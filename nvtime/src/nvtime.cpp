#include "nvtime.h"
#include "stdlib.h"
#include <stdio.h>

uint8_t month_days_count[12] = {31,28,31,30,31,30,31,31,30,31,30,31};

bool is_leap(uint16_t v)
{
	return ((v%4 == 0 && v%100 != 0) || v%400 == 0);
}

uint32_t days_y(uint8_t v, uint16_t year)
{
	uint32_t days = 0;
	
	while(v)
	{
		if(is_leap(year - v))
			days+=LEAP_YEAR_DAYS;
		else
			days+=YEAR_DAYS;
		v--;
	}
	
	return days;
}

uint16_t days_m(uint8_t v, uint8_t leap_offset)
{
	uint16_t days = leap_offset;
	while(v--) 
		days+=month_days_count[v];
	
	return days;
}

uint32_t year(uint32_t *v)
{
	uint32_t year = START_YEAR;
	
	while(*v >= YEAR_DAYS)
	{
		if(is_leap(year))
			*v-=LEAP_YEAR_DAYS;
		else
			*v-=YEAR_DAYS;
		year++;
	}
	
	return year;
}

uint8_t month(uint32_t *v)
{
	uint8_t month = 0;
	while(*v >= month_days_count[month])
	{
		*v-= month_days_count[month];
		month++;
	}

	return month + 1;
}

uint32_t nvtimestampoffset()
{
	return START_OFFSET;
}

//DD,MM,YYYY //hhmmss
#ifdef WITH_TIME
uint32_t nvtimestamp(uint8_t *date, uint8_t *time)
#else
uint32_t nvtimestamp(uint8_t *date)
#endif
{
	uint16_t cY = 
		(date[6] - '0') * 1000 +
		(date[7] - '0') * 100 +
		(date[8] - '0') * 10 +
		(date[9] - '0');

	uint8_t Y = cY - START_YEAR;
	
	uint8_t M = ((date[3] - '0') * 10 + (date[4] - '0')) - 1;

	uint8_t D = ((date[0] - '0') * 10 + (date[1] - '0')) - 1;

#ifdef WITH_TIME
	uint8_t h = (time[0] - '0') * 10 + (time[1] - '0');
	uint8_t m = (time[2] - '0') * 10 + (time[3] - '0');
	uint8_t s = (time[4] - '0') * 10 + (time[5] - '0');
#endif
	uint32_t ydays = days_y(Y,cY);

	uint8_t leap_offset = 0;
	if(is_leap(cY) && M > 1) //is current year leap ?
		leap_offset = 1;

	uint16_t mdays = days_m(M,leap_offset);
	ydays = ydays + mdays + D;

#ifdef WITH_TIME
	return (ydays * SECONDS_IN_DAY) + (h * SECONDS_IN_HOUR) + (m * SECONDS_IN_MINUTE) + s;
#else
	return (ydays * SECONDS_IN_DAY);
#endif

}


uint32_t nvtimestamp_time(uint8_t *time) // from GPS
{	
	uint8_t h = (time[0] * 10) + time[1];
	uint8_t m = (time[2] * 10) + time[3];
	uint8_t s = (time[4] * 10) + time[5];

	return	(h * SECONDS_IN_HOUR) + (m * SECONDS_IN_MINUTE) + s;
}


uint32_t nvtimestamp(int Y,int M,int D)
{
	uint16_t cY = Y;
	cY = Y - START_YEAR;
	M = M - 1;
	D = D - 1;

	uint32_t ydays = days_y(cY,Y);

	uint8_t leap_offset = 0;
	if(is_leap(cY) && M > 1) //is current year leap ?
		leap_offset = 1;

	uint16_t mdays = days_m(M,leap_offset);
	ydays = ydays + mdays + D;

	return (ydays * SECONDS_IN_DAY);

}


void nvdatetime(uint32_t timestamp, nvtime_t *v)
{
	uint32_t days	 = timestamp / SECONDS_IN_DAY;
	uint32_t seconds = timestamp % SECONDS_IN_DAY;
	v->Y = year(&days);
	
	if(is_leap(v->Y))
		days+=1;
		
	v->M = month(&days);
	v->D = days + 1;
	
	v->h = seconds / SECONDS_IN_HOUR;
	seconds = seconds % SECONDS_IN_HOUR;
	v->m = seconds / SECONDS_IN_MINUTE;
	seconds = seconds % SECONDS_IN_MINUTE;
	v->s  = seconds;
	
}