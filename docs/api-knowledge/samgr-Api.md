# samgr API实体知识

按API组组织，每组一张五维表：**接口定义、语义与场景、规格与约束、知识关联、代码与符号**。路径相对仓根；涉及的运行机制细节见 [../knowledge/](../knowledge/)，本页聚焦"对外契约"。

> 源码基线：`e2a8e4856346ea97b9b66a2f73be53f4a6bafe53` | 生成日期：2026-11-20 | 代码路径均相对仓根解析
> API分组与总览见 [api-inventory.md](api-inventory.md)；只摘录本模块**对外承诺**的方法，内部辅助函数不入本页。

## SA注册与查询（SystemAbilityManager）

### 接口定义

| 子维度 | 内容 |
|---|---|
| 头文件与目标库 | `interfaces/innerkits/samgr_proxy/include/if_system_ability_manager.h`（libsamgr_proxy，即BUILD.gn目标 `interfaces/innerkits/samgr_proxy:samgr_proxy`）；SA ID枚举 `interfaces/innerkits/samgr_proxy/include/system_ability_definition.h`；获取入口 `interfaces/innerkits/samgr_proxy/include/iservice_registry.h`；日志标签辅助 `interfaces/innerkits/samgr_proxy/include/sam_log.h` |
| 关键方法 | `AddSystemAbility(int32_t sai, const sptr<IRemoteObject>& ability, const SAExtraProp& extraProp)` — 登记SA对象（重复注册同ID后者覆盖前者）；`RemoveSystemAbility(int32_t sai)` — 移除；`GetSystemAbility(int32_t sai)` — 阻塞重试查询；`CheckSystemAbility(int32_t sai)` — 非阻塞查询；`SubscribeSystemAbility` / `UnSubscribeSystemAbility` — 订阅能力状态；`LoadSystemAbility(sai, timeout)`（阻塞）与 `LoadSystemAbility(sai, callback)`（回调式）— 按需加载；`UnloadSystemAbility` / `CancelUnloadSystemAbility` — 卸载/取消卸载；`ListSystemAbilities(dumpFlags)` — 列举已注册SA；`AddOnDemandSystemAbilityInfo` — 登记按需SA信息；`AddSystemProcess` — 登记系统进程对象；`GetSystemProcessInfo` / `GetRunningSystemProcess` — 进程信息查询；`SendStrategy` — 下发设备状态策略；`GetOnDemandPolicy` / `UpdateOnDemandPolicy` — 查询/更新按需策略；`GetExtensionSaIds` / `GetExtensionRunningSaList` / `GetRunningSaExtensionInfoList` — 按extension筛选；`GetCommonEventExtraDataIdlist` / `GetOnDemandReasonExtraData` — 按需原因附加数据查询；`GetOnDemandSystemAbilityIds` — 列举按需SA；带默认空实现的方法：`UnloadAllIdleSystemAbility`、`UnloadProcess`、`GetLruIdleSystemAbilityProc`、`OnStartSystemAbilityFail`、`SubscribeLowMemSystemProcess`、`UnSubscribeLowMemSystemProcess`、`SubscribeSystemAbilityInImage`、`SetSamgrIpcPrior`、`OnUserStateChanged`（仅accountmgr进程，头文件注释声明）；`SUPPORT_MULTI_INSTANCE` 编译开关下另有带userId的查询/加载/订阅重载（见 `if_system_ability_manager.h` 条件编译段） |
| 数据类型 | SA ID枚举（`system_ability_definition.h`：`SAMGR_DUMP_SAID=0`、`FIRST_SYS_ABILITY_ID=1`、`LAST_SYS_ABILITY_ID=0x00ffffff`、厂商段 `VENDOR_SYS_ABILITY_ID_BEGIN=0x00010000` ~ `VENDOR_SYS_ABILITY_ID_END=0x00020000`）；公共入参校验范围 `FIRST_SYS_ABILITY_ID=0` 至 `LAST_SYS_ABILITY_ID=0x00ffffff`（`if_system_ability_manager.h` 内常量）；`SAExtraProp`（isDistributed/dumpFlags/capability/permission）；`SamgrUserState`（ACTIVATING/SWITCHING/STOPPING）；`IdleProcessInfo`；DUMP_FLAG_PRIORITY_CRITICAL/HIGH/NORMAL/DEFAULT/ALL与 `DUMP_FLAG_PROTO` 位标志；`SystemProcessInfo`（见回调契约组） |
| 获取方式 | `SystemAbilityManagerClient::GetInstance().GetSystemAbilityManager()`（`iservice_registry.h` 声明，`services/samgr/native/source/service_registry.cpp` 实现，经 `IPCSkeleton::GetContextObject` + iface_cast 取代理；`DestroySystemAbilityManagerObject` 释放缓存引用）；`iservice_registry.h` 中另含旧版 `IServiceRegistry`（GetService/CheckService/AddService），其Proxy方法未列入 `interfaces/innerkits/samgr_proxy/libsamgr_proxy.versionscript` 导出白名单，属兼容残留，新代码不应使用 |

### 语义与场景

| 子维度 | 内容 |
|---|---|
| 接口语义 | 登记/查询/订阅/按需调度远程SA对象。三个关键"受理≠完成"边界：`LoadSystemAbility` 返回值是受理码，加载完成经LoadCallback异步通知；`UnloadSystemAbility` 返回OK只代表进入可卸载流程（idle），不代表已完成卸载；`AddOnDemandSystemAbilityInfo` 只登记信息不触发加载。`GetSystemAbility` 阻塞重试（头文件注释：最多尝试7次、间隔200ms；实现常量 `RETRY_TIME_OUT_NUMBER=6` 配合do-while共7次、`SLEEP_INTERVAL_TIME=200`），`CheckSystemAbility` 立即返回不重试 |
| 典型调用流程 | 客户端取manager（单例）→ 参数校验（CheckInputSysAbilityId）→ Proxy封包并写入interface token → Stub校验token与AccessToken后分发 → Base操作abilityMap_（写状态交易带selinux校验）→ 同步返回或异步回调；进程内机制细节见 [../knowledge/samgr-Technology.md](../knowledge/samgr-Technology.md) 的"IPC分发、身份与分层返回"节 |
| 前置条件 | 写状态交易（Add/Remove/策略更新）调用方须为native token（`CanRequest` 要求TOKEN_NATIVE）且通过selinux校验；`GetLocalAbilityManagerProxy` 要求 `ohos.permission.CONTROL_SVC_CMD`；extension系列要求 `ohos.permission.ACCESS_EXT_SYSTEM_ABILITY`；按需加载依赖目标SA已配置SaProfile |
| 后置状态 | 注册成功写入abilityMap_并触发订阅通知；注册/移除存在晚期错误路径（错误返回不代表表未改动），消费方不得以返回值推断无副作用，详见 [../knowledge/samgr-Technology.md](../knowledge/samgr-Technology.md) 的"注册、覆盖、查询与主动移除"节 |

### 规格与约束

