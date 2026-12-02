# samgr API知识库

面向SDD需求开发的API知识导航，回答四类问题：本模块**提供哪些API**、每个API的**契约与约束**、典型需求场景**如何组合API**、新增/修改API要遵守**什么规范**。模块内部实现机制见兄弟目录 [knowledge/](../knowledge/)——两者互补：knowledge解释"内部怎么实现"，本目录解释"API怎么用、怎么改"。

> 源码基线：`e2a8e4856346ea97b9b66a2f73be53f4a6bafe53` | 生成日期：2026-11-20 | 代码路径均相对仓根解析
> 文档与源码冲突时以源码为准，并应同步更新本目录文档。

## 按问题路由

| 问题 | 先读 |
|---|---|
| samgr对外有哪些API面？各面的消费者与稳定性？ | [API清单](api-inventory.md) |
| 某个API的签名、语义、错误码、线程与权限约束？ | [API实体知识](samgr-Api.md) |
| 一类需求场景（注册SA/按需加载/查询/订阅/策略）应组合哪些API？ | [API场景用法](samgr-Api-Usage.md) |
| 新增/修改API的命名、错误码、IPC码冻结与兼容性要求？ | [API设计与变更约束](api-conventions.md) |

细分问题直达：

| 问题 | 去处 |
|---|---|
| 怎么拿samgr代理、注册/查询/加载/卸载SA？各返回值边界？ | [API实体知识 · SA注册与查询](samgr-Api.md) |
| LoadCallback、StatusChange、ProcessStatusChange三类回调怎么选？ | [API实体知识 · 状态订阅与回调契约](samgr-Api.md) |
| LoadSystemAbility返回OK为什么拿不到对象？ | [API场景用法 · 按需加载场景](samgr-Api-Usage.md) |
| GetSystemAbility与CheckSystemAbility怎么选？ | [API场景用法 · 同步查询场景](samgr-Api-Usage.md) |
| 新增SA ID要同步哪几处？IPC接口码为什么不能重排？ | [API设计与变更约束 · 兼容性与版本](api-conventions.md) |
| SaProfile JSON有哪些字段？按需策略怎么动态更新？ | [API实体知识 · 配置文件格式](samgr-Api.md) |
| hidumper怎么查SA状态/监听关系/IPC统计？ | [API实体知识 · 调试查询命令](samgr-Api.md) |
| Rust进程怎么接入SA体系？ | [API实体知识 · Rust绑定](samgr-Api.md) |
| 1000/2000段错误码什么含义？ | [API实体知识 · 错误码与阻塞观测](samgr-Api.md) |

## 与其他知识的关系

| 依赖 | 说明 |
|---|---|
| [docs/knowledge/](../knowledge/) | 术语表、架构、业务实体与技术机制；本目录涉及其术语时直接链接，不重复定义（机制入口：[架构](../knowledge/architecture.md)、[术语表](../knowledge/glossary.md)、[技术机制](../knowledge/samgr-Technology.md)、[编码铁律](../knowledge/coding-standards.md)） |
| AGENTS.md | 代码修改的路由入口；本目录可作为其中"知识路由"的api-knowledge补充行（集成需维护者确认，见生成报告） |
| bundle.json / ohos.build | API面的事实来源之一；清单以 `interfaces/innerkits` 实际目录为准，声明与目录不一致处已在 [API清单](api-inventory.md) 与生成报告中注明 |

## 维护规则

- **变更同步**：新增/修改/删除API（头文件、IPC接口码、versionscript符号、配置格式）的代码合入时，同步更新对应条目；[API清单](api-inventory.md)每个大版本后复查一次。
- **基线更新**：整目录重新生成时刷新基线commit与生成日期；单条目维护不动基线，在条目内注明核实日期。
- **禁止编造**：所有条目必须落到真实代码路径；无法定位来源的写"待核实"并说明原因，不得臆测。
