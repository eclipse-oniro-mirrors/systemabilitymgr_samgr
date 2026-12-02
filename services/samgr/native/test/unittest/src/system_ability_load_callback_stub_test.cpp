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

#include "system_ability_load_callback_stub_test.h"

#include "isystem_ability_load_callback.h"
#include "system_ability_load_callback_stub.h"
#include "test_log.h"

using namespace std;
using namespace testing;
using namespace testing::ext;
using namespace OHOS;

namespace OHOS {
namespace {
constexpr int32_t TEST_SAID = 1499;
constexpr int32_t INVALID_SAID = -1;
constexpr int32_t BOUNDARY_SAID_MIN = 0;
constexpr int32_t BOUNDARY_SAID_MAX = 0x00ffffff;
constexpr int32_t TEST_ERR_CODE = 999;
constexpr uint32_t UNKNOWN_CODE = 0xFFFF;
const std::u16string TEST_TOKEN = u"OHOS.ISystemAbilityLoadCallback";
const std::u16string WRONG_TOKEN = u"OHOS.WrongToken";
const std::string TEST_DEVICE_ID = "test_device_remote";
}

void SystemAbilityLoadCallbackStubTest::SetUpTestCase()
{
    DTEST_LOG << "SetUpTestCase" << std::endl;
}

void SystemAbilityLoadCallbackStubTest::TearDownTestCase()
{
    DTEST_LOG << "TearDownTestCase" << std::endl;
}

void SystemAbilityLoadCallbackStubTest::SetUp()
{
    DTEST_LOG << "SetUp" << std::endl;
}

void SystemAbilityLoadCallbackStubTest::TearDown()
{
    DTEST_LOG << "TearDown" << std::endl;
}

/**
 * @tc.name: OnLoadSystemAbilitySuccess001
 * @tc.desc: OnLoadSystemAbilitySuccess with valid SAId and remote object
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityLoadCallbackStubTest, OnLoadSystemAbilitySuccess001, TestSize.Level3)
{
    sptr<TestLoadCallbackStub> stub = new TestLoadCallbackStub();
    MessageParcel data;
    data.WriteInterfaceToken(TEST_TOKEN);
    data.WriteInt32(TEST_SAID);
    sptr<IRemoteObject> remoteObj = new IPCObjectStub(u"test_remote");
    data.WriteRemoteObject(remoteObj);
    MessageParcel reply;
    MessageOption option;
    int32_t ret = stub->OnRemoteRequest(
        ISystemAbilityLoadCallback::ON_LOAD_SYSTEM_ABILITY_SUCCESS, data, reply, option);
    EXPECT_EQ(ret, ERR_NONE);
    EXPECT_TRUE(stub->onLoadSuccessCalled);
    EXPECT_EQ(stub->lastSuccessSAId, TEST_SAID);
}

/**
 * @tc.name: OnLoadSystemAbilitySuccess002
 * @tc.desc: OnLoadSystemAbilitySuccess with invalid SAId
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityLoadCallbackStubTest, OnLoadSystemAbilitySuccess002, TestSize.Level3)
{
    sptr<TestLoadCallbackStub> stub = new TestLoadCallbackStub();
    MessageParcel data;
    data.WriteInterfaceToken(TEST_TOKEN);
    data.WriteInt32(INVALID_SAID);
    MessageParcel reply;
    MessageOption option;
    int32_t ret = stub->OnRemoteRequest(
        ISystemAbilityLoadCallback::ON_LOAD_SYSTEM_ABILITY_SUCCESS, data, reply, option);
    EXPECT_EQ(ret, ERR_INVALID_VALUE);
    EXPECT_FALSE(stub->onLoadSuccessCalled);
}

/**
 * @tc.name: OnLoadSystemAbilityFail001
 * @tc.desc: OnLoadSystemAbilityFail with valid SAId
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityLoadCallbackStubTest, OnLoadSystemAbilityFail001, TestSize.Level3)
{
    sptr<TestLoadCallbackStub> stub = new TestLoadCallbackStub();
    MessageParcel data;
    data.WriteInterfaceToken(TEST_TOKEN);
    data.WriteInt32(TEST_SAID);
    MessageParcel reply;
    MessageOption option;
    int32_t ret = stub->OnRemoteRequest(
        ISystemAbilityLoadCallback::ON_LOAD_SYSTEM_ABILITY_FAIL, data, reply, option);
    EXPECT_EQ(ret, ERR_NONE);
    EXPECT_TRUE(stub->onLoadFailCalled);
    EXPECT_EQ(stub->lastFailSAId, TEST_SAID);
}

/**
 * @tc.name: OnLoadSystemAbilityFail002
 * @tc.desc: OnLoadSystemAbilityFail with invalid SAId
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityLoadCallbackStubTest, OnLoadSystemAbilityFail002, TestSize.Level3)
{
    sptr<TestLoadCallbackStub> stub = new TestLoadCallbackStub();
    MessageParcel data;
    data.WriteInterfaceToken(TEST_TOKEN);
    data.WriteInt32(INVALID_SAID);
    MessageParcel reply;
    MessageOption option;
    int32_t ret = stub->OnRemoteRequest(
        ISystemAbilityLoadCallback::ON_LOAD_SYSTEM_ABILITY_FAIL, data, reply, option);
    EXPECT_EQ(ret, ERR_INVALID_VALUE);
    EXPECT_FALSE(stub->onLoadFailCalled);
}

/**
 * @tc.name: OnLoadSystemAbilityFailWithCode001
 * @tc.desc: OnLoadSystemAbilityFail with valid SAId and errCode
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityLoadCallbackStubTest, OnLoadSystemAbilityFailWithCode001, TestSize.Level3)
{
    sptr<TestLoadCallbackStub> stub = new TestLoadCallbackStub();
    MessageParcel data;
    data.WriteInterfaceToken(TEST_TOKEN);
    data.WriteInt32(TEST_SAID);
    data.WriteInt32(TEST_ERR_CODE);
    MessageParcel reply;
    MessageOption option;
    int32_t ret = stub->OnRemoteRequest(
        ISystemAbilityLoadCallback::ON_LOAD_SYSTEM_ABILITY_FAIL_WITH_CODE, data, reply, option);
    EXPECT_EQ(ret, ERR_NONE);
    EXPECT_TRUE(stub->onLoadFailWithCodeCalled);
    EXPECT_EQ(stub->lastFailSAId, TEST_SAID);
    EXPECT_EQ(stub->lastFailErrCode, TEST_ERR_CODE);
}

/**
 * @tc.name: OnLoadSystemAbilityFailWithCode002
 * @tc.desc: OnLoadSystemAbilityFailWithCode with invalid SAId
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityLoadCallbackStubTest, OnLoadSystemAbilityFailWithCode002, TestSize.Level3)
{
    sptr<TestLoadCallbackStub> stub = new TestLoadCallbackStub();
    MessageParcel data;
    data.WriteInterfaceToken(TEST_TOKEN);
    data.WriteInt32(INVALID_SAID);
    data.WriteInt32(TEST_ERR_CODE);
    MessageParcel reply;
    MessageOption option;
    int32_t ret = stub->OnRemoteRequest(
        ISystemAbilityLoadCallback::ON_LOAD_SYSTEM_ABILITY_FAIL_WITH_CODE, data, reply, option);
    EXPECT_EQ(ret, ERR_INVALID_VALUE);
    EXPECT_FALSE(stub->onLoadFailWithCodeCalled);
}

/**
 * @tc.name: OnLoadSACompleteForRemote001
 * @tc.desc: OnLoadSACompleteForRemote with remote object (bool=true)
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityLoadCallbackStubTest, OnLoadSACompleteForRemote001, TestSize.Level3)
{
    sptr<TestLoadCallbackStub> stub = new TestLoadCallbackStub();
    MessageParcel data;
    data.WriteInterfaceToken(TEST_TOKEN);
    data.WriteString(TEST_DEVICE_ID);
    data.WriteInt32(TEST_SAID);
    data.WriteBool(true);
    sptr<IRemoteObject> remoteObj = new IPCObjectStub(u"test_remote");
    data.WriteRemoteObject(remoteObj);
    MessageParcel reply;
    MessageOption option;
    int32_t ret = stub->OnRemoteRequest(
        ISystemAbilityLoadCallback::ON_LOAD_SYSTEM_ABILITY_COMPLETE_FOR_REMOTE, data, reply, option);
    EXPECT_EQ(ret, ERR_NONE);
    EXPECT_TRUE(stub->onRemoteCompleteCalled);
    EXPECT_EQ(stub->lastDeviceId, TEST_DEVICE_ID);
    EXPECT_EQ(stub->lastSuccessSAId, TEST_SAID);
}

/**
 * @tc.name: OnLoadSACompleteForRemote002
 * @tc.desc: OnLoadSACompleteForRemote without remote object (bool=false)
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityLoadCallbackStubTest, OnLoadSACompleteForRemote002, TestSize.Level3)
{
    sptr<TestLoadCallbackStub> stub = new TestLoadCallbackStub();
    MessageParcel data;
    data.WriteInterfaceToken(TEST_TOKEN);
    data.WriteString(TEST_DEVICE_ID);
    data.WriteInt32(TEST_SAID);
    data.WriteBool(false);
    MessageParcel reply;
    MessageOption option;
    int32_t ret = stub->OnRemoteRequest(
        ISystemAbilityLoadCallback::ON_LOAD_SYSTEM_ABILITY_COMPLETE_FOR_REMOTE, data, reply, option);
    EXPECT_EQ(ret, ERR_NONE);
    EXPECT_TRUE(stub->onRemoteCompleteCalled);
    EXPECT_EQ(stub->lastDeviceId, TEST_DEVICE_ID);
    EXPECT_EQ(stub->lastSuccessSAId, TEST_SAID);
}

/**
 * @tc.name: OnLoadSACompleteForRemote003
 * @tc.desc: OnLoadSACompleteForRemote with invalid SAId
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityLoadCallbackStubTest, OnLoadSACompleteForRemote003, TestSize.Level3)
{
    sptr<TestLoadCallbackStub> stub = new TestLoadCallbackStub();
    MessageParcel data;
    data.WriteInterfaceToken(TEST_TOKEN);
    data.WriteString(TEST_DEVICE_ID);
    data.WriteInt32(INVALID_SAID);
    data.WriteBool(false);
    MessageParcel reply;
    MessageOption option;
    int32_t ret = stub->OnRemoteRequest(
        ISystemAbilityLoadCallback::ON_LOAD_SYSTEM_ABILITY_COMPLETE_FOR_REMOTE, data, reply, option);
    EXPECT_EQ(ret, ERR_INVALID_VALUE);
    EXPECT_FALSE(stub->onRemoteCompleteCalled);
}

/**
 * @tc.name: OnLoadCallbackWrongToken001
 * @tc.desc: Wrong interface token returns ERR_PERMISSION_DENIED
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityLoadCallbackStubTest, OnLoadCallbackWrongToken001, TestSize.Level3)
{
    sptr<TestLoadCallbackStub> stub = new TestLoadCallbackStub();
    MessageParcel data;
    data.WriteInterfaceToken(WRONG_TOKEN);
    data.WriteInt32(TEST_SAID);
    MessageParcel reply;
    MessageOption option;
    int32_t ret = stub->OnRemoteRequest(
        ISystemAbilityLoadCallback::ON_LOAD_SYSTEM_ABILITY_SUCCESS, data, reply, option);
    EXPECT_EQ(ret, ERR_PERMISSION_DENIED);
    EXPECT_FALSE(stub->onLoadSuccessCalled);
}

/**
 * @tc.name: OnLoadCallbackUnknownCode001
 * @tc.desc: Unknown code delegates to parent IPCObjectStub
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityLoadCallbackStubTest, OnLoadCallbackUnknownCode001, TestSize.Level3)
{
    sptr<TestLoadCallbackStub> stub = new TestLoadCallbackStub();
    MessageParcel data;
    data.WriteInterfaceToken(TEST_TOKEN);
    MessageParcel reply;
    MessageOption option;
    int32_t ret = stub->OnRemoteRequest(UNKNOWN_CODE, data, reply, option);
    EXPECT_NE(ret, ERR_NONE);
    EXPECT_FALSE(stub->onLoadSuccessCalled);
    EXPECT_FALSE(stub->onLoadFailCalled);
    EXPECT_FALSE(stub->onRemoteCompleteCalled);
}

/**
 * @tc.name: OnLoadCallbackBoundarySAId001
 * @tc.desc: Valid boundary SAId (0 and 0x00ffffff)
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityLoadCallbackStubTest, OnLoadCallbackBoundarySAId001, TestSize.Level3)
{
    sptr<TestLoadCallbackStub> stub = new TestLoadCallbackStub();
    MessageParcel data;
    data.WriteInterfaceToken(TEST_TOKEN);
    data.WriteInt32(BOUNDARY_SAID_MIN);
    MessageParcel reply;
    MessageOption option;
    int32_t ret = stub->OnRemoteRequest(
        ISystemAbilityLoadCallback::ON_LOAD_SYSTEM_ABILITY_FAIL, data, reply, option);
    EXPECT_EQ(ret, ERR_NONE);
    EXPECT_TRUE(stub->onLoadFailCalled);
    EXPECT_EQ(stub->lastFailSAId, BOUNDARY_SAID_MIN);

    sptr<TestLoadCallbackStub> stub2 = new TestLoadCallbackStub();
    MessageParcel data2;
    data2.WriteInterfaceToken(TEST_TOKEN);
    data2.WriteInt32(BOUNDARY_SAID_MAX);
    MessageParcel reply2;
    MessageOption option2;
    int32_t ret2 = stub2->OnRemoteRequest(
        ISystemAbilityLoadCallback::ON_LOAD_SYSTEM_ABILITY_FAIL, data2, reply2, option2);
    EXPECT_EQ(ret2, ERR_NONE);
    EXPECT_TRUE(stub2->onLoadFailCalled);
    EXPECT_EQ(stub2->lastFailSAId, BOUNDARY_SAID_MAX);
}
} // OHOS
