/*
 * libTimeTest.c
 *
 *  Created on: ۳ اکتبر ۲۰۲۳
 *      Author: J.Moslehi
 */
#include <mustbeorganized/libTimeTest.h>
#include "utils/uint8array.h"
void time_clock_test() {
	clock_t t1 = time_clock();
	size_t var;
	for (var = 0; var < 50000000; ++var);
	clock_t t2 = time_clock();
	clock_t differenceTime = t2 - t1;
	fprintf (stdout, "It took me %ld clicks (%lf seconds).\n",differenceTime, TIME_CLOCKS_TO_SECONDS(differenceTime));
}
void time_getLocalTimeEpoc_test() {
	time_t seconds = time_epoc(NULL);
	printf("%lld Seconds since January 1, 1970\n", seconds);
	printf("%lld Minutes since January 1, 1970\n", seconds/60);
	printf("%lld Hours since January 1, 1970\n", seconds/3600);
	printf("%lld Days since January 1, 1970\n", seconds/(3600 * 24));
	printf("%lld Weeks since January 1, 1970\n", seconds/(3600 * 24 * 7));
	printf("%lld Month since January 1, 1970\n", seconds/(2629743));
	printf("%lld Years since January 1, 1970\n", seconds/(31556926));
}

void time_describe(Time* time) {
	fprintf(stdout, "Years since 1900: %d\n", time->tm_year);
	fprintf(stdout, "Months since January (0-11): %d\n", time->tm_mon);
	fprintf(stdout, "Day of the month (0-31): %d\n", time->tm_mday);
	fprintf(stdout, "Days since January 1 (0-365): %d\n", time->tm_yday);
	fprintf(stdout, "Days since Sunday (0-6): %d\n", time->tm_wday);
	fprintf(stdout, "Daylight Savings Time flag (greater than zero value means DST is in effect; zero means not in effect; negative means information not available): %s\n", string_boolalpha(time->tm_isdst));
	fprintf(stdout, "Hours after midnight (0-23): %d\n", time->tm_hour);
	fprintf(stdout, "Minutes after the hour (0-59): %d\n", time->tm_min);
	fprintf(stdout, "Seconds after the minute (0-59): %d\n", time->tm_sec);
}
void time_getLocalTime_test() {	
	time_t epoc = time_epoc(NULL);
	Time* time = time_epocToTime(&epoc);
	time_describe(time);
}
void time_localTimeToString_test() {
	time_t epocTime =time_epoc(NULL);
	Time* time = time_epocToTime(&epocTime);
	fprintf(stdout, "time: %s", time_timeToString(time));
}
void time_localTimeEpocToString_test() {
	time_t epocTime = time_epoc(NULL);
	fprintf(stdout, "time: %s", time_epocToString(&epocTime));
}
void time_makeTime_test() {
	time_t epocTime1 = time_epoc(NULL);
	fprintf(stdout, "epocTime1: %lld\n", epocTime1);
	Time *time = time_epocToTime(&epocTime1);
	time_t epocTime2 = time_timeToEpoc(time);
	fprintf(stdout, "epocTime2: %lld\n", epocTime2);
}
void time_diffrenceEpocTime_test() {
	time_t epocTime1 = time_epoc(NULL);
	fprintf(stdout, "epocTime1: %lld\n", epocTime1);
	time_t epocTime2 = epocTime1 + TIME_EPOC_MINUTE;
	fprintf(stdout, "epocTime2: %lld\n", epocTime2);
	double_t seconds = difftime(epocTime2, epocTime1);
	printf ("%.lf seconds since new year in the current timezone.\n", seconds);
}

void time_convertLocalTimeEpocToGmtTime_test() {
	  time_t localTimeEpoc = time_epoc(NULL);
	  fprintf(stdout, "localTimeEpoc: %s", time_epocToString(&localTimeEpoc));
	  Time* afghanistanTime = time_convertEpocTimeToTimeZone(&localTimeEpoc, TIME_ZONE_AFGHANISTAN_TIME);
	  fprintf(stdout, "localTimeEpoc: %s", time_timeToString(afghanistanTime));
}

void time_convertTimeToTimeZone_test() {
	Time* localTime = time_time1();
	fprintf(stdout, "localTime: %s", time_timeToString(localTime));

	Time* armeniaTime = time_convertTimeToTimeZone(localTime, TIME_ZONE_ARMENIA_TIME);
	fprintf(stdout, "armeniaTime: %s\n", time_timeToString(armeniaTime));
}
void time_toString_test() {
	Time* time = time_time1();
	uint8_t string[200] = { 0 };
	time_toString(time, string, ARRAY_LENGTH(string));
	fprintf(stdout, "string: %s\n", string);
}

void time_timeToEpoc_test() {
	Time* time = time_time1();
	uint8_t string[200] = { 0 };


	time_toString(time, string, ARRAY_LENGTH(string));
	fprintf(stdout, "string: %s\n", string);

	time_setDayOfYear(time, 0);
	time_setDayOfWeek(time, TIME_DAY_OF_WEEK_FRIDAY);
	time_setDaylightSavingsTime(time, true);
	time_setSecond(time, 50);
	time_toString(time, string, ARRAY_LENGTH(string));
	fprintf(stdout, "string: %s\n", string);

	time_timeToEpoc(time);
	time_toString(time, string, ARRAY_LENGTH(string));
	fprintf(stdout, "string: %s\n", string);
}


