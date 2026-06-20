"""由Redis 支持的短期对话内存
消息按 用户/会话存储，并基于TTL 过期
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
        """Concect to redis,set _available=false on failure(no exception raised)"""
        try:
            import redis.asyncio as aioredis 
            self._client=aioredis.from_url(
                self._redis_url
                decode_response4s=True,
                socket_connect_timeout=2,
                socket_timeout=2,
                health_check_interval=30,
                retry_on_timeout=True
            )
            await self._client.ping()
            self._available=True
            logger.info("ShortTermMemory:Reedis connnected at %s",self._redis_url)
        except Exception as e:
            logger.warning(
                "ShortTermMemory:Redis unavailable (%s ) short-term memory disable.",exc)
            self._available=False