| 子维度 | 内容 |
|---|---|
| 权限与授权 | IPC统一interface token `u"ohos.samgr.accessToken"`（`SAMANAGER_INTERFACE_TOKEN`）；写状态交易需AccessToken校验（TOKEN_NATIVE + 权限点检：`CONTROL_SVC_CMD`、`ACCESS_EXT_SYSTEM_ABILITY`，见 `services/samgr/native/source/system_ability_manager_stub.cpp` 123~124行常量定义） |
| 错误码 | `interfaces/innerkits/common/include/samgr_err_code.h`：如本地订阅超限返回 `SUBSCRIBE_SIZE_LIMIT`/`ERR_PERMISSION_DENIED`，不应等同权限配置失败；查询失败Get系返回nullptr、控制类返回SamgrErrCode值；`LOAD_SA_TIMEOUT=999` |
| 线程与并发 | 服务端FFRTHandler调度（`services/samgr/native/BUILD.gn` 定义 `SAMGR_USE_FFRT`，禁std::thread）；abilityMap_由 `samgr::shared_mutex` 保护，读 `shared_lock`、写 `unique_lock`（`services/samgr/native/source/base_system_ability_manager.cpp`）；客户端单例含互斥锁，多线程获取安全 |
| 容量与配额 | 同进程SubscribeSystemAbility监听器上限256（`MAX_SUBSCRIBE_COUNT`，`services/samgr/native/include/base_system_ability_manager.h`）；abilityMap_注册容量上限 `MAX_SERVICES=1000`（`utils/native/include/tools.h`），超过拒绝注册；LoadSystemAbility阻塞超时上限默认4秒（`SAMGR_ENABLE_EXTEND_LOAD_TIMEOUT` 特性开时12秒，`config.gni` 默认false），下限0秒 |
| 稳定性等级 | IPC码冻结：`SamgrInterfaceCode` 枚举禁删改重排，新码只追加（见 [api-conventions.md](api-conventions.md)）；libsamgr_proxy符号白名单（versionscript）冻结语义；innerapi标签 platformsdk/chipsetsdk_sp/sasdk |

### 知识关联

| 子维度 | 内容 |
|---|---|
| 上游依赖 | IPC单连（ipc:ipc_single）、AccessToken、init（libbegetutil）；SA进程侧承载依赖safwk `system_ability.h`（跨仓 `foundation/systemabilitymgr/safwk/interfaces/innerkits/safwk/system_ability.h`） |
| 下游影响 | dynamic_cache查询缓存（GetSystemAbility路径）、状态订阅通知、dbinder分布式桥接（`services/samgr/native/source/rpc_callback_imp.cpp`）、HiSysEvent上报 |
| 平级关联 | safwk侧SystemAbility生命周期回调（进程内Start/Stop/Idle）与本组跨进程登记管理互补，见 [../knowledge/](../knowledge/)；与ILocalAbilityManager组区别：本组是"客户端→samgr"方向，该组是"samgr→SA进程"方向 |

### 代码与符号

| 子维度 | 内容 |
|---|---|
| 接口定义 | `interfaces/innerkits/samgr_proxy/include/if_system_ability_manager.h`、`interfaces/innerkits/samgr_proxy/include/iservice_registry.h`、`interfaces/innerkits/samgr_proxy/include/system_ability_definition.h` |
| 实现入口 | Proxy：`frameworks/native/source/system_ability_manager_proxy.cpp`；Stub：`services/samgr/native/source/system_ability_manager_stub.cpp`；语义枢纽Base：`services/samgr/native/source/base_system_ability_manager.cpp`；取代理单例：`services/samgr/native/source/service_registry.cpp` |
| IPC接口码/协议 | `interfaces/innerkits/samgr_proxy/include/samgr_ipc_interface_code.h`（enum `SamgrInterfaceCode`）；符号导出白名单 `interfaces/innerkits/samgr_proxy/libsamgr_proxy.versionscript` |
| 测试参考 | `services/samgr/native/test/unittest/src/system_ability_mgr_test.cpp`（注册/查询标准用法）、`services/samgr/native/test/unittest/src/system_ability_mgr_load_test.cpp`（加载）、`test/fuzztest/systemabilitymanager_fuzzer`、`test/fuzztest/samgr_fuzzer` |

## 状态订阅与回调契约

### 接口定义

| 子维度 | 内容 |
|---|---|
| 头文件与目标库 | `interfaces/innerkits/samgr_proxy/include/isystem_ability_status_change.h`、`isystem_ability_load_callback.h`、`isystem_process_status_change.h`（libsamgr_proxy） |
| 关键方法 | `ISystemAbilityStatusChange`：`OnAddSystemAbility(int32_t sai, const std::string& deviceId)` / `OnRemoveSystemAbility` — SA注册/移除通知；`ISystemAbilityLoadCallback`：`OnLoadSystemAbilitySuccess(sai, remoteObject)` / `OnLoadSystemAbilityFail(sai)` / `OnLoadSystemAbilityFail(sai, errCode)` / `OnLoadSACompleteForRemote(deviceId, sai, remoteObject)` — 加载结果回调；`ISystemProcessStatusChange`：`OnSystemProcessStarted/Stopped/Activated/Idled(SystemProcessInfo&)` — 进程状态回调 |
| 数据类型 | `SystemProcessInfo`（processName/pid/uid，pid与uid缺省-1）；回调侧交易码枚举：StatusChange 1~2、LoadCallback 1~4、ProcessStatusChange 1~4（各头文件内protected enum） |
| 获取方式 | 消费方自行实现接口（继承对应Stub：`system_ability_status_change_stub.h`、`system_ability_load_callback_stub.h`、`system_process_status_change_stub.h`），实例作为listener传入Subscribe/Load接口 |

### 语义与场景

| 子维度 | 内容 |
|---|---|
| 接口语义 | 三类回调语义互斥不可混用：LoadCallback对应**加载请求完成**（一次请求至多一次结果）；StatusChange对应**能力注册/移除**（持续事件流）；ProcessStatusChange对应**进程启停/激活/空闲**。OnRemove回调不携带remoteObject——回调发生时对象已不可用，不得再解引用旧指针 |
| 典型调用流程 | 实现回调类→继承对应Stub→实例化→经SubscribeSystemAbility/LoadSystemAbility/SubscribeSystemProcess注册→samgr侧Proxy（`system_ability_status_change_proxy.cpp` 等）回调→消费方回调线程内处理 |
| 前置条件 | 消费方须已取到manager；listener为sptr管理的合法远程对象；订阅SA状态时目标said在合法范围内 |
| 后置状态 | 订阅关系写入listenerMap；进程退出/对象死亡时经死亡recipient清理（机制见 [../knowledge/samgr-Technology.md](../knowledge/samgr-Technology.md) 的"死亡通知分流与引用清理"节）；反订阅后不再收事件 |

### 规格与约束

