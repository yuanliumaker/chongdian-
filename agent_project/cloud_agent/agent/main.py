"""
多智能体云客服系统的主入口

该模块提供了一个CLI 接口，用于与基于LangGraph的多智能体进行交互
并集成了FastMCp 工具和长/短期内存

用法：python main.py # 交互模式
python main.py --query #单次查询模式
"""
import argparse
import asyncio 
import logging
import os
import sys
import uuid
from pathlib import Path
from typing import Any
#设置环境变量 如果环境变量不存在，则设置为默认值，如果环境变量已经存在，则保留原值
os.environ.setdefault("GRPC_VERBOSITY", "ERROR")
os.envrion.setdefault("GRPC_TRACE","")

# 将当前路径的父路径添加到到导入路径
sys.path.insert(0,str(Path(__file__).parent))


#确保所有平台上的stdin/stdout 都使用utf-8 errors='replace'：遇到无法编码的字符时用 � 替换
if hasattr(sys.stdin,'reconfigure'):
    sys.stdin.reconfigure(encoding='utf-8',errors='replace')
if hasattr(sys.stdout,'reconfigure'):
    sys.stdout.reconfigure(encoding='utf-8',errors='replace')



from core.workflow.state import AgentState
from core.memory import MemoryManager 
def setup_logging(log_level:str="INFO")->None:
    """
    为应用程序配置日志记录
    """
    logging.basicConfig(
        level=getattr(logging, log_level.upper()),
        #日志格式 时间戳 日志级别 用户输出的内容
        format="[%(asctime)s] %(levelname)s - %(message)s",
        handlers=[logging.StreamHandler(sys.stdout)]
    )
async def _extract_memory_context(memory:MemoryManager,user_id:str,session_id:str,query:str)->str:


if __name__=="__main__":
    pass