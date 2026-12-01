/*
 * Copyright (c) 2026 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#ifndef MOCK_HISYSEVENT_H
#define MOCK_HISYSEVENT_H

#include <string>

namespace OHOS {
namespace HiviewDFX {
namespace HiSysEvent {
enum class Domain {
    SAMGR = 1,
};
enum class EventType {
    FAULT,
    STATISTIC,
    BEHAVIOR,
    SECURITY,
};
} // namespace HiSysEvent

inline int g_hisyseventCallCount = 0;
inline std::string g_lastEventName;

inline void ResetHiSysEventCallCount()
{
    g_hisyseventCallCount = 0;
    g_lastEventName.clear();
}

template <typename... Args>
inline int HiSysEventWrite(HiSysEvent::Domain domain, const std::string& name,
    HiSysEvent::EventType type, Args&&... args)
{
    g_hisyseventCallCount++;
    g_lastEventName = name;
    return 0;
}
} // namespace HiviewDFX
} // namespace OHOS

#endif // MOCK_HISYSEVENT_H