| 子维度 | 内容 |
|---|---|
| 权限与授权 | 无额外权限（回调由samgr主动发起，注册时随订阅接口校验） |
| 错误码 | 订阅接口侧见SA注册与查询组；回调本身无返回值；`OnLoadSystemAbilityFail` 携带errCode区分失败原因 |
| 线程与并发 | 回调来自samgr侧Proxy调用（Binder线程），实现方不得在回调内同步等待同一SA（防死锁）；三类回调的计数、死亡recipient与清理语义不同，见 [../knowledge/glossary.md](../knowledge/glossary.md) 的"加载回调与状态监听"节 |
| 容量与配额 | 同进程订阅监听器上限256（与SubscribeSystemAbility共用额度，`SUBSCRIBE_SIZE_LIMIT`） |
| 稳定性等级 | 回调交易码枚举冻结；三个Stub类导出符号列入versionscript白名单，签名不可变更 |

### 知识关联

| 子维度 | 内容 |
|---|---|
| 上游依赖 | samgr的三个回调Proxy：`services/samgr/native/source/system_ability_status_change_proxy.cpp`、`system_ability_load_callback_proxy.cpp`、`system_process_status_change_proxy.cpp` |
| 下游影响 | 消费方据此驱动本进程内的初始化/去初始化逻辑；LoadCallback回调额度回收机制见 [../knowledge/samgr-Technology.md](../knowledge/samgr-Technology.md) |
| 平级关联 | LoadCallback与StatusChange易混淆：前者只跟单次LoadSystemAbility请求绑定，后者持续跟踪注册状态（[../knowledge/glossary.md](../knowledge/glossary.md)） |

### 代码与符号

| 子维度 | 内容 |
|---|---|
| 接口定义 | `interfaces/innerkits/samgr_proxy/include/isystem_ability_status_change.h`、`interfaces/innerkits/samgr_proxy/include/isystem_ability_load_callback.h`、`interfaces/innerkits/samgr_proxy/include/isystem_process_status_change.h` |
| 实现入口 | 客户端Stub：`frameworks/native/source/system_ability_status_change_stub.cpp`、`system_ability_load_callback_stub.cpp`、`system_process_status_change_stub.cpp`；samgr侧Proxy：`services/samgr/native/source/system_ability_status_change_proxy.cpp`、`system_ability_load_callback_proxy.cpp`、`system_process_status_change_proxy.cpp` |
| IPC接口码/协议 | 回调交易码在各接口头文件protected enum（StatusChange 1~2、LoadCallback 1~4、ProcessStatusChange 1~4），冻结约束同SamgrInterfaceCode |
| 测试参考 | `services/samgr/native/test/unittest/src/system_ability_mgr_subscribe_test.cpp`（订阅用法范例）、`services/samgr/native/test/unittest/src/sa_status_change_mock.cpp` |

## 按需事件与策略契约（OnDemandEvent）

### 接口定义

| 子维度 | 内容 |
|---|---|
| 头文件与目标库 | `interfaces/innerkits/samgr_proxy/include/system_ability_on_demand_event.h`（libsamgr_proxy） |
| 关键方法 | `OnDemandEventToParcel::WriteOnDemandEventsToParcel/WriteOnDemandEventToParcel/WriteOnDemandConditionToParcel` 与对应Read系列 — 事件与MessageParcel互转（供按需附加数据交易封包） |
| 数据类型 | `OnDemandEventId`（DEVICE_ONLINE=1/SETTING_SWITCH=2/PARAM=3/COMMON_EVENT=4/TIMED_EVENT=5/UNREF_EVENT=6）；`OnDemandPolicyType`（START_POLICY=0/STOP_POLICY=1）；`SystemAbilityOnDemandEvent`（eventId/name/value/persistence/conditions/enableOnce）；`SystemAbilityOnDemandCondition`（eventId/name/value） |
| 获取方式 | 结构体直接构造；策略经 `GetOnDemandPolicy` / `UpdateOnDemandPolicy` 传递 |

### 语义与场景

| 子维度 | 内容 |
|---|---|
| 接口语义 | 对外（SDK侧）按需事件与策略的**数据契约**：定义哪些事件能触发SA按需启停及其序列化格式。与内部 `sa_profiles.h` 的OnDemandEvent（多extraDataId/loadPriority/extraMessages字段、eventId枚举含INTERFACE_CALL=0）是两个层次——本组面向跨进程交易，内部结构面向samgr进程内调度 |
| 典型调用流程 | 策略管理方调 `GetOnDemandPolicy(sai, type, events)` 取当前策略 → 修改事件列表 → `UpdateOnDemandPolicy(sai, type, events)` 写回；事件匹配与调度机制见 [../knowledge/samgr-Technology.md](../knowledge/samgr-Technology.md) 的"按需事件采集与策略匹配"节 |
| 前置条件 | 策略交易经Stub权限校验；目标SA须为按需SA（profile含start-on-demand/stop-on-demand） |
| 后置状态 | 策略更新生效后影响后续事件触发的加载决策；持久化事件由采集器登记 |
| 线程与并发 | 结构体非线程安全，跨线程传递需自行同步；Parcel读写非原子 |

### 规格与约束

| 子维度 | 内容 |
|---|---|
| 权限与授权 | 策略更新交易受Stub侧AccessToken校验（见SA注册与查询组） |
| 错误码 | `INVALID_POLICY_TYPE`、`INVALID_SWITCH_EVENTID`、`INVALID_SWITCH_EVENT_NAME`、`INVALID_TIMED_EVENT_*` 系列（`samgr_err_code.h` 调度段2000起） |
| 线程与并发 | 无内部锁；序列化调用须在单线程或外部串行化 |
| 容量与配额 | 事件相等比较只看eventId/name/value三 元组（内部OnDemandEvent的operator==语义，见 [../knowledge/glossary.md](../knowledge/glossary.md) 的"按需事件与条件"节） |
| 稳定性等级 | 字段演进须兼容旧Parcel格式（Write/Read系列导出符号在versionscript白名单：`*WriteOnDemandEventsToParcel*`、`*ReadOnDemandEventsFromParcel*`）；枚举值冻结 |

### 知识关联

| 子维度 | 内容 |
|---|---|
| 上游依赖 | MessageParcel（ipc部件） |
| 下游影响 | samgr策略表、采集器插件注册（collect目录）；调度器决策 |
| 平级关联 | 与SaProfile JSON中的on-demand段（配置声明层）对齐：配置是静态声明，本组是运行时查询/更新面 |

### 代码与符号

| 子维度 | 内容 |
|---|---|
| 接口定义 | `interfaces/innerkits/samgr_proxy/include/system_ability_on_demand_event.h` |
| 实现入口 | `frameworks/native/source/system_ability_on_demand_event.cpp` |
| IPC接口码/协议 | 交易经 `GET_ONDEAMND_POLICY_TRANSACTION` / `UPDATE_ONDEAMND_POLICY_TRANSACTION`（`SamgrInterfaceCode` 27/28） |
| 测试参考 | `services/samgr/native/test/unittest/src/system_ability_on_demand_event_test.cpp`、`services/samgr/native/test/unittest/src/ondemand_helper.cpp` |

## 本地能力管理IPC（ILocalAbilityManager）

