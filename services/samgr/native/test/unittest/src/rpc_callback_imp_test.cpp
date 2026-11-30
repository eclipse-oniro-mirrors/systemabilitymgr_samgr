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

#include "rpc_callback_imp_test.h"

#include <string>

#include "test_log.h"

#define protected public
#define private public
#include "rpc_callback_imp.h"
#include "system_ability_manager.h"

using namespace std;
using namespace testing;
using namespace testing::ext;
using namespace OHOS;

namespace OHOS {
namespace {
    constexpr int32_t VALID_SA_ID = 1;
    constexpr int32_t INVALID_SA_ID = -1;
    const std::string TEST_DEVICE_ID = "test_device_id";
    const std::string EMPTY_DEVICE_ID = "";
}
} // namespace OHOS

void RpcCallbackImpTest::SetUpTestCase()
{
    DTEST_LOG << "SetUpTestCase" << std::endl;
}

void RpcCallbackImpTest::TearDownTestCase()
{
    DTEST_LOG << "TearDownTestCase" << std::endl;
}

void RpcCallbackImpTest::SetUp()
{
    DTEST_LOG << "SetUp" << std::endl;
}

void RpcCallbackImpTest::TearDown()
{
    DTEST_LOG << "TearDown" << std::endl;
}

/**
 * @tc.name: GetSystemAbilityFromRemote001
 * @tc.desc: test GetSystemAbilityFromRemote with valid SAId returns nullptr in test env
 * @tc.type: FUNC
 */
HWTEST_F(RpcCallbackImpTest, GetSystemAbilityFromRemote001, TestSize.Level3)
{
    RpcCallbackImp rpcCallback;
    sptr<IRemoteObject> result = rpcCallback.GetSystemAbilityFromRemote(VALID_SA_ID);
    EXPECT_EQ(result, nullptr);
}

/**
 * @tc.name: GetSystemAbilityFromRemote002
 * @tc.desc: test GetSystemAbilityFromRemote with invalid SAId returns nullptr
 * @tc.type: FUNC
 */
HWTEST_F(RpcCallbackImpTest, GetSystemAbilityFromRemote002, TestSize.Level3)
{
    RpcCallbackImp rpcCallback;
    sptr<IRemoteObject> result = rpcCallback.GetSystemAbilityFromRemote(INVALID_SA_ID);
    EXPECT_EQ(result, nullptr);
}

/**
 * @tc.name: IsDistributedSystemAbility001
 * @tc.desc: test IsDistributedSystemAbility with valid SAId returns false in test env
 * @tc.type: FUNC
 */
HWTEST_F(RpcCallbackImpTest, IsDistributedSystemAbility001, TestSize.Level3)
{
    RpcCallbackImp rpcCallback;
    bool result = rpcCallback.IsDistributedSystemAbility(VALID_SA_ID);
    EXPECT_FALSE(result);
}

/**
 * @tc.name: IsDistributedSystemAbility002
 * @tc.desc: test IsDistributedSystemAbility with invalid SAId returns false
 * @tc.type: FUNC
 */
HWTEST_F(RpcCallbackImpTest, IsDistributedSystemAbility002, TestSize.Level3)
{
    RpcCallbackImp rpcCallback;
    bool result = rpcCallback.IsDistributedSystemAbility(INVALID_SA_ID);
    EXPECT_FALSE(result);
}

/**
 * @tc.name: LoadSystemAbilityFromRemote001
 * @tc.desc: test LoadSystemAbilityFromRemote with valid params returns false in test env
 * @tc.type: FUNC
 */
HWTEST_F(RpcCallbackImpTest, LoadSystemAbilityFromRemote001, TestSize.Level3)
{
    RpcCallbackImp rpcCallback;
    bool result = rpcCallback.LoadSystemAbilityFromRemote(TEST_DEVICE_ID, VALID_SA_ID);
    EXPECT_FALSE(result);
}

/**
 * @tc.name: LoadSystemAbilityFromRemote002
 * @tc.desc: test LoadSystemAbilityFromRemote with empty deviceId returns false
 * @tc.type: FUNC
 */
HWTEST_F(RpcCallbackImpTest, LoadSystemAbilityFromRemote002, TestSize.Level3)
{
    RpcCallbackImp rpcCallback;
    bool result = rpcCallback.LoadSystemAbilityFromRemote(EMPTY_DEVICE_ID, VALID_SA_ID);
    EXPECT_FALSE(result);
}

/**
 * @tc.name: LoadCallbackImpOnLoadSuccess001
 * @tc.desc: test LoadCallbackImp OnLoadSystemAbilitySuccess does not crash
 * @tc.type: FUNC
 */
HWTEST_F(RpcCallbackImpTest, LoadCallbackImpOnLoadSuccess001, TestSize.Level3)
{
    sptr<RpcCallbackImp::LoadCallbackImp> loadCallback =
        new RpcCallbackImp::LoadCallbackImp(TEST_DEVICE_ID);
    loadCallback->OnLoadSystemAbilitySuccess(VALID_SA_ID, nullptr);
    EXPECT_TRUE(true);
}

/**
 * @tc.name: LoadCallbackImpOnLoadFail001
 * @tc.desc: test LoadCallbackImp OnLoadSystemAbilityFail does not crash
 * @tc.type: FUNC
 */
HWTEST_F(RpcCallbackImpTest, LoadCallbackImpOnLoadFail001, TestSize.Level3)
{
    sptr<RpcCallbackImp::LoadCallbackImp> loadCallback =
        new RpcCallbackImp::LoadCallbackImp(TEST_DEVICE_ID);
    loadCallback->OnLoadSystemAbilityFail(VALID_SA_ID);
    EXPECT_TRUE(true);
}
