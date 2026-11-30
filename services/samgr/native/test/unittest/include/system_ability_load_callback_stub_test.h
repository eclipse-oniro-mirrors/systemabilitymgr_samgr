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

#ifndef SAMGR_TEST_UNITTEST_INCLUDE_SYSTEM_ABILITY_LOAD_CALLBACK_STUB_TEST_H
#define SAMGR_TEST_UNITTEST_INCLUDE_SYSTEM_ABILITY_LOAD_CALLBACK_STUB_TEST_H

#include "gtest/gtest.h"
#include "isystem_ability_load_callback.h"
#include "system_ability_load_callback_stub.h"

namespace OHOS {
class TestLoadCallbackStub : public SystemAbilityLoadCallbackStub {
public:
    bool onLoadSuccessCalled = false;
    int32_t lastSuccessSAId = -1;
    bool onLoadFailCalled = false;
    int32_t lastFailSAId = -1;
    bool onLoadFailWithCodeCalled = false;
    int32_t lastFailErrCode = -1;
    bool onRemoteCompleteCalled = false;
    std::string lastDeviceId;

    void OnLoadSystemAbilitySuccess(int32_t systemAbilityId, const sptr<IRemoteObject>& remoteObject) override
    {
        onLoadSuccessCalled = true;
        lastSuccessSAId = systemAbilityId;
    }
    void OnLoadSystemAbilityFail(int32_t systemAbilityId) override
    {
        onLoadFailCalled = true;
        lastFailSAId = systemAbilityId;
    }
    void OnLoadSystemAbilityFail(int32_t systemAbilityId, int32_t errCode) override
    {
        onLoadFailWithCodeCalled = true;
        lastFailSAId = systemAbilityId;
        lastFailErrCode = errCode;
    }
    void OnLoadSACompleteForRemote(const std::string& deviceId, int32_t systemAbilityId,
        const sptr<IRemoteObject>& remoteObject) override
    {
        onRemoteCompleteCalled = true;
        lastDeviceId = deviceId;
        lastSuccessSAId = systemAbilityId;
    }
};

class SystemAbilityLoadCallbackStubTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp();
    void TearDown();
};
} // OHOS
#endif // SAMGR_TEST_UNITTEST_INCLUDE_SYSTEM_ABILITY_LOAD_CALLBACK_STUB_TEST_H
