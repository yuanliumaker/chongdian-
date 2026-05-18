# Prompt Engineering 提示工程

## 使用prompt 的目的

* 固化一套prompt 到程序中，成为系统功能的一部分，比如每天生成  公司的简报，AI客服系统，基于公司知识库的问答等

## prompt  调优

* 如果知道训练数据是怎么样的，参考训练数据来构造prompt 是最好的。
* 高质量prompt的核心要点：
  1. 具体、丰富、少歧义
* prompt 的典型构成
  1. 角色：给AI定义一个最匹配任务的角色
  2. 指示：对任务进行描述
  3. 上下文：给出与任务相关的其他背景信息（尤其在多轮交互中）
  4. 例子：必要时给出举例，学术中称为one-shot learning,few-shot learning,
  5. 输入：任务的输入信息，在提示词中明确的标示出输入
  6. 输出：输出的格式描述，以便后续模块自动解析模型的输出
     * 输出格式定义的更精细
     * ![](./5.png)

​	7.加入垂直知识：加入指定情况下的回答模板，这样话术更专业 

​	8.增加约束

注：我们发给大模型的prompt,不会改变大模型的参数。 所以，多轮对话，需要每次都把对话历史带上(很费token)。

大模型应用架构师应该怎么做？

1. 怎么样更准确？ 让更多的环节可控
2. 怎样更省钱？减少prompt 长度
3. 怎样让系统简单好维度？

## 多轮对话系统的基本模块和思路

1. 把输入的自然语言对话，转成结构化的标示
2. 从结构化的表示，生成策略
3. 把策略转成自然语言输出

## 进阶技巧--思维链（chain of thoughts ,cot）

* 它是偶然被发现的（Open AI 的人在训练时没想过会这样）

* 有人在提问时以Let's think step by step 开头，结果发现AI 会把问题分解成多个步骤，然后逐步解决，使得输出的结果更加准确

* 思维链的原理

  1. 让AI生成更多相关的内容，构成更丰富的上文，从而提升下文正确的概率
  2. 对涉及计算和逻辑推理等复杂问题，尤为有效

  ```python
  from openai import OpenAI
  from dotenv import load_dotenv,find_dotenv
  _=load_dotenv(fine_dotenv())
  client=OpenAi()
  def getJ_completion(promt,model="gpt-3.5-turbo"):
      messages=[{"role":"user","content":prompt}]
      response=client.chat.completions.create(
      	model=model,
      	messages=messages,
      	temperature=0,
      )
      return response.choices[0].message.content
  instruction="""
  给定一段用户与手机流量套餐客服的对话，你的任务是
  判断客服介绍产品信息的准确性
  当向用户介绍流量套餐产品时，客服人员必须准确提及产品名称，月费价格和月流量总量，上述信息缺失一项或多项，都算信息不准确
  已知产品包括：
  经济套餐：月费50元，月流量10G
  畅游套餐：月费180元，月流量100G
  无线套餐：月费300元，月流量1000G
  校园套餐：月费150元，月流量200G,限在校生办理
  
  输出描述
  output_format="""
  以JSON格式输出。
  如果 信息准确，输出：{"accurate":true}
  如果信息不准确，输出：{"accurate":false}
  """
  context="""
  用户：你们有什么流量大的套餐
  客服：您好，我们现在正在推广无线套餐，您感兴趣吗
  """
  """
  prompt=f"""
  {insturction}
  {output_format}
  请一步一步分析一下对话：
  {context}
  """
  response=get_complection(prompt)
  print(response)
  ```

  

### 自洽性（self-consistency）

* 一种对抗幻觉的手段。就想我们做数学题，要多次验算一样。同样prompt跑多次，通过投票选出最终结果(下图去掉请一步一步分析)

  ![](./6.png)

