#include <mustbeorganized/ElderDateTime.h>





bool dateTime_isValidYear(int64_t year) {
	//return (1970 <= year && year <= 2037);//It must be written for Persian Date time too
	return (year >= 0);
}
bool dateTime_isValidMonth(int8_t month) {
	return (1 <= month && month <= 12);
}
bool dateTime_isValidDay(int8_t day) {
	return (1 <= day && day <= 31);
}
bool dateTime_isValidHour(int8_t hour) {
	return (0 <= hour && hour <= 23);
}
bool dateTime_isValidMinute(int8_t minute) {
	return (0 <= minute && minute <= 59);
}
bool dateTime_isValidSecond(int8_t second) {
	return (0 <= second && second <= 59);
}
bool dateTime_isValidWeekDay(int8_t dayOfWeek) {
	switch (dayOfWeek) {
	case WEEK_DAY_MONDAY:
	case WEEK_DAY_TUESDAY:
	case WEEK_DAY_WEDNESDAY:
	case WEEK_DAY_THURSDAY:
	case WEEK_DAY_FRIDAY:
	case WEEK_DAY_SATURDAY:
	case WEEK_DAY_SUNDAY:
		return true;
	default:
		break;
	}
	return false;
}
bool dateTime_isValidDateTime(const DateTime* const thisDateTime) {
	return
    (thisDateTime)
    &&
    dateTime_isValidYear(dateTime_getYear(thisDateTime))
    &&
	dateTime_isValidMonth(dateTime_getMonth(thisDateTime))
    &&
	dateTime_isValidDay(dateTime_getDay(thisDateTime))
    &&
	dateTime_isValidHour(dateTime_getHour(thisDateTime))
    &&
	dateTime_isValidMinute(dateTime_getMinute(thisDateTime))
    &&
	dateTime_isValidSecond(dateTime_getSecond(thisDateTime)) 
    // &&
	// dateTime_isValidWeekDay(dateTime_getWeekDay(thisDateTime))//validation for weekday is not important
    ;
}
//===============================================================================================================================================
uint64_t dateTime_toEpoc(const DateTime*const thisDateTime) {
    return 
    (!thisDateTime)
    ?
    (0)
    :
    (
    (uint64_t)
    (
        ((uint64_t)thisDateTime->year       *       DATE_TIME_EPOC_YEAR)
        *
        ((uint64_t)thisDateTime->month      *       DATE_TIME_EPOC_MONTH)
        *
        ((uint64_t)thisDateTime->day        *       DATE_TIME_EPOC_DAY)
        *
        ((uint64_t)thisDateTime->hour       *       DATE_TIME_EPOC_HOUR)
        *
        ((uint64_t)thisDateTime->minute     *       DATE_TIME_EPOC_MINUTE)
        *
        ((uint64_t)thisDateTime->second)
    )
    );
}
//===============================================================================================================================================
void dateTime_setYear(DateTime*const thisDateTime, int64_t year) {
   	(thisDateTime && dateTime_isValidYear(year)) ?(thisDateTime->year = year):(false);
}
int64_t dateTime_getYear(const DateTime* const thisDateTime) {
   	return (thisDateTime ? (thisDateTime->year ): -1);
}
void dateTime_setMonth(DateTime*const thisDateTime, int8_t month) {
   	(thisDateTime && dateTime_isValidMonth(month)) ?(thisDateTime->month = month):(false);
}
uint8_t dateTime_getMonth(const DateTime* const thisDateTime) {
    return (thisDateTime ? (thisDateTime->month ): -1);
}
void dateTime_setDay(DateTime*const thisDateTime, int8_t day) {
    (thisDateTime && dateTime_isValidDay(day)) ?(thisDateTime->day = day):(false);
}
uint8_t dateTime_getDay(const DateTime* const thisDateTime) {
    return (thisDateTime ? (thisDateTime->day ): -1);
}
void dateTime_setHour(DateTime*const thisDateTime, int8_t hour) {
    (thisDateTime && dateTime_isValidHour(hour)) ?(thisDateTime->hour = hour):(false);
}
uint8_t dateTime_getHour(const DateTime* const thisDateTime) {
       	return (thisDateTime ? (thisDateTime->hour ): -1);
}
void dateTime_setMinute(DateTime*const thisDateTime, int8_t minute) {
    (thisDateTime && dateTime_isValidMinute(minute)) ?(thisDateTime->minute = minute):(false);
}
uint8_t dateTime_getMinute(const DateTime* const thisDateTime) {
       	return (thisDateTime ? (thisDateTime->minute ): -1);
}
void dateTime_setSecond(DateTime*const thisDateTime, int8_t second) {
    (thisDateTime && dateTime_isValidSecond(second)) ?(thisDateTime->second = second):(false);
}
uint8_t dateTime_getSecond(const DateTime* const thisDateTime) {
       	return (thisDateTime ? (thisDateTime->second ): -1);
}
void dateTime_setWeekDay(DateTime*const thisDateTime, int8_t weekDay) {
    (thisDateTime && dateTime_isValidWeekDay(weekDay)) ?(thisDateTime->weekDay = weekDay):(false);
}
uint8_t dateTime_getWeekDay(const DateTime* const thisDateTime) {
return (thisDateTime ? (thisDateTime->weekDay ): -1);
}
int8_t* dateTime_getStringOfWeekDay(DateTime *thisDateTime) {
	switch (thisDateTime->weekDay) {
	case WEEK_DAY_MONDAY:
		return (int8_t *)"Monday";
	case WEEK_DAY_TUESDAY:
		return (int8_t *)"Tuesday";
	case WEEK_DAY_WEDNESDAY:
		return (int8_t *)"Wednesday";
	case WEEK_DAY_THURSDAY:
		return (int8_t *)"Thursday";
	case WEEK_DAY_FRIDAY:
		return (int8_t *)"Friday";
	case WEEK_DAY_SATURDAY:
		return (int8_t *)"Saturday";
	case WEEK_DAY_SUNDAY:
		return (int8_t *)"Sunday";
	default:
    break;
	}
	return (int8_t *)"";
}
DateTime*const dateTime_dateTime(DateTime*const thisDateTime, int64_t year, int8_t month, int8_t day, int8_t hour, int8_t minute, int8_t second, int8_t weekDay) {
    dateTime_setYear(thisDateTime, year);
    dateTime_setMonth(thisDateTime, month);
    dateTime_setDay(thisDateTime, day);
    dateTime_setHour(thisDateTime, hour);
    dateTime_setMinute(thisDateTime, minute);
    dateTime_setSecond(thisDateTime, second);
    dateTime_setWeekDay(thisDateTime, weekDay);
    return thisDateTime;
}
//===============================================================================================================================================
int8_t*const dateTime_toString(DateTime* thisDateTime, int8_t*const outputString, size_t outputStringTotalCapacity) {
    if  (!thisDateTime || !outputString)  {
		return NULL;
	}
	if ((int64_t)outputStringTotalCapacity <= 0) {
		return outputString;

	}	
	if ((outputStringTotalCapacity - 1) >= (100 - (1) - (26) + (4 + 2 + 2 + 2 + 2 + 2 + 10))) {
        memset(outputString, 0, outputStringTotalCapacity);
		sprintf((char *)(outputString),
		"DateTime[[year: %04lld], [month: %02d], [day: %02d], [hour: %02d], [minute: %02d], [second: %02d], [weekDay: %s]]",
		(long long)(dateTime_getYear(thisDateTime)),
		dateTime_getMonth(thisDateTime),
		dateTime_getDay(thisDateTime),
		dateTime_getHour(thisDateTime),
		dateTime_getMinute(thisDateTime),
		dateTime_getSecond(thisDateTime),
        dateTime_getStringOfWeekDay(thisDateTime)
		);
	}
	return outputString;
}
int8_t*const dateTime_toStringInFormatYyyyMmDdHhMmSs(DateTime* thisDateTime, int8_t*const outputString, size_t outputStringTotalCapacity) {
    if  (!thisDateTime || !outputString)  {
		return NULL;
	}
	if ((int64_t)outputStringTotalCapacity <= 0) {
		return outputString;
	}	
	if (outputStringTotalCapacity - 1 >= 14) {
        memset(outputString, 0, outputStringTotalCapacity);
		sprintf((char *)(outputString),
		"%04lld%02d%02d%02d%02d%02d",
		(long long)(dateTime_getYear(thisDateTime)),
		dateTime_getMonth(thisDateTime),
		dateTime_getDay(thisDateTime),
		dateTime_getHour(thisDateTime),
		dateTime_getMinute(thisDateTime),
		dateTime_getSecond(thisDateTime));
	}
	return outputString;
}
DateTime*const dateTime_convertYyMmDdHhMmSsStringToDateTime(DateTime*const outputDateTime, const int8_t*const inputYyMmDdHhMmSsString) {
    if (!outputDateTime) return NULL;
    if (string_is_empty((const uint8_t *)(inputYyMmDdHhMmSsString))) return outputDateTime;
    if (string_length((const uint8_t *)(inputYyMmDdHhMmSsString)) != 14) return outputDateTime;
    
    size_t i = 0;

	int8_t year[4 + 1] = { 0 };
    memcpy(year,    inputYyMmDdHhMmSsString + i,    sizeof(year) - 1);
    i += sizeof(year) - 1;


	int8_t month[2 + 1] = { 0 };
    memcpy(month,   inputYyMmDdHhMmSsString + i,    sizeof(month) - 1);
    i += sizeof(month) - 1;

    int8_t day[2 + 1] = { 0 };
        memcpy(day,   inputYyMmDdHhMmSsString + i,    sizeof(day) - 1);
    i += sizeof(day) - 1;

	int8_t hour[2 + 1] = { 0 };
    memcpy(hour,   inputYyMmDdHhMmSsString + i,    sizeof(hour) - 1);
    i += sizeof(hour) - 1;

	int8_t minute[2 + 1] = { 0 };
    memcpy(minute,   inputYyMmDdHhMmSsString + i,    sizeof(minute) - 1);
    i += sizeof(minute) - 1;

    int8_t second[2 + 1] = { 0 };
    memcpy(second,   inputYyMmDdHhMmSsString + i,    sizeof(second) - 1);
    i += sizeof(second) - 1;

    return dateTime_dateTime(outputDateTime, atoi((const char *)(year)), atoi((const char *)(month)), atoi((const char *)(day)), atoi((const char *)(hour)), atoi((const char *)(minute)), atoi((const char *)(second)), -1);
}
//===============================================================================================================================================

