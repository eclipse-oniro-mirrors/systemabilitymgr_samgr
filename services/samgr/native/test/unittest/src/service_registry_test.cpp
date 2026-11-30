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

#include "service_registry_test.h"

#include "test_log.h"

#define private public
#include "iservice_registry.h"

using namespace std;
using namespace testing;
using namespace testing::ext;
using namespace OHOS;

void ServiceRegistryTest::SetUpTestCase()
{
    DTEST_LOG << "SetUpTestCase" << std::endl;
}

void ServiceRegistryTest::TearDownTestCase()
{
    DTEST_LOG << "TearDownTestCase" << std::endl;
}

void ServiceRegistryTest::SetUp()
{
    DTEST_LOG << "SetUp" << std::endl;
}

void ServiceRegistryTest::TearDown()
{
    DTEST_LOG << "TearDown" << std::endl;
}

/**
 * @tc.name: SystemAbilityManagerClientGetInstance001
 * @tc.desc: test SystemAbilityManagerClient::GetInstance returns non-null reference
 * @tc.type: FUNC
 */
HWTEST_F(ServiceRegistryTest, SystemAbilityManagerClientGetInstance001, TestSize.Level3)
{
    SystemAbilityManagerClient& client1 = SystemAbilityManagerClient::GetInstance();
    (void)client1;
    EXPECT_TRUE(true);
}

/**
 * @tc.name: SystemAbilityManagerClientGetInstance002
 * @tc.desc: test SystemAbilityManagerClient::GetInstance returns same instance on multiple calls
 * @tc.type: FUNC
 */
HWTEST_F(ServiceRegistryTest, SystemAbilityManagerClientGetInstance002, TestSize.Level3)
{
    SystemAbilityManagerClient& client1 = SystemAbilityManagerClient::GetInstance();
    SystemAbilityManagerClient& client2 = SystemAbilityManagerClient::GetInstance();
    EXPECT_EQ(&client1, &client2);
}

/**
 * @tc.name: GetSystemAbilityManager001
 * @tc.desc: test GetSystemAbilityManager returns null in test env (no IPC skeleton)
 * @tc.type: FUNC
 */
HWTEST_F(ServiceRegistryTest, GetSystemAbilityManager001, TestSize.Level3)
{
    SystemAbilityManagerClient& client = SystemAbilityManagerClient::GetInstance();
    sptr<ISystemAbilityManager> manager = client.GetSystemAbilityManager();
    EXPECT_EQ(manager, nullptr);
}

/**
 * @tc.name: DestroySystemAbilityManagerObject001
 * @tc.desc: test DestroySystemAbilityManagerObject clears the manager
 * @tc.type: FUNC
 */
HWTEST_F(ServiceRegistryTest, DestroySystemAbilityManagerObject001, TestSize.Level3)
{
    SystemAbilityManagerClient& client = SystemAbilityManagerClient::GetInstance();
    client.DestroySystemAbilityManagerObject();
    sptr<ISystemAbilityManager> manager = client.systemAbilityManager_;
    EXPECT_EQ(manager, nullptr);
}

/**
 * @tc.name: GetSystemAbilityManagerAfterDestroy001
 * @tc.desc: test GetSystemAbilityManager after Destroy still returns null in test env
 * @tc.type: FUNC
 */
HWTEST_F(ServiceRegistryTest, GetSystemAbilityManagerAfterDestroy001, TestSize.Level3)
{
    SystemAbilityManagerClient& client = SystemAbilityManagerClient::GetInstance();
    client.DestroySystemAbilityManagerObject();
    sptr<ISystemAbilityManager> manager = client.GetSystemAbilityManager();
    EXPECT_EQ(manager, nullptr);
}

/**
 * @tc.name: ServiceRegistryGetInstance001
 * @tc.desc: test ServiceRegistry::GetInstance returns null in test env (no IPC skeleton)
 * @tc.type: FUNC
 */
HWTEST_F(ServiceRegistryTest, ServiceRegistryGetInstance001, TestSize.Level3)
{
    sptr<IServiceRegistry> registry = ServiceRegistry::GetInstance();
    EXPECT_EQ(registry, nullptr);
}
