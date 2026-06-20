import operator 
from typing import Annotated,TypeDict,Any,Sequence 
from langchain_core.messages import BaseMessage
class AgentState(TypeDict):
    """
    Langgraph 全局状态
    负责在router、各个子agent 以及memory之间传递信息
    """
    user_id:str
    session_id:str
    # Annotated 用于给类型添加额外的元数据/信息
    messages:Annotated[Sequence[BaseMessage],operator.add]
    #用于标记下一个走向哪个节点的路由标记
    next_agent:str
    #注入的记忆信息（长短期记忆提取出的背景上下文）
    memory_context:str
    #工具调用的附带信息或元数据 key:str,value:Any
    metadata:dict[str,Any]
class AgentOutput(TypeDict):
    """
    agent 执行的标准输出
    """
    response:str
    tool_calls:list[dict[str,Any]]
    metadata:dict[str,Any]

    