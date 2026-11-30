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

#ifndef SAMGR_TEST_UNITTEST_INCLUDE_SYSTEM_PROCESS_STATUS_CHANGE_STUB_TEST_H
#define SAMGR_TEST_UNITTEST_INCLUDE_SYSTEM_PROCESS_STATUS_CHANGE_STUB_TEST_H

#include "gtest/gtest.h"
#include "isystem_process_status_change.h"
#include "system_process_status_change_stub.h"

namespace OHOS {
class TestProcessStatusChangeStub : public SystemProcessStatusChangeStub {
public:
    bool onStartedCalled = false;
    bool onStoppedCalled = false;
    bool onActivatedCalled = false;
    bool onIdledCalled = false;
    SystemProcessInfo lastInfo;

    void OnSystemProcessStarted(SystemProcessInfo& systemProcessInfo) override
    {
        onStartedCalled = true;
        lastInfo = systemProcessInfo;
    }
    void OnSystemProcessStopped(SystemProcessInfo& systemProcessInfo) override
    {
        onStoppedCalled = true;
        lastInfo = systemProcessInfo;
    }
    void OnSystemProcessActivated(SystemProcessInfo& systemProcessInfo) override
    {
        onActivatedCalled = true;
        lastInfo = systemProcessInfo;
    }
    void OnSystemProcessIdled(SystemProcessInfo& systemProcessInfo) override
    {
        onIdledCalled = true;
        lastInfo = systemProcessInfo;
    }
};

class SystemProcessStatusChangeStubTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp();
    void TearDown();
};
} // OHOS
#endif // SAMGR_TEST_UNITTEST_INCLUDE_SYSTEM_PROCESS_STATUS_CHANGE_STUB_TEST_H
