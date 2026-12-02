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

#include "system_process_status_change_stub_test.h"

#include "isystem_process_status_change.h"
#include "system_process_status_change_stub.h"
#include "test_log.h"

using namespace std;
using namespace testing;
using namespace testing::ext;
using namespace OHOS;

namespace OHOS {
namespace {
const std::u16string TEST_TOKEN = u"OHOS.ISystemProcessStatusChange";
const std::u16string WRONG_TOKEN = u"OHOS.WrongToken";
const std::string TEST_PROCESS_NAME = "test_process";
constexpr int32_t TEST_PID = 1234;
constexpr int32_t TEST_UID = 5678;
constexpr uint32_t UNKNOWN_CODE = 0xFFFF;
}

void SystemProcessStatusChangeStubTest::SetUpTestCase()
{
    DTEST_LOG << "SetUpTestCase" << std::endl;
}

void SystemProcessStatusChangeStubTest::TearDownTestCase()
{
    DTEST_LOG << "TearDownTestCase" << std::endl;
}

void SystemProcessStatusChangeStubTest::SetUp()
{
    DTEST_LOG << "SetUp" << std::endl;
}

void SystemProcessStatusChangeStubTest::TearDown()
{
    DTEST_LOG << "TearDown" << std::endl;
}

/**
 * @tc.name: OnSystemProcessStarted001
 * @tc.desc: OnSystemProcessStarted with valid info -> callback called, ERR_NONE
 * @tc.type: FUNC
 */
HWTEST_F(SystemProcessStatusChangeStubTest, OnSystemProcessStarted001, TestSize.Level3)
{
    sptr<TestProcessStatusChangeStub> stub = new TestProcessStatusChangeStub();
    MessageParcel data;
    data.WriteInterfaceToken(TEST_TOKEN);
    data.WriteString(TEST_PROCESS_NAME);
    data.WriteInt32(TEST_PID);
    data.WriteInt32(TEST_UID);
    MessageParcel reply;
    MessageOption option;
    int32_t ret = stub->OnRemoteRequest(
        ISystemProcessStatusChange::ON_SYSTEM_PROCESS_STARTED, data, reply, option);
    EXPECT_EQ(ret, ERR_NONE);
    EXPECT_TRUE(stub->onStartedCalled);
}

/**
 * @tc.name: OnSystemProcessStopped001
 * @tc.desc: OnSystemProcessStopped with valid info -> callback called, ERR_NONE
 * @tc.type: FUNC
 */
HWTEST_F(SystemProcessStatusChangeStubTest, OnSystemProcessStopped001, TestSize.Level3)
{
    sptr<TestProcessStatusChangeStub> stub = new TestProcessStatusChangeStub();
    MessageParcel data;
    data.WriteInterfaceToken(TEST_TOKEN);
    data.WriteString(TEST_PROCESS_NAME);
    data.WriteInt32(TEST_PID);
    data.WriteInt32(TEST_UID);
    MessageParcel reply;
    MessageOption option;
    int32_t ret = stub->OnRemoteRequest(
        ISystemProcessStatusChange::ON_SYSTEM_PROCESS_STOPPED, data, reply, option);
    EXPECT_EQ(ret, ERR_NONE);
    EXPECT_TRUE(stub->onStoppedCalled);
}

/**
 * @tc.name: OnSystemProcessActivated001
 * @tc.desc: OnSystemProcessActivated with valid info -> callback called, ERR_NONE
 * @tc.type: FUNC
 */
HWTEST_F(SystemProcessStatusChangeStubTest, OnSystemProcessActivated001, TestSize.Level3)
{
    sptr<TestProcessStatusChangeStub> stub = new TestProcessStatusChangeStub();
    MessageParcel data;
    data.WriteInterfaceToken(TEST_TOKEN);
    data.WriteString(TEST_PROCESS_NAME);
    data.WriteInt32(TEST_PID);
    data.WriteInt32(TEST_UID);
    MessageParcel reply;
    MessageOption option;
    int32_t ret = stub->OnRemoteRequest(
        ISystemProcessStatusChange::ON_SYSTEM_PROCESS_ACTIVATED, data, reply, option);
    EXPECT_EQ(ret, ERR_NONE);
    EXPECT_TRUE(stub->onActivatedCalled);
}

/**
 * @tc.name: OnSystemProcessIdled001
 * @tc.desc: OnSystemProcessIdled with valid info -> callback called, ERR_NONE
 * @tc.type: FUNC
 */
HWTEST_F(SystemProcessStatusChangeStubTest, OnSystemProcessIdled001, TestSize.Level3)
{
    sptr<TestProcessStatusChangeStub> stub = new TestProcessStatusChangeStub();
    MessageParcel data;
    data.WriteInterfaceToken(TEST_TOKEN);
    data.WriteString(TEST_PROCESS_NAME);
    data.WriteInt32(TEST_PID);
    data.WriteInt32(TEST_UID);
    MessageParcel reply;
    MessageOption option;
    int32_t ret = stub->OnRemoteRequest(
        ISystemProcessStatusChange::ON_SYSTEM_PROCESS_IDLED, data, reply, option);
    EXPECT_EQ(ret, ERR_NONE);
    EXPECT_TRUE(stub->onIdledCalled);
}

/**
 * @tc.name: OnSystemProcessStartedBadParcel001
 * @tc.desc: OnSystemProcessStarted with missing data -> ERR_NULL_OBJECT
 * @tc.type: FUNC
 */
HWTEST_F(SystemProcessStatusChangeStubTest, OnSystemProcessStartedBadParcel001, TestSize.Level3)
{
    sptr<TestProcessStatusChangeStub> stub = new TestProcessStatusChangeStub();
    MessageParcel data;
    data.WriteInterfaceToken(TEST_TOKEN);
    MessageParcel reply;
    MessageOption option;
    int32_t ret = stub->OnRemoteRequest(
        ISystemProcessStatusChange::ON_SYSTEM_PROCESS_STARTED, data, reply, option);
    EXPECT_EQ(ret, ERR_NULL_OBJECT);
    EXPECT_FALSE(stub->onStartedCalled);
}

/**
 * @tc.name: OnSystemProcessWrongToken001
 * @tc.desc: Wrong interface token returns ERR_PERMISSION_DENIED
 * @tc.type: FUNC
 */
HWTEST_F(SystemProcessStatusChangeStubTest, OnSystemProcessWrongToken001, TestSize.Level3)
{
    sptr<TestProcessStatusChangeStub> stub = new TestProcessStatusChangeStub();
    MessageParcel data;
    data.WriteInterfaceToken(WRONG_TOKEN);
    data.WriteString(TEST_PROCESS_NAME);
    data.WriteInt32(TEST_PID);
    data.WriteInt32(TEST_UID);
    MessageParcel reply;
    MessageOption option;
    int32_t ret = stub->OnRemoteRequest(
        ISystemProcessStatusChange::ON_SYSTEM_PROCESS_STARTED, data, reply, option);
    EXPECT_EQ(ret, ERR_PERMISSION_DENIED);
    EXPECT_FALSE(stub->onStartedCalled);
}

/**
 * @tc.name: OnSystemProcessUnknownCode001
 * @tc.desc: Unknown code delegates to parent IPCObjectStub
 * @tc.type: FUNC
 */
HWTEST_F(SystemProcessStatusChangeStubTest, OnSystemProcessUnknownCode001, TestSize.Level3)
{
    sptr<TestProcessStatusChangeStub> stub = new TestProcessStatusChangeStub();
    MessageParcel data;
    data.WriteInterfaceToken(TEST_TOKEN);
    MessageParcel reply;
    MessageOption option;
    int32_t ret = stub->OnRemoteRequest(UNKNOWN_CODE, data, reply, option);
    EXPECT_NE(ret, ERR_NONE);
    EXPECT_FALSE(stub->onStartedCalled);
    EXPECT_FALSE(stub->onStoppedCalled);
    EXPECT_FALSE(stub->onActivatedCalled);
    EXPECT_FALSE(stub->onIdledCalled);
}

/**
 * @tc.name: OnSystemProcessVerifyInfo001
 * @tc.desc: Verify SystemProcessInfo fields are correctly parsed
 * @tc.type: FUNC
 */
HWTEST_F(SystemProcessStatusChangeStubTest, OnSystemProcessVerifyInfo001, TestSize.Level3)
{
    sptr<TestProcessStatusChangeStub> stub = new TestProcessStatusChangeStub();
    MessageParcel data;
    data.WriteInterfaceToken(TEST_TOKEN);
    data.WriteString(TEST_PROCESS_NAME);
    data.WriteInt32(TEST_PID);
    data.WriteInt32(TEST_UID);
    MessageParcel reply;
    MessageOption option;
    int32_t ret = stub->OnRemoteRequest(
        ISystemProcessStatusChange::ON_SYSTEM_PROCESS_STARTED, data, reply, option);
    EXPECT_EQ(ret, ERR_NONE);
    EXPECT_TRUE(stub->onStartedCalled);
    EXPECT_EQ(stub->lastInfo.processName, TEST_PROCESS_NAME);
    EXPECT_EQ(stub->lastInfo.pid, TEST_PID);
    EXPECT_EQ(stub->lastInfo.uid, TEST_UID);
}
} // OHOS
