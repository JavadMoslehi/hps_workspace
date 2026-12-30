/*
 * DateTime.h
 *
 *  Created on: ۳ اکتبر ۲۰۲۳
 *      Author: J.Moslehi
 */

#ifndef INCLUDE_LIBTIME_H_
#define INCLUDE_LIBTIME_H_
//===================================================================================================================================================================
#include <stdio.h>
#include <stdbool.h>
#include <time.h>
#include <math.h>

#include "utils/strutils.h"
//===================================================================================================================================================================
#define TIME_EPOC_MINUTE						60
#define TIME_EPOC_HOUR							3600
#define TIME_EPOC_DAY							86400
#define TIME_EPOC_WEEK							604800
#define TIME_EPOC_MONTH							2629743
#define TIME_EPOC_YEAR							31556926
//===================================================================================================================================================================
#define TIME_MINUTES_TO_SECONDS(minutes)	((time_t)(minutes * TIME_EPOC_MINUTE))
#define TIME_HOURS_TO_SECONDS(hours)		((time_t)(hours * TIME_EPOC_HOUR))
#define TIME_DAYS_TO_SECONDS(days)			((time_t)(days * TIME_EPOC_DAY))
#define TIME_WEEKS_TO_SECONDS(weeks)		((time_t)(weeks * TIME_EPOC_WEEK))
#define TIME_MONTHS_TO_SECONDS(months)		((time_t)(months * TIME_EPOC_MONTH))
#define TIME_YEARS_TO_SECONDS(years)		((time_t)(years * TIME_EPOC_YEAR))
//===================================================================================================================================================================
#define TIME_CLOCKS_TO_SECONDS(clocks)		(((double_t)clocks)/CLOCKS_PER_SEC)
#define TIME_SECONDS_TO_MINUTES(seconds)	(((double_t)seconds) / TIME_EPOC_MINUTE)
#define TIME_SECONDS_TO_HOURS(seconds)		(((double_t)seconds) / TIME_EPOC_HOUR)
#define TIME_SECONDS_TO_DAYS(seconds)		(((double_t)seconds) / TIME_EPOC_DAY)
#define TIME_SECONDS_TO_WEEKS(seconds)		(((double_t)seconds) / TIME_EPOC_WEEK)
#define TIME_SECONDS_TO_MONTHS(seconds)		(((double_t)seconds) / TIME_EPOC_MONTH)
#define TIME_SECONDS_TO_YEARS(seconds)		(((double_t)seconds) / TIME_EPOC_YEAR)
//===================================================================================================================================================================
#define TIME_CONVERT_SECOND_TO_MILISECOND(second)          (((time_t)second)* 1000)
#define TIME_CONVERT_MINUTE_TO_SECOND(minute)              (((time_t)minute) * 60)
#define TIME_CONVERT_HOUR_TO_MINUTE(hour)                  (((time_t)hour) * 60)
#define TIME_CONVERT_DAY_TO_HOUR(day)                      (((time_t)day) * 24)
#define TIME_CONVERT_WEEK_TO_DAY(week)                     (((time_t)week) * 7)
// //month can be 28, 29, 30 or 31 days
// //1 year can be 365 or 366 days
#define TIME_CONVERT_YEAR_TO_MONTH(year)                    (((time_t)year) * 12)
#define TIME_CONVERT_DECADE_TO_YEAR(decade)                 (((time_t)decade) * 10)
#define TIME_CONVERT_CENTURY_TO_YEAR(century)               (((time_t)century) * 100)
#define TIME_CONVERT_MILLENNIUM_TO_YEAR(millennium)         (((time_t)millennium) * 1000)
#define TIME_CONVERT_NANOSECOND_TO_SECOND(nanoSecond)       (((double_t)nanoSecond) / 1000000000)
#define TIME_CONVERT_MILLISECOND_TO_SECOND(milliSecond)     (((double_t)milliSecond) / 100)
#define TIME_CONVERT_HOUR_TO_SECOND(hour)                   (((time_t)hour)*3600)
#define TIME_CONVERT_DAY_TO_SECOND(day)                     (((time_t)day)*86400)
#define TIME_CONVERT_WEEK_TO_SECOND(week)                   (((time_t)week)*604800)
#define TIME_CONVERT_MONTH_TO_SECOND(month)                 (((time_t)month)*2628000)
#define TIME_CONVERT_YEAR_TO_SECOND(year)                   (((time_t)year)*31536000)
#define TIME_CONVERT_DECADE_TO_SECOND(decade)               (((time_t)decade)*315360000)
#define TIME_CONVERT_CENTURY_TO_SECOND(century)             (((time_t)century)*3153600000)
#define TIME_CONVERT_MILLENNIUM_TO_SECOND(millennium)       (((time_t)millennium)*31536000000)
//===================================================================================================================================================================
#define TIME_ZONE_GMT_TO_LOCAL_TIME(hours, minutes, seconds)				((time_t)((hours * TIME_EPOC_HOUR) + (minutes * TIME_EPOC_MINUTE) + (seconds)))
//===================================================================================================================================================================
#define TIME_ZONE_UTC														TIME_ZONE_GMT_TO_LOCAL_TIME(0, 0, 0)//GMT/UTC+0
#define TIME_ZONE_WET														TIME_ZONE_GMT_TO_LOCAL_TIME(0, 0, 0)//GMT/UTC+0
#define TIME_ZONE_GMT														TIME_ZONE_GMT_TO_LOCAL_TIME(0, 0, 0)//GMT/UTC+0
#define TIME_ZONE_AUSTRALIAN_CENTRAL_DAYLIGHT_TIME							TIME_ZONE_GMT_TO_LOCAL_TIME(10, 30, 0)//GMT/UTC+10:30
#define TIME_ZONE_AUSTRALIAN_CENTRAL_STANDARD_TIME							TIME_ZONE_GMT_TO_LOCAL_TIME(9, 30, 0)//GMT/UTC+9:30
#define TIME_ZONE_ATLANTIC_DAYLIGHT_TIME									TIME_ZONE_GMT_TO_LOCAL_TIME(-3, 0, 0)//GMT/UTC−3
#define TIME_ZONE_ATLANTIC_STANDARD_TIME									TIME_ZONE_GMT_TO_LOCAL_TIME(-4, 0, 0)//GMT/UTC−4
#define TIME_ZONE_AUSTRALIAN_EASTERN_DAYLIGHT_TIME							TIME_ZONE_GMT_TO_LOCAL_TIME(11, 0, 0)//GMT/UTC+11
#define TIME_ZONE_AUSTRALIAN_EASTERN_STANDARD_TIME							TIME_ZONE_GMT_TO_LOCAL_TIME(10, 0, 0)//GMT/UTC+10
#define TIME_ZONE_AUSTRALIAN_WESTERN_DAYLIGHT_TIME							TIME_ZONE_GMT_TO_LOCAL_TIME(9, 0, 0)//GMT/UTC+9
#define TIME_ZONE_AUSTRALIAN_WESTERN_STANDARD_TIME							TIME_ZONE_GMT_TO_LOCAL_TIME(8, 0, 0)//GMT/UTC+8
#define TIME_ZONE_AFGHANISTAN_TIME											TIME_ZONE_GMT_TO_LOCAL_TIME(4, 30, 0)//GMT/UTC+4:30
#define TIME_ZONE_ALASKA_DAYLIGHT_TIME										TIME_ZONE_GMT_TO_LOCAL_TIME(-8, 0, 0)//GMT/UTC−8
#define TIME_ZONE_ALASKA_STANDARD_TIME										TIME_ZONE_GMT_TO_LOCAL_TIME(-9, 0, 0)//GMT/UTC−9
#define TIME_ZONE_ARMENIA_TIME												TIME_ZONE_GMT_TO_LOCAL_TIME(4, 0, 0)//GMT+4
#define TIME_ZONE_ARGENTINA_TIME											TIME_ZONE_GMT_TO_LOCAL_TIME(-3, 0, 0)//GMT/UTC−3
#define TIME_ZONE_ARABIA_STANDARD_TIME										TIME_ZONE_GMT_TO_LOCAL_TIME(3, 0, 0)//GMT/UTC+3
#define TIME_ZONE_AZORE_SUMMER_TIME											TIME_ZONE_GMT_TO_LOCAL_TIME(-1, 0, 0)//GMT/UTC−1
#define TIME_ZONE_AZERBAIJAN_TIME											TIME_ZONE_GMT_TO_LOCAL_TIME(4, 0, 0)//GMT/UTC+4
#define TIME_ZONE_BRUNEI_TIME												TIME_ZONE_GMT_TO_LOCAL_TIME(8, 0, 0)//GMT/UTC+8
#define TIME_ZONE_BRITISH_INDIAN_OCEAN_TIME									TIME_ZONE_GMT_TO_LOCAL_TIME(6, 0, 0)//GMT/UTC+6
#define TIME_ZONE_BAKER_ISLAND_TIME											TIME_ZONE_GMT_TO_LOCAL_TIME(-12, 0, 0)//GMT/UTC−12
#define TIME_ZONE_BOLIVIA_TIME												TIME_ZONE_GMT_TO_LOCAL_TIME(-4, 0, 0)//GMT/UTC−4
#define TIME_ZONE_BRASILIA_TIME												TIME_ZONE_GMT_TO_LOCAL_TIME(-3, 0, 0)//GMT/UTC−3
#define TIME_ZONE_BANGLADESH_STANDARD_TIME									TIME_ZONE_GMT_TO_LOCAL_TIME(6, 0, 0)//GMT/UTC+6
#define TIME_ZONE_BRITISH_SUMMER_TIME										TIME_ZONE_GMT_TO_LOCAL_TIME(1, 0, 0)//GMT/UTC+1
#define TIME_ZONE_BHUTAN_TIME												TIME_ZONE_GMT_TO_LOCAL_TIME(6, 0, 0)//GMT/UTC+6
#define TIME_ZONE_CENTRAL_AFRICA_TIME										TIME_ZONE_GMT_TO_LOCAL_TIME(2, 0, 0)//GMT/UTC+2
#define TIME_ZONE_COCOS_ISLAND_TIME											TIME_ZONE_GMT_TO_LOCAL_TIME(6, 30, 0)//GMT/UTC+6:30
#define TIME_ZONE_CENTRAL_DAYLIGHT_TIME										TIME_ZONE_GMT_TO_LOCAL_TIME(-5, 0, 0)//GMT/UTC−5
#define TIME_ZONE_CENTRAL_EUROPEAN_SUMMER_TIME								TIME_ZONE_GMT_TO_LOCAL_TIME(2, 0, 0)//GMT/UTC+2
#define TIME_ZONE_CENTRAL_EUROPEAN_STANDARD_TIME							TIME_ZONE_GMT_TO_LOCAL_TIME(1, 0, 0)//GMT/UTC+1
#define TIME_ZONE_CHATHAM_DAYLIGHT_TIME										TIME_ZONE_GMT_TO_LOCAL_TIME(13, 45, 0)//GMT/UTC+13:45
#define TIME_ZONE_CHATHAM_STANDARD_TIME										TIME_ZONE_GMT_TO_LOCAL_TIME(12, 45, 0)//GMT/UTC+12:45
#define TIME_ZONE_CLIPPERTON_ISLAND_STANDARD_TIME							TIME_ZONE_GMT_TO_LOCAL_TIME(-8, 0, 0)//GMT/UTC−8
#define TIME_ZONE_COOK_ISLAND_TIME											TIME_ZONE_GMT_TO_LOCAL_TIME(-10, 0, 0)//GMT/UTC−10
#define TIME_ZONE_CHILE_SUMMER_TIME											TIME_ZONE_GMT_TO_LOCAL_TIME(-3, 0, 0)//GMT/UTC−3
#define TIME_ZONE_CHILE_STANDARD_TIME										TIME_ZONE_GMT_TO_LOCAL_TIME(-4, 0, 0)//GMT/UTC−4
#define TIME_ZONE_COLOMBIA_TIME												TIME_ZONE_GMT_TO_LOCAL_TIME(-5, 0, 0)//GMT/UTC−5
#define TIME_ZONE_CENTRAL_STANDARD_TIME_NORTH_AMERICA						TIME_ZONE_GMT_TO_LOCAL_TIME(-6, 0, 0)//GMT/UTC−6
#define TIME_ZONE_CHINA_STANDARD_TIME										TIME_ZONE_GMT_TO_LOCAL_TIME(8, 0, 0)//GMT/UTC+8
#define TIME_ZONE_CAPE_VERDE_TIME											TIME_ZONE_GMT_TO_LOCAL_TIME(-1, 0, 0)//GMT/UTC−1
#define TIME_ZONE_CHRISTMAS_ISLAND_TIME										TIME_ZONE_GMT_TO_LOCAL_TIME(7, 0, 0)//GMT/UTC+7
#define TIME_ZONE_CHAMORRO_STANDARD_TIME									TIME_ZONE_GMT_TO_LOCAL_TIME(10, 0, 0)//GMT/UTC+10
#define TIME_ZONE_AIX_SPECIFIC_EQUIVALENT_OF_CENTRAL_EUROPEAN_TIME			TIME_ZONE_GMT_TO_LOCAL_TIME(1, 0, 0)//GMT/UTC+1
#define TIME_ZONE_EASTER_ISLAND_STANDARD_TIME								TIME_ZONE_GMT_TO_LOCAL_TIME(-6, 0, 0)//GMT/UTC−6
#define TIME_ZONE_EAST_AFRICA_TIME											TIME_ZONE_GMT_TO_LOCAL_TIME(3, 0, 0)//GMT/UTC+3
#define TIME_ZONE_EASTERN_CARIBBEAN_TIME									TIME_ZONE_GMT_TO_LOCAL_TIME(-4, 0, 0)//GMT/UTC−4
#define TIME_ZONE_ECUADOR_TIME												TIME_ZONE_GMT_TO_LOCAL_TIME(-5, 0, 0)//GMT/UTC−5
#define TIME_ZONE_EASTERN_DAYLIGHT_TIME_NORTH_AMERICA						TIME_ZONE_GMT_TO_LOCAL_TIME(-4, 0, 0)//GMT/UTC−4
#define TIME_ZONE_EASTERN_EUROPEAN_TIME										TIME_ZONE_GMT_TO_LOCAL_TIME(2, 0, 0)//GMT/UTC+2
#define TIME_ZONE_EASTERN_EUROPEAN_SUMMER_TIME								TIME_ZONE_GMT_TO_LOCAL_TIME(3, 0, 0)//GMT/UTC+3
#define TIME_ZONE_EASTERN_STANDARD_TIME_NORTH_AMERICA						TIME_ZONE_GMT_TO_LOCAL_TIME(-5, 0, 0)//GMT/UTC−5
#define TIME_ZONE_FIJI_STANDARD_TIME										TIME_ZONE_GMT_TO_LOCAL_TIME(12, 0, 0)//GMT/UTC+12
#define TIME_ZONE_FALKLAND_ISLANDS_TIME										TIME_ZONE_GMT_TO_LOCAL_TIME(-3, 0, 0)//GMT/UTC−3
#define TIME_ZONE_GALAPAGGOS_TIME											TIME_ZONE_GMT_TO_LOCAL_TIME(-6, 0, 0)//GMT/UTC−6
#define TIME_ZONE_GEORGIA_STANDARD_TIME										TIME_ZONE_GMT_TO_LOCAL_TIME(4, 0, 0)//GMT/UTC+4
#define TIME_ZONE_FRENCH_GUIANA_TIME										TIME_ZONE_GMT_TO_LOCAL_TIME(-3, 0, 0)//GMT/UTC−3
#define TIME_ZONE_GILBERT_ISLAND_TIME										TIME_ZONE_GMT_TO_LOCAL_TIME(12, 0, 0)//GMT/UTC+12
#define TIME_ZONE_GAMBIER_ISLAND_TIME										TIME_ZONE_GMT_TO_LOCAL_TIME(-9, 0, 0)//GMT/UTC−9
#define TIME_ZONE_SOUTH_GEORGIA_AND_THE_SOUTH_SANDWICH_ISLAND				TIME_ZONE_GMT_TO_LOCAL_TIME(-2, 0, 0)//GMT/UTC−2
#define TIME_ZONE_GULF_STANDARD_TIME										TIME_ZONE_GMT_TO_LOCAL_TIME(4, 0, 0)//GMT/UTC+4
#define TIME_ZONE_GUYANA_TIME												TIME_ZONE_GMT_TO_LOCAL_TIME(-4, 0, 0)//GMT/UTC−4
#define TIME_ZONE_HEURE_AVANCEE_D_EUROPE_CENTRALE_FRENCH_FOR_CEST			TIME_ZONE_GMT_TO_LOCAL_TIME(2, 0, 0)//GMT/UTC+2
#define TIME_ZONE_HAWAII_ALEUTIAN_STANDARD_TIME								TIME_ZONE_GMT_TO_LOCAL_TIME(-10, 0, 0)//GMT/UTC−10
#define TIME_ZONE_HAWAII_ALEUTIAN_DAYLIGHT_TIME								TIME_ZONE_GMT_TO_LOCAL_TIME(-9, 0, 0)//GMT/UTC−9
#define TIME_ZONE_HONG_KONG_TIME											TIME_ZONE_GMT_TO_LOCAL_TIME(8, 0, 0)//GMT/UTC+8
#define TIME_ZONE_HEARD_AND_MACDONALD_ISLANDS_TIME							TIME_ZONE_GMT_TO_LOCAL_TIME(5, 0, 0)//GMT/UTC+5
#define TIME_ZONE_HAWAII_STANDARD_TIME										TIME_ZONE_GMT_TO_LOCAL_TIME(-10, 0, 0)//GMT/UTC−10
#define TIME_ZONE_INDOCHINA_TIME											TIME_ZONE_GMT_TO_LOCAL_TIME(7, 0, 0)//GMT/UTC+7
#define TIME_ZONE_ISRAEL_DAYLIGHT_TIME										TIME_ZONE_GMT_TO_LOCAL_TIME(3, 0, 0)//GMT/UTC+3
#define TIME_ZONE_IRKUTSK_TIME												TIME_ZONE_GMT_TO_LOCAL_TIME(8, 0, 0)//GMT/UTC+8
#define TIME_ZONE_IRAN_STANDARD_TIME										TIME_ZONE_GMT_TO_LOCAL_TIME(3, 30, 0)//GMT/UTC+3:30
#define TIME_ZONE_INDIA_STANDARD_TIME										TIME_ZONE_GMT_TO_LOCAL_TIME(5, 30, 0)//GMT/UTC+5:30
#define TIME_ZONE_IRISH_SUMMER_TIME											TIME_ZONE_GMT_TO_LOCAL_TIME(1, 0, 0)//GMT/UTC+1
#define TIME_ZONE_ISRAEL_STANDARD_TIME										TIME_ZONE_GMT_TO_LOCAL_TIME(2, 0, 0)//GMT/UTC+2
#define TIME_ZONE_JAPAN_STANDARD_TIME										TIME_ZONE_GMT_TO_LOCAL_TIME(9, 0, 0)//GMT/UTC+9
#define TIME_ZONE_KRASNOYARSK_TIME_RUSSIA_TIME_ZONE_6						TIME_ZONE_GMT_TO_LOCAL_TIME(7, 0, 0)//GMT/UTC+7
#define TIME_ZONE_KOREA_STANDARD_TIME										TIME_ZONE_GMT_TO_LOCAL_TIME(9, 0, 0)//GMT/UTC+9
#define TIME_ZONE_LORD_HOWE_STANDARD_TIME									TIME_ZONE_GMT_TO_LOCAL_TIME(10, 30, 0)//GMT/UTC+10:30
#define TIME_ZONE_LINE_ISLANDS_TIME											TIME_ZONE_GMT_TO_LOCAL_TIME(14, 0, 0)//GMT/UTC+14
#define TIME_ZONE_MAGADAN_TIME_RUSSIA_TIME_ZONE_10							TIME_ZONE_GMT_TO_LOCAL_TIME(11, 0, 0)//GMT/UTC+11
#define TIME_ZONE_MOUNTAIN_DAYLIGHT_TIME_NORTH_AMERICA						TIME_ZONE_GMT_TO_LOCAL_TIME(-6, 0, 0)//GMT/UTC−6
#define TIME_ZONE_MIDDLE_EUROPEAN_TIME										TIME_ZONE_GMT_TO_LOCAL_TIME(1, 0, 0)//GMT/UTC+1
#define TIME_ZONE_MIDDLE_EUROPEAN_SAVING_TIME								TIME_ZONE_GMT_TO_LOCAL_TIME(2, 0, 0)//GMT/UTC+2
#define TIME_ZONE_MARQUESAS_ISLANDS_TIME									TIME_ZONE_GMT_TO_LOCAL_TIME(-9, 30, 0)//GMT/UTC−9:30
#define TIME_ZONE_MOSCOW_STANDARD_TIME_RUSSIA_TIME_ZONE_2					TIME_ZONE_GMT_TO_LOCAL_TIME(3, 0, 0)//GMT/UTC+3
#define TIME_ZONE_MALAYSIA_STANDARD_TIME									TIME_ZONE_GMT_TO_LOCAL_TIME(8, 0, 0)//GMT/UTC+8
#define TIME_ZONE_MOUNTAIN_STANDARD_TIME_NORTH_AMERICA						TIME_ZONE_GMT_TO_LOCAL_TIME(-7, 0, 0)//GMT/UTC−7
#define TIME_ZONE_MYANMAR_STANDARD_TIME										TIME_ZONE_GMT_TO_LOCAL_TIME(6, 30, 0)//GMT/UTC+6:30
#define TIME_ZONE_MAURITIUS_TIME											TIME_ZONE_GMT_TO_LOCAL_TIME(4, 0, 0)//GMT/UTC+4
#define TIME_ZONE_MALAYSIAN_TIME											TIME_ZONE_GMT_TO_LOCAL_TIME(8, 0, 0)//GMT/UTC+8
#define TIME_ZONE_NORFOLK_TIME												TIME_ZONE_GMT_TO_LOCAL_TIME(11, 30, 0)//GMT/UTC+11:30
#define TIME_ZONE_NEPAL_TIME												TIME_ZONE_GMT_TO_LOCAL_TIME(5, 45, 0)//GMT/UTC+5:45
#define TIME_ZONE_NEWFOUNDLAND_STANDARD_TIME								TIME_ZONE_GMT_TO_LOCAL_TIME(-3, 30, 0)//GMT/UTC−3:30
#define TIME_ZONE_NEWFOUNDLAND_DAYLIGHT_TIME								TIME_ZONE_GMT_TO_LOCAL_TIME(-2, 30, 0)//GMT/UTC−2:30
#define TIME_ZONE_NEWZEALAND_DAYLIGHT_TIME									TIME_ZONE_GMT_TO_LOCAL_TIME(13, 0, 0)//GMT/UTC+13
#define TIME_ZONE_NEWZEALAND_STANDARD_TIME									TIME_ZONE_GMT_TO_LOCAL_TIME(12, 0, 0)//GMT/UTC+12
#define TIME_ZONE_OMSK_TIME_RUSSIA_ZONE5									TIME_ZONE_GMT_TO_LOCAL_TIME(6, 0, 0)//GMT/UTC+6
#define TIME_ZONE_PACIFIC_DAYLIGHT_TIME_NORTH_AMERICA						TIME_ZONE_GMT_TO_LOCAL_TIME(-7, 0, 0)//GMT/UTC−7
#define TIME_ZONE_KAMCHATKA_TIME_RUSIIA_TIME_ZONE11							TIME_ZONE_GMT_TO_LOCAL_TIME(12, 0, 0)//GMT/UTC+12
#define TIME_ZONE_PHOENIX_TIME												TIME_ZONE_GMT_TO_LOCAL_TIME(13, 0, 0)//GMT/UTC+13
#define TIME_ZONE_PAKISTAN_STANDARD_TIME									TIME_ZONE_GMT_TO_LOCAL_TIME(5, 0, 0)//GMT/UTC+5
#define TIME_ZONE_PACIFIC_STANDARD_TIME_NORTH_AMERICA						TIME_ZONE_GMT_TO_LOCAL_TIME(-8, 0, 0)//GMT/UTC−8
#define TIME_ZONE_PHILIPPIENES_STANDARD_TIME								TIME_ZONE_GMT_TO_LOCAL_TIME(8, 0, 0)//GMT/UTC+8
#define TIME_ZONE_RENION_TIME												TIME_ZONE_GMT_TO_LOCAL_TIME(4, 0, 0)//GMT/UTC+4
#define TIME_ZONE_SAMARA_TIME_RUSSIA_TIME_ZONE_3							TIME_ZONE_GMT_TO_LOCAL_TIME(4, 0, 0)//GMT/UTC+4
#define TIME_ZONE_SOUTH_AFRICAN_STANDARD_TIME								TIME_ZONE_GMT_TO_LOCAL_TIME(2, 0, 0)//GMT/UTC+2
#define TIME_ZONE_SOLOMON_ISLANDS_TIME										TIME_ZONE_GMT_TO_LOCAL_TIME(11, 0, 0)//GMT/UTC+11
#define TIME_ZONE_SEYCHELLES_TIME											TIME_ZONE_GMT_TO_LOCAL_TIME(4, 0, 0)//GMT/UTC+4
#define TIME_ZONE_SRI_LANKA_TIME											TIME_ZONE_GMT_TO_LOCAL_TIME(5, 30, 0)//GMT/UTC+5:30
#define TIME_ZONE_SINGAPORE_TIME											TIME_ZONE_GMT_TO_LOCAL_TIME(8, 0, 0)//GMT/UTC+8
#define TIME_ZONE_SAMOA_STANDARD_TIME										TIME_ZONE_GMT_TO_LOCAL_TIME(-11, 0, 0)//GMT−11
#define TIME_ZONE_SINGAPORE_STANDARD_TIME									TIME_ZONE_GMT_TO_LOCAL_TIME(8, 0, 0)//GMT/UTC+8
#define TIME_ZONE_TAHITI_TIME												TIME_ZONE_GMT_TO_LOCAL_TIME(-10, 0, 0)//GMT/UTC−10
#define TIME_ZONE_THAILAND_STANDARD_TIME									TIME_ZONE_GMT_TO_LOCAL_TIME(7, 0, 0)//GMT/UTC+7
#define TIME_ZONE_URUGUARY_SUMMER_TIME										TIME_ZONE_GMT_TO_LOCAL_TIME(-2, 0, 0)//GMT/UTC−2
#define TIME_ZONE_URUGUARY_STANDARD_TIME									TIME_ZONE_GMT_TO_LOCAL_TIME(-3, 0, 0)//GMT/UTC−3
#define TIME_ZONE_VENEZUELA_STANDARD_TIME									TIME_ZONE_GMT_TO_LOCAL_TIME(-4, 0, 0)//GMT/UTC−4
#define TIME_ZONE_VLADIVOSTOK_TIME_RUSSIA_TIME_ZONE_9						TIME_ZONE_GMT_TO_LOCAL_TIME(10, 0, 0)//GMT/UTC+10
#define TIME_ZONE_WEST_AFRICA_TIME											TIME_ZONE_GMT_TO_LOCAL_TIME(1, 0, 0)//GMT/UTC+1
#define TIME_ZONE_WESTERN_EUROPEAN_SUMMER_TIME								TIME_ZONE_GMT_TO_LOCAL_TIME(1, 0, 0)//GMT/UTC+1
#define TIME_ZONE_WESTERN_EUROPEAN_STANDARD_TIME							TIME_ZONE_GMT_TO_LOCAL_TIME(0, 0, 0)//GMT/UTC+0
#define TIME_ZONE_YAKUTSK_TIME_RUSSIA_TIME_ZONE_8							TIME_ZONE_GMT_TO_LOCAL_TIME(9, 0, 0)//GMT/UTC+9
#define TIME_ZONE_YEKTERINBURG_TIME_RUSSIA_TIME_ZONE_4						TIME_ZONE_GMT_TO_LOCAL_TIME(5, 0, 0)//GMT/UTC+5
//===================================================================================================================================================================
typedef struct tm Time;
//===================================================================================================================================================================
typedef enum {
    TIME_DAY_OF_WEEK_SUNDAY  = 0,
    TIME_DAY_OF_WEEK_MONDAY = 1,
    TIME_DAY_OF_WEEK_TUESDAY = 2,
    TIME_DAY_OF_WEEK_WEDNESDAY = 3,
    TIME_DAY_OF_WEEK_THURSDAY = 4,
    TIME_DAY_OF_WEEK_FRIDAY = 5,
    TIME_DAY_OF_WEEK_SATURDAY = 6,
} TimeDayOfWeek;
//===================================================================================================================================================================
bool time_isValidYear(int year);
bool time_isValidMonth(int month);
bool time_isValidDayOfYear(int daysOfYear);
bool time_isValidDayOfMonth(int daysOfMonth);
bool time_isValidDayOfWeek(int daysOfWeek);
bool time_isValidDaylightSavingsTime(int daylightSavingsTime);
bool time_isValidHour(int hour) ;
bool time_isValidMinute(int minute) ;
bool time_isValidSecond(int second);
//===================================================================================================================================================================
void time_setYear(Time* thisTime, int year);
void time_setMonth(Time* thisTime, int month);
void time_setDayOfYear(Time* thisTime, int dayOfYear);
void time_setDayOfMonth(Time* thisTime, int dayOfMonth);
void time_setDayOfWeek(Time* thisTime, int dayOfWeek);
void time_setDaylightSavingsTime(Time* thisTime, int daylightSavingsTime);
void time_setHour(Time* thisTime, int hour);
void time_setMinute(Time* thisTime, int minute) ;
void time_setSecond(Time* thisTime, int second);
//===================================================================================================================================================================
int time_getYear(Time* thisTime);
int time_getMonth(Time* thisTime);
int time_getDayOfYear(Time* thisTime);
int time_getDayOfMonth(Time* thisTime);
int time_getDayOfWeek(Time* thisTime) ;
int time_getDaylightSavingsTime(Time* thisTime);
int time_getHour(Time* thisTime) ;
int time_getMinute(Time* thisTime);
int time_getSecond(Time* thisTime);
//==============================================================================================================================================================
clock_t time_clock();
time_t time_epoc(time_t* thisEpocTime);
Time* time_epocToTime(time_t* localTimeEpoc);
//==============================================================================================================================================================
Time* time_time1();
Time* time_time2(Time*thisTime, int year, int month, int dayOfYear, int dayOfMonth, int dayOfWeek, int daylightSavingsTime, int hour, int minute, int second);
//==============================================================================================================================================================
uint8_t* time_toString(Time*thisTime, uint8_t* outputString, size_t outputStringTotalCapacity);
uint8_t* time_toStringInFormatYyyyMmDdHhMmSs(Time*thisTime, uint8_t* outputString, size_t outputStringTotalCapacity);
char* time_epocToString(const time_t*const thisEpocTime);
char* time_timeToString(const Time*const thisTime);
//==============================================================================================================================================================
time_t time_timeToEpoc(Time* thisTime);
double_t time_diffrence(time_t end, time_t beginning);
Time*time_epocToGmt(time_t* time);
time_t time_gmtToLocalEpoc(Time*thisGmtTime, time_t timeZoneEpoc);
time_t time_convertEpocTimeToEpocTimeZone(time_t* thisLocalTimeEpoc, time_t destinationGmtTimeZone);
Time* time_convertEpocTimeToTimeZone(time_t* thisTimeEpoc, time_t destinationGmtTimeZone);
Time* time_convertTimeToTimeZone(Time* thisTime, time_t destinationGmtTimeZone);
//==============================================================================================================================================================

#endif /* INCLUDE_LIBTIME_H_ */
