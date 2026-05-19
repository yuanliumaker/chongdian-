### LangGraph

#### LangGraph 的五大核心优势：

1. 持久化执行：不仅保存状态，更保存执行上下文。任何故障后皆可无缝恢复，确保建造过程永不中断。
2. 完整的内存管理：融合短期工作记忆与长期持久记忆，为智能体赋予真正的上下文感知能力
3. 人在回路：强大的中断机制，允许架构师在关键节点介入，审核与引导，实现人机协同
4. 生产级可靠：经过Kalma等公司的实战，提供工业级稳定性
5. 深度可观测性：与LangSmith无缝集成，将复杂的执行路径可视化，让每一次建造都有迹可循。

State: 图的记忆与血液。所有数据通过State在节点间传递和更新。它是LangGraph的核心，State是 一切之基石，是LangGraph应用的核心数据结构。它定义了应用的所有数据，在所有节点间传递，并被持久化保存。Reducer则定义状态如何被安全地、原子化地更新。Checkpoint是LangGraph的游戏存档机制(类似断点续存)，在每个节点执行后自动保存状态，可以随时恢复到任意历史节点。

![](D:\个人充电\RAG\7.png)

### 实战：构建智能内容审核系统 

任务：审核用户提交的文本，判断是否包含不当内容

挑战：如何在成本、速度与准确性之间找到最佳平衡

将对比两种实现路径：

* 路径1:workflow 实现
* 路径2：Agent实现

```python
from typing import TypeDict,Literal 
from langgraph.graph import StateGraph,START,END
from langchain.chat_models import init_chat_model
from langchain.messages import SystemMessage,HumanMessage
#State 定义
#TypeDict 用于定义字典的结构 注意 TypeDict 的键也必须是str类型
class AgentModerationState(TyepDict)：
	content:str
    analysis:str
    decision:str # "approved" | "rejected" | "need_review"
    reasion:str
    confidence:float
model=init_chat_model(
	"Qwen/Qwen-8b",
    model_provider="openai",
    base_url=...
    api_key=api_key
    temperture=0
    
	)
==================节点实现=================
def analyze_content(state:AgentModerationState)->dict:
    """使用LLM 分析内容"""
    content=state["content"]
    system_prompt="""你是一个内容审核助手。分析给定的内容，判断是否包含
    1.不当言语（脏话、侮辱）
    2.垃圾信息（广告、刷屏）
    3.敏感话题（政治、暴力、色情）
    请以JSON格式返回:
    {
    	"has_issues":true/false,
    	"issues":["issues1","issues2"],
    	"severity":"low/medium/high",
    	"confidence":0.0-1.0
    }
    """
    messages=[SystemMessage(content=system_prompt),
             HumanMessage(content=f"内容：{content}")]
    response=model.invoke(messages)
    return {"analysis":response.content}
def make_agent_decision(state:AgentModerationState)->dict:
    """基于LLM分析做决策"""
    analysis=state["analysis"]
    content=state["content"]
    system_prompt="""基于之前的分析结果，做出审核决策:
    --approved:内容正常，通过
    --rejected:明显违规，直接拒绝
    --needs_review:需要人工审核
    返回JSON 格式：
    {
    	"decision":"approved/rejected/needs_review",
    	"reason":"简短说明",
    	"confidence":0.0-1.0
    }
    """
    messages=[SystemMessage(content=system_prompt),
             HumanMessage(content=f"原内容：{content}\n\n 分析结果：{analysis}")]
    response=model.invoke(messages)
    #简化处理，直接解析响应 实际应用中应该用JSON mode
    import json
    try:
        results=json.loads(response.content)
        return {
            "decision":results["decision"],
            "reason":results["reason"],
            "confidence":results["confidence"]
        }
    except:
        return {
            "decision":"needs_review",
            "reason":"分析结果解析失败",
            "confidence"：0.0
        }
    
    
    
#===路由函数===    
def should_auto_decide(state:AgentModerationState)->Literal["decide","review"]:
	"""根据分析结果确定是否需要人工"""
    #这里可以添加更复杂的逻辑 例如如果分析中提到高风险，直接赚人工
    if "high" in state.get("analysis","").lower():
        return "review"
    #否则，直接取decide 的状态结果
    return "decide"
def human_review_placeholder(state:AgentModerationState)->dict:
    """人工审核占位符(实际应用中会中断等待人工)"""
    return  {
        "decision":"needs_review",
        "reason":"已转人工审核",
        "confidence":1.0
    }
#==================构建Agent graph============
agent_graph=StateGraph(AgentModerationState)
agent_graph.add_node("analyze",analyze_content)
agent_graph.add_node("decide",make_agent_decision)
agent_graph.add_node("human_review",human_review_placeholder)
agent_graph.add_edge(START,"analyze")
agent_graph.add_conditional_edges("analyze",
                                  should_auto_decide,
                                  {
                                      "decide"："decide",
                                      "review":"human_review"
                                  }#根据should_auto_decide 返回结果决定下一步走向哪个节点，返回review则走向humam_review节点
                                 )
agent_graph.add_edge("decide",END)
agent_graph.add_edge("human_review",END)
agent_app=agent_graph.compile()
from IPython.display import Image,display
try:
    display(Image(agent_app.get_graph(xray=True).draw_png()))
except Exception as e:
    print("渲染图失败")
    
    
```

 ![](./8.png)![](./9.png)

