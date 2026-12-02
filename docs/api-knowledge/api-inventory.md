# samgr API清单

本模块全部对外API面的盘点。共4类API面（Inner API、SA IPC接口码、调试命令、配置声明格式）、11个API组；核心是samgr_proxy SDK的SA注册/查询/按需调度族，其余面为回调契约、LSA方向IPC、配置格式与调试入口。

> 源码基线：`e2a8e4856346ea97b9b66a2f73be53f4a6bafe53` | 生成日期：2026-11-20 | 代码路径均相对仓根解析
> 每组的契约详情见 [API实体知识](samgr-Api.md)；本页只回答"有什么、给谁用、多稳定"。

## API分类总览

| API类别 | 覆盖内容（目录/头文件） | 主要消费者 | 稳定性 | 详细条目 |
|---|---|---|---|---|
| Inner API（C++ innerkits） | `interfaces/innerkits`（samgr_proxy、common、dynamic_cache、rust） | 系统服务/SA进程/框架 | 需跨仓同步（versionscript符号白名单+innerapi标签） | SA注册与查询（SystemAbilityManager）等8组 |
| SA IPC接口码 | `interfaces/innerkits/samgr_proxy/include/samgr_ipc_interface_code.h` 及回调/LSA接口码 | 跨进程调用方 | IPC码冻结 | SA注册与查询（SystemAbilityManager）等3组 |
| CLI / 工具 | `services/samgr/native/source/system_ability_manager_dumper.cpp`（经hidumper调用） | 开发者/调试 | 视工具定（调试面，无兼容承诺） | 调试查询命令（hidumper -s 0） |
| 配置声明格式 | `etc/samgr.para`、`etc/samgr.para.dac`、`etc/samgr_standard.cfg`、`hisysevent.yaml`、SaProfile JSON格式 | 配置编写者/解析方 | 需跨仓同步（SaProfile JSON由各SA提供仓编写） | SaProfile配置文件格式（JSON）等2组 |

说明：samgr无A3（HDI）、A4（NDK/CAPI）、A5（NAPI/d.ts）、A6（DDK）API面——`interfaces/` 下无对应目录，未在本仓声明任何对外kit。

## 各API面明细

### 1. Inner API（C++ innerkits）

| 头文件 | 库（BUILD.gn目标） | 接口组/类 | 用途一句话 | 条目 |
|---|---|---|---|---|
| `interfaces/innerkits/samgr_proxy/include/if_system_ability_manager.h`（配套 `iservice_registry.h`、`system_ability_definition.h`、`sam_log.h`） | `interfaces/innerkits/samgr_proxy:samgr_proxy` | ISystemAbilityManager / SystemAbilityManagerClient | SA注册、查询、订阅、按需加载卸载的核心入口 | SA注册与查询（SystemAbilityManager） |
| `interfaces/innerkits/samgr_proxy/include/isystem_ability_status_change.h`、`isystem_ability_load_callback.h`、`isystem_process_status_change.h` | `interfaces/innerkits/samgr_proxy:samgr_proxy` | ISystemAbilityStatusChange / ISystemAbilityLoadCallback / ISystemProcessStatusChange | 客户端实现的三个回调契约（状态/加载/进程） | 状态订阅与回调契约 |
| `interfaces/innerkits/samgr_proxy/include/system_ability_on_demand_event.h` | `interfaces/innerkits/samgr_proxy:samgr_proxy` | OnDemandEventToParcel / SystemAbilityOnDemandEvent | 按需事件结构、策略类型与Parcel序列化 | 按需事件与策略契约（OnDemandEvent） |
| `interfaces/innerkits/samgr_proxy/include/if_local_ability_manager.h`、`local_ability_manager_proxy.h` | `interfaces/innerkits/samgr_proxy:samgr_proxy` | ILocalAbilityManager / LocalAbilityManagerProxy | samgr向SA进程下发Start/Stop/Active/Idle等指令 | 本地能力管理IPC（ILocalAbilityManager） |
| `interfaces/innerkits/common/include/sa_profiles.h`、`parse_util.h` | `interfaces/innerkits/common:samgr_common` | SaProfile / ParseUtil | SA配置结构与JSON解析 | SA配置解析（SaProfile与ParseUtil） |
| `interfaces/innerkits/common/include/samgr_err_code.h`、`samgr_xcollie.h` | `interfaces/innerkits/common:samgr_common` | SamgrErrCode / SamgrXCollie | 统一错误码枚举与阻塞观测封装 | 错误码与阻塞观测（SamgrErrCode与SamgrXCollie） |
| `interfaces/innerkits/dynamic_cache/include/dynamic_cache.h` | `interfaces/innerkits/dynamic_cache:dynamic_cache` | DynamicCache | SA查询结果的水位缓存（降低IPC） | SA查询动态缓存（DynamicCache） |
| `interfaces/innerkits/rust/src/manage.rs` 等（见Rust绑定条目） | `interfaces/innerkits/rust:samgr_rust` | samgr::manage::SystemAbilityManager | C++ SDK的Rust绑定（crate名samgr） | Rust绑定（samgr_rust） |

### 2. SA IPC接口码