//===============================================================================================================================================
bool dateTime_equal(const DateTime* const thisDateTime, const DateTime* const inputDateTime) {
	if (!thisDateTime && !inputDateTime)
		return true;
	if ((!thisDateTime && inputDateTime) || (thisDateTime && !inputDateTime))
		return false;
	if ((DateTime*)thisDateTime == (DateTime*)inputDateTime) {
		return true;
	}
	return (
		(dateTime_getYear(thisDateTime) == dateTime_getYear(inputDateTime))
		&&
		(dateTime_getMonth(thisDateTime) == dateTime_getMonth(inputDateTime))
		&&
		(dateTime_getDay(thisDateTime) == dateTime_getDay(inputDateTime))
		&&
		(dateTime_getHour(thisDateTime) == dateTime_getHour(inputDateTime))
		&&
		(dateTime_getMinute(thisDateTime) == dateTime_getMinute(inputDateTime))
		&&
		(dateTime_getSecond(thisDateTime) == dateTime_getSecond(inputDateTime))
		// &&
		// (dateTime_getWeekDay(thisDateTime) == dateTime_getWeekDay(inputDateTime))//week day is not important to check equality
		);
}
int32_t dateTime_compare(const DateTime*const dateTime1Address, const DateTime*const dateTime2Address) {
    return (memcmp(dateTime1Address, dateTime2Address, sizeof(DateTime)));
}
DateTime*const dateTime_copy(DateTime*const thisDateTime, const DateTime* const inputDateTime) {
	if (!thisDateTime)
		return NULL;
	if (!inputDateTime)
		return thisDateTime;
	memset(thisDateTime, 0, sizeof(DateTime));
	if (dateTime_isValidDateTime(inputDateTime)) {
		*thisDateTime = *inputDateTime;
	}
	return thisDateTime;
}
//===============================================================================================================================================

