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

#include "hisysevent_adapter_test.h"

#include "hisysevent.h"
#include "hisysevent_adapter.h"

using namespace std;
using namespace testing;
using namespace testing::ext;
using namespace OHOS;
using namespace OHOS::HiviewDFX;

namespace OHOS {
namespace {
constexpr int32_t TEST_SAID = 401;
constexpr int32_t TEST_WHITELIST_SA = 1205;
constexpr int32_t TEST_CONTAINER_SA = 0x00010501;
constexpr int32_t TEST_OPENSO_WHITELIST_SA = 4606;
}

void HisyseventAdapterTest::SetUpTestCase() {}

void HisyseventAdapterTest::TearDownTestCase() {}

void HisyseventAdapterTest::SetUp()
{
    ResetHiSysEventCallCount();
}

void HisyseventAdapterTest::TearDown() {}

/**
 * @tc.name: ReportSaLoadDuration001
 * @tc.desc: duration below threshold (199ms) should not report
 */
HWTEST_F(HisyseventAdapterTest, ReportSaLoadDuration001, TestSize.Level3)
{
    ReportSaLoadDuration(TEST_SAID, 1, 199);
    EXPECT_EQ(g_hisyseventCallCount, 0);
}

/**
 * @tc.name: ReportSaLoadDuration002
 * @tc.desc: duration at threshold (200ms) should report
 */
HWTEST_F(HisyseventAdapterTest, ReportSaLoadDuration002, TestSize.Level3)
{
    ReportSaLoadDuration(TEST_SAID, 1, 200);
    EXPECT_EQ(g_hisyseventCallCount, 1);
}

/**
 * @tc.name: ReportSaLoadDuration003
 * @tc.desc: duration above threshold (201ms) should report
 */
HWTEST_F(HisyseventAdapterTest, ReportSaLoadDuration003, TestSize.Level3)
{
    ReportSaLoadDuration(TEST_SAID, 1, 201);
    EXPECT_EQ(g_hisyseventCallCount, 1);
}

/**
 * @tc.name: ReportSaLoadDuration004
 * @tc.desc: duration zero should not report
 */
HWTEST_F(HisyseventAdapterTest, ReportSaLoadDuration004, TestSize.Level3)
{
    ReportSaLoadDuration(TEST_SAID, 1, 0);
    EXPECT_EQ(g_hisyseventCallCount, 0);
}

/**
 * @tc.name: ReportSaLoadDuration005
 * @tc.desc: negative duration should not report
 */
HWTEST_F(HisyseventAdapterTest, ReportSaLoadDuration005, TestSize.Level3)
{
    ReportSaLoadDuration(TEST_SAID, 1, -1);
    EXPECT_EQ(g_hisyseventCallCount, 0);
}

/**
 * @tc.name: ReportSaUnLoadDuration001
 * @tc.desc: duration below threshold (99ms) should not report
 */
HWTEST_F(HisyseventAdapterTest, ReportSaUnLoadDuration001, TestSize.Level3)
{
    ReportSaUnLoadDuration(TEST_SAID, 1, 99);
    EXPECT_EQ(g_hisyseventCallCount, 0);
}

/**
 * @tc.name: ReportSaUnLoadDuration002
 * @tc.desc: duration at threshold (100ms) should report
 */
HWTEST_F(HisyseventAdapterTest, ReportSaUnLoadDuration002, TestSize.Level3)
{
    ReportSaUnLoadDuration(TEST_SAID, 1, 100);
    EXPECT_EQ(g_hisyseventCallCount, 1);
}

/**
 * @tc.name: ReportSaUnLoadDuration003
 * @tc.desc: duration zero should not report
 */
HWTEST_F(HisyseventAdapterTest, ReportSaUnLoadDuration003, TestSize.Level3)
{
    ReportSaUnLoadDuration(TEST_SAID, 1, 0);
    EXPECT_EQ(g_hisyseventCallCount, 0);
}

/**
 * @tc.name: ReportProcessStartDuration001
 * @tc.desc: duration at threshold (500ms, <=) should not report
 */
HWTEST_F(HisyseventAdapterTest, ReportProcessStartDuration001, TestSize.Level3)
{
    ProcessStartDurationInfo info;
    info.duration = 500;
    ReportProcessStartDuration(info);
    EXPECT_EQ(g_hisyseventCallCount, 0);
}

/**
 * @tc.name: ReportProcessStartDuration002
 * @tc.desc: duration above threshold (501ms) should report
 */
HWTEST_F(HisyseventAdapterTest, ReportProcessStartDuration002, TestSize.Level3)
{
    ProcessStartDurationInfo info;
    info.duration = 501;
    ReportProcessStartDuration(info);
    EXPECT_EQ(g_hisyseventCallCount, 1);
}

/**
 * @tc.name: ReportProcessStartDuration003
 * @tc.desc: duration zero should not report
 */
HWTEST_F(HisyseventAdapterTest, ReportProcessStartDuration003, TestSize.Level3)
{
    ProcessStartDurationInfo info;
    info.duration = 0;
    ReportProcessStartDuration(info);
    EXPECT_EQ(g_hisyseventCallCount, 0);
}

/**
 * @tc.name: ReportProcessStopDuration001
 * @tc.desc: duration at threshold (500ms, <=) should not report
 */
HWTEST_F(HisyseventAdapterTest, ReportProcessStopDuration001, TestSize.Level3)
{
    ReportProcessStopDuration("test_process", 1, 1000, 500);
    EXPECT_EQ(g_hisyseventCallCount, 0);
}

/**
 * @tc.name: ReportProcessStopDuration002
 * @tc.desc: duration above threshold (501ms) should report
 */
HWTEST_F(HisyseventAdapterTest, ReportProcessStopDuration002, TestSize.Level3)
{
    ReportProcessStopDuration("test_process", 1, 1000, 501);
    EXPECT_EQ(g_hisyseventCallCount, 1);
}

/**
 * @tc.name: ReportProcessStopDuration003
 * @tc.desc: duration zero should not report
 */
HWTEST_F(HisyseventAdapterTest, ReportProcessStopDuration003, TestSize.Level3)
{
    ReportProcessStopDuration("test_process", 1, 1000, 0);
    EXPECT_EQ(g_hisyseventCallCount, 0);
}

/**
 * @tc.name: ReportProcessStopDuration004
 * @tc.desc: negative duration should not report
 */
HWTEST_F(HisyseventAdapterTest, ReportProcessStopDuration004, TestSize.Level3)
{
    ReportProcessStopDuration("test_process", 1, 1000, -10);
    EXPECT_EQ(g_hisyseventCallCount, 0);
}

/**
 * @tc.name: ReportSaCrash001
 * @tc.desc: crash whitelist SA should not report
 */
HWTEST_F(HisyseventAdapterTest, ReportSaCrash001, TestSize.Level3)
{
    ReportSaCrash(TEST_WHITELIST_SA);
    EXPECT_EQ(g_hisyseventCallCount, 0);
}

/**
 * @tc.name: ReportSaCrash002
 * @tc.desc: container SA range should not report
 */
HWTEST_F(HisyseventAdapterTest, ReportSaCrash002, TestSize.Level3)
{
    ReportSaCrash(TEST_CONTAINER_SA);
    EXPECT_EQ(g_hisyseventCallCount, 0);
}

/**
 * @tc.name: ReportSaCrash003
 * @tc.desc: non-whitelist SA should report
 */
HWTEST_F(HisyseventAdapterTest, ReportSaCrash003, TestSize.Level3)
{
    ReportSaCrash(TEST_SAID);
    EXPECT_EQ(g_hisyseventCallCount, 1);
}

/**
 * @tc.name: ReportAddSystemAbilityFailed001
 * @tc.desc: openso whitelist SA (4606) should not report
 */
HWTEST_F(HisyseventAdapterTest, ReportAddSystemAbilityFailed001, TestSize.Level3)
{
    ReportAddSystemAbilityFailed(TEST_OPENSO_WHITELIST_SA, 1, 1000, "test.so");
    EXPECT_EQ(g_hisyseventCallCount, 0);
}

/**
 * @tc.name: ReportAddSystemAbilityFailed002
 * @tc.desc: non-whitelist SA should report
 */
HWTEST_F(HisyseventAdapterTest, ReportAddSystemAbilityFailed002, TestSize.Level3)
{
    ReportAddSystemAbilityFailed(TEST_SAID, 1, 1000, "test.so");
    EXPECT_EQ(g_hisyseventCallCount, 1);
}

/**
 * @tc.name: ReportSaMainExit001
 * @tc.desc: verify ReportSaMainExit calls HiSysEventWrite
 */
HWTEST_F(HisyseventAdapterTest, ReportSaMainExit001, TestSize.Level3)
{
    ReportSaMainExit("test_reason");
    EXPECT_EQ(g_hisyseventCallCount, 1);
}

/**
 * @tc.name: ReportSaUnLoadFail001
 * @tc.desc: verify ReportSaUnLoadFail calls HiSysEventWrite
 */
HWTEST_F(HisyseventAdapterTest, ReportSaUnLoadFail001, TestSize.Level3)
{
    ReportSaUnLoadFail(TEST_SAID, 1, 1000, "unload_fail_reason");
    EXPECT_EQ(g_hisyseventCallCount, 1);
}

/**
 * @tc.name: ReportSamgrSaLoadFail001
 * @tc.desc: verify ReportSamgrSaLoadFail calls HiSysEventWrite
 */
HWTEST_F(HisyseventAdapterTest, ReportSamgrSaLoadFail001, TestSize.Level3)
{
    ReportSamgrSaLoadFail(TEST_SAID, 1, 1000, "load_fail_reason");
    EXPECT_EQ(g_hisyseventCallCount, 1);
}

/**
 * @tc.name: ReportSamgrSaLoad001
 * @tc.desc: verify ReportSamgrSaLoad calls HiSysEventWrite
 */
HWTEST_F(HisyseventAdapterTest, ReportSamgrSaLoad001, TestSize.Level3)
{
    SamgrSaLoadInfo info;
    info.said = TEST_SAID;
    ReportSamgrSaLoad(info);
    EXPECT_EQ(g_hisyseventCallCount, 1);
}

/**
 * @tc.name: ReportSamgrSaUnload001
 * @tc.desc: verify ReportSamgrSaUnload calls HiSysEventWrite
 */
HWTEST_F(HisyseventAdapterTest, ReportSamgrSaUnload001, TestSize.Level3)
{
    ReportSamgrSaUnload(TEST_SAID, 1, 1000, 1);
    EXPECT_EQ(g_hisyseventCallCount, 1);
}

/**
 * @tc.name: ReportProcessStartFail001
 * @tc.desc: verify ReportProcessStartFail calls HiSysEventWrite
 */
HWTEST_F(HisyseventAdapterTest, ReportProcessStartFail001, TestSize.Level3)
{
    ReportProcessStartFail("test_process", 1, 1000, "start_fail");
    EXPECT_EQ(g_hisyseventCallCount, 1);
}

/**
 * @tc.name: ReportProcessStopFail001
 * @tc.desc: verify ReportProcessStopFail calls HiSysEventWrite
 */
HWTEST_F(HisyseventAdapterTest, ReportProcessStopFail001, TestSize.Level3)
{
    ReportProcessStopFail("test_process", 1, 1000, "stop_fail");
    EXPECT_EQ(g_hisyseventCallCount, 1);
}

/**
 * @tc.name: ReportGetSAFrequency001
 * @tc.desc: verify ReportGetSAFrequency calls HiSysEventWrite
 */
HWTEST_F(HisyseventAdapterTest, ReportGetSAFrequency001, TestSize.Level3)
{
    ReportGetSAFrequency(1000, TEST_SAID, 5);
    EXPECT_EQ(g_hisyseventCallCount, 1);
}

/**
 * @tc.name: WatchDogSendEvent001
 * @tc.desc: verify WatchDogSendEvent calls HiSysEventWrite
 */
HWTEST_F(HisyseventAdapterTest, WatchDogSendEvent001, TestSize.Level3)
{
    WatchDogSendEvent(1, 1000, "watchdog_msg", "SERVICE_BLOCK");
    EXPECT_EQ(g_hisyseventCallCount, 1);
}

/**
 * @tc.name: ReportSaAbnormallyFrozen001
 * @tc.desc: verify ReportSaAbnormallyFrozen calls HiSysEventWrite
 */
HWTEST_F(HisyseventAdapterTest, ReportSaAbnormallyFrozen001, TestSize.Level3)
{
    ReportSaAbnormallyFrozen(TEST_SAID, "test_process", "frozen_reason");
    EXPECT_EQ(g_hisyseventCallCount, 1);
}

/**
 * @tc.name: AppendUserId001
 * @tc.desc: invalid or base user id should keep origin string unchanged
 * @tc.type: FUNC
 */
HWTEST_F(HisyseventAdapterTest, AppendUserId001, TestSize.Level3)
{
    EXPECT_EQ(AppendUserId("origin", -1), "origin");
    EXPECT_EQ(AppendUserId("origin", 0), "origin");
}

/**
 * @tc.name: AppendUserId002
 * @tc.desc: multi-instance user id appends suffix only when multi-instance enabled
 * @tc.type: FUNC
 */
HWTEST_F(HisyseventAdapterTest, AppendUserId002, TestSize.Level3)
{
#ifdef SUPPORT_MULTI_INSTANCE
    EXPECT_EQ(AppendUserId("origin", 100), "origin_userId#100");
#else
    EXPECT_EQ(AppendUserId("origin", 100), "origin");
#endif
}

/**
 * @tc.name: AppendUserId003
 * @tc.desc: empty origin string should be handled correctly
 * @tc.type: FUNC
 */
HWTEST_F(HisyseventAdapterTest, AppendUserId003, TestSize.Level3)
{
#ifdef SUPPORT_MULTI_INSTANCE
    EXPECT_EQ(AppendUserId("", 100), "_userId#100");
    EXPECT_EQ(AppendUserId("", 1), "_userId#1");
#else
    EXPECT_EQ(AppendUserId("", 100), "");
#endif
}

/**
 * @tc.name: ReportSaUnLoadFailWithUserId001
 * @tc.desc: verify ReportSaUnLoadFail with explicit user id still reports
 * @tc.type: FUNC
 */
HWTEST_F(HisyseventAdapterTest, ReportSaUnLoadFailWithUserId001, TestSize.Level3)
{
    ReportSaUnLoadFail(TEST_SAID, 1, 1000, "unload_fail_reason", 100);
    EXPECT_EQ(g_hisyseventCallCount, 1);
}

/**
 * @tc.name: ReportSamgrSaLoadFailWithUserId001
 * @tc.desc: verify ReportSamgrSaLoadFail with explicit user id still reports
 * @tc.type: FUNC
 */
HWTEST_F(HisyseventAdapterTest, ReportSamgrSaLoadFailWithUserId001, TestSize.Level3)
{
    ReportSamgrSaLoadFail(TEST_SAID, 1, 1000, "load_fail_reason", 100);
    EXPECT_EQ(g_hisyseventCallCount, 1);
}

/**
 * @tc.name: ReportSaAbnormallyFrozenWithUserId001
 * @tc.desc: verify ReportSaAbnormallyFrozen with explicit user id still reports
 * @tc.type: FUNC
 */
HWTEST_F(HisyseventAdapterTest, ReportSaAbnormallyFrozenWithUserId001, TestSize.Level3)
{
    ReportSaAbnormallyFrozen(TEST_SAID, "test_process", "frozen_reason", 100);
    EXPECT_EQ(g_hisyseventCallCount, 1);
}

/**
 * @tc.name: ReportSamgrSaLoadWithUserId001
 * @tc.desc: verify ReportSamgrSaLoad with user id in info still reports
 * @tc.type: FUNC
 */
HWTEST_F(HisyseventAdapterTest, ReportSamgrSaLoadWithUserId001, TestSize.Level3)
{
    SamgrSaLoadInfo info;
    info.said = TEST_SAID;
    info.userId = 100;
    ReportSamgrSaLoad(info);
    EXPECT_EQ(g_hisyseventCallCount, 1);
}

} // OHOS
