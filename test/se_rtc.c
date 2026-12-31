#include "global.h"
#include "rtc.h"
#include "test/test.h"

TEST("SE RTC: invalid calendar samples do not index the month table")
{
    EXPECT_EQ(ConvertDateToDayCount(0, 1, 1), 1);
    EXPECT_EQ(ConvertDateToDayCount(0, 2, 29), 60);
    EXPECT_EQ(ConvertDateToDayCount(1, 3, 1), 426);
    EXPECT_EQ(ConvertDateToDayCount(26, 0, 15), 1);
    EXPECT_EQ(ConvertDateToDayCount(26, 13, 1), 1);
    EXPECT_EQ(ConvertDateToDayCount(26, 2, 29), 1);
    EXPECT_EQ(ConvertDateToDayCount(255, 12, 31), 1);
}

TEST("SE RTC: zero dates and out-of-range time values are rejected")
{
    struct SiiRtcInfo rtc = {
        .year = 0x26, .month = 0x12, .day = 0x31,
        .hour = 0x23, .minute = 0x59, .second = 0x59,
        .status = SIIRTCINFO_24HOUR,
    };

    if (OW_USE_FAKE_RTC)
        return;

    EXPECT_EQ(RtcCheckInfo(&rtc), 0);
    rtc.month = 0;
    EXPECT(RtcCheckInfo(&rtc) & RTC_ERR_INVALID_MONTH);
    rtc.month = 0x13;
    EXPECT(RtcCheckInfo(&rtc) & RTC_ERR_INVALID_MONTH);
    rtc.month = 0x12;
    rtc.day = 0;
    EXPECT(RtcCheckInfo(&rtc) & RTC_ERR_INVALID_DAY);
    rtc.day = 0x31;
    rtc.hour = 0x24;
    rtc.minute = 0x60;
    rtc.second = 0x60;
    EXPECT_EQ(RtcCheckInfo(&rtc), RTC_ERR_INVALID_HOUR | RTC_ERR_INVALID_MINUTE | RTC_ERR_INVALID_SECOND);
}
