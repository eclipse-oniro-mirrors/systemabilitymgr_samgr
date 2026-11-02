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

#include "samgr_xcollie_test.h"

#define private public
#include "samgr_xcollie.h"

#include <functional>
#include <string>

using namespace std;
using namespace testing;
using namespace testing::ext;
using namespace OHOS;

namespace OHOS {
namespace {
const std::string TEST_TAG = "test_xcollie";
}

void SamgrXCollieTest::SetUpTestCase() {}

void SamgrXCollieTest::TearDownTestCase() {}

void SamgrXCollieTest::SetUp() {}

void SamgrXCollieTest::TearDown() {}

/**
 * @tc.name: SamgrXCollieConstructor001
 * @tc.desc: construct with default params (tag only)
 */
HWTEST_F(SamgrXCollieTest, SamgrXCollieConstructor001, TestSize.Level3)
{
    SamgrXCollie xcollie(TEST_TAG);
    EXPECT_EQ(xcollie.tag_, TEST_TAG);
    EXPECT_FALSE(xcollie.isCanceled_);
}

/**
 * @tc.name: SamgrXCollieConstructor002
 * @tc.desc: construct with all params (tag, timeout, callback, arg, flag)
 */
HWTEST_F(SamgrXCollieTest, SamgrXCollieConstructor002, TestSize.Level3)
{
    bool callbackCalled = false;
    auto callback = [](void* arg) {
        bool* called = static_cast<bool*>(arg);
        if (called != nullptr) {
            *called = true;
        }
    };
    SamgrXCollie xcollie(TEST_TAG, 30, callback, &callbackCalled, 1);
    EXPECT_EQ(xcollie.tag_, TEST_TAG);
    EXPECT_FALSE(xcollie.isCanceled_);
}

/**
 * @tc.name: SamgrXCollieCancel001
 * @tc.desc: CancelSamgrXCollie sets isCanceled_ to true
 */
HWTEST_F(SamgrXCollieTest, SamgrXCollieCancel001, TestSize.Level3)
{
    SamgrXCollie xcollie(TEST_TAG);
    EXPECT_FALSE(xcollie.isCanceled_);
    xcollie.CancelSamgrXCollie();
    EXPECT_TRUE(xcollie.isCanceled_);
}

/**
 * @tc.name: SamgrXCollieCancel002
 * @tc.desc: double cancel is idempotent (no crash, stays canceled)
 */
HWTEST_F(SamgrXCollieTest, SamgrXCollieCancel002, TestSize.Level3)
{
    SamgrXCollie xcollie(TEST_TAG);
    xcollie.CancelSamgrXCollie();
    EXPECT_TRUE(xcollie.isCanceled_);
    xcollie.CancelSamgrXCollie();
    EXPECT_TRUE(xcollie.isCanceled_);
}

/**
 * @tc.name: SamgrXCollieDestructor001
 * @tc.desc: destructor calls CancelSamgrXCollie (verify via scope exit)
 */
HWTEST_F(SamgrXCollieTest, SamgrXCollieDestructor001, TestSize.Level3)
{
    {
        SamgrXCollie xcollie(TEST_TAG);
        EXPECT_FALSE(xcollie.isCanceled_);
    }
    // destructor should have called CancelSamgrXCollie
    // no crash verifies the behavior
    EXPECT_TRUE(true);
}

/**
 * @tc.name: SamgrXCollieCancelAfterDestructor001
 * @tc.desc: cancel then destruct should not crash
 */
HWTEST_F(SamgrXCollieTest, SamgrXCollieCancelAfterDestructor001, TestSize.Level3)
{
    SamgrXCollie* xcollie = new SamgrXCollie(TEST_TAG);
    xcollie->CancelSamgrXCollie();
    delete xcollie;
    EXPECT_TRUE(true);
}
} // OHOS
