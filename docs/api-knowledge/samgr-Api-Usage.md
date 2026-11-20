# samgr API场景用法

面向SDD需求开发的场景知识：**需求场景 → API组合 → 用法骨架 → 约束检查点**。每节回答"要做X需求，用哪些API、怎么组合、坑在哪"。场景选取标准：SDD需求开发中反复出现的调用模式（消费方接入、能力扩展、状态订阅、配置变更等）。

> 源码基线：`e2a8e4856346ea97b9b66a2f73be53f4a6bafe53` | 生成日期：2026-11-20 | 代码路径均相对仓根解析
> 单API契约见 [API实体知识](samgr-Api.md)；新增API规范见 [api-conventions.md](api-conventions.md)。

## 场景：新增并注册一个系统SA（SA提供方接入）

| 子维度 | 内容 |
|---|---|
| 需求描述 | 作为SA提供方，把新服务以系统SA形态接入：分配ID、承载于SA进程并向samgr登记。SDD设计先确定三件事：① SA ID取值与三处同步；② 注册进程是否native token（系统进程经safwk承载天然满足）；③ SA是常驻（run-on-create）还是按需（profile驱动） |
| 涉及API | [SA注册与查询](samgr-Api.md) 的 AddSystemAbility / SAExtraProp / SA ID枚举；承载层用safwk SystemAbility（跨仓 foundation/systemabilitymgr/safwk，见 [api-conventions.md](api-conventions.md) 咬合说明）；常驻/按需由 [SaProfile配置文件格式](samgr-Api.md) 声明 |
| 用法骨架 | 见下方代码块；注册侧标准范例：`services/samgr/native/test/unittest/src/system_ability_mgr_test.cpp` 的AddSystemAbility系列用例 |
| 约束检查点 | ① SA ID三处同步（本仓枚举、hidumper saNameMap_、rust definition.rs）；② ID范围：公共入参校验接受0至0x00ffffff，厂商段0x00010000~0x00020000，新ID分配从子系统段起始递增；③ abilityMap_容量上限1000（MAX_SERVICES），注册满返回错误；④ 同ID重复注册后者覆盖前者——升级需求要评估覆盖语义；⑤ AddSystemAbility为写状态交易，调用方须TOKEN_NATIVE+selinux通过；⑥ extraProp的isDistributed决定跨设备可见性 |
| 常见错误 | ① 注册返回非0但SA实际已部分写入（晚期错误路径）→ 表现为下次GetSystemAbility可能查到对象 → 正确做法：失败后不推断注册表状态，重试前先RemoveSystemAbility；② 硬编码SA ID数值而不用枚举 → 与三处同步脱节 → 用 `interfaces/innerkits/samgr_proxy/include/system_ability_definition.h` 枚举常量；③ ability传nullptr → AddSystemAbility001用例即断言该路径失败 |

```cpp
#include "if_system_ability_manager.h"
#include "iservice_registry.h"
#include "system_ability_definition.h"

// 1. 取manager（单例；失败说明samgr服务不可达）
sptr<ISystemAbilityManager> samgr = SystemAbilityManagerClient::GetInstance().GetSystemAbilityManager();
if (samgr == nullptr) {
    return ERR_INVALID_OPERATION;
}

// 2. 准备扩展属性（isDistributed=false / dumpFlags / capability / permission）
ISystemAbilityManager::SAExtraProp extraProp(false,
    ISystemAbilityManager::DUMP_FLAG_PRIORITY_DEFAULT, u"", u"");

// 3. 登记（myAbility为合法IRemoteObject，通常由safwk SystemAbility框架持有）
int32_t ret = samgr->AddSystemAbility(MY_SERVICE_ID, myAbility, extraProp);
if (ret != ERR_OK) {
    // 错误码见 samgr_err_code.h：INVALID_SYSTEM_ABILITY_ID / ABILITY_MAP_SIZE_LIMIT /
    // ERR_PERMISSION_DENIED 等；失败路径可能已部分写入，勿据此推断注册表状态
    return ret;
}
// 4. 无需显式释放：SA对象生命周期由进程与samgr死亡通知共同管理
```

## 场景：按需加载SA并获取其代理（SA消费方，异步回调式）

