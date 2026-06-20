"""由Redis 支持的短期对话内存
消息按 用户/会话存储，并基于TTL（time to live 秒） 过期
当消息数量超过COMPRESSION_THRESHOLD时，较旧的消息会自动被修剪，仅保留最近的消息
"""
import json 
import logging 
from typing import Any
logger=logging.getLogger(__name__)

COMPRESSION_THRESHOLD=10 #当消息超过数量时，会被压缩/修剪
DEFAULT_TTL=1800 #默认TTL 半小时


class ShortTermMemory:
    """
    基于Redis 的短期会话内容
    功能：
    - 按用户/会话的键隔离('memory:short:{user_id}:{session_id}')
    - 基于TTL 的自动过期(默认半小时，可配置)
    - 当超过COMPRESSION_THRESHOLD 时，自动修剪旧消息，仅保留最近的消息
    - 优雅降级:如果redis 不可用，操作将变为空操作
    用法：
       mem=ShortTermMemory()
       await mem.initialize()
       await mem.save_messages("user1","s1",messages)
       msgs=await mem.get_messages("user1","s1")
       await mem.close()

    """
    def __init__(self,redis_url:str="redis://localhost:6379",ttl:int=DEFAULT_TTL)->None:
        self._redis_url=redis_url
        self._ttl=ttl
        self._client:Any=None
        self._available:bool=False
    #-----------------------------------------------------
    #Lifecycle
    #-----------------------------------------------------
    async def initialize(self)->None:
        """Concect to redis,set _available=false on failure(no exception raised)
        异步连接到redis 服务器，失败时不会抛出异常，而是标记为不可用"""
        try:
            import redis.asyncio as aioredis 
            self._client=aioredis.from_url(
                self._redis_url
                decode_responses=True,# 自动将redis 返回的字节解码为字符串
                socket_connect_timeout=2,# 连接超时 2秒
                socket_timeout=2, #读写超时 2秒
                health_check_interval=30,# 每30秒检查一次连接健康状态
                retry_on_timeout=True #超时自动重试
            )
            #self._client 是一个redis 异步客户端对象 type(self._client)
            await self._client.ping()
            self._available=True
            logger.info("ShortTermMemory:Reedis connnected at %s",self._redis_url)
        except Exception as exc:
            logger.warning(
                "ShortTermMemory:Redis unavailable (%s ) short-term memory disable.",exc)
            self._available=False
    async def close(self)->None:
        """关闭redis 连接"""
        if self._client is not None:
            try:
                await self._client.aclose()
            except Exception:
                pass

    #--------------------------------------------------------
    # public api
    #-------------------------------------------------------
    async def get_messages(self,user_id:str,session_id:str)->list[dict[str,Any]]:
        """
        给定user_id 或session_id，返回存储的内容
        返回空列表当redis 断开连接或key is missing
        """
        if not self._available:
            return []
        try:
            data =await self._client.get(self._key(user_id,session_id))
            #Json 字符串-> python 对象
            return json.loads(data) if data else []
        except Exception as exc:
            logger.warning("SHortTermMemory.get_messages failed %s",exc)
            self._available=False
            return []

    async def save_messages(self,user_id:str,session_id:str,messages:list[dict[str,Any]])->None:
        """保存消息到redis
        检查redis是否可用，否，直接返回，是则检查消息数量是否超过阈值，是则压缩消息，否，则将消息序列化为json 存储到redis（带过期时间）"""
        if not self._available:
            return 
        try:
            if len(messages)>COMPRESSION_THRESHOLD:
                messages=self._trim(messages)
            await self._client.set(
                self._key(user_id,session_id),
                json.dumps(messages,ensure_ascii=False),
                ex=self._ttl, #半小时后自动删除
            )
            logger.debug("ShortTermMemory:saved %d messages for %s:%s",len(messages),user_id,session_id)
        


        except Exception as exc:
            logger.warning("ShortTermMemory.save_messages failed: %s",exc)
            self._available=False
    async def append_messages(self,user_id:str,session_id:str,role:str,content:str)->None:
        """append a single message and re-persist"""
        messages=await self.get_messages(user_id,session_id)
        messages.append({"role":role,"content":content})
        await self.save_messages(user_id,session_id,messages)
    async def clear(self,user_id:str,session_id:str)->None:
        """删除给定user_id,session_id 的所有消息 """
        if not self._available:
            return 
        try:
            await self._client.delete(self._key(user_id,session_id))
        except Exception as exc:
            logger.error("ShortTermMemory.clear failed: %s",exc)
    @property
    def available(self)->None:
        """true if redis is reachable"""
        return self._available
    
    @staticmethod
    def _key(user_id:str,session_id)->str:
        return f"memory:short:{user_id}:{session_id}"










    @staticmethod 
    def _trim(messages:list[dict[str,Any]])->list[dict[str,Any]]:
        """keep system messages +the 6 most recent non-system messages"""
        system_msgs=[m for m in messages if m.get('role')=='system']
        other_msgs=[m for m in messages if m.get('role')!='system']
        return system_msgs+other_msgs[-6:]