### 接口定义

| 子维度 | 内容 |
|---|---|
| 头文件与目标库 | `interfaces/innerkits/samgr_proxy/include/if_local_ability_manager.h`、`local_ability_manager_proxy.h`（libsamgr_proxy；实现源 `services/lsamgr/src/local_ability_manager_proxy.cpp` 编入该库） |
| 关键方法 | `StartAbility(sai, eventStr)` / `StopAbility(sai, eventStr)` — 启停SA进程内能力；`ActiveAbility(sai, activeReason)` / `IdleAbility(sai, idleReason, delayTime&)` — 激活/空闲（delayTime回传延迟）；`SendStrategyToSA(type, sai, level, action)` — 策略直达；`IpcStatCmdProc(fd, cmd)` / `FfrtStatCmdProc(fd, cmd)` / `FfrtDumperProc(result&)` — IPC/FFRT统计与dump；`SystemAbilityExtProc(extension, said, callback, isAsync)` — 扩展交易（回调经 `SystemAbilityExtensionPara` 双向传参）；`ServiceControlCmd(fd, sai, args)` — 服务控制命令（hidumper --listener/--ipc/--ffrt 转发通道） |
| 数据类型 | `IPC_STAT_CMD_START` / `IPC_STAT_CMD_STOP` / `IPC_STAT_CMD_GET`（0~2）、`FFRT_STAT_CMD_START` / `FFRT_STAT_CMD_STOP` / `FFRT_STAT_CMD_GET`（0~2）；`SystemAbilityExtensionPara`（data_/reply_两个MessageParcel指针+InputParaSet/OutputParaGet钩子） |
| 获取方式 | samgr进程内经 `BaseSystemAbilityManager::GetLocalAbilityManagerProxy` 按profile定位SA进程后构造（`services/samgr/native/source/base_system_ability_manager.cpp`），代理对象由 `services/lsamgr/src/local_abilitys.cpp` 的LocalAbilitys按said缓存；外部消费方经 `GetLocalAbilityManagerProxy` 交易取该代理（需 `CONTROL_SVC_CMD` 权限） |

### 语义与场景

| 子维度 | 内容 |
|---|---|
| 接口语义 | samgr→SA进程方向的**生命周期指令通道**：samgr调度器决策后经此接口驱动SA进程内（safwk承载的）LocalAbilityManager执行Start/Stop/Active/Idle。本仓只定义接口与Proxy；Stub侧在safwk仓实现（见 [api-conventions.md](api-conventions.md) 的跨仓咬合说明） |
| 典型调用流程 | samgr调度器状态推进 → 按said查profile取进程代理 → LocalAbilityManagerProxy封包（token `u"ohos.localabilitymanager.accessToken"`）→ safwk侧Stub分发 → SA进程状态机执行 → 结果同步返回 |
| 前置条件 | 目标SA进程已启动且已登记其LSA代理；调用方为samgr进程或持 `CONTROL_SVC_CMD` 的系统进程 |
| 后置状态 | SA进程内状态机迁移（机制见 [../knowledge/samgr-Technology.md](../knowledge/samgr-Technology.md) 的"状态机守卫与SA/进程计数"节）；统计类命令写fd |
| 线程与并发 | 由samgr FFRT调度线程发起；IdleAbility的delayTime为出参，调用方按回传值安排延迟卸载 |

### 规格与约束

| 子维度 | 内容 |
|---|---|
| 权限与授权 | 交易interface token `u"ohos.localabilitymanager.accessToken"`；`GetLocalAbilityManagerProxy` 需 `ohos.permission.CONTROL_SVC_CMD`（`services/samgr/native/source/system_ability_manager_stub.cpp` GetLocalAbilityManagerProxyInner） |
| 错误码 | bool返回false表示指令下发失败（进程不可达/封包失败）；int32返回SamgrErrCode |
| 线程与并发 | Proxy无内部状态，可并发调用；fd类命令要求fd合法 |
| 容量与配额 | 无独立配额（受目标进程承载能力限制） |
| 稳定性等级 | `SafwkInterfaceCode` 冻结（1~10，新码只追加）；`LocalAbilityManagerProxy` 导出符号在versionscript白名单 |

### 知识关联

| 子维度 | 内容 |
|---|---|
| 上游依赖 | samgr调度器（`services/samgr/native/source/schedule`）、hidumper命令转发 |
| 下游影响 | safwk侧LocalAbilityManager（跨仓safwk，接口 `foundation/systemabilitymgr/safwk/interfaces/innerkits/safwk/system_ability.h` 体系）；SA进程内生命周期 |
| 平级关联 | 与SA注册与查询组构成双向：客户端→samgr用SamgrInterfaceCode，samgr→SA进程用SafwkInterfaceCode；samgr↔safwk双向依赖是设计内（见 [api-conventions.md](api-conventions.md)） |

### 代码与符号

| 子维度 | 内容 |
|---|---|
| 接口定义 | `interfaces/innerkits/samgr_proxy/include/if_local_ability_manager.h`、`interfaces/innerkits/samgr_proxy/include/local_ability_manager_proxy.h` |
| 实现入口 | Proxy：`services/lsamgr/src/local_ability_manager_proxy.cpp`；代理缓存：`services/lsamgr/src/local_abilitys.cpp`；samgr侧取LSA代理：`services/samgr/native/source/base_system_ability_manager.cpp` |
| IPC接口码/协议 | `interfaces/innerkits/samgr_proxy/include/safwk_ipc_interface_code.h`（enum `SafwkInterfaceCode` 1~10，Stub侧在safwk仓分发） |
| 测试参考 | `services/samgr/native/test/unittest/src/local_ability_manager_proxy_test.cpp`、`services/samgr/native/test/unittest/src/local_abilitys_test.cpp` |

## SA配置解析（SaProfile与ParseUtil）

### 接口定义

| 子维度 | 内容 |
|---|---|
| 头文件与目标库 | `interfaces/innerkits/common/include/sa_profiles.h`、`parse_util.h`（libsamgr_common，即 `interfaces/innerkits/common:samgr_common`） |
| 关键方法 | `ParseUtil::ParseSaProfiles(profilePath)` — 解析profile目录全部JSON；`GetAllSaProfiles()` / `GetProfile(saId, out)` — 查询解析结果；`OpenSo(bootPhase)` / `CloseSo(sai)` / `LoadSaLib(sai)` — 按启动阶段dlopen SA动态库；`ParseTrustConfig(path, values&)` — 解析进程信任配置；静态工具：`StringToMap` / `StringToJsonObj` / `JsonObjToMap` / `CheckLogicRelationship` |
| 数据类型 | `SaProfile`（process/saId/libPath/dependSa/dependTimeout/runOnCreate/moduleUpdate/autoRestart/distributed/dumpLevel/bootPhase缺省3/startOnDemand/stopOnDemand/extension/cacheCommonEvent/independentUnload等）；`OnDemandEvent`（内部版：多extraDataId/loadPriority/extraMessages）；`OnDemandCondition`（多extraMessages）；`StartOnDemand`/`StopOnDemand`（allowUpdate/unrefUnload/delayTime缺省20000/unusedTimeout缺省-1）；`SaControlInfo`；`CommonSaProfile`；`CollMgrSaProfile`；枚举：事件类型（INTERFACE_CALL=0起）、`SA_LOAD_OPENSO` 与 `SA_LOAD_ON_START`、`SA_UNLOAD_ON_STOP`、优先级（HIGH=1/MEDIUM=2/LOW=3）、回收策略（IMMEDIATELY=0/LOW_MEMORY）、BootPhase映射 |
| 获取方式 | samgr/safwk进程内各自构造ParseUtil实例；BootPhase与profile派生机制见 [../knowledge/samgr-Technology.md](../knowledge/samgr-Technology.md) 的"启动发布与profile派生"节 |

