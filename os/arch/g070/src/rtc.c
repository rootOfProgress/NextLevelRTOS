/*
 * STM32G070 rtc - MOCK
 * @todo g070: implement (RM0454 23)
 */
#include "rtc.h"
#include "lang.h"

RTCErrorCode_t RTC_init(void)
{
  return RTC_LSEOscillatorStartupFail;
}

void RTC_setTimeAndDate(UNUSED TimeRepresentation_t* time, UNUSED DateRepresentation_t* date) {}

void RTC_readCurrentTime(TimeRepresentation_t* time)
{
  time->hour = 0;
  time->minute = 0;
  time->second = 0;
  time->reserved = 0;
}

void RTC_readCurrentDate(DateRepresentation_t* date)
{
  date->year = 0;
  date->month = 0;
  date->day = 0;
  date->weekDay = MONDAY;
}

void RTC_readCurrentDateTimeRaw(DateTimeRepresentationRaw_t* dateTime)
{
  dateTime->time = 0;
  dateTime->date = 0;
}
