### 大模型私有化部署基础

#### 大模型服务的需求是什么

* 好用：不仅能快速适配市面上主流的开源大模型，还能让用户无缝接入现有的智能化应用或业务系统流程中
* 多用户支持：大模型在线服务必须能够同时支持多个用户
* 高吞吐量和低延迟：有效地处理大量请求并快速返回响应

#### 大模型服务使用方案概览

* Huggingface Transformer 本地部署 
  1. 优点：私有化部署，安全靠谱
  2. 缺点：需要GPU ,只能自己用

* 大模型厂商的开放服务平台
  1. 优点：免费
  2. 缺点：数据无隐私，无法批量调用
* 大模型厂商-LLM API 服务
  1. 优点：不需要GPU,批量调用，高效接入
  2. 缺点：数据无隐私，要付费购买服务
* 开源推理框架部署API 服务
  1. 优点：数据隐私，不需要付费购买服务，批量调用，快速接入
  2. 缺点：需要自备gpu 

#### vLLM 

vLLM是一个开源的大模型推理加速框架，通过PagedAttention 高效的管理attention中缓存的张量

实现了比HuggingFace Transformers 高14-24倍的吞吐量

优化的核心：提升内存(显存)的利用效率->GPU内存碎片化、太慢

#### 动手构建大模型推理服务

1.配置环境

conda create -n vllm python=3.9

2.安装vLLM

pip install vllm 

pip show vllm

3.从HuggingFace /Modelscope 下载模型文件

```py
#安装依赖
pip install -U huggingface_hub
#设置环境变量
export HF_ENDPOINT=https://hf-mirror.com
#下载模型到指定路径
huggingface-cli download --resume-download  Qwqen/Qwen3-8B --local-dir {local_path} 

```

4 .部署OpenAI API服务

```py
#使用两卡来部署QwQ-32B
CUDA_VISIBLE_DEVICES=0,1 vllm serve {local_path}\
--api-key abc123\ #设置api-key
--served-model-name Qwen/Qwen3-8b \#API 服务的模型名称
--max_model_len 4096 \# 最大处理长度(输入prompt +生成内容的token总数)
--tensor-paraller-size 2 \ #张量并行数量，和使用gpu卡数保持一致
--port 7890
```