| 子维度 | 内容 |
|---|---|
| 需求描述 | 作为SA消费方，触发一个未加载SA的按需加载并在完成后取得其代理。先确定：① 目标SA已配置start-on-demand（否则加载无入口）；② 选阻塞式还是回调式（回调式不占线程、推荐）；③ 加载失败的超时与兜底策略 |
| 涉及API | [SA注册与查询](samgr-Api.md) 的 LoadSystemAbility（回调式/阻塞式/远程deviceId式）；[状态订阅与回调契约](samgr-Api.md) 的 ISystemAbilityLoadCallback（继承SystemAbilityLoadCallbackStub）；卸载面 UnloadSystemAbility / CancelUnloadSystemAbility；调度机制见 [../knowledge/samgr-Technology.md](../knowledge/samgr-Technology.md) 的"加载请求、超时与回调额度回收"节 |
| 用法骨架 | 见下方代码块；范例：`services/samgr/native/test/unittest/src/system_ability_mgr_load_test.cpp` |
| 约束检查点 | ① 返回值ERR_OK仅代表受理，加载完成只认OnLoadSystemAbilitySuccess回调；② 阻塞式LoadSystemAbility超时上限默认4秒（SAMGR_ENABLE_EXTEND_LOAD_TIMEOUT开时12秒），传入timeout会被钳制到[0, 上限]；③ OnLoadSystemAbilitySuccess的remoteObject可能为nullptr（受理成功但对象获取失败）；④ UnloadSystemAbility返回OK只代表进入idle流程；CancelUnloadSystemAbility用于idle后反悔；⑤ 回调在Binder线程，勿在回调内同步等待同一SA |
| 常见错误 | ① 把LoadSystemAbility返回值当加载结果 → 表现为"成功"但拿不到对象 → 正确做法：以回调为准；② 回调里不判remoteObject空 → 空指针崩溃（测试用例显式覆盖nullptr入参路径）；③ 卸载后继续用旧代理 → OnRemoveSystemAbility已声明对象不可用 → 重新LoadSystemAbility |

```cpp
#include "if_system_ability_manager.h"
#include "iservice_registry.h"
#include "system_ability_load_callback_stub.h"

class MyLoadCallback : public SystemAbilityLoadCallbackStub {
public:
    void OnLoadSystemAbilitySuccess(int32_t sai, const sptr<IRemoteObject>& remoteObject) override
    {
        // 加载完成：remoteObject仍需判空；在此保存代理并唤醒业务
    }
    void OnLoadSystemAbilityFail(int32_t sai) override
    {
        // 加载失败：结合 errCode 版重载区分原因（LOAD_SA_TIMEOUT=999 等）
    }
};

sptr<ISystemAbilityManager> samgr = SystemAbilityManagerClient::GetInstance().GetSystemAbilityManager();
sptr<MyLoadCallback> callback = new MyLoadCallback();
int32_t ret = samgr->LoadSystemAbility(TARGET_SA_ID, callback);
// ret == ERR_OK 仅代表受理成功，不代表加载完成；结果只认回调

// 阻塞式替代（占用调用线程，超时被钳制）：
// sptr<IRemoteObject> remote = samgr->LoadSystemAbility(TARGET_SA_ID, timeoutSeconds);

// 卸载与反悔（返回OK只代表进入idle流程，非已卸载）：
// samgr->UnloadSystemAbility(TARGET_SA_ID);
// samgr->CancelUnloadSystemAbility(TARGET_SA_ID);
```

## 场景：同步查询SA代理（Get与Check的选择及缓存水位）

| 子维度 | 内容 |
|---|---|
| 需求描述 | 作为SA消费方，查询一个应当已注册的SA并拿代理。先确定：① 目标SA当前大概率已注册（否则该走按需加载场景）；② 能否容忍最长约1.4秒阻塞重试（GetSystemAbility 7次×200ms）；③ 本进程查询频率是否高到需要关心缓存水位 |
| 涉及API | [SA注册与查询](samgr-Api.md) 的 GetSystemAbility / CheckSystemAbility / ListSystemAbilities；[SA查询动态缓存](samgr-Api.md)（水位参数 samgr.cache.sa，对消费方透明）；跨设备变体 GetSystemAbility(sai, deviceId) |
| 用法骨架 | 见下方代码块；范例：`services/samgr/native/test/unittest/src/system_ability_mgr_proxy_test.cpp` |
| 约束检查点 | ① GetSystemAbility会阻塞重试，禁在关键路径/锁内调用；② 返回值必须判空（反模式：不判空直接iface_cast）；③ CheckSystemAbility非阻塞，未注册立即返回nullptr——启动早期时序敏感场景用它+订阅；④ 水位缓存：samgr.cache.sa参数值变化会使各进程缓存失效（`etc/samgr.para` 缺省0），运维变更该参数等于全局缓存刷新；⑤ ListSystemAbilities的dumpFlags过滤结果，默认DUMP_FLAG_PRIORITY_ALL |
| 常见错误 | ① GetSystemAbility返回nullptr当崩溃处理 → 根因是目标SA尚未注册/已卸载 → 正确做法：判空后走LoadSystemAbility或订阅等待；② 高频轮询查询 → samgr侧GETSA_FREQUENCY事件飙高 → 用订阅代替轮询或依赖水位缓存；③ 用GetSystemAbility做存在性探测 → 阻塞拖慢启动 → 用CheckSystemAbility |

