#ifndef _DATETIME_H
#define _DATETIME_H
//===================================================================================================================================================================
#include <mustbeorganized/Debug.h>
#include <stdbool.h>
#include <stdint.h>

#include "utils/strutils.h"
//===================================================================================================================================================================

// transaction->solarDateTime: 1402/10/10-17:19:04
// transaction->gregorianDateTime: 2023/12/31-17:19:04
//===================================================================================================================================================================
#define DATE_TIME_CLOCKS_PER_SEC  ((uint64_t)1000)
//===================================================================================================================================================================
#define DATE_TIME_EPOC_MINUTE						60
#define DATE_TIME_EPOC_HOUR							3600
#define DATE_TIME_EPOC_DAY							86400
#define DATE_TIME_EPOC_WEEK							604800
#define DATE_TIME_EPOC_MONTH						2629743
#define DATE_TIME_EPOC_YEAR							31556926
//===================================================================================================================================================================
#define DATE_TIME_MINUTES_TO_SECONDS(minutes)		((uint64_t)(minutes			* 		DATE_TIME_EPOC_MINUTE))
#define DATE_TIME_HOURS_TO_SECONDS(hours)			((uint64_t)(hours			* 		DATE_TIME_EPOC_HOUR))
#define DATE_TIME_DAYS_TO_SECONDS(days)				((uint64_t)(days			* 		DATE_TIME_EPOC_DAY))
#define DATE_TIME_WEEKS_TO_SECONDS(weeks)			((uint64_t)(weeks			* 		DATE_TIME_EPOC_WEEK))
#define DATE_TIME_MONTHS_TO_SECONDS(months)			((uint64_t)(months			* 		DATE_TIME_EPOC_MONTH))
#define DATE_TIME_YEARS_TO_SECONDS(years)			((uint64_t)(years			*		DATE_TIME_EPOC_YEAR))
//===================================================================================================================================================================
#define DATE_TIME_CLOCKS_TO_SECONDS(clocks)			(((double)clocks)			/		DATE_TIME_CLOCKS_PER_SEC)
#define DATE_TIME_SECONDS_TO_MINUTES(seconds)		(((double)seconds)			/ 		DATE_TIME_EPOC_MINUTE)
#define DATE_TIME_SECONDS_TO_HOURS(seconds)			(((double)seconds)			/ 		DATE_TIME_EPOC_HOUR)
#define DATE_TIME_SECONDS_TO_DAYS(seconds)			(((double)seconds)			/ 		DATE_TIME_EPOC_DAY)
#define DATE_TIME_SECONDS_TO_WEEKS(seconds)			(((double)seconds)			/ 		DATE_TIME_EPOC_WEEK)
#define DATE_TIME_SECONDS_TO_MONTHS(seconds)		(((double)seconds)			/ 		DATE_TIME_EPOC_MONTH)
#define DATE_TIME_SECONDS_TO_YEARS(seconds)			(((double)seconds)			/ 		DATE_TIME_EPOC_YEAR)
//===================================================================================================================================================================
#define DATE_TIME_ZONE_GMT_TO_LOCAL_TIME(hours, minutes, seconds)				((uint64_t)((hours * DATE_TIME_EPOC_HOUR) + (minutes * DATE_TIME_EPOC_MINUTE) + (seconds)))
//===================================================================================================================================================================
typedef enum {
	WEEK_DAY_MONDAY = 1,
	WEEK_DAY_TUESDAY = 2,
	WEEK_DAY_WEDNESDAY = 3,
	WEEK_DAY_THURSDAY = 4,
	WEEK_DAY_FRIDAY = 5,
	WEEK_DAY_SATURDAY = 6,
	WEEK_DAY_SUNDAY = 7,
} WeekDay;
//===================================================================================================================================================================
typedef struct {
	uint64_t year;
	uint8_t month;
	uint8_t day;
	uint8_t hour;
	uint8_t minute;
	uint8_t second;
	uint8_t weekDay;
} DateTime;
//===============================================================================================================================================
bool dateTime_isValidYear(int64_t year);
bool dateTime_isValidMonth(int8_t month);
bool dateTime_isValidDay(int8_t day);
bool dateTime_isValidHour(int8_t hour);
bool dateTime_isValidMinute(int8_t minute);
bool dateTime_isValidSecond(int8_t second);
bool dateTime_isValidWeekDay(int8_t dayOfWeek);
bool dateTime_isValidDateTime(const DateTime* const thisDateTime);
//===============================================================================================================================================
uint64_t dateTime_toEpoc(const DateTime*const thisDateTime);
//===============================================================================================================================================
void dateTime_setYear(DateTime*const thisDateTime, int64_t year);
int64_t dateTime_getYear(const DateTime* const thisDateTime);
void dateTime_setMonth(DateTime*const thisDateTime, int8_t month);
uint8_t dateTime_getMonth(const DateTime* const thisDateTime);
void dateTime_setDay(DateTime*const thisDateTime, int8_t day);
uint8_t dateTime_getDay(const DateTime* const thisDateTime);
void dateTime_setHour(DateTime*const thisDateTime, int8_t hour);
uint8_t dateTime_getHour(const DateTime* const thisDateTime);
void dateTime_setMinute(DateTime*const thisDateTime, int8_t minute);
uint8_t dateTime_getMinute(const DateTime* const thisDateTime);
void dateTime_setSecond(DateTime*const thisDateTime, int8_t second);
uint8_t dateTime_getSecond(const DateTime* const thisDateTime);
void dateTime_setWeekDay(DateTime*const thisDateTime, int8_t weekDay);
uint8_t dateTime_getWeekDay(const DateTime* const thisDateTime);
int8_t* dateTime_getStringOfWeekDay(DateTime *thisDateTime);
DateTime*const dateTime_dateTime(DateTime*const thisDateTime, int64_t year, int8_t month, int8_t day, int8_t hour, int8_t minute, int8_t second, int8_t weekDay);
//===============================================================================================================================================
int8_t*const dateTime_toString(DateTime* thisDateTime, int8_t*const outputString, size_t outputStringTotalCapacity);
int8_t*const dateTime_toStringInFormatYyyyMmDdHhMmSs(DateTime* thisDateTime, int8_t*const outputString, size_t outputStringTotalCapacity);
DateTime*const dateTime_convertYyMmDdHhMmSsStringToDateTime(DateTime*const outputDateTime, const int8_t*const inputYyMmDdHhMmSsString);
//===============================================================================================================================================
bool dateTime_equal(const DateTime* const thisDateTime, const DateTime* const inputDateTime);
DateTime*const dateTime_copy(DateTime*const thisDateTime, const DateTime* const inputDateTime);
int32_t dateTime_compare(const DateTime*const dateTime1Address, const DateTime*const dateTime2Address);
//===============================================================================================================================================
void dateTime_convertStringShamsiToMiladi(char date[], DateTime* dtPersian);
bool dateTime_isSolarYearLeapOrNot(int inputSolarYear);
int dateTime_getLeftDaysToEndOfSolarYear(DateTime *solarDateTime);
int dateTime_getSpentDaysFromStartOfSolarYear(DateTime *solarDateTime);
void dateTime_copyTimeFromGregorianToPersian(const DateTime *gregorianDateTime, DateTime *persianDateTime);
//===============================================================================================================================================
void dateTime_convertDateFromGregorianToPersian(DateTime *outputPersianDateTime, const DateTime *inputGregorianDateTime);
void dateTime_convertDateFromPersianToGregorian(DateTime* outputGregorianDateTime,const DateTime* inputPersianDateTime);






#endif
