# 从零到 LLM 训练／微调工程师：52 周全职路线

> **适用对象**：编程零基础 · 每天可投入 6 小时以上 · 目标是大模型（LLM）训练与微调方向
> **计划周期**：2026-11-25 ～ 2027-11-23（共 52 周）
> **每日提醒**：07:30（北京时间 Asia/Shanghai）
> **环境**：中国大陆网络与平台（镜像源、AutoDL、ModelScope 见第 13 节）
> **打卡文件**：[progress.md](progress.md)

---

## 0. 先说清楚三件事

1. **一年能到什么水平？**
   全职 6 小时 × 每周 6 天 ≈ 每年 1800–2000 小时。这个投入足以让你从零基础走到「能独立完成 7B 级模型的 LoRA/QLoRA 微调、SFT + DPO 后训练、vLLM 部署与评测」的工程师水平，达到可以投递大模型岗位的入门线。
   但「大佬」不是一年能练成的——那需要 3–5 年持续做有分量的项目。这份计划负责把你送上轨道，第 11 节写了第 2–3 年怎么走。

2. **全职 ≠ 每天学 12 小时。**
   每天 6 小时高质量学习（2h 理论 + 3h 动手 + 1h 复盘/英语）比 10 小时低效硬撑更有效。每周留 1 天休息，每天睡够 7–8 小时，每天运动 30 分钟。**倦怠是这份计划最大的敌人。**

3. **计划是活的。**
   落后 1 周以内不调整；落后 2 周以上就砍内容——优先保「项目 + 训练实战」，砍掉选修和重复刷课。每周日复盘时调整下一周。

---

## 1. 目标能力模型

一年后你应该同时具备这 5 块能力：

| 能力 | 具体标准 |
| --- | --- |
| 工程基础 | 熟练 Python；会用 Linux 命令行、Git、Docker；能读懂并改开源代码 |
| 理论基础 | 能手推反向传播；能白板画出 Transformer；理解预训练目标、缩放定律、对齐方法 |
| 训练实战 | 从零训练过 10M–100M 参数 GPT；独立做过 7B 模型的 LoRA/QLoRA 微调与 SFT |
| 后训练 | 理解并实现过 DPO；知道 RLHF/PPO、GRPO 的原理与适用场景 |
| 推理部署 | 用 vLLM 部署模型、做量化、压测，能算清显存和吞吐 |

---

## 2. 总览

| 阶段 | 周次 | 日期 | 主题 | 核心产出 |
| --- | --- | --- | --- | --- |
| P0 | W1 | 11/25–12/01 | 环境与工具 | 开发环境跑通，GitHub 有第一个仓库 |
| P1 | W2–W6 | 12/02–01/05 | Python 编程 | 能独立写 300 行项目 |
| P2 | W7–W11 | 01/06–02/09 | 数学基础 | 手推梯度下降与反向传播；numpy 实现线性/逻辑回归 |
| P3 | W12–W19 | 02/10–04/06 | 机器学习 + 深度学习 | Kaggle 入门赛 + PyTorch 图像/文本项目 |
| P4 | W20–W27 | 04/07–06/01 | Transformer 与 LLM 原理 | 手写 Transformer，训练一个中文小 GPT |
| P5 | W28–W34 | 06/02–07/20 | 大模型训练工程 | 7B 模型 LoRA 微调全流程 |
| P6 | W35–W39 | 07/21–08/24 | 后训练与对齐 | SFT + DPO 项目，前后效果对比 |
| P7 | W40–W44 | 08/25–09/28 | 推理部署与工程化 | vLLM 部署 + 量化 + 压测报告 |
| P8 | W45–W52 | 09/29–11/23 | 作品集与求职 | 1 个开源项目 + 3 篇博客 + 简历 |

**时间分配建议**：理论 30% · 编码/实验 50% · 复盘/英语/社区 20%。

---

## 3. 今天就能做的 5 件事（W1 启动清单）

- [ ] 注册 GitHub 账号，安装 Git，配置 `user.name` / `user.email`
- [ ] 安装 Python 3.12+（Windows 用官方安装包或 `winget`，勾选 Add to PATH）
- [ ] 安装 VS Code，装 Python、Jupyter、GitLens 插件
- [ ] 建一个仓库 `ai-journey`，写下第一个 `hello.py` 并 push
- [ ] 在 [progress.md](progress.md) 里写下今天完成的事（打卡从这里开始）

---

## 4. 分阶段周计划

### P0 · W1：环境与工具（11/25–12/01）

