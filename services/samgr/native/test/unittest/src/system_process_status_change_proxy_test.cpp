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

#include "system_process_status_change_proxy_test.h"

#include "isystem_process_status_change.h"
#include "mock_iro_sendrequest.h"
#include "system_process_status_change_proxy.h"
#include "test_log.h"

using namespace std;
using namespace testing;
using namespace testing::ext;
using namespace OHOS;

namespace OHOS {
namespace {
constexpr int32_t TEST_PID = 1234;
constexpr int32_t TEST_UID = 5678;
const std::string TEST_PROCESS_NAME = "test_process";
}

void SystemProcessStatusChangeProxyTest::SetUpTestCase()
{
    DTEST_LOG << "SetUpTestCase" << std::endl;
}

void SystemProcessStatusChangeProxyTest::TearDownTestCase()
{
    DTEST_LOG << "TearDownTestCase" << std::endl;
}

void SystemProcessStatusChangeProxyTest::SetUp()
{
    DTEST_LOG << "SetUp" << std::endl;
}

void SystemProcessStatusChangeProxyTest::TearDown()
{
    DTEST_LOG << "TearDown" << std::endl;
}

/**
 * @tc.name: SystemProcessStatusChangeProxyTest001
 * @tc.desc: OnSystemProcessStarted with valid info, should send
 * @tc.type: FUNC
 */
HWTEST_F(SystemProcessStatusChangeProxyTest, SystemProcessStatusChangeProxyTest001, TestSize.Level3)
{
    sptr<MockIroSendrequesteStub> remote = new MockIroSendrequesteStub();
    remote->result_ = 0;
    remote->flag_ = false;
    sptr<SystemProcessStatusChangeProxy> proxy = new SystemProcessStatusChangeProxy(remote);
    SystemProcessInfo info;
    info.processName = TEST_PROCESS_NAME;
    info.pid = TEST_PID;
    info.uid = TEST_UID;
    proxy->OnSystemProcessStarted(info);
    EXPECT_EQ(remote->flag_, true);
}

/**
 * @tc.name: SystemProcessStatusChangeProxyTest002
 * @tc.desc: OnSystemProcessStopped with valid info, should send
 * @tc.type: FUNC
 */
HWTEST_F(SystemProcessStatusChangeProxyTest, SystemProcessStatusChangeProxyTest002, TestSize.Level3)
{
    sptr<MockIroSendrequesteStub> remote = new MockIroSendrequesteStub();
    remote->result_ = 0;
    remote->flag_ = false;
    sptr<SystemProcessStatusChangeProxy> proxy = new SystemProcessStatusChangeProxy(remote);
    SystemProcessInfo info;
    info.processName = TEST_PROCESS_NAME;
    info.pid = TEST_PID;
    info.uid = TEST_UID;
    proxy->OnSystemProcessStopped(info);
    EXPECT_EQ(remote->flag_, true);
}

/**
 * @tc.name: SystemProcessStatusChangeProxyTest003
 * @tc.desc: OnSystemProcessActivated with valid info, should send
 * @tc.type: FUNC
 */
HWTEST_F(SystemProcessStatusChangeProxyTest, SystemProcessStatusChangeProxyTest003, TestSize.Level3)
{
    sptr<MockIroSendrequesteStub> remote = new MockIroSendrequesteStub();
    remote->result_ = 0;
    remote->flag_ = false;
    sptr<SystemProcessStatusChangeProxy> proxy = new SystemProcessStatusChangeProxy(remote);
    SystemProcessInfo info;
    info.processName = TEST_PROCESS_NAME;
    info.pid = TEST_PID;
    info.uid = TEST_UID;
    proxy->OnSystemProcessActivated(info);
    EXPECT_EQ(remote->flag_, true);
}

/**
 * @tc.name: SystemProcessStatusChangeProxyTest004
 * @tc.desc: OnSystemProcessIdled with valid info, should send
 * @tc.type: FUNC
 */
HWTEST_F(SystemProcessStatusChangeProxyTest, SystemProcessStatusChangeProxyTest004, TestSize.Level3)
{
    sptr<MockIroSendrequesteStub> remote = new MockIroSendrequesteStub();
    remote->result_ = 0;
    remote->flag_ = false;
    sptr<SystemProcessStatusChangeProxy> proxy = new SystemProcessStatusChangeProxy(remote);
    SystemProcessInfo info;
    info.processName = TEST_PROCESS_NAME;
    info.pid = TEST_PID;
    info.uid = TEST_UID;
    proxy->OnSystemProcessIdled(info);
    EXPECT_EQ(remote->flag_, true);
}

/**
 * @tc.name: SystemProcessStatusChangeProxyTest005
 * @tc.desc: OnSystemProcessStarted with empty processName, should not send
 * @tc.type: FUNC
 */
HWTEST_F(SystemProcessStatusChangeProxyTest, SystemProcessStatusChangeProxyTest005, TestSize.Level3)
{
    sptr<MockIroSendrequesteStub> remote = new MockIroSendrequesteStub();
    remote->result_ = 0;
    remote->flag_ = false;
    sptr<SystemProcessStatusChangeProxy> proxy = new SystemProcessStatusChangeProxy(remote);
    SystemProcessInfo info;
    info.processName = "";
    info.pid = TEST_PID;
    info.uid = TEST_UID;
    proxy->OnSystemProcessStarted(info);
    EXPECT_EQ(remote->flag_, false);
}

/**
 * @tc.name: SystemProcessStatusChangeProxyTest006
 * @tc.desc: OnSystemProcessStopped with SendRequest failure (result_ != NO_ERROR)
 * @tc.type: FUNC
 */
HWTEST_F(SystemProcessStatusChangeProxyTest, SystemProcessStatusChangeProxyTest006, TestSize.Level3)
{
    sptr<MockIroSendrequesteStub> remote = new MockIroSendrequesteStub();
    remote->result_ = 1;
    remote->flag_ = false;
    sptr<SystemProcessStatusChangeProxy> proxy = new SystemProcessStatusChangeProxy(remote);
    SystemProcessInfo info;
    info.processName = TEST_PROCESS_NAME;
    info.pid = TEST_PID;
    info.uid = TEST_UID;
    proxy->OnSystemProcessStopped(info);
    EXPECT_EQ(remote->flag_, true);
}

/**
 * @tc.name: SystemProcessStatusChangeProxyTest007
 * @tc.desc: OnSystemProcessActivated with SendRequest failure (result_ != NO_ERROR)
 * @tc.type: FUNC
 */
HWTEST_F(SystemProcessStatusChangeProxyTest, SystemProcessStatusChangeProxyTest007, TestSize.Level3)
{
    sptr<MockIroSendrequesteStub> remote = new MockIroSendrequesteStub();
    remote->result_ = 1;
    remote->flag_ = false;
    sptr<SystemProcessStatusChangeProxy> proxy = new SystemProcessStatusChangeProxy(remote);
    SystemProcessInfo info;
    info.processName = TEST_PROCESS_NAME;
    info.pid = TEST_PID;
    info.uid = TEST_UID;
    proxy->OnSystemProcessActivated(info);
    EXPECT_EQ(remote->flag_, true);
}

/**
 * @tc.name: SystemProcessStatusChangeProxyTest008
 * @tc.desc: OnSystemProcessIdled with empty processName, should not send
 * @tc.type: FUNC
 */
HWTEST_F(SystemProcessStatusChangeProxyTest, SystemProcessStatusChangeProxyTest008, TestSize.Level3)
{
    sptr<MockIroSendrequesteStub> remote = new MockIroSendrequesteStub();
    remote->result_ = 0;
    remote->flag_ = false;
    sptr<SystemProcessStatusChangeProxy> proxy = new SystemProcessStatusChangeProxy(remote);
    SystemProcessInfo info;
    info.processName = "";
    info.pid = TEST_PID;
    info.uid = TEST_UID;
    proxy->OnSystemProcessIdled(info);
    EXPECT_EQ(remote->flag_, false);
}

/**
 * @tc.name: SystemProcessStatusChangeProxyTest009
 * @tc.desc: OnSystemProcessStopped with empty processName, should not send
 * @tc.type: FUNC
 */
HWTEST_F(SystemProcessStatusChangeProxyTest, SystemProcessStatusChangeProxyTest009, TestSize.Level3)
{
    sptr<MockIroSendrequesteStub> remote = new MockIroSendrequesteStub();
    remote->result_ = 0;
    remote->flag_ = false;
    sptr<SystemProcessStatusChangeProxy> proxy = new SystemProcessStatusChangeProxy(remote);
    SystemProcessInfo info;
    info.processName = "";
    info.pid = TEST_PID;
    info.uid = TEST_UID;
    proxy->OnSystemProcessStopped(info);
    EXPECT_EQ(remote->flag_, false);
}
} // namespace OHOS