```cpp
#include "if_system_ability_manager.h"
#include "iservice_registry.h"

sptr<ISystemAbilityManager> samgr = SystemAbilityManagerClient::GetInstance().GetSystemAbilityManager();

// 非阻塞探测（启动早期时序敏感时使用）
sptr<IRemoteObject> quick = samgr->CheckSystemAbility(TARGET_SA_ID);
if (quick == nullptr) {
    // 未注册：转按需加载场景或订阅等待
}

// 阻塞重试查询（最多7次、间隔200ms，注意水位缓存可能直接命中）
sptr<IRemoteObject> proxy = samgr->GetSystemAbility(TARGET_SA_ID);
if (proxy == nullptr) {
    return ERR_INVALID_OPERATION; // 查询失败必须处理
}
// 使用 proxy 前按需 iface_cast；跨设备：samgr->GetSystemAbility(TARGET_SA_ID, deviceId);
```

## 场景：订阅SA状态与进程状态变化

| 子维度 | 内容 |
|---|---|
| 需求描述 | 作为依赖方，跟踪目标SA/SA进程的上下线以驱动本进程初始化与降级。先确定：① 订阅SA状态还是进程状态（SA粒度更细，一个进程多SA）；② 回调里做什么（只置标志位，重活回业务线程）；③ 生命周期结束时是否显式反订阅 |
| 涉及API | [SA注册与查询](samgr-Api.md) 的 SubscribeSystemAbility / UnSubscribeSystemAbility / SubscribeSystemProcess / UnSubscribeSystemProcess；[状态订阅与回调契约](samgr-Api.md) 的 ISystemAbilityStatusChange（继承SystemAbilityStatusChangeStub）与 ISystemProcessStatusChange（继承SystemProcessStatusChangeStub） |
| 用法骨架 | 见下方代码块；范例：`services/samgr/native/test/unittest/src/system_ability_mgr_subscribe_test.cpp` |
| 约束检查点 | ① 同进程监听器上限256（含SA与进程订阅），超限返回SUBSCRIBE_SIZE_LIMIT——批量订阅需求要先数额度；② OnRemoveSystemAbility回调内旧remoteObject不可再解引用；③ 进程回调OnSystemProcessStarted/Stopped/Activated/Idled四态语义不同（Activated/Idled有默认空实现，旧 Stub 二进制不通知这两态）；④ UnSubscribe须传同一listener实例；⑤ 监听关系可用调试命令 `--listener` 查询（见 [调试查询命令](samgr-Api.md)） |
| 常见错误 | ① 以为订阅成功后SA必在 → 订阅只保证"变化通知"，不保证当前状态 → 订阅后立即CheckSystemAbility一次拿初值；② 回调内同步调用被订阅SA的接口 → 死锁风险（回调在Binder线程）→ 回调内置标志、业务线程处理；③ 忘记反订阅且listener生命周期先于进程结束 → 悬挂引用，samgr侧经死亡recipient清理但有时延 |

```cpp
#include "if_system_ability_manager.h"
#include "iservice_registry.h"
#include "system_ability_status_change_stub.h"

class MyStatusChange : public SystemAbilityStatusChangeStub {
public:
    void OnAddSystemAbility(int32_t sai, const std::string& deviceId) override
    {
        // SA已注册：可发起查询/初始化（deviceId为空表示本设备）
    }
    void OnRemoveSystemAbility(int32_t sai, const std::string& deviceId) override
    {
        // SA已移除：此时旧代理对象不可再用
    }
};

sptr<ISystemAbilityManager> samgr = SystemAbilityManagerClient::GetInstance().GetSystemAbilityManager();
sptr<MyStatusChange> listener = new MyStatusChange();
int32_t ret = samgr->SubscribeSystemAbility(TARGET_SA_ID, listener);
if (ret != ERR_OK) {
    // SUBSCRIBE_SIZE_LIMIT：同进程监听器超256；ERR_PERMISSION_DENIED：校验失败
}

// 退出前反订阅（同一listener实例）：
// samgr->UnSubscribeSystemAbility(TARGET_SA_ID, listener);

// 进程状态订阅（ISystemProcessStatusChange 同构，四态回调）：
// samgr->SubscribeSystemProcess(processListener);
// samgr->UnSubscribeSystemProcess(processListener);
```

