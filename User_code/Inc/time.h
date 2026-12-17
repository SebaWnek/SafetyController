/*
 * DS3231.h
 *
 *  Created on: 16 gru 2026
 *      Author: sebaw
 *
 *  We assume epoch starts from 2000-01-01, which is a Saturday.
 *  The DS3231 RTC counts years from 00 to 99, so we will store the year as an offset from 2000.
 */

#ifndef INC_TIME_H_
#define INC_TIME_H_

#include "stdint.h"

typedef struct {
	uint8_t seconds;
	uint8_t minutes;
	uint8_t hours;
	uint8_t day;
	uint8_t date;
	uint8_t month;
	uint8_t year;
} DS3231_Time;

typedef struct {
	uint8_t seconds;
	uint8_t minutes;
	uint8_t hours;
	uint8_t day;
	uint8_t date;
	uint8_t month;
	uint8_t year;
} General_Time;

void DS3231_Init(void);
void DS3231_SetTime(General_Time* time);
void DS3231_GetTime(General_Time* time);
float DS3231_ReadTemperature(void);
void RTC_SetTime(General_Time* time);
void RTC_SetTime_From_DS3231(void);
void RTC_GetTime(General_Time* time);
uint32_t RTC_GetCurrentTimestamp(void);
void TimestampToGeneralTime(uint32_t timestamp, General_Time* time);
void GeneralTimeToDS3231Time(const General_Time* generalTime, DS3231_Time* ds3231Time);
void DS3231TimeToGeneralTime(const DS3231_Time* ds3231Time, General_Time* generalTime);

#endif /* INC_TIME_H_ */