### 语义与场景

| 子维度 | 内容 |
|---|---|
| 接口语义 | 进程内profile模型：解析磁盘JSON为内存SaProfile集，支撑调度、依赖与启动顺序。配置存在不保证对象已注册（[../knowledge/glossary.md](../knowledge/glossary.md) 的"配置声明与注册对象"节） |
| 典型调用流程 | 进程启动 → ParseSaProfiles(目录) → 按bootPhase分层OpenSo → SA注册时GetProfile定位libPath与依赖；saId移除时RemoveSaProfile |
| 前置条件 | profile文件符合SaProfile JSON格式（见配置文件格式组）；进程有读权限 |
| 后置状态 | 内存profile列表与多实例SA ID集合（`GetMultiInstanceSaIds`）就绪；OpenSo持有DlHandle |
| 线程与并发 | samgr进程内FFRT串行使用为主；多线程并发查询需外部保证（无文档化内部锁承诺，待核实：ParseUtil实例并发调用安全性未在头文件声明） |

### 规格与约束

| 子维度 | 内容 |
|---|---|
| 权限与授权 | 无独立权限（进程内库）；profile解析失败报 `PROFILE_NOT_EXIST` |
| 错误码 | `PROFILE_NOT_EXIST`、`ONDEMAND_SIZE_LIMIT`、`PROC_NOT_EXIST` 等common段（`samgr_err_code.h`） |
| 线程与并发 | 同上（待核实项） |
| 容量与配额 | profile规模上限受SaProfile解析逻辑与内存约束，无显式常量（无硬编码上限，待核实：是否有隐性上限） |
| 稳定性等级 | `*ParseUtil*` 导出符号在 `interfaces/innerkits/common/libsamgr_common.versionscript` 白名单；结构体字段演进须兼容旧JSON |

### 知识关联

| 子维度 | 内容 |
|---|---|
| 上游依赖 | nlohmann json、libxml2（`interfaces/innerkits/common/BUILD.gn` external_deps） |
| 下游影响 | samgr调度模型派生、safwk进程内SA管理、依赖加载顺序（dependSa/dependTimeout） |
| 平级关联 | 与"SaProfile配置文件格式（JSON）"组分工：本组是C++解析API，该组是JSON格式契约（面向配置编写方） |

### 代码与符号

| 子维度 | 内容 |
|---|---|
| 接口定义 | `interfaces/innerkits/common/include/sa_profiles.h`、`interfaces/innerkits/common/include/parse_util.h` |
| 实现入口 | `services/common/src/parse_util.cpp`（编译入samgr_common，见 `interfaces/innerkits/common/BUILD.gn` sources） |
| IPC接口码/协议 | 无（进程内API） |
| 测试参考 | `services/common/test`（bundle.json build.test登记）；profile样例 `test/resource/profile/sa_profile.json` |

## 错误码与阻塞观测（SamgrErrCode与SamgrXCollie）

### 接口定义

| 子维度 | 内容 |
|---|---|
| 头文件与目标库 | `interfaces/innerkits/common/include/samgr_err_code.h`、`samgr_xcollie.h`（libsamgr_common） |
| 关键方法 | `SamgrXCollie(tag, timeoutSeconds=60, func, arg, flag=1)` — 构造即注册阻塞监测；`CancelSamgrXCollie()` — 提前取消 |
| 数据类型 | `SamgrErrCode` 枚举：`SAMGR_OK=0`；`LOAD_SA_TIMEOUT=999`；common段1000起（INVALID_SYSTEM_ABILITY_ID=1000、INVALID_INPUT_PARA、PROFILE_NOT_EXIST、CALLBACK_NULL、CALLBACK_MAP_SIZE_LIMIT、CHECK_CALL_PROC_FAIL、SA_NOT_EXIST、SUBSCRIBE_SIZE_LIMIT、ABILITY_MAP_SIZE_LIMIT、PROC_MAP_SIZE_LIMIT、INVALID_CALLING_USER_ID=1026、SA_OPERATION_NOT_ALLOWED=1027等）；调度段2000起（GET_SA_CONTEXT_FAIL=2000至PROC_STATE_HANDLER_NULL） |
| 获取方式 | 直接include；SamgrXCollie栈对象用法（构造起观测、析构自动结束） |

### 语义与场景

| 子维度 | 内容 |
|---|---|
| 接口语义 | 统一错误码是全部samgr交易与SDK返回值的语义字典（IPC层错误如 `ERR_PERMISSION_DENIED` 来自ipc部件errors.h，与SamgrErrCode并存）；SamgrXCollie用于阻塞型IPC/调度操作的看门狗（默认60秒超时，触发时经HiSysEvent上报SERVICE_BLOCK事件） |
| 典型调用流程 | 调用前构造SamgrXCollie包裹临界段 → 操作完成/失败后离开作用域或显式Cancel → 超时未取消则上报 |
| 前置条件 | samgr进程/SDK内使用；依赖hicollie部件（`HICOLLIE_ENABLE` 条件编译，`interfaces/innerkits/common/BUILD.gn`） |
| 后置状态 | 超时事件落 `hisysevent.yaml` 的SERVICE_BLOCK schema；错误码原样回传调用方 |
| 线程与并发 | SamgrXCollie实例非共享对象，一临界段一实例 |

### 规格与约束

| 子维度 | 内容 |
|---|---|
| 权限与授权 | 无 |
| 错误码 | 本组即错误码定义源；两段编号（1000/2000）内的追加不得重排已占用值 |
| 线程与并发 | 无锁；观测回调（func/arg）在超时上下文执行 |
| 容量与配额 | 默认超时60秒（构造参数可覆盖） |
| 稳定性等级 | `*SamgrXCollie*` 与DFX Report系列符号在libsamgr_common.versionscript白名单；错误码枚举值一经发布不得改号 |

### 知识关联

| 子维度 | 内容 |
|---|---|
| 上游依赖 | hicollie、hisysevent（`services/dfx/source/hisysevent_adapter.cpp` 封装上报） |
| 下游影响 | 全部API组的错误语义；事件schema见"系统参数与启动配置"组 |
| 平级关联 | SamgrXCollie仅进程内观测；跨进程超时由LoadSystemAbility的timeout参数控制（SA注册与查询组） |