### 复杂AI应用的核心挑战

* 状态丢失： 如何在漫长的交互中保持上下文

* 长期记忆：如何让智能体跨会话学习和记忆

  ![](./14.png)

  ![](./15.png)

* 执行中断：任务失败或重启后如何恢复

* 可维护性：如何构建清晰、可拓展的数据流

### 四大核心能力

* 动态控制：条件路由与循环

  * 条件路由：超越简单的线性流程，根据实时数据和逻辑动态选择执行路径

  * LLM驱动路由：利用大模型的推理能力，实现复杂的、语义驱动的决策

  * 循环模式：赋予agent "思考-行动"的能力，通过迭代不断接近目标

    ![](./10.png)

* 实时透明：Streaming 流式输出

  * 为什么要Streaming 
    1. 提升用户体验：在长耗时任务中提供即时反馈，避免用户焦虑
    2. 实时过程监控：观察Agent的思考过程，而不仅仅是最终结果
    3. Token-by-token 输出：实现类似chatgpt的打字机效果

  * 三种streaming 模式

    1. values-完整状态

       * 传输内容：返回图的当前完整State(状态)
       * 触发时机：每个节点（node）执行结束后
       * 数据格式：包含State中定义的所有字段(即使某些字段没变，也会一起返回)

       适用场景：

       * 你需要前端页面始终同步展示所有的上下文信息

       * 调试时想看每一步执行完后，整体状态变成了什么样

       * 缺点：如果State非常大（比如存了上百轮对话历史），每次都传输全量数据会浪费带宽

         ![](./12.png)

    2.updates --状态更新 告诉我刚刚发生了什么变化

    * 传输内容：返回刚刚执行完的那个节点所产出的输出(即对State的修改量)

    * 触发时机：每个节点执行结束后

    * 数据格式：一个字典，key 是节点名称，value 是该节点的输出结果

    * 适用场景： 

      * 构建多Agent 系统时，想知道具体是哪个Agent 在干活，以及它产出了什么 

      * 节省带宽，只传输变化的数据
      * 前端只需要追加显示新产生的消息，而不需要刷新整个页面

      

    3. messages -Token流 --- 别等说完，想到一个字就告诉我一个字
       * 传输内容：LLM 生成的token 词元以及相关的元数据
       * 触发时机：在节点执行过程中，LLM 生成的内容的瞬间(实时)
       * 数据格式：通常是（message_chunk,metadata）的元组
       * 核心区别： 前两种模式都要等一个节点彻底跑完代码才返回数据(step-by-step),而messages 是在节点内部一边跑一边返回
       * 适用场景：
         1. ChatGpt式的打字机效果：让用户感觉AI响应很快，不用等整个恢复生成完
         2. 实时反馈：在长文本生成任务中提供视觉反馈。

* 人机协作：Interrupts 人工干预

  1. 人工审核：在关键决策点暂停，等待人工批准

  2. 动态修正：允许用户在流程中修改数据或重试失败步骤

  3. 信息注入：在AI需要额外上下文时，由人类提供

     Core Function:'Interrupt()'-在图的任何节点设置断点，无缝等待外部输入

* 系统韧性：Time Travel 状态回溯

  * 查看历史：完整复现每一次执行的完整状态历史

  * 回溯状态：将系统恢复到过去的任意一个时间点

  * 创建分支：从历史状态出发，探索新的可能性或修正错误

    关键应用场景：调试分析、测试、审计追踪、实现撤销操作

### 实战：构建交互式内容审核工作流

![](./11.png)