| 接口码枚举 | 交易（Stub分发） | 说明 | 条目 |
|---|---|---|---|
| `interfaces/innerkits/samgr_proxy/include/samgr_ipc_interface_code.h` | `SamgrInterfaceCode`（1~44，多实例45~54随 `SUPPORT_MULTI_INSTANCE` 条件编译） | 客户端→samgr的全部交易码；冻结，新码只追加 | SA注册与查询（SystemAbilityManager） |
| `interfaces/innerkits/samgr_proxy/include/safwk_ipc_interface_code.h` | `SafwkInterfaceCode`（1~10） | samgr→SA进程（LSA方向）交易码；冻结 | 本地能力管理IPC（ILocalAbilityManager） |
| `interfaces/innerkits/samgr_proxy/include/isystem_ability_status_change.h` | ON_ADD_SYSTEM_ABILITY / ON_REMOVE_SYSTEM_ABILITY（1~2） | samgr→订阅方回调交易码 | 状态订阅与回调契约 |
| `interfaces/innerkits/samgr_proxy/include/isystem_ability_load_callback.h` | ON_LOAD_SYSTEM_ABILITY_SUCCESS 等（1~4） | samgr→加载请求方回调交易码 | 状态订阅与回调契约 |
| `interfaces/innerkits/samgr_proxy/include/isystem_process_status_change.h` | ON_SYSTEM_PROCESS_STARTED 等（1~4） | samgr→进程订阅方回调交易码 | 状态订阅与回调契约 |

### 3. CLI / 工具

| 工具 | 入口 | 子命令/用法 | 说明 | 条目 |
|---|---|---|---|---|
| hidumper（SA 0调试面） | `services/samgr/native/source/system_ability_manager_dumper.cpp`（`--listener`、`--ipc`、`--ffrt` 参数在 `services/samgr/native/source/system_ability_manager.cpp` 分发） | -l / -sa / -sm / -p / --listener / --ipc / --ffrt | 经hidumper -s 0 传参查询SA状态、监听关系与IPC/FFRT统计 | 调试查询命令（hidumper -s 0） |

### 4. 配置声明格式

| 格式 | 典型文件位置 | 声明对象 | 解析方 | 条目 |
|---|---|---|---|---|
| JSON（SaProfile格式） | `test/resource/profile/sa_profile.json`（测试样例；正式文件由各SA提供仓放在其profile目录并随镜像部署） | SA部署、依赖与按需启停策略 | samgr进程与SA进程内的ParseUtil | SaProfile配置文件格式（JSON） |
| 系统参数（para） | `etc/samgr.para`、`etc/samgr.para.dac` | 按需性能开关、查询缓存水位等运行参数 | init（DAC）、samgr、DynamicCache | 系统参数与启动配置 |
| init服务配置（cfg） | `etc/samgr_standard.cfg` | samgr进程启动方式、权限、SELinux标签 | init | 系统参数与启动配置 |
| DFX事件schema（yaml） | `hisysevent.yaml` | SAMGR domain的16个事件定义 | hiview/事件消费方 | 系统参数与启动配置 |

## 消费者视图

| API面 | 已知主要消费方 | 跨仓同步点（如有） |
|---|---|---|
| samgr_proxy SDK（注册/查询/订阅/回调） | 全体系统服务进程（SA提供方与消费方）、safwk、distributedschedule等 | `interfaces/innerkits/samgr_proxy/libsamgr_proxy.versionscript` 符号白名单变更影响所有链接方 |
| SA ID枚举（system_ability_definition.h） | 全体SA提供仓（引用ID常量） | 新增SA ID需三处同步：本仓 `interfaces/innerkits/samgr_proxy/include/system_ability_definition.h`、hidumper仓 `base/hiviewdfx/hidumper/frameworks/native/dump_utils.cpp` 的saNameMap_、本仓 `interfaces/innerkits/rust/src/definition.rs` |
| SA IPC接口码（SamgrInterfaceCode / SafwkInterfaceCode / 回调码） | 所有经IPC访问samgr的进程、safwk（SafwkInterfaceCode的Stub侧） | 接口码冻结，禁删改重排，新码只追加 |
| SaProfile JSON格式 | 全体SA提供仓（编写profile） | 格式字段演进需保持向后兼容（老镜像profile可被新samgr解析） |
| samgr_common（SaProfile解析、错误码、DFX） | samgr进程、safwk（profile解析） | `interfaces/innerkits/common/libsamgr_common.versionscript` 符号白名单 |
| dynamic_cache | samgr_proxy内部（GetSystemAbility查询路径） | 无（静态库，随samgr_proxy分发） |
| samgr_rust | Rust SA进程（如部分使用Rust的系统服务） | `interfaces/innerkits/rust/libsamgr_rust.versionscript` 导出的cxx桥接符号 |

## 稳定性与变更边界

- **自由演进**：`services/samgr/native` 服务端实现、`utils/native`（tools.h等内部工具）、`services/lsamgr` 实现细节——无对外兼容承诺，可随版本重构。
- **需跨仓同步**：
  - SA ID枚举三处同步（见消费者视图）；
  - 两个IPC接口码枚举与三个回调码枚举：冻结，新码只追加到末尾；
  - versionscript符号白名单（samgr_proxy、samgr_common、samgr_rust三个文件）：新增导出符号须同步追加，删改会破坏下游链接；
  - SaProfile JSON格式字段：由各SA仓编写，演进须向后兼容；
  - `hisysevent.yaml` 事件schema：hiview侧行为依赖事件名与参数名；
  - bundle.json inner_kits头文件清单：新增对外头须同步登记。
- **版本化/评审冻结**：samgr无HDI/NDK/NAPI面，无版本化评审冻结项；`interfaces/innerkits/samgr_proxy/BUILD.gn` 的innerapi_tags（chipsetsdk_sp、platformsdk、sasdk）标记SDK按inner API管理，签名与语义变更受inner API评审约束。
