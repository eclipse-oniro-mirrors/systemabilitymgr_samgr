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

#include "system_ability_load_callback_proxy_test.h"

#include "isystem_ability_load_callback.h"
#include "mock_iro_sendrequest.h"
#include "system_ability_load_callback_proxy.h"
#include "test_log.h"

using namespace std;
using namespace testing;
using namespace testing::ext;
using namespace OHOS;

namespace OHOS {
namespace {
constexpr int32_t TEST_SAID_VALID = 9999;
constexpr int32_t TEST_SAID_INVALID = -1;
constexpr int32_t TEST_ERR_CODE = 1001;
const std::string TEST_DEVICE_ID = "test_device_id";
}

void SystemAbilityLoadCallbackProxyTest::SetUpTestCase()
{
    DTEST_LOG << "SetUpTestCase" << std::endl;
}

void SystemAbilityLoadCallbackProxyTest::TearDownTestCase()
{
    DTEST_LOG << "TearDownTestCase" << std::endl;
}

void SystemAbilityLoadCallbackProxyTest::SetUp()
{
    DTEST_LOG << "SetUp" << std::endl;
}

void SystemAbilityLoadCallbackProxyTest::TearDown()
{
    DTEST_LOG << "TearDown" << std::endl;
}

/**
 * @tc.name: SystemAbilityLoadCallbackProxyTest001
 * @tc.desc: OnLoadSystemAbilitySuccess with valid SAId and remoteObject
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityLoadCallbackProxyTest, SystemAbilityLoadCallbackProxyTest001, TestSize.Level3)
{
    sptr<MockIroSendrequesteStub> remote = new MockIroSendrequesteStub();
    remote->result_ = 0;
    remote->flag_ = false;
    sptr<SystemAbilityLoadCallbackProxy> proxy = new SystemAbilityLoadCallbackProxy(remote);
    sptr<IRemoteObject> remoteObject = new MockIroSendrequesteStub();
    proxy->OnLoadSystemAbilitySuccess(TEST_SAID_VALID, remoteObject);
    EXPECT_EQ(remote->flag_, true);
}

/**
 * @tc.name: SystemAbilityLoadCallbackProxyTest002
 * @tc.desc: OnLoadSystemAbilitySuccess with invalid SAId (<=0), should not send
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityLoadCallbackProxyTest, SystemAbilityLoadCallbackProxyTest002, TestSize.Level3)
{
    sptr<MockIroSendrequesteStub> remote = new MockIroSendrequesteStub();
    remote->result_ = 0;
    remote->flag_ = false;
    sptr<SystemAbilityLoadCallbackProxy> proxy = new SystemAbilityLoadCallbackProxy(remote);
    sptr<IRemoteObject> remoteObject = new MockIroSendrequesteStub();
    proxy->OnLoadSystemAbilitySuccess(TEST_SAID_INVALID, remoteObject);
    EXPECT_EQ(remote->flag_, false);
}

/**
 * @tc.name: SystemAbilityLoadCallbackProxyTest003
 * @tc.desc: OnLoadSystemAbilitySuccess with nullptr remoteObject, should not send
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityLoadCallbackProxyTest, SystemAbilityLoadCallbackProxyTest003, TestSize.Level3)
{
    sptr<MockIroSendrequesteStub> remote = new MockIroSendrequesteStub();
    remote->result_ = 0;
    remote->flag_ = false;
    sptr<SystemAbilityLoadCallbackProxy> proxy = new SystemAbilityLoadCallbackProxy(remote);
    sptr<IRemoteObject> remoteObject = nullptr;
    proxy->OnLoadSystemAbilitySuccess(TEST_SAID_VALID, remoteObject);
    EXPECT_EQ(remote->flag_, false);
}


/**
 * @tc.name: SystemAbilityLoadCallbackProxyTest004
 * @tc.desc: OnLoadSystemAbilityFail(1arg) with valid SAId, should send
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityLoadCallbackProxyTest, SystemAbilityLoadCallbackProxyTest005, TestSize.Level3)
{
    sptr<MockIroSendrequesteStub> remote = new MockIroSendrequesteStub();
    remote->result_ = 0;
    remote->flag_ = false;
    sptr<SystemAbilityLoadCallbackProxy> proxy = new SystemAbilityLoadCallbackProxy(remote);
    proxy->OnLoadSystemAbilityFail(TEST_SAID_VALID);
    EXPECT_EQ(remote->flag_, true);
}

/**
 * @tc.name: SystemAbilityLoadCallbackProxyTest005
 * @tc.desc: OnLoadSystemAbilityFail(1arg) with invalid SAId (<=0), should not send
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityLoadCallbackProxyTest, SystemAbilityLoadCallbackProxyTest006, TestSize.Level3)
{
    sptr<MockIroSendrequesteStub> remote = new MockIroSendrequesteStub();
    remote->result_ = 0;
    remote->flag_ = false;
    sptr<SystemAbilityLoadCallbackProxy> proxy = new SystemAbilityLoadCallbackProxy(remote);
    proxy->OnLoadSystemAbilityFail(TEST_SAID_INVALID);
    EXPECT_EQ(remote->flag_, false);
}

/**
 * @tc.name: SystemAbilityLoadCallbackProxyTest006
 * @tc.desc: OnLoadSystemAbilityFail(2arg) with valid SAId and errCode, should send
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityLoadCallbackProxyTest, SystemAbilityLoadCallbackProxyTest007, TestSize.Level3)
{
    sptr<MockIroSendrequesteStub> remote = new MockIroSendrequesteStub();
    remote->result_ = 0;
    remote->flag_ = false;
    sptr<SystemAbilityLoadCallbackProxy> proxy = new SystemAbilityLoadCallbackProxy(remote);
    proxy->OnLoadSystemAbilityFail(TEST_SAID_VALID, TEST_ERR_CODE);
    EXPECT_EQ(remote->flag_, true);
}

/**
 * @tc.name: SystemAbilityLoadCallbackProxyTest007
 * @tc.desc: OnLoadSystemAbilityFail(2arg) with invalid SAId (<=0), should not send
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityLoadCallbackProxyTest, SystemAbilityLoadCallbackProxyTest008, TestSize.Level3)
{
    sptr<MockIroSendrequesteStub> remote = new MockIroSendrequesteStub();
    remote->result_ = 0;
    remote->flag_ = false;
    sptr<SystemAbilityLoadCallbackProxy> proxy = new SystemAbilityLoadCallbackProxy(remote);
    proxy->OnLoadSystemAbilityFail(TEST_SAID_INVALID, TEST_ERR_CODE);
    EXPECT_EQ(remote->flag_, false);
}

/**
 * @tc.name: SystemAbilityLoadCallbackProxyTest008
 * @tc.desc: OnLoadSACompleteForRemote with valid SAId and non-null remoteObject, should send
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityLoadCallbackProxyTest, SystemAbilityLoadCallbackProxyTest009, TestSize.Level3)
{
    sptr<MockIroSendrequesteStub> remote = new MockIroSendrequesteStub();
    remote->result_ = 0;
    remote->flag_ = false;
    sptr<SystemAbilityLoadCallbackProxy> proxy = new SystemAbilityLoadCallbackProxy(remote);
    sptr<IRemoteObject> remoteObject = new MockIroSendrequesteStub();
    proxy->OnLoadSACompleteForRemote(TEST_DEVICE_ID, TEST_SAID_VALID, remoteObject);
    EXPECT_EQ(remote->flag_, true);
}

/**
 * @tc.name: SystemAbilityLoadCallbackProxyTest09
 * @tc.desc: OnLoadSACompleteForRemote with valid SAId and nullptr remoteObject, should send (writes false bool)
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityLoadCallbackProxyTest, SystemAbilityLoadCallbackProxyTest010, TestSize.Level3)
{
    sptr<MockIroSendrequesteStub> remote = new MockIroSendrequesteStub();
    remote->result_ = 0;
    remote->flag_ = false;
    sptr<SystemAbilityLoadCallbackProxy> proxy = new SystemAbilityLoadCallbackProxy(remote);
    sptr<IRemoteObject> remoteObject = nullptr;
    proxy->OnLoadSACompleteForRemote(TEST_DEVICE_ID, TEST_SAID_VALID, remoteObject);
    EXPECT_EQ(remote->flag_, true);
}

/**
 * @tc.name: SystemAbilityLoadCallbackProxyTest010
 * @tc.desc: OnLoadSACompleteForRemote with invalid SAId (<=0), should not send
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityLoadCallbackProxyTest, SystemAbilityLoadCallbackProxyTest011, TestSize.Level3)
{
    sptr<MockIroSendrequesteStub> remote = new MockIroSendrequesteStub();
    remote->result_ = 0;
    remote->flag_ = false;
    sptr<SystemAbilityLoadCallbackProxy> proxy = new SystemAbilityLoadCallbackProxy(remote);
    sptr<IRemoteObject> remoteObject = new MockIroSendrequesteStub();
    proxy->OnLoadSACompleteForRemote(TEST_DEVICE_ID, TEST_SAID_INVALID, remoteObject);
    EXPECT_EQ(remote->flag_, false);
}
} // namespace OHOS