void dateTime_convertStringShamsiToMiladi(char date[], DateTime* dtPersian) {
	char year[4 + 1] = { 0 };
	char month[2 + 1] = { 0 };
	char day[2 + 1] = { 0 };
	memcpy(year, date + 0, 4);
	memcpy(month, date + 5, 2);
	memcpy(day, date + 8, 2);
	dtPersian->year = (short)atol(year);
	dtPersian->month = (char)atol(month);
	dtPersian->day = (char)atol(day);
}
bool dateTime_isSolarYearLeapOrNot(int inputSolarYear) {
//	bool isThisYearLeapOrNot = false;
//	int persianLeapYears[] = { 1399, 1403, 1408, 1412, 1416, 1420, 1424, 1428, 1432, 1436, 1441, 1445, 1449, 1453, 1457, 1461, 1465, 1469};
//	int i;
//	for (i = 0; i < ARRAY_LENGTH(persianLeapYears); i++) {
//		if (inputSolarYear == persianLeapYears[i]) {
//			isThisYearLeapOrNot = true;// true;
//			break;
//		}
//		else {
//			continue;
//		}
//	}
//	return isThisYearLeapOrNot;
	return false;
}
int dateTime_getLeftDaysToEndOfSolarYear(DateTime *solarDateTime) {
#define NUMBER_OF_FARVARDIN_DAYS	31
#define	NUMBER_OF_ORDIBEHESHT_DAYS	31
#define	NUMBER_OF_KHORDAD_DAYS		31
#define	NUMBER_OF_TIR_DAYS			31
#define	NUMBER_OF_MORDAD_DAYS		31
#define	NUMBER_OF_SHAHRIVAR_DAYS	31
#define	NUMBER_OF_MEHR_DAYS			30
#define	NUMBER_OF_ABAN_DAYS			30
#define	NUMBER_OF_AZAR_DAYS			30
#define	NUMBER_OF_DEY_DAYS			30
#define	NUMBER_OF_BAHMAN_DAYS		30
#define	NUMBER_OF_ESFAND_DAYS		29
	typedef enum {
		FARVARDIN = 1,
		ORDIBEHESHT = 2,
		KHORDAD = 3,
		TIR = 4,
		MORDAD = 5,
		SHAHRIVAR = 6,
		MEHR = 7,
		ABAN = 8,
		AZAR = 9,
		DEY = 10,
		BAHMAN = 11,
		ESFAND = 12
	} PersianMonths;
	int remainDaysToEndOfYear = 0;
	char isThisYearLeapOrNot = dateTime_isSolarYearLeapOrNot((*(solarDateTime)).year);
	//============================================================================================================	

	switch ((*(solarDateTime)).month) {
	case FARVARDIN:
	{
		remainDaysToEndOfYear =
			(NUMBER_OF_FARVARDIN_DAYS - (*(solarDateTime)).day)
			+
			(
			(NUMBER_OF_ORDIBEHESHT_DAYS)+
				(NUMBER_OF_KHORDAD_DAYS)+
				(NUMBER_OF_TIR_DAYS)+
				(NUMBER_OF_MORDAD_DAYS)+
				(NUMBER_OF_SHAHRIVAR_DAYS)+
				(NUMBER_OF_MEHR_DAYS)+
				(NUMBER_OF_ABAN_DAYS)+
				(NUMBER_OF_AZAR_DAYS)+
				(NUMBER_OF_DEY_DAYS)+
				(NUMBER_OF_BAHMAN_DAYS)+
				(isThisYearLeapOrNot ? 30 : NUMBER_OF_ESFAND_DAYS)
				);

	}
	break;
	case ORDIBEHESHT:
	{
		remainDaysToEndOfYear =
			(NUMBER_OF_ORDIBEHESHT_DAYS - (*(solarDateTime)).day)
			+
			(
			(NUMBER_OF_KHORDAD_DAYS)+
				(NUMBER_OF_TIR_DAYS)+
				(NUMBER_OF_MORDAD_DAYS)+
				(NUMBER_OF_SHAHRIVAR_DAYS)+
				(NUMBER_OF_MEHR_DAYS)+
				(NUMBER_OF_ABAN_DAYS)+
				(NUMBER_OF_AZAR_DAYS)+
				(NUMBER_OF_DEY_DAYS)+
				(NUMBER_OF_BAHMAN_DAYS)+
				(isThisYearLeapOrNot ? 30 : NUMBER_OF_ESFAND_DAYS)
				);

	}
	break;
	case KHORDAD:
	{
		remainDaysToEndOfYear =
			(NUMBER_OF_KHORDAD_DAYS - (*(solarDateTime)).day)
			+
			(
			(NUMBER_OF_TIR_DAYS)+
				(NUMBER_OF_MORDAD_DAYS)+
				(NUMBER_OF_SHAHRIVAR_DAYS)+
				(NUMBER_OF_MEHR_DAYS)+
				(NUMBER_OF_ABAN_DAYS)+
				(NUMBER_OF_AZAR_DAYS)+
				(NUMBER_OF_DEY_DAYS)+
				(NUMBER_OF_BAHMAN_DAYS)+
				(isThisYearLeapOrNot ? 30 : NUMBER_OF_ESFAND_DAYS)
				);

	}
	break;
	case TIR:
	{
		remainDaysToEndOfYear =
			(NUMBER_OF_TIR_DAYS - (*(solarDateTime)).day)
			+
			(
			(NUMBER_OF_MORDAD_DAYS)+
				(NUMBER_OF_SHAHRIVAR_DAYS)+
				(NUMBER_OF_MEHR_DAYS)+
				(NUMBER_OF_ABAN_DAYS)+
				(NUMBER_OF_AZAR_DAYS)+
				(NUMBER_OF_DEY_DAYS)+
				(NUMBER_OF_BAHMAN_DAYS)+
				(isThisYearLeapOrNot ? 30 : NUMBER_OF_ESFAND_DAYS)
				);

	}
	break;
	case MORDAD:
	{
		remainDaysToEndOfYear =
			(NUMBER_OF_MORDAD_DAYS - (*(solarDateTime)).day)
			+
			(
			(NUMBER_OF_SHAHRIVAR_DAYS)+
				(NUMBER_OF_MEHR_DAYS)+
				(NUMBER_OF_ABAN_DAYS)+
				(NUMBER_OF_AZAR_DAYS)+
				(NUMBER_OF_DEY_DAYS)+
				(NUMBER_OF_BAHMAN_DAYS)+
				(isThisYearLeapOrNot ? 30 : NUMBER_OF_ESFAND_DAYS)
				);

	}
	break;
	case SHAHRIVAR:
	{
		remainDaysToEndOfYear =
			(NUMBER_OF_SHAHRIVAR_DAYS - (*(solarDateTime)).day)
			+
			(
			(NUMBER_OF_MEHR_DAYS)+
				(NUMBER_OF_ABAN_DAYS)+
				(NUMBER_OF_AZAR_DAYS)+
				(NUMBER_OF_DEY_DAYS)+
				(NUMBER_OF_BAHMAN_DAYS)+
				(isThisYearLeapOrNot ? 30 : NUMBER_OF_ESFAND_DAYS)
				);

	}
	break;
	case MEHR:
	{
		remainDaysToEndOfYear =
			(NUMBER_OF_MEHR_DAYS - (*(solarDateTime)).day)
			+
			(
			(NUMBER_OF_ABAN_DAYS)+
				(NUMBER_OF_AZAR_DAYS)+
				(NUMBER_OF_DEY_DAYS)+
				(NUMBER_OF_BAHMAN_DAYS)+
				(isThisYearLeapOrNot ? 30 : NUMBER_OF_ESFAND_DAYS)
				);

	}
	break;
	case ABAN:
	{
		remainDaysToEndOfYear =
			(NUMBER_OF_ABAN_DAYS - (*(solarDateTime)).day)
			+
			(
			(NUMBER_OF_AZAR_DAYS)+
				(NUMBER_OF_DEY_DAYS)+
				(NUMBER_OF_BAHMAN_DAYS)+
				(isThisYearLeapOrNot ? 30 : NUMBER_OF_ESFAND_DAYS)
				);

	}
	break;
	case AZAR:
	{
		remainDaysToEndOfYear =
			(NUMBER_OF_AZAR_DAYS - (*(solarDateTime)).day)
			+
			(
			(NUMBER_OF_DEY_DAYS)+
				(NUMBER_OF_BAHMAN_DAYS)+
				(isThisYearLeapOrNot ? 30 : NUMBER_OF_ESFAND_DAYS)
				);
	}
	break;
	case DEY:
	{
		remainDaysToEndOfYear =
			(NUMBER_OF_DEY_DAYS - (*(solarDateTime)).day)
			+
			(
			(NUMBER_OF_BAHMAN_DAYS)
				+
				((isThisYearLeapOrNot ? 30 : NUMBER_OF_ESFAND_DAYS))
				);
	}
	break;
	case BAHMAN:
	{
		remainDaysToEndOfYear =
			(NUMBER_OF_BAHMAN_DAYS - (*(solarDateTime)).day)
			+
			(
			(isThisYearLeapOrNot ? 30 : NUMBER_OF_ESFAND_DAYS)
				);
	}
	break;
	case ESFAND:
	{
		remainDaysToEndOfYear = ((isThisYearLeapOrNot ? 30 : NUMBER_OF_ESFAND_DAYS) - (*(solarDateTime)).day);
	}
	break;
	default:
		return -1;
	}
	return remainDaysToEndOfYear;
}
int dateTime_getSpentDaysFromStartOfSolarYear(DateTime *solarDateTime) {
#define NUMBER_OF_FARVARDIN_DAYS	31
#define	NUMBER_OF_ORDIBEHESHT_DAYS	31
#define	NUMBER_OF_KHORDAD_DAYS		31
#define	NUMBER_OF_TIR_DAYS			31
#define	NUMBER_OF_MORDAD_DAYS		31
#define	NUMBER_OF_SHAHRIVAR_DAYS	31
#define	NUMBER_OF_MEHR_DAYS			30
#define	NUMBER_OF_ABAN_DAYS			30
#define	NUMBER_OF_AZAR_DAYS			30
#define	NUMBER_OF_DEY_DAYS			30
#define	NUMBER_OF_BAHMAN_DAYS		30
#define	NUMBER_OF_ESFAND_DAYS		29
	typedef enum {
		FARVARDIN = 1,
		ORDIBEHESHT = 2,
		KHORDAD = 3,
		TIR = 4,
		MORDAD = 5,
		SHAHRIVAR = 6,
		MEHR = 7,
		ABAN = 8,
		AZAR = 9,
		DEY = 10,
		BAHMAN = 11,
		ESFAND = 12
	} PersianMonths;
	int leftDaysToEndOfYear = 0;
	char isThisYearLeapOrNot = dateTime_isSolarYearLeapOrNot((*(solarDateTime)).year);
	//============================================================================================================	

	switch ((*(solarDateTime)).month) {
	case FARVARDIN:
	{
		leftDaysToEndOfYear = (*(solarDateTime)).day;
	}
	break;
	case ORDIBEHESHT:
	{
		leftDaysToEndOfYear = (*(solarDateTime)).day + NUMBER_OF_FARVARDIN_DAYS;
	}
	break;
	case KHORDAD:
	{
		leftDaysToEndOfYear = (*(solarDateTime)).day + NUMBER_OF_ORDIBEHESHT_DAYS + NUMBER_OF_FARVARDIN_DAYS;
	}
	break;
	case TIR:
	{
		leftDaysToEndOfYear = (*(solarDateTime)).day + NUMBER_OF_KHORDAD_DAYS + NUMBER_OF_ORDIBEHESHT_DAYS + NUMBER_OF_FARVARDIN_DAYS;
	}
	break;
	case MORDAD:
	{
		leftDaysToEndOfYear = (*(solarDateTime)).day + NUMBER_OF_TIR_DAYS + NUMBER_OF_KHORDAD_DAYS + NUMBER_OF_ORDIBEHESHT_DAYS + NUMBER_OF_FARVARDIN_DAYS;
	}
	break;
	case SHAHRIVAR:
	{
		leftDaysToEndOfYear = (*(solarDateTime)).day + NUMBER_OF_MORDAD_DAYS + NUMBER_OF_TIR_DAYS + NUMBER_OF_KHORDAD_DAYS + NUMBER_OF_ORDIBEHESHT_DAYS + NUMBER_OF_FARVARDIN_DAYS;
	}
	break;
	case MEHR:
	{
		leftDaysToEndOfYear = (*(solarDateTime)).day + NUMBER_OF_SHAHRIVAR_DAYS + NUMBER_OF_MORDAD_DAYS + NUMBER_OF_TIR_DAYS + NUMBER_OF_KHORDAD_DAYS + NUMBER_OF_ORDIBEHESHT_DAYS + NUMBER_OF_FARVARDIN_DAYS;
	}
	break;
	case ABAN:
	{
		leftDaysToEndOfYear = (*(solarDateTime)).day + NUMBER_OF_MEHR_DAYS + NUMBER_OF_SHAHRIVAR_DAYS + NUMBER_OF_MORDAD_DAYS + NUMBER_OF_TIR_DAYS + NUMBER_OF_KHORDAD_DAYS + NUMBER_OF_ORDIBEHESHT_DAYS + NUMBER_OF_FARVARDIN_DAYS;
	}
	break;
	case AZAR:
	{
		leftDaysToEndOfYear = (*(solarDateTime)).day + NUMBER_OF_ABAN_DAYS + NUMBER_OF_MEHR_DAYS + NUMBER_OF_SHAHRIVAR_DAYS + NUMBER_OF_MORDAD_DAYS + NUMBER_OF_TIR_DAYS + NUMBER_OF_KHORDAD_DAYS + NUMBER_OF_ORDIBEHESHT_DAYS + NUMBER_OF_FARVARDIN_DAYS;
	}
	break;
	case DEY:
	{
		leftDaysToEndOfYear = (*(solarDateTime)).day + NUMBER_OF_AZAR_DAYS + NUMBER_OF_ABAN_DAYS + NUMBER_OF_MEHR_DAYS + NUMBER_OF_SHAHRIVAR_DAYS + NUMBER_OF_MORDAD_DAYS + NUMBER_OF_TIR_DAYS + NUMBER_OF_KHORDAD_DAYS + NUMBER_OF_ORDIBEHESHT_DAYS + NUMBER_OF_FARVARDIN_DAYS;
	}
	break;
	case BAHMAN:
	{
		leftDaysToEndOfYear = (*(solarDateTime)).day + NUMBER_OF_DEY_DAYS + NUMBER_OF_AZAR_DAYS + NUMBER_OF_ABAN_DAYS + NUMBER_OF_MEHR_DAYS + NUMBER_OF_SHAHRIVAR_DAYS + NUMBER_OF_MORDAD_DAYS + NUMBER_OF_TIR_DAYS + NUMBER_OF_KHORDAD_DAYS + NUMBER_OF_ORDIBEHESHT_DAYS + NUMBER_OF_FARVARDIN_DAYS;
	}
	break;
	case ESFAND:
	{
		leftDaysToEndOfYear = (*(solarDateTime)).day + NUMBER_OF_BAHMAN_DAYS + NUMBER_OF_DEY_DAYS + NUMBER_OF_AZAR_DAYS + NUMBER_OF_ABAN_DAYS + NUMBER_OF_MEHR_DAYS + NUMBER_OF_SHAHRIVAR_DAYS + NUMBER_OF_MORDAD_DAYS + NUMBER_OF_TIR_DAYS + NUMBER_OF_KHORDAD_DAYS + NUMBER_OF_ORDIBEHESHT_DAYS + NUMBER_OF_FARVARDIN_DAYS;
	}
	break;
	default:
		return -1;
	}
	return leftDaysToEndOfYear;
}
void dateTime_copyTimeFromGregorianToPersian(const DateTime *gregorianDateTime, DateTime *persianDateTime) {
	(*(persianDateTime)).hour = (*(gregorianDateTime)).hour;
	(*(persianDateTime)).minute = (*(gregorianDateTime)).minute;
	(*(persianDateTime)).second = (*(gregorianDateTime)).second;
}
//===============================================================================================================================================
int pv_km(int greg) {
	return ((greg / 400) + (greg / 4) - (greg / 100) + 2);
}
int pv_ki(int persian) {
	int y, y1, y2, y3, y4;
	y = (persian - 508);
	y1 = y / 128;
	y2 = y % 128;
	y3 = y2 / 33;
	y4 = y2 % 33;
	return (y1 * 31 + y3 * 8 + (y4 / 4) - (y2 / 127) - (y4 / 32));
}
int pv_rsm(int persian) {
	return pv_ki(persian - 1) - pv_km(persian + 620) + 355;
}
void dateTime_convertDateFromGregorianToPersian(DateTime *outputPersianDateTime, const DateTime *inputGregorianDateTime) {
	int mt[][12] = { { 0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334 },{ 0, 31, 60, 91, 121, 152, 182, 213, 244, 274, 305, 335 } };
	int it[12] = { 0, 31, 62, 93, 124, 155, 186, 216, 246, 276, 306, 336 };
	int r;
	int r2;
	int r3;
	int i;
	DateTime dtGreg;
	memcpy(&dtGreg, inputGregorianDateTime, sizeof(dtGreg));

	outputPersianDateTime->year = dtGreg.year - 621;
	r = pv_rsm(outputPersianDateTime->year);
	r3 = dtGreg.day + mt[pv_km(dtGreg.year) - pv_km(dtGreg.year - 1)][dtGreg.month - 1];
	if (r3 > r) {
		r2 = r3 - r;
	}
	else {
		outputPersianDateTime->year = outputPersianDateTime->year - 1;
		r2 = r3 + 365 + pv_ki(outputPersianDateTime->year) - pv_ki(outputPersianDateTime->year - 1) - r;
	}
	for (i = 1; i <= 12 && !(r2 <= it[i - 1]); i++) {
		;
	}
	i--;

	outputPersianDateTime->day = r2 - it[i - 1];
	outputPersianDateTime->month = i;
	outputPersianDateTime->hour = dtGreg.hour;
	outputPersianDateTime->minute = dtGreg.minute;
	outputPersianDateTime->second = dtGreg.second;
	outputPersianDateTime->weekDay = dtGreg.weekDay;
}

