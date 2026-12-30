/*
 * DateTime.c
 *
 *  Created on: ۳ اکتبر ۲۰۲۳
 *      Author: J.Moslehi
 */

#include <mustbeorganized/libTime.h>
//===================================================================================================================================================================
bool time_isValidYear(int year) {
	return ((bool)(year >= 0));
}
bool time_isValidMonth(int month) {
	return ((bool)(0 <= month) && (month <= 11));
}
bool time_isValidDayOfYear(int daysOfYear) {
	// If day of the year, tm_yday is 0-365, is not used for calculation, its validity is optional
	return ((bool)((0 <= daysOfYear) && (daysOfYear <= 365)));
}
bool time_isValidDayOfMonth(int daysOfMonth) {
	return ((bool)((1 <= daysOfMonth) && (daysOfMonth <= 31)));
}
bool time_isValidDayOfWeek(int daysOfWeek) {
	// If weekday, tm_wday is 0-6, is not used for calculation, its validity is optional
	return ((bool)((0 <= daysOfWeek) && (daysOfWeek <= 6)));
}
bool time_isValidDaylightSavingsTime(int daylightSavingsTime) {
	//The Daylight Saving Time flag (tm_isdst) is greater than zero if Daylight Saving Time is in effect, zero if Daylight Saving Time is not in effect, and less than zero if the information is not available.
	return ((bool)(daylightSavingsTime > 0));
}
bool time_isValidHour(int hour) {
	return ((bool)((0 <= hour) && (hour <= 23)));
}
bool time_isValidMinute(int minute) {
	return ((bool)((0 <= minute) && (minute <= 59)));
}
bool time_isValidSecond(int second) {
	//tm_sec is generally 0-59. The extra range is to accommodate for leap seconds in certain systems.
	return ((bool)((0 <= second) && (second <= 61)));
}