```python
"""
综合实战：交互式内容审核工作流
功能：
- 自动内容分析
- 流式输出分析进度
- 多级人工审核 (Interrupt)
- 历史追溯(time travel)
- 可撤销决策
"""
from typing import TyepDict,Annotated,Literal
from langgraph.graph import StateGraph,START,END
from langgraph.graph.message import add_messages
from langgraph.checkpoint.sqlite impoet SqliteSaver
from langgraph.types import interrupt
from langgraph.messages imort HumanMessage,SystemMessage
import sqlite3
import json 
import time 
#==========================
# State 定义
#==========================
class ContentReviewState(TypeDict):
    #内容信息
    content_id:str
    content:str
    content_type:str #"article","comment","post"
    #分析结果
    toxicity_score:float
    spam_score:float
    quality_score:float
    ai_recommendation:str
    #审核流程
    review_level:int #1,2,3
    reviewer_decision:Annotated[list,lambda old,new:old+new]
    final_decision:str #"approved","rejected","flagged"
    #元数据
    processing_steps:Annotated[list,lambda old,new:old+new]
    created_at:str
    reviewed_at:str
#==========================
#分析节点
#==========================
def analyze_toxicity(state:ContentReviewState)->dict:
    """分析毒性"""
    print("分析毒性")
    time.sleep(0.5)
    content=state["content"]
    prompt=f"""
    分析一下内容的毒性(0.0-1.0)：
    {content}
    只返回数字
    """
    try:
        response=model.invoke([HumanMessage(content=prompt)])
        score=float(response.content.strip())
    except:
        score=0.0
    return {
        "toxicity_score":min(max(score,0.0),1.0),
        "processing_steps":["分析毒性完成"]
    }
def analyze_spam(state:ContentReviewState)->dict:
    """分析垃圾信息"""
    print("分析垃圾信息")
    time.sleep(0.5)
    content=state["content"]
    prompt=f"""
    分析一下内容是否为垃圾信息(0.0-1.0):
    {content}
    只返回数字
    """
    try:
        response=model.invoke([HumanMessage(content=promt)])
        score=float(response.content.strip())
    except:
        score=0.0
    return {
        "spam_score":min(max(score,0.0),1.0),
        "processing_steps":["分析垃圾信息完成"]
    }
def analyze_quality(state:ContentReviewState)->dict:
    """分析内容质量"""
    print("分析内容质量")
    time.sleep(0.5)
    content=state["content"]
    prompt=f"""
    分析一下内容质量(0.0-1.0):
    {content}
    只返回数字
    """
    try:
        response=model.invoke([HumanMessage(content=promt)])
        score=float(response.content.strip())
    except:
        score=0.0
    return {
        "quality_score":min(max(score,0.0),1.0),
        "processing_steps":["分析内容质量完成"]
    }
    
def make_ai_recommendation(state:ContentReviewState)->dict:
    """
    AI 综合建议
    """
    print("生成AI 建议")
    toxicity=state["toxicity_score"]
    spam=state["spam_score"]
    quality=state["quality_score"]
    #规则基于的建议
    if toxicity>0.7 or spam>0.7:
        recommendation="auto_reject"
    elif toxicity <0.3 and spam<0.3 and quality>0.6:
        recommendation="auto_approve"
    else:
        recommendation="human_review"
    return {
        	"ai_recommendation":recommendation,
        	"processing_steps":["AI 建议生成完成"]
        	
    }
#==========================
# 路由决策
#==========================
def route_by_ai_recommendation(state:ContentReview)->Literal["auto_approve","auto_reject","level1_review"]:
	"""根据ai建议选择approve，reject或者人工审核"""

def route_after_level2(state:ContentReview)->Literal["approve","reject","flag"]:
    """进一步审核"""
#==========================
# 审核节点
#==========================
def level1_review_node(state:ContentReviewState)->dict:
    """一级审核(Interrupt)"""
    print("\n"+"="*60)
    print("一级审核")
    print("="*60)
    print(f"内容：{state['content']}")
    print(f"毒性分数：{state['toxicity_score']:.2f}")
    print(f"垃圾分数：{state['spam_score']:.2f}")
    print("="*60 +"\n")
    #中断，等待审核决策
    decision=interrupt({
        "type":"level1_review",
        "content":state['content'],
        "score":{
            "toxicity":state["toxicity_score"],
            "spam":state["spam_score"],
            "quality":state["quality_score"]
        },
        "options":["approve","escalate","reject"]
    }
    )
    return {
        "review_leval":1,
        "reviewer_decisions":[{
            "level":1,
            "decision":decision,
            "timestamp":time.time()
            
        }],
        "processing_steps":["一级审核完成"]
    }
def level2_review_node(state:ContentReviewState)->dict:
    """二级审核(高级)"""
    print("\n"+"="*60)
    print("二级审核(高级)")
    print("="*60)
    print(f"内容:{state["content"]}")
    print(f"一级审核决策：{state["review_decision"]}")
    print("="*60+"\n")
    decision=interrupt({
        "type":"level2_review",
        "content":state["content"],
        "previous_decision":state["reviewer_decisions"],
        "options":["approve","reject","flag"]
    })
    return {
        "review_level":2,
        "reviewer_decisions":[
            {
                "level":2,
                "decision":decision,
                "timestamp":time.time(),
                
            }
        ],
        "processing_steps":["二级审核完成"]
    }
#=======================
#最终处理节点
#=======================
    
#======================
#构建流程
#=======================
agent_graph=StateGraph(AgentModerationState)
agent_graph.add_node("analyze_toxicity",analyze_toxicity)
agent_graph.add_node("analyze_spam",analyze_spame)
agent_graph.add_node("analyze_quality",analyze_quality)
agent_graph.add_node("ai_recommendation",make_ai_recommendation)
agent_graph.add_node("level1_review",level1_review_node)
agent_graph.add_node("level2_review",level2_review_node)
agent_graph.add_node("auto_approve",auto_approve_node)
agent_graph.add_node("auto_reject",auto_reject_node)
agent_graph.add_node("approve",approve_node)
agent_graph.add_node("reject",reject_node)
agent_graph.add_node("flag",flag_node)



agent_graph.add_edge("START","analyze_toxicity")
agent_graph.add_edge("analyze_toxicity","analyze_spam")
agent_graph.add_edge("analyze_spam","analyze_quality")
agent_graph.add_edge("analyze_quality","ai_recommendation")
agent_graph.add_conditional_edges(
					"ai_recommendation",
					route_by_ai_recommendation
    				{
                        "auto_approve":"auto_approve",
                        "auto_reject":"auto_reject"
                        "level1_review":"level1_review"


                    }
	)
agent_graph.add_conditional_edges(
					"level2_review",
    				route_after_level2,
    				{
                        "approve":"approve",
                        "reject":"reject",
                        "flag"："flag"
                    }
)
#所有终点流向END
for node in ["auto_approve","auto_reject","approve","reject","flag"]:
    agent_graph.add_edge(node,END)
#编译 (使用SQLite checkpoint)，配置checkpointer,实现工作流状态的断点续传和历史回溯能力
checkpointer=SqliteSaver(sqlite3.connect("content_review.db",check_same_thread=False))
#传入checkpointer 后，agent 的每一步执行都会自动保存状态快照
agent.app=agent_graph.compile(checkpointer=checkpointer)
display_graph(agent_graph)
    

```