int dateTime_getDayofYear(int Month, int day) {
	int days = 0;
	if (Month == 12) {
		days += (6 * 31) + (5 * 30);
	}
	else if (Month > 6) {
		days += 186;
		days += (Month - 7) * 30;
	}
	else {
		days += (Month - 1) * 31;
	}
	days += day;

	return days;
}
void dateTime_debug(DateTime *thisDateTime) {
#ifdef COMMUNICATION_PORT_USB_TRANSMITTING_DATA_IS_ACTIVE
	communicationPort_usb_int_sendAsDecimal("thisDateTime.year: ", thisDateTime->year, "");
	communicationPort_usb_int_sendAsDecimal("thisDateTime.month: ", thisDateTime->month, "");
	communicationPort_usb_int_sendAsDecimal("thisDateTime.day: ", thisDateTime->day, "");
	communicationPort_usb_int_sendAsDecimal("thisDateTime.Hour: ", thisDateTime->hour, "");
	communicationPort_usb_int_sendAsDecimal("thisDateTime.Minute: ", thisDateTime->minutes, "");
	communicationPort_usb_int_sendAsDecimal("thisDateTime.seconds: ", thisDateTime->seconds, "");
#endif
}



int it[12] = { 0, 31, 62, 93, 124, 155, 186, 216, 246, 276, 306, 336 };
int mt[][12] = { { 0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334 },{ 0, 31, 60, 91, 121, 152, 182, 213, 244, 274, 305, 335 } };
int dateTime_convertToGregorianDate_ki(int shamsi) {
	int y;
	int y1;
	int y2;
	int y3;
	int y4;
	y = (shamsi - 508);
	y1 = y / 128;
	y2 = y % 128;
	y3 = y2 / 33;
	y4 = y2 % 33;
	return (y1 * 31 + y3 * 8 + (y4 / 4) - (y2 / 127) - (y4 / 32));
}