| 周次 | 内容 | 产出 / 验收 |
| --- | --- | --- |
| W1 | Linux/WSL 或 Windows 终端基础；文件与目录、管道、权限；VS Code；Git 基本操作；Python 安装与虚拟环境（venv/uv）；Jupyter；GitHub | 能不看教程完成：新建仓库 → 写脚本 → 提交 → push；能说出 `cd/ls/cat/grep/管道` 的作用 |

**资源**：Git 官方书 [Pro Git](https://git-scm.com/book/zh/v2) 前 3 章；[Python 官方教程](https://docs.python.org/3/tutorial/) 第 1–2 章；B 站「Git 教程」任选一个 1 小时版本。

**验收**：终端里 10 条常用命令不查资料；Git 的 add/commit/push/branch 能独立完成。

> **编辑器选择**：首选 VS Code（后面连 AutoDL 远程开发也靠它）；不想装可以用 PyCharm Community（免费）。**DevEco Studio 是鸿蒙开发工具，不适合 Python/AI 学习**，详见文末 FAQ。

---

### P1 · W2–W6：Python 编程（12/02–01/05）

| 周次 | 主题 | 具体内容 | 产出 |
| --- | --- | --- | --- |
| W2 | 基础语法 I | 变量、类型、输入输出、if/for/while、函数、作用域 | 20 道基础练习 |
| W3 | 基础语法 II | list/dict/set/tuple、字符串、文件读写、异常处理 | 命令行通讯录 |
| W4 | 进阶 | 模块与包、类与对象、迭代器/生成器、装饰器入门、类型注解 | 用类重写通讯录 |
| W5 | 常用库 | numpy、pandas、matplotlib；虚拟环境与 pip/uv | 一份数据分析小报告（含图） |
| W6 | 工程化 | 调试、单元测试 pytest、命令行参数、项目结构、Git 分支 | 一个 300 行以上的完整项目（记账本 / 爬虫 / 小游戏任选） |

**资源**：
- [廖雪峰 Python 教程](https://www.liaoxuefeng.com/wiki/1016959663602400)（中文，速查）
- [CS50P](https://cs50.harvard.edu/python/)（哈佛 Python 入门课，英文，讲得极好）
- 刷题：[LeetCode](https://leetcode.cn/) 简单题 30 道，或 [Codewars](https://www.codewars.com/) 8–7 kyu

**验收**：不看教程从零写 300 行项目；能解释 list 和 dict 的底层差异；会用 pytest 写 3 个测试。

> 这一阶段的目标不是「学完 Python」，而是「能动手」。看不懂的先跳过，第 5 周会用 numpy 逼你回来补。

---

### P2 · W7–W11：数学基础（01/06–02/09）

| 周次 | 主题 | 具体内容 | 产出 |
| --- | --- | --- | --- |
| W7 | 线性代数 I | 向量、矩阵乘法、秩、逆、线性方程组 | numpy 手写矩阵运算 |
| W8 | 线性代数 II | 特征值/特征向量、SVD、正交、投影 | 用 SVD 做图像压缩 |
| W9 | 微积分 | 导数、偏导、链式法则、梯度、Jacobian、泰勒展开 | 手推 3 层网络反向传播 |
| W10 | 概率统计 | 分布、期望方差、条件概率、贝叶斯、最大似然 | 用 numpy 实现朴素贝叶斯 |
| W11 | 优化 + 手写 ML | 梯度下降、动量、学习率；线性/逻辑回归、正则化、k-means | 纯 numpy 实现线性回归 + 逻辑回归（不用 sklearn） |

**资源**：
- [3Blue1Brown 线性代数/微积分系列](https://www.3blue1brown.com/)（建立直觉，先看）
- [MIT 18.06 线性代数](https://ocw.mit.edu/courses/18-06-linear-algebra-spring-2010/)（系统学，选看）
- [Khan Academy 统计与概率](https://www.khanacademy.org/math/statistics-probability)
- 《统计学习方法》李航（第 1–2 章）

**验收**：白纸上推导逻辑回归的梯度；解释为什么用交叉熵而不是 MSE；能手写 GD 并画出 loss 曲线。

> 数学不要追求「学完」。这一阶段的底线是：**看见公式不害怕，能把它翻译成 numpy 代码**。后面每用一个概念就回来补一次。

---

### P3 · W12–W19：机器学习 + 深度学习（02/10–04/06）

| 周次 | 主题 | 具体内容 | 产出 |
| --- | --- | --- | --- |
| W12 | ML 基础 I | 监督/无监督、训练/验证/测试、过拟合与正则、偏差方差、评估指标 | 用 sklearn 跑通 3 个数据集 |
| W13 | ML 基础 II | 决策树、随机森林、GBDT、SVM、聚类、降维 | 模型对比实验报告 |
| W14 | Kaggle 实战 | 特征工程、交叉验证、调参、提交 | 完成一个入门赛，进前 50% |
| W15 | DL 基础 I | 感知机、MLP、激活函数、损失函数、反向传播 | 纯 numpy 实现 2 层 MLP |
| W16 | DL 基础 II | 优化器（SGD/Momentum/Adam）、初始化、归一化、学习率调度、正则 | 实验对比不同优化器 |
| W17 | PyTorch | 张量、autograd、Dataset/DataLoader、训练循环、保存加载 | PyTorch 重写 MLP，MNIST 准确率 > 97% |
| W18 | CNN | 卷积、池化、经典网络（LeNet/ResNet）、数据增强 | CIFAR-10 分类 > 85% |
| W19 | RNN/文本 | RNN/LSTM/GRU、Seq2Seq、词向量、文本分类 | 影评情感分类项目；阶段复盘 |

**资源**：
- [吴恩达 Machine Learning Specialization](https://www.coursera.org/specializations/machine-learning-introduction)
- 李宏毅机器学习课（[课程主页](https://speech.ee.ntu.edu.tw/~hylee/index.php)，B 站有搬运）
- [《动手学深度学习》](https://zh.d2l.ai/)（PyTorch 版，重点看 3–6、8–10 章）
- [PyTorch 官方教程](https://pytorch.org/tutorials/)

**验收**：能从零写出训练循环；能解释 BN 和 LN 的区别；Kaggle 有成绩；有一个可展示的 CV/NLP 小项目。

---

### P4 · W20–W27：Transformer 与 LLM 原理（04/07–06/01）

这是整条路线的分水岭。**不要只调包，必须手写一遍。**

| 周次 | 主题 | 具体内容 | 产出 |
| --- | --- | --- | --- |
| W20 | NLP 与语言模型 | 分词、BPE、词向量、n-gram、语言模型、困惑度 | 手写 BPE 分词器（简化版） |
| W21 | Attention 精读 | Scaled Dot-Product、多头注意力、mask；逐行推导 | 手写多头注意力，通过 shape 测试 |
| W22 | Transformer 全解 | Encoder/Decoder、残差、LN、位置编码、FFN | 从零实现 mini Transformer（约 200 行） |
| W23 | 训练一个小 GPT | 字符级语言模型、采样、温度、top-k；复现 nanoGPT | 训练一个能生成文本的字符级 GPT |
| W24 | 中文小 GPT | 中文语料、tokenizer、训练、调参、生成 | 训练 10M–50M 参数中文模型，写训练报告 |
| W25 | 现代架构 | RoPE、RMSNorm、SwiGLU、GQA、MoE 简介；LLaMA vs GPT | 画一张架构对比表 |
| W26 | 缩放定律与数据 | Scaling Laws、Chinchilla、数据配比、去重、质量过滤 | 阅读笔记 + 数据清洗脚本 |
| W27 | 论文精读 + 复盘 | 精读 5 篇核心论文；补前面漏洞 | 5 篇论文笔记；阶段验收 |

**资源**：
- 论文：[Attention Is All You Need](https://arxiv.org/abs/1706.03762)、[GPT-3](https://arxiv.org/abs/2005.14165)、[Chinchilla](https://arxiv.org/abs/2203.15556)、[LLaMA](https://arxiv.org/abs/2302.13971)、[InstructGPT](https://arxiv.org/abs/2203.02155)
- [Karpathy: Let's build GPT](https://www.youtube.com/watch?v=kCc8FmEb1nY)（必看，跟着敲）
- [nanoGPT](https://github.com/karpathy/nanoGPT)、[nanochat](https://github.com/karpathy/nanochat)
- [Stanford CS224n](https://web.stanford.edu/class/cs224n/)（NLP 系统课）
- [Stanford CS336: Language Modeling from Scratch](https://cs336.stanford.edu/)（进阶，第 5 阶段配合看）
- [HuggingFace NLP Course](https://huggingface.co/learn/nlp-course)

**验收**：不看参考写出带 mask 的多头注意力；能解释 KV cache 为什么能加速；自己的小 GPT 能收敛并生成通顺句子。

---

### P5 · W28–W34：大模型训练工程（06/02–07/20）

| 周次 | 主题 | 具体内容 | 产出 |
| --- | --- | --- | --- |
| W28 | 数据工程 | 语料清洗、去重（MinHash）、质量过滤、tokenizer 训练 | 处理 1GB 中文语料的数据管线 |
| W29 | 分布式 I | DDP、混合精度（bf16/fp16）、梯度累积、checkpoint、断点续训 | 多卡/单卡跑通 DDP 训练 |
| W30 | 分布式 II | FSDP / DeepSpeed ZeRO、显存估算、通信开销 | 写一个显存/参数量计算器 |
| W31 | 微调 I | 全参 SFT vs LoRA/QLoRA；低秩分解原理；秩、alpha、target modules | 手写 LoRA 层并接入模型 |
| W32 | 微调 II | LLaMA-Factory / TRL / PEFT 实战：7B 模型 LoRA 微调 | 在 24G 显卡或云上完成一次 7B 微调 |
| W33 | 微调 III | 数据构造、chat template、loss mask、超参、过拟合判断 | 一份微调实验记录（至少 3 组对比） |
| W34 | 评测 | perplexity、MMLU/C-Eval/GSM8K、LLM-as-judge、人工评测 | 评测脚本 + 阶段报告 |

**资源**：
- [HuggingFace Transformers 文档](https://huggingface.co/docs/transformers)
- [PEFT](https://github.com/huggingface/peft)、[TRL](https://github.com/huggingface/trl)
- [LLaMA-Factory](https://github.com/hiyouga/LLaMA-Factory)（中文友好，先跑通再读源码）
- [DeepSpeed](https://github.com/microsoft/DeepSpeed)、[Megatron-LM](https://github.com/NVIDIA/Megatron-LM)
- 论文：[LoRA](https://arxiv.org/abs/2106.09685)、[QLoRA](https://arxiv.org/abs/2305.14314)、[ZeRO](https://arxiv.org/abs/1910.02054)、[FlashAttention](https://arxiv.org/abs/2205.14135)
- [CS336](https://cs336.stanford.edu/) 后半（训练系统部分）

**验收**：能估算「7B 模型全参训练需要多少显存」；能独立完成 LoRA 微调并解释每个超参；能判断微调失败是数据、超参还是代码问题。

---

### P6 · W35–W39：后训练与对齐（07/21–08/24）

| 周次 | 主题 | 具体内容 | 产出 |
| --- | --- | --- | --- |
| W35 | RLHF 原理 | 奖励模型、PPO、KL 约束、RM 训练 | 能讲清 RLHF 三步流程 |
| W36 | DPO | 从 RLHF 推导 DPO；偏好数据构造；实现 | 用 TRL 跑通 DPO，对比前后效果 |
| W37 | 其他对齐方法 | ORPO、KTO、GRPO；推理模型（o1/R1 类）简介 | 方法对比表 + 小实验 |
| W38 | 后训练项目 | SFT + DPO 完整链路，同一个小模型前后对比，做评测 | 项目报告 + 模型卡 |
| W39 | 安全与评测 | 幻觉、越狱、红队、内容安全、偏见 | 安全评测清单；阶段复盘 |

**资源**：
- 论文：[InstructGPT](https://arxiv.org/abs/2203.02155)、[DPO](https://arxiv.org/abs/2305.18290)、[DeepSeek-R1](https://arxiv.org/abs/2501.12948)
- [TRL 文档](https://huggingface.co/docs/trl)
- 李沐论文精读系列（B 站，DPO/RLHF 相关几期）

**验收**：白板推导 DPO loss；能解释为什么 DPO 不需要显式奖励模型；能构造一份可用的偏好数据集。

---

### P7 · W40–W44：推理部署与工程化（08/25–09/28）

| 周次 | 主题 | 具体内容 | 产出 |
| --- | --- | --- | --- |
| W40 | 推理基础 | 自回归解码、KV cache、batching、采样策略、显存计算 | 手写一个简单 KV cache 解码器 |
| W41 | 推理引擎 | vLLM / SGLang、PagedAttention、连续批处理、OpenAI 兼容 API | 用 vLLM 部署 7B 模型并跑通 API |
| W42 | 量化 | GPTQ、AWQ、GGUF、FP8、INT8；精度与速度权衡 | 同一模型 3 种量化对比报告 |
| W43 | 服务化 | FastAPI、流式输出、并发、压测（QPS/延迟/显存）、监控 | 部署 + 压测报告 |
| W44 | 应用层 | RAG 基础、Agent 基础、工具调用；把模型接进一个小产品 | 一个可演示的 Demo；阶段验收 |

**资源**：
- [vLLM](https://github.com/vllm-project/vllm)、[SGLang](https://github.com/sgl-project/sglang)、[llama.cpp](https://github.com/ggerganov/llama.cpp)
- 论文：[PagedAttention](https://arxiv.org/abs/2309.06180)
- [FastAPI 文档](https://fastapi.tiangolo.com/)

**验收**：能算清给定显卡能部署多大模型、并发多少；能解释 PagedAttention 解决了什么问题；有压测数据。

---

### P8 · W45–W52：作品集、科研与求职（09/29–11/23）

| 周次 | 主题 | 具体内容 | 产出 |
| --- | --- | --- | --- |
| W45 | 项目选题 | 从「训练/微调/推理优化/数据」里选一个方向，定一个有难度的作品集项目 | 项目提案（目标、方法、评测） |
| W46 | 项目实现 I | 搭环境、跑 baseline、迭代 | 可运行的第一版 |
| W47 | 项目实现 II | 实验对比、消融、评测 | 完整实验记录 |
| W48 | 开源与复现 | 复现一篇论文或给开源项目提 PR | 1 个 PR 或复现报告 |
| W49 | 输出 | 写 3 篇技术博客；整理 GitHub；写简历 | 博客 ×3 + 简历初稿 |
| W50 | 面试准备 | Transformer 八股、显存计算、分布式、微调、DPO；手撕代码 | 一份面试题库笔记 |
| W51 | 模拟面试 | 找同学/AI 模拟；补短板 | 模拟面试复盘 |
| W52 | 总结与第二年规划 | 复盘 52 周；定细分方向 | 年度总结 + 下一年计划 |

**资源**：
- [HuggingFace 模型/数据集](https://huggingface.co/)、[arXiv](https://arxiv.org/)、[Kaggle](https://www.kaggle.com/competitions)
- 简历与面试：整理 3 个项目，每个准备「背景-方法-结果-反思」四段话

**验收**：GitHub 有一个 100+ star 潜力的完整项目；能 30 分钟讲清楚自己的项目；面试八股能答 80%。

---

## 5. 每日时间表（6 小时模板，以下时间均为北京时间）

| 时间 | 内容 | 说明 |
| --- | --- | --- |
| 07:30–08:00 | 起床、打卡、看今日任务 | 回复提醒，写下 3 件事 |
| 08:00–10:00 | **深度学习块 1**：课程/理论 | 手写笔记，禁止只看不写 |
| 10:00–10:15 | 休息 | 离开屏幕 |
| 10:15–12:15 | **编码块**：实现/练习 | 当天理论立刻写代码 |
| 12:15–13:30 | 午饭 + 午休 | 睡 20 分钟 |
| 13:30–15:30 | **学习块 2**：论文/教材/刷题 | 难度最高的放这里 |
| 15:30–15:45 | 休息 | |
| 15:45–17:15 | **项目块**：项目/实验 | 每周至少 8 小时项目 |
| 17:15–17:45 | 英语 | 技术文档/论文/视频，30 分钟 |
| 17:45–18:00 | 复盘 + 打卡 | 3 句话总结 + 卡点 |
| 晚上 | 运动、休息 | 不安排学习 |

**每周节奏**：周一到周六按上表执行；**周日只做 2–3 小时复盘**（本周产出、卡点、下周调整），其余时间休息。

---

## 6. 学习方法（比努力更重要）

1. **项目驱动**：每个阶段必须有能跑、能演示、能写进简历的产出。没有产出的学习不算完成。
2. **费曼输出**：每天用 3 句话写下「今天学会了什么」，讲不清就是没学会。
3. **主动回忆 + 间隔重复**：用 Anki 记概念、公式、代码片段，每天 10 分钟。
4. **一个资源学完再开下一个**：收藏夹吃灰是零基础最大的坑。
5. **官方文档优先**：教程会过时，文档不会。
6. **遇到 bug 的四步**：读报错 → 最小复现 → 搜索 → 问 AI（但必须理解答案）。
7. **英语每天 30 分钟**：前 2 个月可以看中文，第 3 个月起必须读英文文档和论文。
8. **每周日复盘**：完成了什么、卡在哪、下周砍什么。

---

## 7. 资源总清单

**课程**
- [CS50P（Python）](https://cs50.harvard.edu/python/)
- [吴恩达机器学习](https://www.coursera.org/specializations/machine-learning-introduction)
- [《动手学深度学习》](https://zh.d2l.ai/)
- [CS224n（NLP）](https://web.stanford.edu/class/cs224n/)
- [CS336（从零训练语言模型）](https://cs336.stanford.edu/)
- [HuggingFace NLP Course](https://huggingface.co/learn/nlp-course)

**书**
- 《Python 编程：从入门到实践》
- 《统计学习方法》（李航）
- 《动手学深度学习》
- 《大规模语言模型：从理论到实践》（张奇 等）

**论文（按顺序读）**
1. [Attention Is All You Need](https://arxiv.org/abs/1706.03762)
2. [GPT-3](https://arxiv.org/abs/2005.14165)
3. [Scaling Laws](https://arxiv.org/abs/2001.08361)
4. [Chinchilla](https://arxiv.org/abs/2203.15556)
5. [LLaMA](https://arxiv.org/abs/2302.13971)
6. [InstructGPT](https://arxiv.org/abs/2203.02155)
7. [LoRA](https://arxiv.org/abs/2106.09685)
8. [QLoRA](https://arxiv.org/abs/2305.14314)
9. [FlashAttention](https://arxiv.org/abs/2205.14135)
10. [DPO](https://arxiv.org/abs/2305.18290)
11. [PagedAttention / vLLM](https://arxiv.org/abs/2309.06180)
12. [DeepSeek-R1](https://arxiv.org/abs/2501.12948)

**工具链**
Git · Linux · VS Code（或 PyCharm Community）· Jupyter · uv/conda · PyTorch · Transformers · PEFT · TRL · LLaMA-Factory · DeepSpeed · vLLM · SGLang · Docker · W&B / TensorBoard · Anki · Obsidian

**社区**
[HuggingFace](https://huggingface.co/) · [GitHub](https://github.com/) · [arXiv](https://arxiv.org/) · [Kaggle](https://www.kaggle.com/) · 机器之心 · 量子位 · Reddit r/MachineLearning

---

## 8. 硬件与预算

| 方案 | 配置 | 成本 | 用途 |
| --- | --- | --- | --- |
| 免费 | Colab 免费版 | 0 | 前 5 个月够用（T4，会断） |
| 免费 | Kaggle Notebooks | 0 | 每周约 30 小时 GPU |
| 云 GPU | AutoDL 4090 24G | 约 ¥2–3/小时 | LoRA 微调 7B（QLoRA） |
| 云 GPU | RunPod A100 80G | 约 $1.5–2/小时 | 全参微调/小规模预训练 |
| 本地 | RTX 4090 24G | 约 ¥1.3 万 | 长期最划算，但非必需 |

**全年预算建议**：$300–600 的云 GPU 费用足够完成所有项目。**不要在第一个月买显卡**，先用免费额度验证自己能不能坚持。

> 国内用户：AutoDL、恒源云等按小时租 4090 更划算，支付宝即可付款；详见第 13 节。

---

## 9. 里程碑自测表

- [ ] 能独立写 300 行 Python 项目并通过测试
- [ ] 能手推 3 层网络的反向传播
- [ ] 能白板画出 Transformer 并解释每个组件
- [ ] 能不看参考实现多头注意力
- [ ] 训练过一个 10M+ 参数的语言模型并调通
- [ ] 能估算 7B 模型训练/推理的显存
- [ ] 完成一次 7B 模型 LoRA 微调并写出实验报告
- [ ] 能手推 DPO loss 并跑通 DPO
- [ ] 能用 vLLM 部署并给出压测数据
- [ ] 有 1 个开源项目 + 3 篇技术博客 + 一份简历

---

## 10. 常见坑（提前打预防针）

1. **教程地狱**：看完一个教程必须写一个东西，否则不许看下一个。
2. **数学完美主义**：数学是边用边补的，不是学完才能开始。
3. **追新**：新模型每天都有，先把 Transformer 和训练流程吃透。
4. **只看 loss**：loss 下降不代表模型变好，要看数据和评测。
5. **不做项目**：没有项目，学得再多也找不到工作。
6. **闭门造车**：加社区、发博客、找人交流。
7. **忽略英语**：一手资料几乎全是英文。
8. **硬件焦虑**：先用云，别一开始就买卡。
9. **熬夜硬撑**：连续 3 天睡眠不足，学习效率会掉一半。
10. **孤军奋战**：找一个学习搭子或公开打卡，坚持率会高很多。

---

## 11. 第 2–3 年：从工程师到「大佬」

一年后你已经能独立做训练/微调/部署。接下来拼的是**深度和影响力**：

- **选一个细分方向深耕**：预训练（数据/架构/缩放）、后训练（RL/偏好对齐）、推理系统（编译/调度/量化）、多模态、Agent。
- **做有分量的项目**：主导一次真实规模的训练或优化，哪怕是在开源社区。
- **输出**：每年 12 篇技术博客、4 次分享、1 个被使用的开源项目。
- **读论文**：每周 5 篇摘要、每月精读 2 篇、每季度复现 1 篇。
- **建立判断力**：能判断一个新技术值不值得跟、一个方案能不能落地、一个 claim 可不可信。
- **人脉**：会议、社区、前同事——机会大多来自人。

「大佬」的本质不是知道得多，而是**做成过别人做不成的事，并且能讲清楚为什么**。

---

## 12. 打卡与调整规则

- 每天 07:30 会收到提醒；回复「今天做了什么 / 卡在哪」，我会记录到 [progress.md](progress.md)。
- 连续 2 天没打卡：我会把当天任务减半，先帮你恢复节奏。
- 每周日复盘：更新进度、调整下一周任务量。
- 落后 1 周内不调整；落后 2 周以上，砍选修、保项目和训练实战。
- 计划可以改，**但每天必须动手**——这是唯一的硬规则。

---

## 13. 附：中国大陆环境适配

这一节解决「在国内怎么顺利学完」的现实问题：网络、云 GPU、平台、求职。

### 13.1 网络与镜像（先配好，省一半时间）

| 用途 | 方案 |
| --- | --- |
| Python 包 | 清华源：`pip config set global.index-url https://pypi.tuna.tsinghua.edu.cn/simple` |
| conda | 清华 anaconda 镜像源（`.condarc` 配置） |
| GitHub | 直连不稳时用 GitHub 加速代理；大仓库用 `git clone --depth 1` |
| HuggingFace | 设置环境变量 `HF_ENDPOINT=https://hf-mirror.com`，或改用 [ModelScope](https://modelscope.cn/) 下载权重 |
| Docker | 配置阿里云容器镜像加速器 |
| 论文 | [arXiv](https://arxiv.org/) 一般可直连；打不开时用 Semantic Scholar、paper.cool 等 |
| 视频课 | Coursera/YouTube 不稳定，优先 B 站搬运和国内平台 |

**代码托管双保险**：GitHub 做主仓库（求职看这个），[Gitee](https://gitee.com/) 做备份和国内演示。

### 13.2 云 GPU（支付宝/微信付款）

| 平台 | 特点 | 大致价格 |
| --- | --- | --- |
| [AutoDL](https://www.autodl.com/) | 中文界面、按小时计费、镜像预装 PyTorch，最推荐 | 4090 约 ¥2–3/小时 |
| 恒源云 / 智星云 / 揽睿星舟 | 同类按小时平台，活动价更低 | ¥2–5/小时 |
| 阿里云 PAI / 腾讯云 TI | 企业级、可开发票，适合公司项目 | 较贵 |
| Colab / Kaggle | 免费，但需要网络条件且会断 | 0 |

**建议**：前 3 个月用免费额度或最低配；进入 P5（第 28 周）再租 4090 做 7B 的 QLoRA。**不要在第一个月买显卡。**

### 13.3 模型、数据与社区

- **[ModelScope 魔搭](https://modelscope.cn/)**：Qwen、GLM、DeepSeek 等权重和数据集，国内下载快，还有免费 Notebook。
- **[OpenI 启智社区](https://openi.pcl.ac.cn/)**：国产算力与开源数据集。
- **[天池](https://tianchi.aliyun.com/)**、DataFountain：国内比赛，简历含金量不错。
- **[飞桨 PaddlePaddle](https://www.paddlepaddle.org.cn/)**：国内生态，选学即可，主线仍是 PyTorch。
- **[Datawhale](https://github.com/datawhalechina)**：中文开源学习组织（动手学大模型、LLM Cookbook 等）。
- 书生·浦语大模型实战营：上海 AI Lab 的免费实战课，适合 P5 阶段。

### 13.4 国内可用的模型 API（练习/产品都用这些）

DeepSeek、通义千问（DashScope）、智谱 GLM、Kimi（Moonshot）、豆包（火山方舟）、MiniMax——基本都提供 OpenAI 兼容接口，注册即用、支付宝充值。

**不要**把学习项目或产品建立在 ChatGPT / Claude 之上：中国大陆无法直接商用，账号和合规都有风险（详见 13.6）。

### 13.5 求职（国内大模型岗位）

- **岗位方向**：预训练/后训练算法、推理优化、数据工程、AI 应用（RAG/Agent）。
- **城市**：北京、上海、杭州、深圳、成都。
- **门槛**：算法岗硕士起步居多，但工程能力强、有硬项目的本科生/转行者一样有机会；**作品集 > 学历**。
- **面试重点**：Transformer 细节、显存计算、分布式训练、微调方案、项目深挖、手写 attention。
- **实习**：第 8–10 个月开始投；日常实习比暑期实习容易进。
- **加分项**：天池/ModelScope 比赛名次、GitHub 项目、技术博客、开源 PR。

### 13.6 合规提醒（别踩坑）

- 面向公众提供生成式 AI 服务需要备案；学习项目自己用没问题，做成产品要评估。
- 处理个人信息注意《个人信息保护法》《数据安全法》，不要把用户数据传到境外 API。
- 遵守所在单位/学校的网络与数据规定。

### 13.7 国内学习节奏的现实建议

- **别等「网络配好」再开始**：镜像先配 PyPI 和 HF，其余遇到再解决。
- **别囤课**：B 站收藏几百个视频不如跟着一个写完。
- **找搭子**：国内大模型社区（魔搭、Datawhale）都有学习群，公开打卡坚持率更高。
- **英语不能丢**：一手论文和文档全是英文，每天 30 分钟，半年后你会感谢自己。

---

## 14. FAQ（新手常问）

**Q1：可以用 DevEco Studio 代替 VS Code 吗？**
不建议。DevEco Studio 是华为的**鸿蒙（HarmonyOS/ArkTS）开发工具**，基于 IntelliJ 社区版内核，定位是移动/鸿蒙应用开发：

- 没有 Python 解释器、运行配置、调试器和 Jupyter 支持；
- 装不了 PyCharm 那套 Python 插件（社区版内核不提供）；
- 内存占用大（动辄 2–4 GB），启动慢；
- 后面连 AutoDL 远程 GPU 开发也不方便。

它可以临时打开文件夹看代码、用内置终端跑 Git，但作为 AI 学习的主力编辑器效率很低。
**推荐**：VS Code（首选，配 Python + Jupyter 插件，后续用 Remote-SSH 连服务器）；不想装就用 **PyCharm Community**（免费）。DevEco 留着做鸿蒙项目。

**Q2：没有独立显卡能学吗？**
能。前 5 个月的学习（Python、数学、ML、PyTorch 小模型）用 CPU 和免费 GPU 就够；进入微调阶段再租 AutoDL 的 4090（¥2–3/小时），比买卡划算。

**Q3：英语不好怎么办？**
先看中文课打基础，第 3 个月起强制自己读英文文档（配合翻译插件），每天 30 分钟。论文先读摘要和图，再决定要不要精读。

---

## 15. 竞赛线（辅助线，服务保研/复试）

> **定位**：竞赛是加分项，不是主线。优先级：**绩点/数学 > AI 项目 > 竞赛**。
> **时间上限**：每周不超过 8 小时；GPA 掉出前 10% 立即暂停。

### 15.1 时间表

| 时间 | 任务 | 产出 |
| --- | --- | --- |
| 2026-12 | **12/18 前报名 2027 蓝桥杯**（软件赛 Python 组） | 报名成功 |
| 2026-12 – 2027-01 | Python 收尾；寒假学 C++ 语法；LeetCode easy 每天 1 题 | C++ 能写基础题 |
| 2027-02 – 06 | 数据结构 + 算法基础：数组/链表/栈队列/哈希/排序/二分/递归/DFS/BFS/DP 入门 | 200 题；蓝桥杯省赛 |
| 2027-07 – 08 | 暑期集训（校队/线上），组队 | 固定队友 2 人 |
| 2027-09 – 12 | ICPC/CCPC 区域赛、天梯赛 | 区域赛经历/奖项 |
| 2028 起 | 竞赛减量，让位科研/保研/考研 | 最多 1 项/学期 |

### 15.2 每周训练模板（赛季）

| 时间 | 内容 |
| --- | --- |
| 周二晚 2h | 专题学习（一个模型 + 3 题） |
| 周四晚 2h | 专题练习（4–6 题） |
| 周六 5h | 虚拟赛 + 补题 |
| 周日 1h | 复盘：错题、知识点漏洞 |

### 15.3 平台与资源

- **刷题**：洛谷、Codeforces、AtCoder、LeetCode
- **教材**：《算法竞赛进阶指南》、OI Wiki、Hello 算法
- **比赛**：蓝桥杯、天梯赛、ICPC/CCPC 区域赛、Codeforces Div.2/3
- **数模**：全国大学生数学建模（9 月）、美赛（2 月）

### 15.4 里程碑

- [ ] 2027-04 蓝桥杯省赛 ≥ 省二
- [ ] 2027-06 前 LeetCode 200 题
- [ ] 2027-09 组队参加一场 ICPC/CCPC 区域赛
- [ ] 2027-12 前 Codeforces 达到 1200+（Pupil）

### 15.5 红线

1. 竞赛时间不挤占数学和绩点；
2. 不为了比赛翘课；
3. 大三起竞赛让位考研/保研；
4. 不为「竞赛生」身份牺牲 AI 主线。


