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

#ifndef SAMGR_TEST_UNITTEST_INCLUDE_SYSTEM_ABILITY_STATUS_CHANGE_STUB_TEST_H
#define SAMGR_TEST_UNITTEST_INCLUDE_SYSTEM_ABILITY_STATUS_CHANGE_STUB_TEST_H

#include "gtest/gtest.h"
#include "isystem_ability_status_change.h"
#include "system_ability_status_change_stub.h"

namespace OHOS {
class TestAbilityStatusChangeStub : public SystemAbilityStatusChangeStub {
public:
    bool onAddCalled = false;
    int32_t lastAddSAId = -1;
    std::string lastAddDeviceId;
    bool onRemoveCalled = false;
    int32_t lastRemoveSAId = -1;
    std::string lastRemoveDeviceId;

    void OnAddSystemAbility(int32_t systemAbilityId, const std::string& deviceId) override
    {
        onAddCalled = true;
        lastAddSAId = systemAbilityId;
        lastAddDeviceId = deviceId;
    }
    void OnRemoveSystemAbility(int32_t systemAbilityId, const std::string& deviceId) override
    {
        onRemoveCalled = true;
        lastRemoveSAId = systemAbilityId;
        lastRemoveDeviceId = deviceId;
    }
};

class SystemAbilityStatusChangeStubTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp();
    void TearDown();
};
} // OHOS
#endif // SAMGR_TEST_UNITTEST_INCLUDE_SYSTEM_ABILITY_STATUS_CHANGE_STUB_TEST_H
