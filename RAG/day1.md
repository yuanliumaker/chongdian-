### Milvus

1. milvus 为何如此快速

   * 硬件感知优化：为了让milvus适应各种硬件环境，专门针对多种硬件架构和平台优化了其性能，包括AVZ512,SIMD，GPU和NVMe SSD
   * 高级搜索算法： Milvus 支持多种内存和磁盘索引/搜索算法，包括IVF，HNSW，所有这些算法都经过了深度优化，与FAISS 等相比，Milvus性能提高了30%~70%
   * c++搜索引擎：向量数据库性能的80%以上取决于其搜索引擎，Milvus集成了大量硬件感知代码优化，从汇编级向量到多线程并行化和调度，以充分利用硬件能力

   2. milvus 支持的搜索类型
      * ANN搜索：查找最接近查询向量的前k个向量
      * 过滤搜索：在指定的过滤条件下执行ANN搜索
      * 范围搜索：查找查询向量指定半径范围内的向量
      * 全文搜索：基于BM25的全文搜索
      * rerankers:根据附加标准或辅助算法调整搜索结果顺序，完善初始ANN搜索结果
      * 获取：根据主键检索数据
      * 查询：使用特定表达式检索数据

   

   ```python
   # 导入必要的库
   from pymilvus import MilvusClient 
   import numpy as np 
   client=MilvusClient("./milvus_demo.db")
   # 创建集合collection 
   # 集合类似于关系型数据库中的表
   client.create_collection(
       collection_name="demo_collection",#集合名称
       dimension=384# 向量的维度为384
   )
   # 准备数据：文档、向量和其他字段
   docs=[
       "Artificial intelligence was founded as an academic discipline in 1956",
       "Alan Turing was the first person to conduct substantial research in AI",
       "Born in Maida vale,london,Turing was reised in southern England",
   ]
   # 为每段文本生成一个随机的384维向量
   #那么这个向量应该是[3,384]
   vector=[[np.random.uniform(-1,1) for _ in range (384)] for _ in range(len(docs))]
   print(len(vector))
   # 将文档、向量、ID和主题打包成字典格式
   # 每个字典包含以下字段：
   # id:唯一标识符
   # vector:向量数据
   #text：文本内容
   # subject:主题标签,(这里是history)
   data=[
       {"id":i,"vector":vector[i],"text":docs[i],"subject":"history"}
       for i in range (len(vector))
   ]
   # 将数据插入到集合中
   res=client.insert(
       collection_name="demo_collection",
       data=data
   )
   print("insert result",res)
   # 执行查询操作
   # 根据条件筛选记录，类似于sql查询
   res=client.query(
       colleciton_name="demo_collection",
       filter="subject=='history'",
       output_fields=["text","subject"],
   )
   # 输出查询结果 通常返回成功状态或插入的记录数
   print("query result",res)
   # 执行相似性搜索
   # 在集合中查找与查询向量最相似的记录
   res=client.search(
       collection_name="demo_collection",
       data=[vector[0]],#查询向量(这里使用了第一个文档的向量)
       filter="subject=='history'",
       limit=2,#返回的最大结果数量
       output_fields=["text","subject"],
   )
   print("search result",res)
   
   #删除记录
   # 根据条件删除记录
   res=client.delete(
       collection_name="demo_collection",
       filter="subject=='history'",
   
   )
   print("delete result",res)
   ```

   ```python
   3
   insert result {'insert_count': 3, 'ids': [0, 1, 2]}
   query result data: ["{'id': 0, 'text': 'Artificial intelligence was founded as an academic discipline in 1956', 'subject': 'history'}", "{'id': 1, 'text': 'Alan Turing was the first person to conduct substantial research in AI', 'subject': 'history'}", "{'id': 2, 'text': 'Born in Maida vale,london,Turing was reised in southern England', 'subject': 'history'}"], extra_info: {}
   search result data: [[{'id': 0, 'distance': 1.0000001192092896, 'entity': {'text': 'Artificial intelligence was founded as an academic discipline in 1956', 'subject': 'history'}}, {'id': 1, 'distance': 0.06792589277029037, 'entity': {'text': 'Alan Turing was the first person to conduct substantial research in AI', 'subject': 'history'}}]]
   delete result [0, 1, 2]
   
   ```

   

### RAG的高级解决方案

* 向量数据库：Milvus,Chroma,PostgreSQL等
* 数据的加载：html,markdown,pdf,excel,word等
* 数据的切片：标题，段落，分隔符，语义等
* 嵌入模型：openai,bge-large
* 检索器：ANN,全文检索，过滤检索，混合检索，分组
* 重排序：加权排序，RRFranker等
* agent+rag 
* graph+rag
* 多源rag 自评测rag等

1.PDF文件加载和切割

pdf中的文本通常通过文本框表示，它们也可能包含图像。pdf解析器可能会执行以下操作的某种组合

* 通过启发式或ML推理将文本框聚合为行、段落或其他结构

* 对图像进行OCR以检测其中的文本
* 将文本分类为属于段落、列表、表格或其他结构
* 将文本构建为表格行或列或键值对