### 代码与符号

| 子维度 | 内容 |
|---|---|
| 接口定义 | `interfaces/innerkits/common/include/samgr_err_code.h`、`interfaces/innerkits/common/include/samgr_xcollie.h` |
| 实现入口 | `services/dfx/source/samgr_xcollie.cpp`、`services/dfx/source/hisysevent_adapter.cpp` |
| IPC接口码/协议 | 无（进程内API） |
| 测试参考 | `services/samgr/native/test/unittest/src/mock_accesstoken_kit.cpp`（错误路径模拟）；fuzz `test/fuzztest/samgr_fuzzer` |

## SA查询动态缓存（DynamicCache）

### 接口定义

| 子维度 | 内容 |
|---|---|
| 头文件与目标库 | `interfaces/innerkits/dynamic_cache/include/dynamic_cache.h`（libdynamic_cache：`interfaces/innerkits/dynamic_cache:dynamic_cache`，**静态库**——`interfaces/innerkits/dynamic_cache/BUILD.gn` 为 `ohos_static_library`，随samgr_proxy分发） |
| 关键方法 | `QueryResult(querySaId, code)` — 命中缓存返回上次代理对象；`CanUseCache(querySaId, waterLine, defaultValue)` — 水位判断；`ClearCache()` — 清缓存并解除死亡监听；`Recompute(querySaId, code)` — 缓存失效后的重取钩子（基类virtual，仅同said命中时返回缓存） |
| 数据类型 | 继承 `IRemoteObject::DeathRecipient`；缓存键 `samgr.cache.sa`（参数名，同时是etc/samgr.para中的参数） |
| 获取方式 | 由 `frameworks/native/source/system_ability_manager_proxy.cpp` 查询路径内部持有，外部无需直接实例化（导出面经static library链入） |

### 语义与场景

| 子维度 | 内容 |
|---|---|
| 接口语义 | 以**参数字符串水位**判定本地缓存是否仍适用（`GetParameter("samgr.cache.sa")` 值未变且said相同则复用上次代理，减少到samgr的IPC）；SA死亡时 `OnRemoteDied` 自动清缓存。不同于只按TTL缓存（[../knowledge/glossary.md](../knowledge/glossary.md) 的"动态缓存水位"节） |
| 典型调用流程 | GetSystemAbility → 读水位参数（128字节缓冲，`interfaces/innerkits/dynamic_cache/src/dynamic_cache.cpp`）→ CanUseCache命中 → 返回lastQuerySaProxy_；未命中 → 正常IPC → 写localPara_ |
| 前置条件 | 参数服务可用；samgr.cache.sa参数已配置（`etc/samgr.para` 缺省0） |
| 后置状态 | 缓存对象注册死亡recipient；失效信号与重取机制见 [../knowledge/samgr-Technology.md](../knowledge/samgr-Technology.md) 的"动态查询缓存及失效信号"节 |
| 线程与并发 | `queryCacheLock_`（std::mutex）保护全部缓存字段；ClearCache标注 `no_sanitize("cfi")`（CFI策略豁免登记于 `cfi_blocklist.txt` 体系） |

### 规格与约束

| 子维度 | 内容 |
|---|---|
| 权限与授权 | 无（进程内） |
| 错误码 | 命中失败返回nullptr，由调用方回退真实查询 |
| 线程与并发 | 互斥锁内完成判断与取值；OnRemoteDied回调线程与查询线程互斥 |
| 容量与配额 | 单said单条缓存（lastQuerySaId_/lastQuerySaProxy_）；水位缓冲128字节 |
| 稳定性等级 | 静态库内化：符号不独立导出，接口变更随samgr_proxy版本演进 |

### 知识关联

| 子维度 | 内容 |
|---|---|
| 上游依赖 | init系统参数（libbegetutil）、ipc_core |
| 下游影响 | GetSystemAbility路径IPC次数；samgr侧GETSA_FREQUENCY事件观测频度 |
| 平级关联 | 与"系统参数与启动配置"组关联：水位参数名 `samgr.cache.sa` 由该组para文件定义 |

### 代码与符号

| 子维度 | 内容 |
|---|---|
| 接口定义 | `interfaces/innerkits/dynamic_cache/include/dynamic_cache.h` |
| 实现入口 | `interfaces/innerkits/dynamic_cache/src/dynamic_cache.cpp` |
| IPC接口码/协议 | 无独立接口码（包裹GetSystemAbility交易） |
| 测试参考 | `services/samgr/native/test/unittest/src/system_ability_mgr_proxy_test.cpp`（查询路径覆盖） |

## Rust绑定（samgr_rust）

### 接口定义

| 子维度 | 内容 |
|---|---|
| 头文件与目标库 | crate源 `interfaces/innerkits/rust/src/lib.rs`（crate名 `samgr`，`interfaces/innerkits/rust:samgr_rust` rust共享库）；C++桥接头 `interfaces/innerkits/rust/include/system_ability_manager_wrapper.h`、`status_change_wrapper.h` |
| 关键方法 | `samgr::manage::SystemAbilityManager` 静态方法族：`get_context_manager`、`list_system_abilities`(+with_dump_flag)、`get_system_ability`(said/by_user_id/with_device_id)、`check_system_ability`(同上三变体)、`add_systemability`(+with_extra)、`remove_system_ability`、`load_system_ability`(timeout/by_user_id/with_callback)、`subscribe_system_ability`(+by_user_id，返回 `UnsubscribeHandler`)、`subscribe_system_process`(+by_user_id)、`add_ondemand_system_ability_info`、`unload_system_ability`、`cancel_unload_system_ability`、`unload_all_idle_system_ability`、`get_system_process_info`(+by_user_id)、`get_running_system_process`、`send_strategy`、`get_common_event_extra_data_id_list`、`get_on_demand_reason_extra_date`；`UnsubscribeHandler::unsubscribe`(+by_user_id) |
| 数据类型 | `samgr::definition`（317个SA ID常量，与C++枚举同步）；`samgr::DumpFlagPriority`；`SystemProcessInfo`；`RemoteObj`（ipc_rust） |
| 获取方式 | Cargo依赖crate `samgr`（`interfaces/innerkits/rust/Cargo.toml`）；调用前须设置native token（示例见 `interfaces/innerkits/rust/examples/basic.rs` 经 `SetSelfTokenID`） |

### 语义与场景

| 子维度 | 内容 |
|---|---|
| 接口语义 | C++ SDK的一一映射（Rust命名转snake_case）：注册/查询/订阅/按需调度/策略全覆盖；多实例方法随 `--cfg=multi_instance` 条件编译（`interfaces/innerkits/rust/BUILD.gn` rustflags），默认关闭（`config.gni` samgr_support_multi_instance=false） |
| 典型调用流程 | 设token → `samgr::manage::SystemAbilityManager` 静态方法调用 → 回调闭包（on_success/on_fail/on_add/on_remove等，经cxx桥接稳定符号导出）→ UnsubscribeHandler解订阅 |
| 前置条件 | rust进程已链接samgr_rust与samgr_rust_cpp（cxx生成物）；token为native |
| 后置状态 | 与C++路径一致（同一samgr服务端） |
| 线程与并发 | 回调闭包经 `interfaces/innerkits/rust/src/cxx/system_ability_manager_wrapper.cpp` 桥接执行；一致性机制见 [../knowledge/samgr-Technology.md](../knowledge/samgr-Technology.md) 的"Rust绑定与多语言接口一致性"节 |

