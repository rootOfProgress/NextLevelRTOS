#ifndef RTC_H
#define RTC_H

#include "util/timeFormats.h"

// RM0454 Table 5: RTC 0x4000 2800
// @todo g070: hal not implemented yet, see src/rtc.c (mocked)
enum
{
  RTCBaseAdress = 0x40002800
};

typedef enum RTCErrorCode
{
  RTC_LSEOscillatorStartupFail = 0,
  RTC_EnumMax,
  RTC_NoError = RTC_EnumMax
} RTCErrorCode_t;

RTCErrorCode_t RTC_init(void);
void RTC_setTimeAndDate(TimeRepresentation_t* time, DateRepresentation_t* date);
void RTC_readCurrentTime(TimeRepresentation_t* time);
void RTC_readCurrentDate(DateRepresentation_t* date);
void RTC_readCurrentDateTimeRaw(DateTimeRepresentationRaw_t* dateTime);
void RTC_collectConvertedDateTime(void);
#endif