### 智能架构：构建多智能体协作系统

从单一瓶颈到协同智能

* 现状：单一agent

  1. 职责不清
  2. 难以维护
  3. 无法实现专业化
* 未来：多智能体系统

  1. 专业分工
  2. 简单清晰
  3. 独立开发与测试

#### 核心基石：Subgprah

Subgraph(子图)是嵌套在主图中的一个完整的图，它本身是一个独立的graph,拥有自己的State,Nodes,和edges,并可以被当做一个节点在主图中使用

#### 为什么Subgraph 是构建复杂系统的关键

* 模块化：将复杂逻辑封装成独立的、可管理的子图
* 可复用：同一个子图可以在系统的不同部分被多次调用
* 清晰：保持主图的逻辑简洁，将实现细节隐藏在子图中
* 独立测试：每个子图都可以作为独立单元进行开发和验证

问题：主图和子图的state 通常是不同的，如何高效、安全的传递数据

解决方案：定义 一个清晰的状态映射函数，精确控制两个图之间的数据流

* 顺序协作：Agent按顺序执行，每个agent 的输出是下一个agent的输入。适合文档处理，数据清洗等流水线任务
* 并行协作：多个agent 同时执行，任务互不依赖。适合多角分析，并行数据采集等场景。
* 主控专家：主控agent 分配任务给多个专家agent ，并整合结果。适用于客服系、研究助理、复杂决策
* 协商模式：多个agent通过投票或协商达成一致策略。用于需要鲁棒性和多视角验证的决策系统。

### 架构实战：构建旅行规划助手

机票查询agent 酒店预定agent 活动推荐agent，预算管理agent。 主控agent 接收用户请求，将其分解并分配给各个专家agent ,最后汇总信息生成一份完整的旅行计划。

```python 
pip install langchain langchain-openai langgraph-checkpoint-sqlite
pip installl pygraphviz
```