### 规格与约束

| 子维度 | 内容 |
|---|---|
| 权限与授权 | 同C++面（token与权限语义不变） |
| 错误码 | i32返回值与C++ SamgrErrCode同值；Option<RemoteObj>表达nullptr查询失败 |
| 线程与并发 | 静态方法无内部锁（单例上下文由get_context_manager获取） |
| 容量与配额 | 同C++（256监听器、SA ID范围、加载超时） |
| 稳定性等级 | `interfaces/innerkits/rust/libsamgr_rust.versionscript` 冻结cxx桥接符号名（AbilityStub$dump、LoadSystemAbilityWithCallback闭包等），删改符号名直接破坏ABI |

### 知识关联

| 子维度 | 内容 |
|---|---|
| 上游依赖 | ipc_rust、hilog_rust、rust_cxx（cxx桥）、samgr_proxy |
| 下游影响 | Rust系统服务SA接入；definition.rs与C++枚举/Hidumper三处同步 |
| 平级关联 | 与SA注册与查询组同语义不同语言面；新增SA ID必须同步 `interfaces/innerkits/rust/src/definition.rs`（[api-conventions.md](api-conventions.md)） |

### 代码与符号

| 子维度 | 内容 |
|---|---|
| 接口定义 | `interfaces/innerkits/rust/src/manage.rs`、`interfaces/innerkits/rust/src/wrapper.rs`、`interfaces/innerkits/rust/src/definition.rs`、`interfaces/innerkits/rust/src/dump_flag.rs` |
| 实现入口 | 桥接实现：`interfaces/innerkits/rust/src/cxx/system_ability_manager_wrapper.cpp`、`interfaces/innerkits/rust/src/cxx/status_change_wrapper.cpp`（cxx生成物，禁手改，见 [api-conventions.md](api-conventions.md)） |
| IPC接口码/协议 | 复用 `SamgrInterfaceCode`（wrapper.rs封包），无独立接口码 |
| 测试参考 | `interfaces/innerkits/rust/examples/basic.rs`（订阅/加载完整示例）、`interfaces/innerkits/rust/tests/entry.rs`、内存测试 `interfaces/innerkits/rust/tests/cxx/samgr_rust_test_mem.cpp` |

## 调试查询命令（hidumper -s 0）

### 接口定义

| 子维度 | 内容 |
|---|---|
| 入口与实现 | 命令行入口：hidumper加 -s 0 与 -a 参数（SA 0即samgr自身，`SAMGR_DUMP_SAID=0`）；Dump实现：`services/samgr/native/source/system_ability_manager_dumper.cpp`；`--listener`、`--ipc`、`--ffrt` 参数在 `services/samgr/native/source/system_ability_manager.cpp` 分发后经LSA通道转发至SA进程 |
| 子命令/参数 | `-l` 列出全部SA；`-sa` 后接said查询指定SA状态；`-sm` 后接状态值（ACTIVE、IDLE、NOT_LOADED）按状态筛选；`-p` 后接进程名查询进程状态；`--listener` 配合 `-l`、`-sa` 查监听关系；`--ipc` 后接进程名或all，配 `--start-stat` / `--stat` / `--stop-stat` 三步做IPC统计；`--ffrt` 后接pid，配同一组stat子命令做FFRT统计 |
| 输出 | 文本（标准输出/指定fd；统计类命令结果写fd） |
| 获取方式 | 设备shell直接执行hidumper |

### 语义与场景

| 子维度 | 内容 |
|---|---|
| 接口语义 | samgr的诊断面：不改变注册状态，只读取/统计；IPC与FFRT统计命令是"启动采集→取数→停止"三步协议（`IPC_STAT_CMD_START` / `IPC_STAT_CMD_STOP` / `IPC_STAT_CMD_GET` 与 `FFRT_STAT_CMD_START` / `FFRT_STAT_CMD_STOP` / `FFRT_STAT_CMD_GET`） |
| 典型调用流程 | hidumper → samgr Stub `OnRemoteRequest` dump入口 → `system_ability_manager_dumper.cpp` 解析参数（ARGS_QUERY_ALL="-l"、ARGS_QUERY_SA="-sa"、ARGS_QUERY_SA_IN_CURRENT_STATE="-sm"、ARGS_QUERY_PROCESS="-p"，见 `system_ability_manager_dumper.cpp` 32~36行常量）→ 直接拼装或经LSA转发 → 输出 |
| 前置条件 | 调试设备hidumper可用；samgr已启动（`bootevent.samgr.ready=true`） |
| 后置状态 | 统计命令改变目标进程的采集状态（start/stop），纯查询命令无副作用 |
| 线程与并发 | dump在调用方Binder线程执行，与业务并发 |

### 规格与约束

| 子维度 | 内容 |
|---|---|
| 权限与授权 | hidumper工具侧权限约束（调试场景）；samgr侧无额外校验面 |
| 错误码 | 参数不识别输出help文本（`--listener` 配 `-h` 输出帮助，见 `system_ability_manager_dumper.cpp` 759行起） |
| 线程与并发 | 统计状态由目标SA进程维护，跨命令生命周期 |
| 容量与配额 | 无 |
| 稳定性等级 | 调试面，无兼容承诺，参数语法可随版本调整 |

### 知识关联

| 子维度 | 内容 |
|---|---|
| 上游依赖 | hidumper框架（跨仓 `base/hiviewdfx/hidumper`）、ILocalAbilityManager转发通道 |
| 下游影响 | 运维诊断、问题定位（配合 `hilog -T SAMGR`） |
| 平级关联 | 与DFX事件观测互补：本组是主动查询，hisysevent是被动上报 |

### 代码与符号

| 子维度 | 内容 |
|---|---|
| 接口定义 | `services/samgr/native/include/system_ability_manager_dumper.h` |
| 实现入口 | `services/samgr/native/source/system_ability_manager_dumper.cpp`、参数分发 `services/samgr/native/source/system_ability_manager.cpp` |
| IPC接口码/协议 | dump入口与LSA的 `IpcStatCmdProc` / `FfrtStatCmdProc` / `ServiceControlCmd` |
| 测试参考 | `services/samgr/native/test/unittest/src/system_ability_manager_dumper_test.cpp`、fuzz `test/fuzztest/samgrdumper_fuzzer` |

## SaProfile配置文件格式（JSON）

### 接口定义

