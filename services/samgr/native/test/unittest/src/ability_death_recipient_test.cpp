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

#include "ability_death_recipient_test.h"

#include <memory>

#include "test_log.h"

#define private public
#include "ability_death_recipient.h"
#include "base_system_ability_manager.h"

using namespace std;
using namespace testing;
using namespace testing::ext;
using namespace OHOS;

namespace OHOS {
class MockBaseSystemAbilityManager : public BaseSystemAbilityManager {
public:
    MockBaseSystemAbilityManager() = default;
    ~MockBaseSystemAbilityManager() override = default;
};
} // namespace OHOS

void AbilityDeathRecipientTest::SetUpTestCase()
{
    DTEST_LOG << "SetUpTestCase" << std::endl;
}

void AbilityDeathRecipientTest::TearDownTestCase()
{
    DTEST_LOG << "TearDownTestCase" << std::endl;
}

void AbilityDeathRecipientTest::SetUp()
{
    DTEST_LOG << "SetUp" << std::endl;
}

void AbilityDeathRecipientTest::TearDown()
{
    DTEST_LOG << "TearDown" << std::endl;
}

/**
 * @tc.name: AbilityDeathRecipientExpiredManager001
 * @tc.desc: test AbilityDeathRecipient OnRemoteDied with expired manager does not crash
 * @tc.type: FUNC
 */
HWTEST_F(AbilityDeathRecipientTest, AbilityDeathRecipientExpiredManager001, TestSize.Level3)
{
    std::weak_ptr<BaseSystemAbilityManager> expiredManager;
    auto recipient = std::make_shared<AbilityDeathRecipient>(expiredManager);
    wptr<IRemoteObject> remote(nullptr);
    recipient->OnRemoteDied(remote);
    EXPECT_TRUE(true);
}

/**
 * @tc.name: SystemProcessDeathRecipientExpiredManager001
 * @tc.desc: test SystemProcessDeathRecipient OnRemoteDied with expired manager does not crash
 * @tc.type: FUNC
 */
HWTEST_F(AbilityDeathRecipientTest, SystemProcessDeathRecipientExpiredManager001, TestSize.Level3)
{
    std::weak_ptr<BaseSystemAbilityManager> expiredManager;
    auto recipient = std::make_shared<SystemProcessDeathRecipient>(expiredManager);
    wptr<IRemoteObject> remote(nullptr);
    recipient->OnRemoteDied(remote);
    EXPECT_TRUE(true);
}

/**
 * @tc.name: AbilityStatusDeathRecipientExpiredManager001
 * @tc.desc: test AbilityStatusDeathRecipient OnRemoteDied with expired manager does not crash
 * @tc.type: FUNC
 */
HWTEST_F(AbilityDeathRecipientTest, AbilityStatusDeathRecipientExpiredManager001, TestSize.Level3)
{
    std::weak_ptr<BaseSystemAbilityManager> expiredManager;
    auto recipient = std::make_shared<AbilityStatusDeathRecipient>(expiredManager);
    wptr<IRemoteObject> remote(nullptr);
    recipient->OnRemoteDied(remote);
    EXPECT_TRUE(true);
}

/**
 * @tc.name: AbilityCallbackDeathRecipientExpiredManager001
 * @tc.desc: test AbilityCallbackDeathRecipient OnRemoteDied with expired manager does not crash
 * @tc.type: FUNC
 */
HWTEST_F(AbilityDeathRecipientTest, AbilityCallbackDeathRecipientExpiredManager001, TestSize.Level3)
{
    std::weak_ptr<BaseSystemAbilityManager> expiredManager;
    auto recipient = std::make_shared<AbilityCallbackDeathRecipient>(expiredManager);
    wptr<IRemoteObject> remote(nullptr);
    recipient->OnRemoteDied(remote);
    EXPECT_TRUE(true);
}

/**
 * @tc.name: RemoteCallbackDeathRecipientExpiredManager001
 * @tc.desc: test RemoteCallbackDeathRecipient OnRemoteDied with expired manager does not crash
 * @tc.type: FUNC
 */
HWTEST_F(AbilityDeathRecipientTest, RemoteCallbackDeathRecipientExpiredManager001, TestSize.Level3)
{
    std::weak_ptr<BaseSystemAbilityManager> expiredManager;
    auto recipient = std::make_shared<RemoteCallbackDeathRecipient>(expiredManager);
    wptr<IRemoteObject> remote(nullptr);
    recipient->OnRemoteDied(remote);
    EXPECT_TRUE(true);
}

/**
 * @tc.name: SystemProcessListenerDeathRecipientExpiredManager001
 * @tc.desc: test SystemProcessListenerDeathRecipient OnRemoteDied with expired manager does not crash
 * @tc.type: FUNC
 */
