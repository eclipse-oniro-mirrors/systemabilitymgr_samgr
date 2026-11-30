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

#include "system_ability_status_change_stub_test.h"

#include "isystem_ability_status_change.h"
#include "system_ability_status_change_stub.h"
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
constexpr uint32_t UNKNOWN_CODE = 0xFFFF;
const std::u16string TEST_TOKEN = u"OHOS.ISystemAbilityStatusChange";
const std::u16string WRONG_TOKEN = u"OHOS.WrongToken";
const std::string TEST_DEVICE_ID = "test_device_id";
}

void SystemAbilityStatusChangeStubTest::SetUpTestCase()
{
    DTEST_LOG << "SetUpTestCase" << std::endl;
}

void SystemAbilityStatusChangeStubTest::TearDownTestCase()
{
    DTEST_LOG << "TearDownTestCase" << std::endl;
}

void SystemAbilityStatusChangeStubTest::SetUp()
{
    DTEST_LOG << "SetUp" << std::endl;
}

void SystemAbilityStatusChangeStubTest::TearDown()
{
    DTEST_LOG << "TearDown" << std::endl;
}

/**
 * @tc.name: OnAddSystemAbility001
 * @tc.desc: OnAddSystemAbility with valid SAId and deviceId -> callback called
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityStatusChangeStubTest, OnAddSystemAbility001, TestSize.Level3)
{
    sptr<TestAbilityStatusChangeStub> stub = new TestAbilityStatusChangeStub();
    MessageParcel data;
    data.WriteInterfaceToken(TEST_TOKEN);
    data.WriteInt32(TEST_SAID);
    data.WriteString(TEST_DEVICE_ID);
    MessageParcel reply;
    MessageOption option;
    int32_t ret = stub->OnRemoteRequest(
        ISystemAbilityStatusChange::ON_ADD_SYSTEM_ABILITY, data, reply, option);
    EXPECT_EQ(ret, ERR_NONE);
    EXPECT_TRUE(stub->onAddCalled);
    EXPECT_EQ(stub->lastAddSAId, TEST_SAID);
}

/**
 * @tc.name: OnAddSystemAbility002
 * @tc.desc: OnAddSystemAbility with invalid SAId -> ERR_NULL_OBJECT
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityStatusChangeStubTest, OnAddSystemAbility002, TestSize.Level3)
{
    sptr<TestAbilityStatusChangeStub> stub = new TestAbilityStatusChangeStub();
    MessageParcel data;
    data.WriteInterfaceToken(TEST_TOKEN);
    data.WriteInt32(INVALID_SAID);
    data.WriteString(TEST_DEVICE_ID);
    MessageParcel reply;
    MessageOption option;
    int32_t ret = stub->OnRemoteRequest(
        ISystemAbilityStatusChange::ON_ADD_SYSTEM_ABILITY, data, reply, option);
    EXPECT_EQ(ret, ERR_NULL_OBJECT);
    EXPECT_FALSE(stub->onAddCalled);
}

/**
 * @tc.name: OnAddSystemAbility003
 * @tc.desc: OnAddSystemAbility with boundary SAId (0) -> callback called
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityStatusChangeStubTest, OnAddSystemAbility003, TestSize.Level3)
{
    sptr<TestAbilityStatusChangeStub> stub = new TestAbilityStatusChangeStub();
    MessageParcel data;
    data.WriteInterfaceToken(TEST_TOKEN);
    data.WriteInt32(BOUNDARY_SAID_MIN);
    data.WriteString(TEST_DEVICE_ID);
    MessageParcel reply;
    MessageOption option;
    int32_t ret = stub->OnRemoteRequest(
        ISystemAbilityStatusChange::ON_ADD_SYSTEM_ABILITY, data, reply, option);
    EXPECT_EQ(ret, ERR_NONE);
    EXPECT_TRUE(stub->onAddCalled);
    EXPECT_EQ(stub->lastAddSAId, BOUNDARY_SAID_MIN);
}

/**
 * @tc.name: OnRemoveSystemAbility001
 * @tc.desc: OnRemoveSystemAbility with valid SAId -> callback called
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityStatusChangeStubTest, OnRemoveSystemAbility001, TestSize.Level3)
{
    sptr<TestAbilityStatusChangeStub> stub = new TestAbilityStatusChangeStub();
    MessageParcel data;
    data.WriteInterfaceToken(TEST_TOKEN);
    data.WriteInt32(TEST_SAID);
    data.WriteString(TEST_DEVICE_ID);
    MessageParcel reply;
    MessageOption option;
    int32_t ret = stub->OnRemoteRequest(
        ISystemAbilityStatusChange::ON_REMOVE_SYSTEM_ABILITY, data, reply, option);
    EXPECT_EQ(ret, ERR_NONE);
    EXPECT_TRUE(stub->onRemoveCalled);
    EXPECT_EQ(stub->lastRemoveSAId, TEST_SAID);
}

/**
 * @tc.name: OnRemoveSystemAbility002
 * @tc.desc: OnRemoveSystemAbility with invalid SAId -> ERR_NULL_OBJECT
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityStatusChangeStubTest, OnRemoveSystemAbility002, TestSize.Level3)
{
    sptr<TestAbilityStatusChangeStub> stub = new TestAbilityStatusChangeStub();
    MessageParcel data;
    data.WriteInterfaceToken(TEST_TOKEN);
    data.WriteInt32(INVALID_SAID);
    data.WriteString(TEST_DEVICE_ID);
    MessageParcel reply;
    MessageOption option;
    int32_t ret = stub->OnRemoteRequest(
        ISystemAbilityStatusChange::ON_REMOVE_SYSTEM_ABILITY, data, reply, option);
    EXPECT_EQ(ret, ERR_NULL_OBJECT);
    EXPECT_FALSE(stub->onRemoveCalled);
}

/**
 * @tc.name: OnAbilityStatusChangeWrongToken001
 * @tc.desc: Wrong interface token returns ERR_PERMISSION_DENIED
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityStatusChangeStubTest, OnAbilityStatusChangeWrongToken001, TestSize.Level3)
{
    sptr<TestAbilityStatusChangeStub> stub = new TestAbilityStatusChangeStub();
    MessageParcel data;
    data.WriteInterfaceToken(WRONG_TOKEN);
    data.WriteInt32(TEST_SAID);
    data.WriteString(TEST_DEVICE_ID);
    MessageParcel reply;
    MessageOption option;
    int32_t ret = stub->OnRemoteRequest(
        ISystemAbilityStatusChange::ON_ADD_SYSTEM_ABILITY, data, reply, option);
    EXPECT_EQ(ret, ERR_PERMISSION_DENIED);
    EXPECT_FALSE(stub->onAddCalled);
}

/**
 * @tc.name: OnAbilityStatusChangeUnknownCode001
 * @tc.desc: Unknown code delegates to parent IPCObjectStub
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityStatusChangeStubTest, OnAbilityStatusChangeUnknownCode001, TestSize.Level3)
{
    sptr<TestAbilityStatusChangeStub> stub = new TestAbilityStatusChangeStub();
    MessageParcel data;
    data.WriteInterfaceToken(TEST_TOKEN);
    MessageParcel reply;
    MessageOption option;
    int32_t ret = stub->OnRemoteRequest(UNKNOWN_CODE, data, reply, option);
    EXPECT_NE(ret, ERR_NONE);
    EXPECT_FALSE(stub->onAddCalled);
    EXPECT_FALSE(stub->onRemoveCalled);
}

/**
 * @tc.name: OnAddSystemAbilityVerifyDeviceId001
 * @tc.desc: Verify deviceId is correctly parsed
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityStatusChangeStubTest, OnAddSystemAbilityVerifyDeviceId001, TestSize.Level3)
{
    sptr<TestAbilityStatusChangeStub> stub = new TestAbilityStatusChangeStub();
    MessageParcel data;
    data.WriteInterfaceToken(TEST_TOKEN);
    data.WriteInt32(TEST_SAID);
    data.WriteString(TEST_DEVICE_ID);
    MessageParcel reply;
    MessageOption option;
    int32_t ret = stub->OnRemoteRequest(
        ISystemAbilityStatusChange::ON_ADD_SYSTEM_ABILITY, data, reply, option);
    EXPECT_EQ(ret, ERR_NONE);
    EXPECT_TRUE(stub->onAddCalled);
    EXPECT_EQ(stub->lastAddDeviceId, TEST_DEVICE_ID);
}
} // OHOS
