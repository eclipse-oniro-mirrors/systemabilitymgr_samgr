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

#include "samgr_time_handler_test.h"

#include <atomic>
#include <chrono>
#include <functional>
#include <thread>

#include "test_log.h"

#define private public
#include "samgr_time_handler.h"

using namespace std;
using namespace testing;
using namespace testing::ext;
using namespace OHOS;

namespace OHOS {
namespace {
    constexpr int32_t SLEEP_MS = 2000;
}
} // namespace OHOS

void SamgrTimeHandlerTest::SetUpTestCase()
{
    DTEST_LOG << "SetUpTestCase" << std::endl;
}

void SamgrTimeHandlerTest::TearDownTestCase()
{
    DTEST_LOG << "TearDownTestCase" << std::endl;
}

void SamgrTimeHandlerTest::SetUp()
{
    DTEST_LOG << "SetUp" << std::endl;
}

void SamgrTimeHandlerTest::TearDown()
{
    DTEST_LOG << "TearDown" << std::endl;
}

/**
 * @tc.name: GetInstance001
 * @tc.desc: test GetInstance returns non-null singleton
 * @tc.type: FUNC
 */
HWTEST_F(SamgrTimeHandlerTest, GetInstance001, TestSize.Level3)
{
    SamgrTimeHandler* instance = SamgrTimeHandler::GetInstance();
    EXPECT_NE(instance, nullptr);
}

/**
 * @tc.name: GetInstance002
 * @tc.desc: test GetInstance returns the same instance on multiple calls
 * @tc.type: FUNC
 */
HWTEST_F(SamgrTimeHandlerTest, GetInstance002, TestSize.Level3)
{
    SamgrTimeHandler* instance1 = SamgrTimeHandler::GetInstance();
    SamgrTimeHandler* instance2 = SamgrTimeHandler::GetInstance();
    EXPECT_NE(instance1, nullptr);
    EXPECT_NE(instance2, nullptr);
    EXPECT_EQ(instance1, instance2);
}

/**
 * @tc.name: PostTaskNullFunc001
 * @tc.desc: test PostTask with null function returns false
 * @tc.type: FUNC
 */
HWTEST_F(SamgrTimeHandlerTest, PostTaskNullFunc001, TestSize.Level3)
{
    SamgrTimeHandler* instance = SamgrTimeHandler::GetInstance();
    ASSERT_NE(instance, nullptr);
    SamgrTimeHandler::TaskType nullTask = nullptr;
    bool ret = instance->PostTask(nullTask, 0);
    EXPECT_FALSE(ret);
}

/**
 * @tc.name: PostTaskDelayOne001
 * @tc.desc: test PostTask with valid function and delayTime=1 returns true
 * @tc.type: FUNC
 */
HWTEST_F(SamgrTimeHandlerTest, PostTaskDelayOne001, TestSize.Level3)
{
    SamgrTimeHandler* instance = SamgrTimeHandler::GetInstance();
    ASSERT_NE(instance, nullptr);
    std::atomic<bool> executed(false);
    SamgrTimeHandler::TaskType task = [&executed]() { executed.store(true); };
    bool ret = instance->PostTask(task, 1);
    EXPECT_TRUE(ret);
    std::this_thread::sleep_for(std::chrono::milliseconds(SLEEP_MS));
    EXPECT_TRUE(executed.load());
}

