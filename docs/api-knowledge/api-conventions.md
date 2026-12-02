# samgr API设计与变更约束

新增或修改本模块API前必读。本页是**API层面的模块铁律**；通用编码约束见 [../knowledge/coding-standards.md](../knowledge/coding-standards.md)，不重复。

> 源码基线：`e2a8e4856346ea97b9b66a2f73be53f4a6bafe53` | 生成日期：2026-11-20 | 代码路径均相对仓根解析
> 本页规则必须从当前代码/构建配置中核实得出；社区通用规范仅在与本仓实际一致时引用。

## 命名与风格

- 接口码枚举追加规则：`SamgrInterfaceCode`（`interfaces/innerkits/samgr_proxy/include/samgr_ipc_interface_code.h`）与 `SafwkInterfaceCode`（`interfaces/innerkits/samgr_proxy/include/safwk_ipc_interface_code.h`）**禁止新增中间值改号、禁止删除、禁止重排**；新码只能追加到枚举末尾。当前存在历史空洞（11、13、14、16、19号缺号），空洞不得复用——重排或复用会静默破坏全系统跨进程IPC。三个回调接口头文件内的交易码枚举（各1~2/1~4/1~4）同样冻结。
- 管理器接口命名：samgr侧 I前缀+DECLARE_INTERFACE_DESCRIPTOR（`OHOS.ISystemAbilityManager` 等）；客户端实现继承对应Stub（`frameworks/native/source` 下 `*_stub.cpp`）。
- 头文件放置规则：对外承诺一律放 `interfaces/innerkits/`（samgr_proxy/core SDK、common/解析与错误码、dynamic_cache、rust）；服务端实现放 `services/samgr/native`，反向代理放 `services/lsamgr`，内部工具放 `utils/native`——后三者不构成对外API，不得被外部仓include。
- bundle.json `inner_kits` 头文件清单与 `interfaces/innerkits/samgr_proxy/libsamgr_proxy.versionscript` 符号白名单必须随新增对外符号同步登记（当前 `samgr_err_code.h`、`samgr_ipc_interface_code.h`、`system_ability_on_demand_event.h`、`if_local_ability_manager.h` 在目录内但未列入inner_kits清单——新增头文件时评估是否补登）。

## 错误码

- 唯一定义源：`interfaces/innerkits/common/include/samgr_err_code.h`。值域分配：`LOAD_SA_TIMEOUT=999` 保留；common段1000起（当前用至1027）、scheduler段2000起（当前用至约2037）。
- 新增错误码：在对应段末尾**追加不复用**，已发布值不得改号改义。
- 与ipc部件通用错误并存：IPC层错误（如ERR_PERMISSION_DENIED、ERR_FLATTEN_OBJECT、ERR_INVALID_VALUE）来自ipc部件，SamgrErrCode是业务层码；新增API返回值设计须明确用哪一层，不得混造新码。

## 权限与安全

- IPC token纪律：客户端→samgr全部交易写 `SAMANAGER_INTERFACE_TOKEN`（u"ohos.samgr.accessToken"，`if_system_ability_manager.h`）；samgr→SA进程交易写 `LOCAL_ABILITY_MANAGER_INTERFACE_TOKEN`（u"ohos.localabilitymanager.accessToken"，`if_local_ability_manager.h`）。两token用途不同（见 [../knowledge/glossary.md](../knowledge/glossary.md) 的"IPC descriptor和interface token"节），不得互用或省略。
- 写状态交易必须AccessToken校验：Stub侧 `CanRequest` 要求调用方TOKEN_NATIVE，另有selinux校验；权限点：`ohos.permission.CONTROL_SVC_CMD`（GetLocalAbilityManagerProxy等）、`ohos.permission.ACCESS_EXT_SYSTEM_ABILITY`（extension系列交易）。新增写状态交易必须沿用该校验链（常量见 `services/samgr/native/source/system_ability_manager_stub.cpp`）。
- 敏感信息约束：日志与dump不输出token明文、不输出内部对象地址（`services/samgr/native/source/system_ability_manager_stub.cpp` 使用KHILOGE脱敏宏）；dump命令面仅输出状态与统计。

## 兼容性与版本