//===================================================================================================================================================================
void time_setYear(Time* thisTime, int year) {
	(thisTime && time_isValidYear(year)) ?(	thisTime->tm_year = year - 1900):(false);
}
void time_setMonth(Time* thisTime, int month) {
	 (thisTime && time_isValidMonth(month)) ?(thisTime->tm_mon = month):(false);
}
void time_setDayOfYear(Time* thisTime, int dayOfYear) {
	(thisTime && time_isValidDayOfYear(dayOfYear)) ?(thisTime->tm_yday = dayOfYear):(false);
}
void time_setDayOfMonth(Time* thisTime, int dayOfMonth) {
	(thisTime && time_isValidDayOfMonth(dayOfMonth)) ?	(thisTime->tm_mday = dayOfMonth):(false);
}
void time_setDayOfWeek(Time* thisTime, int dayOfWeek) {
	 (thisTime && time_isValidDayOfWeek(dayOfWeek)) ?(thisTime->tm_wday = dayOfWeek):(false);
}
void time_setDaylightSavingsTime(Time* thisTime, int daylightSavingsTime) {
	(thisTime && time_isValidDaylightSavingsTime(daylightSavingsTime)) ?(		thisTime->tm_isdst = daylightSavingsTime):(false);
}
void time_setHour(Time* thisTime, int hour) {
	(thisTime && time_isValidHour(hour)) ?	(thisTime->tm_hour = hour):(false);
}
void time_setMinute(Time* thisTime, int minute) {
	(thisTime && time_isValidMinute(minute)) ?(	thisTime->tm_min = minute):(false);
}
void time_setSecond(Time* thisTime, int second) {
	(thisTime && time_isValidSecond(second)) ? (thisTime->tm_sec = second) : (false);
}
//===================================================================================================================================================================
int time_getYear(Time* thisTime) {
	return (thisTime ? (thisTime->tm_year + 1900): -1);

}
int time_getMonth(Time* thisTime) {
	return (thisTime ? thisTime->tm_mon : -1);
}
int time_getDayOfYear(Time* thisTime) {
	return (thisTime ? thisTime->tm_yday : -1);
}
int time_getDayOfMonth(Time* thisTime) {
	return (thisTime ? thisTime->tm_mday : -1);
}
int time_getDayOfWeek(Time* thisTime) {
	return (thisTime ? thisTime->tm_wday : -1);

}
int time_getDaylightSavingsTime(Time* thisTime) {
	return (thisTime ? thisTime->tm_isdst : -1);

}
int time_getHour(Time* thisTime) {
	return (thisTime ? thisTime->tm_hour : -1);
}
int time_getMinute(Time* thisTime) {
	return (thisTime ? thisTime->tm_min : -1);
}
int time_getSecond(Time* thisTime) {
	return (thisTime ? thisTime->tm_sec : -1);
}
//==============================================================================================================================================================
clock_t time_clock() {
	return clock();
}
time_t time_epoc(time_t* thisEpocTime) {
	return time(thisEpocTime);
}
Time* time_epocToTime(time_t* localTimeEpoc) {
	if (!localTimeEpoc) {
		return NULL;
	}
	return localtime(localTimeEpoc);;
}
//==============================================================================================================================================================
Time* time_time1() {
	time_t epocTime = time_epoc(NULL);
	return time_epocToTime(&epocTime);
}
Time* time_time2(Time*thisTime, int year, int month, int dayOfYear, int dayOfMonth, int dayOfWeek, int daylightSavingsTime, int hour, int minute, int second) {
	if (!thisTime) {
		return NULL;
	}
	// If day of the week, tm_wday is 0-6, is not used for calculation, its validity is optional
    // If day of the year, tm_yday is 0-365, is not used for calculation, its validity is optional
	// same as for Daylight Savings Time
	if(
		time_isValidYear(year) &&
		time_isValidMonth(month) &&
		//time_isValidDayOfYear(dayOfYear) &&
		time_isValidDayOfMonth(dayOfMonth) &&
		//time_isValidDayOfWeek(dayOfWeek) &&
		//time_isValidDaylightSavingsTime(daylightSavingsTime) &&
		time_isValidHour(hour) &&
		time_isValidMinute(minute) &&
		time_isValidSecond(second)
	) {
		time_setYear(thisTime,year);
		time_setMonth(thisTime,month);
		time_setDayOfYear(thisTime,dayOfYear);
		time_setDayOfMonth(thisTime,dayOfMonth);
		time_setDayOfWeek(thisTime,dayOfWeek);
		time_setDaylightSavingsTime(thisTime,daylightSavingsTime);
		time_setHour(thisTime,hour);
		time_setMinute(thisTime,minute);
		time_setSecond(thisTime,second);

		time_timeToEpoc(thisTime);
	}
	return thisTime;
}
//==============================================================================================================================================================
uint8_t* time_toString(Time*thisTime, uint8_t* outputString, size_t outputStringTotalCapacity) {
	if  (!thisTime)  {
		return NULL;
	}
	if (!outputString) {
		return NULL;
	}
	if ((int64_t)outputStringTotalCapacity <= 0) {
		return outputString;
	}
	
	if ((outputStringTotalCapacity - 1) >= ((148 - 18) - (10 + 2 + 3 + 2 + 1 + 7 + 2 + 2 + 2))) {
		//---------------------------------------------------------------------------------------------------------------------------------------------------------------
		uint8_t daylightSavingsTimeStaus[10 + 1] = {0};
		int value = time_getDaylightSavingsTime(thisTime);
		if (value > 0) {
			strcpy(daylightSavingsTimeStaus, "true");
		} else if (value == 0) {
			strcpy(daylightSavingsTimeStaus, "false");
		} else {
			strcpy(daylightSavingsTimeStaus, "unknown");
		}
		//---------------------------------------------------------------------------------------------------------------------------------------------------------------
		sprintf(outputString,
		"Time[[year: %d], [month: %d], [dayOfYear: %d], [dayOfMonth: %d], [dayOfWeek: %d], [DaylightSavingsTime: %s], [hour: %d], [minute: %d], [second: %d]]",
		time_getYear(thisTime),
		time_getMonth(thisTime),
		time_getDayOfYear(thisTime),
		time_getDayOfMonth(thisTime),
		time_getDayOfWeek(thisTime),
		daylightSavingsTimeStaus,
		time_getHour(thisTime),
		time_getMinute(thisTime),
		time_getSecond(thisTime)
		);
	}
	return outputString;
}
uint8_t* time_toStringInFormatYyyyMmDdHhMmSs(Time*thisTime, uint8_t* outputString, size_t outputStringTotalCapacity) {
	if  (!thisTime)  {
		return NULL;
	}
	if (!outputString) {
		return NULL;
	}
	if ((int64_t)outputStringTotalCapacity <= 0) {
		return outputString;
	}
	
	if ((outputStringTotalCapacity - 1) >= (14)) {
		//---------------------------------------------------------------------------------------------------------------------------------------------------------------
		sprintf(outputString,
		"%04d%02d%02d%02d%02d%02d",
		time_getYear(thisTime),
		time_getMonth(thisTime),
		time_getDayOfMonth(thisTime),
		time_getHour(thisTime),
		time_getMinute(thisTime),
		time_getSecond(thisTime)
		);
	}
	return outputString;
}