## 场景：为SA配置按需启停策略（profile声明与运行时更新）

| 子维度 | 内容 |
|---|---|
| 需求描述 | 作为SA提供方或策略管理方，声明并动态调整SA的按需启动/停止条件（参数、公共事件、定时、设备在线等）。先确定：① 事件类型与name/value语义（对应samgr采集器）；② 策略更新是否持久（persistence/enableOnce）；③ 更新走配置文件（随镜像/OTA）还是运行时接口 |
| 涉及API | [SaProfile配置文件格式](samgr-Api.md)（start-on-demand/stop-on-demand声明）；[SA配置解析](samgr-Api.md)（ParseUtil解析侧）；[按需事件与策略契约](samgr-Api.md) 的 OnDemandEventId / SystemAbilityOnDemandEvent / GetOnDemandPolicy / UpdateOnDemandPolicy；采集机制见 [../knowledge/samgr-Technology.md](../knowledge/samgr-Technology.md) 的"按需事件采集与策略匹配"节 |
| 用法骨架 | 见下方代码块（JSON声明+运行时更新）；profile样例：`test/resource/profile/sa_profile.json`；策略工具参考：`services/samgr/native/test/unittest/src/ondemand_helper.cpp` |
| 约束检查点 | ① profile字段名与事件类型字符串须与 `services/common/src/parse_util.cpp` 解析键完全匹配；② 事件相等比较只看eventId/name/value三元组；③ UpdateOnDemandPolicy要求目标SA为按需SA且allowUpdate允许（StartOnDemand.allowUpdate缺省false）；④ 运行时策略交易经AccessToken校验；⑤ stop-on-demand的delayTime缺省20000（ms）、unusedTimeout缺省-1，语义见 [../knowledge/glossary.md](../knowledge/glossary.md) 的"空闲与可卸载"节 |
| 常见错误 | ① profile里写自造事件类型字符串 → 解析不入事件表 → 按需永不触发 → 事件类型只用已采集支持的六类；② 以为UpdateOnDemandPolicy立即影响已加载SA → 策略只影响后续触发决策；③ enableOnce/persistence混用 → 一次性事件被持久化重复触发 → 按需求明确标注两字段 |

```json
// profile声明（SA提供仓随镜像部署；字段以 services/common/src/parse_util.cpp 为准）
{
    "process": "my_sa_process",
    "systemability": [
        {
            "name": 4901,
            "libpath": "libmy_service.z.so",
            "run-on-create": true,
            "distributed": false,
            "dump-level": 1,
            "start-on-demand": {
                "param": [
                    { "name": "bootevent.my.start", "value": "true" }
                ]
            },
            "stop-on-demand": {
                "deviceonline": [
                    { "name": "deviceonline", "value": "off" }
                ]
            }
        }
    ]
}
```

```cpp
// 运行时策略更新（要求 allowUpdate 且经权限校验）
#include "if_system_ability_manager.h"
#include "iservice_registry.h"
#include "system_ability_on_demand_event.h"

sptr<ISystemAbilityManager> samgr = SystemAbilityManagerClient::GetInstance().GetSystemAbilityManager();

std::vector<SystemAbilityOnDemandEvent> events;
SystemAbilityOnDemandEvent ev;
ev.eventId = OnDemandEventId::PARAM;      // 六类之一：DEVICE_ONLINE/SETTING_SWITCH/PARAM/
ev.name = "bootevent.my.start";           // COMMON_EVENT/TIMED_EVENT/UNREF_EVENT
ev.value = "true";
ev.enableOnce = false;
events.push_back(ev);

int32_t ret = samgr->UpdateOnDemandPolicy(MY_SA_ID, OnDemandPolicyType::START_POLICY, events);
if (ret != ERR_OK) {
    // INVALID_POLICY_TYPE / NOT_ONDEMAND_SA / ERR_PERMISSION_DENIED 等
}

// 查询当前策略：
// std::vector<SystemAbilityOnDemandEvent> current;
// samgr->GetOnDemandPolicy(MY_SA_ID, OnDemandPolicyType::START_POLICY, current);
```