- **IPC与序列化**：接口码冻结（见"命名与风格"）；Parcel读写顺序是跨版本契约（`frameworks/native/source/system_ability_on_demand_event.cpp` 的Write/Read系列符号在versionscript白名单），字段演进只能追加、旧序不得改；`SystemProcessInfo`、`SAExtraProp`、`SaControlInfo` 等结构体字段同样只增不改。
- **枚举与ID**：SA ID三处同步——① 本仓 `interfaces/innerkits/samgr_proxy/include/system_ability_definition.h`；② hidumper仓 `base/hiviewdfx/hidumper/frameworks/native/dump_utils.cpp` 的saNameMap_；③ 本仓 `interfaces/innerkits/rust/src/definition.rs`（当前317个常量）。值域：公共校验0至0x00ffffff、厂商段0x00010000~0x00020000，子系统段按 SUBSYS_*_BEGIN 划分，新ID在各子系统段内追加。
- **条件编译面**：`SUPPORT_MULTI_INSTANCE`（`config.gni` 缺省false）门控接口码45~54与带userId方法族；`SAMGR_ENABLE_EXTEND_LOAD_TIMEOUT`（缺省false）改变加载超时上限（4秒→12秒）。新增条件编译API时，Proxy/Stub两侧与Rust绑定（`--cfg=multi_instance` rustflags）必须同步，否则产生单侧可见的ABI缝隙。
- **HDI版本化**：不适用——samgr无HDI接口面。
- **NDK/公共API**：不适用——samgr不暴露NDK/NAPI面（interfaces下无kits/c、kits/js）；不得在本仓新增 `@ohos.*` 公共API，SA能力经inner API暴露给系统进程。
- **versionscript三文件**：`interfaces/innerkits/samgr_proxy/libsamgr_proxy.versionscript`、`interfaces/innerkits/common/libsamgr_common.versionscript`、`interfaces/innerkits/rust/libsamgr_rust.versionscript` 的导出符号是全系统链接依赖——删改即破坏ABI；Rust侧cxx桥接符号名（如AbilityStub方法、回调闭包符号）生成后冻结。

## syscap与产品适配

- syscap：samgr部件不声明独立syscap（bundle.json无syscap段）；仅标准系统（`adapted_system_type: standard`），不随小系统裁剪发布。
- 特性开关（`config.gni`）与API行为：`samgr_enable_delay_dbinder`（缺省true）影响dbinder延迟加载行为；`samgr_enable_extend_load_timeout`、`samgr_support_multi_instance`、`samgr_mksh_enable` 语义见上文。产品定制改开关属于行为变更，须评估消费方。
- `interfaces/innerkits/samgr_proxy/BUILD.gn` 的innerapi标签（chipsetsdk_sp、platformsdk、sasdk）声明SDK稳定层级，变更签名/语义走inner API评审。

## DFX要求

- HiSysEvent：新增加载/卸载/错误路径必须经 `services/dfx/include/hisysevent_adapter.h` 上报，事件名与参数必须与 `hisysevent.yaml` schema一致（SAMGR domain现16事件）。
- 阻塞观测：新增阻塞型IPC或调度操作必须用SamgrXCollie（`interfaces/innerkits/common/include/samgr_xcollie.h`，默认60秒）包裹，超时落SERVICE_BLOCK事件。
- HiLog：标签与domain见 `interfaces/innerkits/samgr_proxy/include/sam_log.h`（client侧LOG_DOMAIN 0xD001810/SA_CLIENT，服务侧0xD001800/SAMGR）；调试面支持hidumper（见 [samgr-Api.md](samgr-Api.md) 调试查询命令节）与 `hilog -T SAMGR`。

## 变更检查清单

### 新增API

- [ ] 声明位置符合"命名与风格"规则；错误码已在 `samgr_err_code.h` 对应段追加
- [ ] 权限/AccessToken校验链已接入（写状态交易必须）；token纪律未破坏
- [ ] IPC接口码追加到枚举末尾（不复用空洞）；Proxy/Stub两侧+Parcel读写成对实现；Rust绑定同步
- [ ] versionscript符号白名单、bundle.json inner_kits清单已同步登记
- [ ] 消费者视图核对：若属SA ID/公共结构变更，三处同步点已逐项处理
- [ ] 单测/接口测试已新增（测试目标见 `services/samgr/native/test/unittest/BUILD.gn`：SystemAbilityMgrTest等；fuzz见 `test/fuzztest`）
- [ ] [api-inventory.md](api-inventory.md) 与 [samgr-Api.md](samgr-Api.md) 已同步新条目

### 修改API

- [ ] 签名/语义/返回值变化的影响域已核对（"受理≠完成"边界若改变，须全系统排查消费方）
- [ ] 兼容性评估完成：接口码未重排、Parcel旧序未改、versionscript未删符号；或有明确不兼容说明与评审结论
- [ ] 序列化/协议变更的两侧（Proxy/Stub）已同步，Rust绑定与cxx桥接已同步
- [ ] 条件编译门（SUPPORT_MULTI_INSTANCE等）两侧一致
- [ ] 相关知识条目已更新到新语义（含本目录与 [../knowledge/](../knowledge/) 的对应机制文档）

### 删除/废弃API

- [ ] 消费方已确认（无消费或已迁移）；deprecated标注与替代说明已给出；接口码只废弃不复用
- [ ] versionscript白名单的对应符号保留至少一个大版本（链接方旧二进制依赖符号存在性）
- [ ] [api-inventory.md](api-inventory.md) 稳定性边界声明未违反（IPC码冻结项不可删除）