HWTEST_F(AbilityDeathRecipientTest, SystemProcessListenerDeathRecipientExpiredManager001, TestSize.Level3)
{
    std::weak_ptr<BaseSystemAbilityManager> expiredManager;
    auto recipient = std::make_shared<SystemProcessListenerDeathRecipient>(expiredManager);
    wptr<IRemoteObject> remote(nullptr);
    recipient->OnRemoteDied(remote);
    EXPECT_TRUE(true);
}

/**
 * @tc.name: AbilityDeathRecipientConstructor001
 * @tc.desc: test AbilityDeathRecipient constructor stores the weak_ptr manager
 * @tc.type: FUNC
 */
HWTEST_F(AbilityDeathRecipientTest, AbilityDeathRecipientConstructor001, TestSize.Level3)
{
    auto manager = std::make_shared<MockBaseSystemAbilityManager>();
    std::weak_ptr<BaseSystemAbilityManager> weakManager(manager);
    auto recipient = std::make_shared<AbilityDeathRecipient>(weakManager);
    auto locked = recipient->manager_.lock();
    EXPECT_NE(locked, nullptr);
    EXPECT_EQ(locked.get(), manager.get());
}

/**
 * @tc.name: SystemProcessDeathRecipientConstructor001
 * @tc.desc: test SystemProcessDeathRecipient constructor stores the weak_ptr manager
 * @tc.type: FUNC
 */
HWTEST_F(AbilityDeathRecipientTest, SystemProcessDeathRecipientConstructor001, TestSize.Level3)
{
    auto manager = std::make_shared<MockBaseSystemAbilityManager>();
    std::weak_ptr<BaseSystemAbilityManager> weakManager(manager);
    auto recipient = std::make_shared<SystemProcessDeathRecipient>(weakManager);
    auto locked = recipient->manager_.lock();
    EXPECT_NE(locked, nullptr);
    EXPECT_EQ(locked.get(), manager.get());
}

/**
 * @tc.name: AbilityDeathRecipientValidManager001
 * @tc.desc: test AbilityDeathRecipient OnRemoteDied with valid manager and null remote does not crash
 * @tc.type: FUNC
 */
HWTEST_F(AbilityDeathRecipientTest, AbilityDeathRecipientValidManager001, TestSize.Level3)
{
    auto manager = std::make_shared<MockBaseSystemAbilityManager>();
    std::weak_ptr<BaseSystemAbilityManager> weakManager(manager);
    auto recipient = std::make_shared<AbilityDeathRecipient>(weakManager);
    wptr<IRemoteObject> remote(nullptr);
    recipient->OnRemoteDied(remote);
    EXPECT_TRUE(true);
}

/**
 * @tc.name: SystemProcessDeathRecipientValidManager001
 * @tc.desc: test SystemProcessDeathRecipient OnRemoteDied with valid manager and null remote does not crash
 * @tc.type: FUNC
 */
HWTEST_F(AbilityDeathRecipientTest, SystemProcessDeathRecipientValidManager001, TestSize.Level3)
{
    auto manager = std::make_shared<MockBaseSystemAbilityManager>();
    std::weak_ptr<BaseSystemAbilityManager> weakManager(manager);
    auto recipient = std::make_shared<SystemProcessDeathRecipient>(weakManager);
    wptr<IRemoteObject> remote(nullptr);
    recipient->OnRemoteDied(remote);
    EXPECT_TRUE(true);
}

/**
 * @tc.name: AbilityCallbackDeathRecipientValidManager001
 * @tc.desc: test AbilityCallbackDeathRecipient OnRemoteDied with valid manager and null remote does not crash
 * @tc.type: FUNC
 */
HWTEST_F(AbilityDeathRecipientTest, AbilityCallbackDeathRecipientValidManager001, TestSize.Level3)
{
    auto manager = std::make_shared<MockBaseSystemAbilityManager>();
    std::weak_ptr<BaseSystemAbilityManager> weakManager(manager);
    auto recipient = std::make_shared<AbilityCallbackDeathRecipient>(weakManager);
    wptr<IRemoteObject> remote(nullptr);
    recipient->OnRemoteDied(remote);
    EXPECT_TRUE(true);
}

/**
 * @tc.name: RemoteCallbackDeathRecipientValidManager001
 * @tc.desc: test RemoteCallbackDeathRecipient OnRemoteDied with valid manager and null remote does not crash
 * @tc.type: FUNC
 */
HWTEST_F(AbilityDeathRecipientTest, RemoteCallbackDeathRecipientValidManager001, TestSize.Level3)
{
    auto manager = std::make_shared<MockBaseSystemAbilityManager>();
    std::weak_ptr<BaseSystemAbilityManager> weakManager(manager);
    auto recipient = std::make_shared<RemoteCallbackDeathRecipient>(weakManager);
    wptr<IRemoteObject> remote(nullptr);
    recipient->OnRemoteDied(remote);
    EXPECT_TRUE(true);
}
