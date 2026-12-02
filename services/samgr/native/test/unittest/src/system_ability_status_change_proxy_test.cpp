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

#include "system_ability_status_change_proxy_test.h"

#include "isystem_ability_status_change.h"
#include "mock_iro_sendrequest.h"
#include "system_ability_status_change_proxy.h"
#include "test_log.h"

using namespace std;
using namespace testing;
using namespace testing::ext;
using namespace OHOS;

namespace OHOS {
namespace {
constexpr int32_t TEST_SAID_VALID = 9999;
constexpr int32_t TEST_SAID_INVALID_ZERO = 0;
constexpr int32_t TEST_SAID_INVALID_NEG = -1;
const std::string TEST_DEVICE_ID = "test_device_id";
}

void SystemAbilityStatusChangeProxyTest::SetUpTestCase()
{
    DTEST_LOG << "SetUpTestCase" << std::endl;
}

void SystemAbilityStatusChangeProxyTest::TearDownTestCase()
{
    DTEST_LOG << "TearDownTestCase" << std::endl;
}

void SystemAbilityStatusChangeProxyTest::SetUp()
{
    DTEST_LOG << "SetUp" << std::endl;
}

void SystemAbilityStatusChangeProxyTest::TearDown()
{
    DTEST_LOG << "TearDown" << std::endl;
}

/**
 * @tc.name: SystemAbilityStatusChangeProxyTest001
 * @tc.desc: OnAddSystemAbility with valid SAId, should send
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityStatusChangeProxyTest, SystemAbilityStatusChangeProxyTest001, TestSize.Level3)
{
    sptr<MockIroSendrequesteStub> remote = new MockIroSendrequesteStub();
    remote->result_ = 0;
    remote->flag_ = false;
    sptr<SystemAbilityStatusChangeProxy> proxy = new SystemAbilityStatusChangeProxy(remote);
    proxy->OnAddSystemAbility(TEST_SAID_VALID);
    EXPECT_EQ(remote->flag_, true);
}

/**
 * @tc.name: SystemAbilityStatusChangeProxyTest002
 * @tc.desc: OnAddSystemAbility with invalid SAId (0), should not send
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityStatusChangeProxyTest, SystemAbilityStatusChangeProxyTest002, TestSize.Level3)
{
    sptr<MockIroSendrequesteStub> remote = new MockIroSendrequesteStub();
    remote->result_ = 0;
    remote->flag_ = false;
    sptr<SystemAbilityStatusChangeProxy> proxy = new SystemAbilityStatusChangeProxy(remote);
    proxy->OnAddSystemAbility(TEST_SAID_INVALID_ZERO);
    EXPECT_EQ(remote->flag_, false);
}

/**
 * @tc.name: SystemAbilityStatusChangeProxyTest003
 * @tc.desc: OnAddSystemAbility with SendRequest failure (result_ != NO_ERROR), flag still true
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityStatusChangeProxyTest, SystemAbilityStatusChangeProxyTest003, TestSize.Level3)
{
    sptr<MockIroSendrequesteStub> remote = new MockIroSendrequesteStub();
    remote->result_ = 1;
    remote->flag_ = false;
    sptr<SystemAbilityStatusChangeProxy> proxy = new SystemAbilityStatusChangeProxy(remote);
    proxy->OnAddSystemAbility(TEST_SAID_VALID);
    EXPECT_EQ(remote->flag_, true);
}

/**
 * @tc.name: SystemAbilityStatusChangeProxyTest004
 * @tc.desc: OnRemoveSystemAbility with valid SAId, should send
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityStatusChangeProxyTest, SystemAbilityStatusChangeProxyTest004, TestSize.Level3)
{
    sptr<MockIroSendrequesteStub> remote = new MockIroSendrequesteStub();
    remote->result_ = 0;
    remote->flag_ = false;
    sptr<SystemAbilityStatusChangeProxy> proxy = new SystemAbilityStatusChangeProxy(remote);
    proxy->OnRemoveSystemAbility(TEST_SAID_VALID);
    EXPECT_EQ(remote->flag_, true);
}

/**
 * @tc.name: SystemAbilityStatusChangeProxyTest005
 * @tc.desc: OnRemoveSystemAbility with invalid SAId (-1), should not send
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityStatusChangeProxyTest, SystemAbilityStatusChangeProxyTest005, TestSize.Level3)
{
    sptr<MockIroSendrequesteStub> remote = new MockIroSendrequesteStub();
    remote->result_ = 0;
    remote->flag_ = false;
    sptr<SystemAbilityStatusChangeProxy> proxy = new SystemAbilityStatusChangeProxy(remote);
    proxy->OnRemoveSystemAbility(TEST_SAID_INVALID_NEG);
    EXPECT_EQ(remote->flag_, false);
}

/**
 * @tc.name: SystemAbilityStatusChangeProxyTest006
 * @tc.desc: OnRemoveSystemAbility with valid SAId and deviceId, should send
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityStatusChangeProxyTest, SystemAbilityStatusChangeProxyTest006, TestSize.Level3)
{
    sptr<MockIroSendrequesteStub> remote = new MockIroSendrequesteStub();
    remote->result_ = 0;
    remote->flag_ = false;
    sptr<SystemAbilityStatusChangeProxy> proxy = new SystemAbilityStatusChangeProxy(remote);
    proxy->OnRemoveSystemAbility(TEST_SAID_VALID, TEST_DEVICE_ID);
    EXPECT_EQ(remote->flag_, true);
}

/**
 * @tc.name: SystemAbilityStatusChangeProxyTest007
 * @tc.desc: OnAddSystemAbility with valid SAId and deviceId, should send
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityStatusChangeProxyTest, SystemAbilityStatusChangeProxyTest007, TestSize.Level3)
{
    sptr<MockIroSendrequesteStub> remote = new MockIroSendrequesteStub();
    remote->result_ = 0;
    remote->flag_ = false;
    sptr<SystemAbilityStatusChangeProxy> proxy = new SystemAbilityStatusChangeProxy(remote);
    proxy->OnAddSystemAbility(TEST_SAID_VALID, TEST_DEVICE_ID);
    EXPECT_EQ(remote->flag_, true);
}

/**
 * @tc.name: SystemAbilityStatusChangeProxyTest008
 * @tc.desc: OnRemoveSystemAbility with SendRequest failure (result_ != NO_ERROR), flag still true
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityStatusChangeProxyTest, SystemAbilityStatusChangeProxyTest008, TestSize.Level3)
{
    sptr<MockIroSendrequesteStub> remote = new MockIroSendrequesteStub();
    remote->result_ = 1;
    remote->flag_ = false;
    sptr<SystemAbilityStatusChangeProxy> proxy = new SystemAbilityStatusChangeProxy(remote);
    proxy->OnRemoveSystemAbility(TEST_SAID_VALID);
    EXPECT_EQ(remote->flag_, true);
}
} // namespace OHOS