int dateTime_convertToGregorianDate_km(int milady) {
	return ((milady / 400) + (milady / 4) - (milady / 100) + 2);
}
int dateTime_convertToMiladiDate_rsm(int shamsi) {
	return dateTime_convertToGregorianDate_ki(shamsi - 1) - dateTime_convertToGregorianDate_km(shamsi + 620) + 355;
}
void dateTime_convertDateFromPersianToGregorian(DateTime* outputGregorianDateTime,const DateTime* inputPersianDateTime) {
	int r, r1, r2, i, mk;
	outputGregorianDateTime->year = inputPersianDateTime->year + 621;
	r = dateTime_convertToMiladiDate_rsm(inputPersianDateTime->year);
	r1 = inputPersianDateTime->day + it[inputPersianDateTime->month - 1];
	r2 = r + r1;
	mk = dateTime_convertToGregorianDate_km(outputGregorianDateTime->year) - dateTime_convertToGregorianDate_km(outputGregorianDateTime->year - 1);
	if (r2 > (365 + mk)) {
		outputGregorianDateTime->year = outputGregorianDateTime->year + 1;
		r2 = r2 - 365 + mk;
		mk = dateTime_convertToGregorianDate_km(outputGregorianDateTime->year) - dateTime_convertToGregorianDate_km(outputGregorianDateTime->year - 1);
	}
	for (i = 1; i <= 12 && r2 > mt[mk][i - 1]; i++);
	i--;
	outputGregorianDateTime->day = r2 - mt[mk][i - 1];
	outputGregorianDateTime->month = i;

	outputGregorianDateTime->hour = inputPersianDateTime->hour;
	outputGregorianDateTime->minute = inputPersianDateTime->minute;
	outputGregorianDateTime->second = inputPersianDateTime->second;
	outputGregorianDateTime->weekDay = inputPersianDateTime->weekDay;
}
//=====================================================================from SEP=====================================================================

//=====================================================================from SEP=====================================================================

//=====================================================================from SEP=====================================================================



//=====================================================================from SEP=====================================================================

//=====================================================================from SEP=====================================================================

//=====================================================================from SEP=====================================================================