char* time_epocToString(const time_t*const thisEpocTime) {
	if (!thisEpocTime) {
		return NULL;
	}
	return ctime(thisEpocTime);
}
char* time_timeToString(const Time*const thisTime) {
	if (!thisTime) {
		return NULL;
	}
	return asctime(thisTime);
}

//==============================================================================================================================================================
time_t time_timeToEpoc(Time* thisTime) {
	if (!thisTime) {
		return -1;
	}
	return mktime(thisTime);
}
double_t time_diffrence(time_t endEpocTime, time_t beginningEpocTime) {
	return difftime (endEpocTime, beginningEpocTime);
}
Time*time_epocToGmt(time_t* thisEpocTime) {
	if (!thisEpocTime) {
		return NULL;
	}
	return gmtime(thisEpocTime);
}
time_t time_gmtToLocalEpoc(Time*thisGmtTime, time_t timeZoneEpoc) {
	if (!thisGmtTime) {
		return -1;
	}
	return time_timeToEpoc(thisGmtTime) + timeZoneEpoc;
}
time_t time_convertEpocTimeToEpocTimeZone(time_t* thisEpocTime, time_t destinationGmtTimeZone) {
	if (!thisEpocTime) {
		return -1;
	}
	Time* gmtTime = time_epocToGmt(thisEpocTime);
	time_t gmtLocalTimeEpoc = time_gmtToLocalEpoc(gmtTime, destinationGmtTimeZone);
	return gmtLocalTimeEpoc;
}

Time* time_convertEpocTimeToTimeZone(time_t* thisEpocTime, time_t destinationGmtTimeZone) {
	if (!thisEpocTime) {
		return NULL;
	}
	time_t gmtLocalTimeEpoc = time_convertEpocTimeToEpocTimeZone(thisEpocTime, destinationGmtTimeZone);
	Time* gmtLocalTime = time_epocToTime(&gmtLocalTimeEpoc);
	return gmtLocalTime;
}

Time* time_convertTimeToTimeZone(Time* thisTime, time_t destinationGmtTimeZone) {
	if (!thisTime) {
		return NULL;
	}
	time_t thisTimeEpoc = time_timeToEpoc(thisTime);
	time_t gmtLocalTimeEpoc = time_convertEpocTimeToEpocTimeZone(&thisTimeEpoc, destinationGmtTimeZone);
	Time* gmtTime = time_epocToTime(&gmtLocalTimeEpoc);
	return gmtTime;
}