| 子维度 | 内容 |
|---|---|
| 格式与样例 | JSON数组：顶层 `process` + `systemability` 数组；成员字段：`name`（saId）、`libpath`、`run-on-create`、`distributed`、`dump-level`、`start-on-demand`（按事件类型分节：deviceonline/param/commonevent/timedevent等，每项name/value/conditions）、`stop-on-demand`、`depend`、`depend-timeout`、`bootphase`、`extension` 等（解析代码映射见 `services/common/src/parse_util.cpp`；测试样例 `test/resource/profile/sa_profile.json`、`test/resource/profile/multi_sa_profile.json`） |
| 声明对象 | 一个进程的SA部署集：哪些SA、装在哪个动态库、什么条件启动/停止、依赖谁 |
| 典型文件位置 | 各SA提供仓的profile资源目录，随部件镜像部署到系统profile目录；samgr仓自身不带sa_profile（samgr是SA 0，由init按 `etc/samgr_standard.cfg` 直接拉起） |
| 解析方 | samgr进程与SA进程（safwk）内的ParseUtil（见"SA配置解析"组） |

### 语义与场景

| 子维度 | 内容 |
|---|---|
| 格式语义 | 配置是**声明**：声明存在不等于SA已注册（[../knowledge/glossary.md](../knowledge/glossary.md)）；start-on-demand事件与运行时采集器对应（机制见 [../knowledge/samgr-Technology.md](../knowledge/samgr-Technology.md) 的"按需事件采集与策略匹配"节） |
| 典型使用流程 | SA提供仓编写profile JSON → 部署 → samgr/safwk启动时ParseSaProfiles解析 → 派生调度与加载模型 |
| 前置条件 | 字段名/事件类型字符串须与ParseUtil解析键匹配（大小写与连字符规则以解析代码为准） |
| 后置状态 | 解析失败该SA配置不生效（错误码 `PROFILE_NOT_EXIST`） |

### 规格与约束

| 子维度 | 内容 |
|---|---|
| 权限与授权 | 无（静态资源） |
| 错误码 | 解析侧 `PROFILE_NOT_EXIST`、`ONDEMAND_SIZE_LIMIT`；测试用错误样例 `test/resource/profile/sa_profile_error_said.json`、`test/resource/profile/sa_profile_error_bootphase.json` |
| 线程与并发 | 不适用 |
| 容量与配额 | 无显式上限（受解析内存约束） |
| 稳定性等级 | 向后兼容契约：老镜像profile必须可被新samgr/safwk解析；删改既有字段名属于跨仓破坏性变更（[api-conventions.md](api-conventions.md)） |

### 知识关联

| 子维度 | 内容 |
|---|---|
| 上游依赖 | 无 |
| 下游影响 | 调度/采集/依赖加载模型；bootPhase决定OpenSo分层（[../knowledge/glossary.md](../knowledge/glossary.md) 的"启动阶段"节） |
| 平级关联 | 运行时策略面（GetOnDemandPolicy/UpdateOnDemandPolicy）可对profile声明做有限更新（StartOnDemand.allowUpdate） |

### 代码与符号

| 子维度 | 内容 |
|---|---|
| 格式定义源 | `services/common/src/parse_util.cpp`（唯一权威：字段以解析代码为准） |
| 结构定义 | `interfaces/innerkits/common/include/sa_profiles.h` |
| 实现入口 | 同"SA配置解析"组 |
| 测试参考 | `test/resource/profile/sa_profile.json` 及同目录其余12个测试样例 |

## 系统参数与启动配置

### 接口定义

| 子维度 | 内容 |
|---|---|
| 文件与对象 | `etc/samgr.para` — 运行参数：`persist.samgr.perf.ondemand`（缺省false）、`samgr.cache.sa`（缺省0，DynamicCache水位）、`persist.samgr.moduleupdate.start`（缺省false）、`const.samgr.setprior.support` / `const.samgr.setdeathprior.support` / `const.samgr.settopprior.support`（缺省false）；`etc/samgr.para.dac` — 参数DAC（samgr:samgr:0775）；`etc/samgr_standard.cfg` — init服务配置（critical [1,1,60]、importance -20、uid/gid、boot启动、SELinux secon、权限清单）；`hisysevent.yaml` — SAMGR domain的16个事件schema（SA_MAIN_EXIT、PROCESS_START/STOP_DURATION、PROCESS_START/STOP_FAIL、SA_CRASH、SA_LOAD/UNLOAD_DURATION、SA_UNLOAD_FAIL、ONDEMAND_SA_LOAD/UNLOAD、ONDEMAND_SA_LOAD_FAIL、GETSA_FREQUENCY、ADD_SYSTEMABILITY_FAIL、SERVICE_BLOCK、SA_ABNORMALLY_FROZEN） |
| 声明对象 | samgr进程启动契约、运行开关、DFX事件契约 |
| 典型文件位置 | `etc/` 随 `interfaces/../etc:samgr_etc` 目标部署（bundle.json service_group登记） |
| 解析方 | init（cfg/para/DAC）、samgr/DynamicCache（para读）、hiview（yaml） |

### 语义与场景

| 子维度 | 内容 |
|---|---|
| 配置语义 | 三类契约：cfg描述"init如何拉起samgr"；para描述"运行期开关"（其中 `samgr.cache.sa` 同时是SDK缓存水位键）；yaml描述"事件名与参数"供故障分析订阅 |
| 典型使用流程 | 开机init按cfg启动samgr → samgr读para开关 → 运行期hiview按yaml解析事件；调试用 `param get bootevent.samgr.ready` 确认初始化完成 |
| 前置条件 | 参数名/DAC登记成对出现；事件名与上报代码一致 |
| 后置状态 | 开关变更影响行为路径（如水位非0启用查询缓存） |

### 规格与约束

| 子维度 | 内容 |
|---|---|
| 权限与授权 | 参数读写受DAC约束（samgr:samgr:0775）；cfg内权限清单含 `ohos.permission.MONITOR_DEVICE_NETWORK_STATE` 等及其ACL |
| 错误码 | 无 |
| 线程与并发 | 参数读取线程安全（begetutil保证） |
| 容量与配额 | 无 |
| 稳定性等级 | para参数名与DAC、cfg字段、yaml事件schema均为跨版本契约：删改需评估全系统消费方 |

### 知识关联

| 子维度 | 内容 |
|---|---|
| 上游依赖 | init（cfg/para体系）、hisysevent工具链 |
| 下游影响 | DynamicCache水位（`interfaces/innerkits/dynamic_cache/src/dynamic_cache.cpp`）；hiview侧故障分析 |
| 平级关联 | 与"错误码与阻塞观测"组关联：SERVICE_BLOCK事件即SamgrXCollie超时上报 |

### 代码与符号

| 子维度 | 内容 |
|---|---|
| 格式定义源 | `etc/samgr.para`、`etc/samgr.para.dac`、`etc/samgr_standard.cfg`、`hisysevent.yaml` |
| 实现入口 | 事件上报：`services/dfx/source/hisysevent_adapter.cpp`；构建登记 `etc/BUILD.gn` |
| IPC接口码/协议 | 不适用 |
| 测试参考 | `services/samgr/native/test/unittest/src/mock_accesstoken_kit.cpp`（配合权限mock） |