python中有许多pdf解析器集成。有些是简单且相对较低的，有些或支持ocr和图像处理，或执行高级文档布局分析

 * pypdf:它将返回一个Document对象列表--每页一个--在Document 的属性中包含页面文本的单个字符串，它不会解析图像或扫描的pdf页面中的文本

 * Unstructured: 如果需要对文本进行更精细的分割(例如，分割成不同的段落、标题、表格或其他结构)或需要从图像中提取文本，则以下方法适用。它将返回Document对象列表，其中每个对象代表页面上的一个结构。Document的元数据存储页码和与对象相关的其他信息(unstructured 可以在unstructure io 网站提供的服务器，也可以本地部署，本地部署需要hugging face ，利用yolo进行图像识别)

 * Unstructured 解析pdf 的有三种策略：hi-res等

   ![](./13.png)

 * Unstructured解析markdown两种模式:

   * element:将markdown解析为结构化元素(标题、段落、列表等)，每个元素都带有元数据，如类型，层级关系等

   * single:将整个Markdown 文件作为单个文档加载，不保留结构信息

     ```python
     from langchain_community.document_loaders import UnstructuredMarkdownLoader
     loader=UnstructuredMarkdownLoader(file_path=filepath,
                                       mode='element')
     docs=loader.load()
     print(len(docs))
     print(docs[0].metadata)
     print(docs[0].page_content)
     
     ```

   ### 文档切割

   有的时候，利用unstructured 对文档进行更精细的分割时，比如对markdown 分割，会发现分割的document太多，文档切分的过于精细，这时可以利用元数据中的parent id ,将属于同一个parent id 的document 合并；当一个document 中内容太长时，也可以根据语义对长文本进一步 切割

   ### Embeddings 和向量存储

   在RAG的混合检索中，密集嵌入(Dense Embeddings)和稀疏嵌入(Sparse Embeddings)是两种互补的向量表示方法，分别用于捕捉语义信息和关键词匹配

   混合搜素结合了不同搜索范式的优势，以提高检索的准确性和鲁棒性。它充分利用了密集向量搜索和稀疏向量搜索的能力，以及多种密集向量搜索策略的组合，确保对各种查询进行全面而精确的检索

   在这种情况下，使用语义向量相似性和精确关键词匹配两种方法检索候选内容。两者这些方法的结果会被合并、重新排序，并传递给LLM以生成最终答案。这种方法兼顾了精确性和语义理解，对各种查询场景都非常有效。

   * 密集嵌入：bge-large,是由北京智源人工智能研究院推出的开源文本嵌入模型，属于密集嵌入的代表性模型，专为语义检索、问答、聚类等任务优化，主要针对中文优化，但也支持多种语言。
   * 稀疏嵌入：bm25(best matching 25)是一种基于 统计的稀疏检索算法，是信息检索领域最经典的排序函数之一。它是对传统词频-逆文档频率的改进，能够更合理的衡量文档与查询的相关性，广泛应用于搜索引擎和问答系统。
   * BM25的核心算法规避了复杂的语义理解，而是通过关键词匹配的精确程度来计算相关性，工作原理可以归纳为三个关键点：
     * 词频：一个词在文档中出现次数越多，文档可能越相关
     * 逆文档频率：一个词在越少文档中出现，它就越珍贵，权重越高
     * 长度归一化：对长文档进行惩罚，避免它们因内容多而获得虚高的分数
     * 基于BM25生成的就是一种稀疏向量，其维度等于词汇表的大小，大多数维度的值为0

   嵌入向量归一化的优点：

   * 提高相似度计算的稳定性：在许多应用场景中，如余弦相似度计算，归一化后的向量可以避免向量长度不同而导致的相似度偏差，使相似度计算更加专注于向量的方向而非长度
   * 一致性：在某些情况下，归一化可以确保不同批次或不同模型生成的嵌入向量在同一尺度上，便于比较和整合。

### 向量存储的索引

索引是建立在数据之上的附加结构。其内部结构取决于所使用的近似近邻搜索算法。索引可以加快 搜索速度，但在搜索过程中会产生额外的预处理时间、空间和RAM.此外，使用索引通常会降低召回率[^1]( 召回率=查全率(全是指所有的答案都被找到)，召回率分母是所有正确答案的总数，分子是被找出的正确答案数。)(虽然影响可以忽略不计，但仍然很重要)

![](./1.png)

![](./2.png)

### RAG 评价指标

#### 检索模块

1. 准确率(precision)Precision=(检索到的相关文档数量)/(检索到的文档总数) 衡量检索到的结果中有多少是相关的
2. 召回率(recall) Recall=(检索到的相关文档数)/(数据库中所有相关文档的数量) 衡量检索系统能够找到多少比例的所有相关文档
3. F1分数(F1 Score) F1 Score=2*(Precision* * Recall)/(Precision+Recall) 准确率和召回率的调和平均，是一个综合指标
4. 平均精确率(Mean Average Precision Map) 综合了模型的精确率和召回率两个方面的表现

#### RAG的价值

* 核心价值：将外部知识显示注入生成过程，突破模型参数化记忆的静态性与有限性，实现可追溯、可更新、事实增强的推理
* 构建解耦的知识架构：知识检索独立于模型，支持实时更新，多源融合与审计追踪，显著降低知识迭代成本，提升系统可靠性与可控性

* 与Agent tool calling 的本质区别
  * rag:检索是上下文供给，为生成提供增强依据，输出仍由模型主导，本质是知识增强的推理
  * agent 调用工具：动作是任务执行，调用外部API 或函数以完成状态变更或获取确定性结果，本质是决策驱动的行动
  * 
