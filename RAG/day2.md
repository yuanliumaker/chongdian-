###  AI工程化

![](./3.png)

#### 大模型调用与函数调用 --能力层 掌握与LLM 交互的基础能力

OpenAI Function Calling 原理

OpenAI 的Function Calling(现称为Tool Calling)是构建智能Agent的核心技术之一，它改变了传统LLM 直接生成答案的模式，转而让模型“思考”是否需要调用外部工具来完成任务

一个Agent Loop(代理循环):

User input 

-> LLM 判断是否调用工具

->若是，->输出tool_call(Json)

-> 执行工具获取结果

-> 将结果注入上下文再次输入LLM

-> LLM 生成最终回复

Function calling 的工程意义

* 解耦：模型只负责要不要查，不负责怎么 查
* 智能调度：实现多工具协同、条件判断、链式调用
* 易于拓展：新增工具无需改主逻辑，只需注册
* 可观察性：能追踪每一步决策和动作
* 安全性：可在执行前审查tool_call 参数，防注入
* 支持复杂流程

### 工程化组件的价值

组件化思想：以langchain 和langgraph 为例

核心区别一句话：langchain 是工具库，langgraph 是流程引擎

用langchain来加载文档、调用模型、执行工具，用langgraph 来定义：谁先执行？什么条件下重试？失败后走哪个分支

### Tool Calling 之外的工程强化手段

1. 流式输出
2. 异步调用与批处理
3. 超时控制与重试策略
4. 上下文管理与长度优化
5. 工具调用审批机制
6. 结构化输出
7. 认证与安全头管理
8. 限流、熔断与降级策略
9. 监控、日志与链路追踪
10. 输入净化与提示词注入防护

### langchain 与langgraph 

![](./4.png)

### Llamaindex 与知识增强系统 --数据层，解决“如何让AI企业内部信息”的问题

