/*
 * DS3231.c
 *
 *  Created on: 16 gru 2026
 *      Author: sebaw
 */

#include "time.h"
#include "main.h"

#define DS3231_ADDRESS 0b1101000 // 7-bit address for DS3231

#define DS3231_REG_SECONDS 	0x00
#define DS3231_REG_MINUTES 	0x01
#define DS3231_REG_HOURS 	0x02
#define DS3231_REG_DAY 		0x03
#define DS3231_REG_DATE 	0x04
#define DS3231_REG_MONTH 	0x05
#define DS3231_REG_YEAR 	0x06

#define DS3231_REG_CONTROL 	0x0E
#define DS3231_REG_STATUS 	0x0F
#define DS3231_REG_TEMP_MSB 0x11
#define DS3231_REG_TEMP_LSB 0x12

void DS3231_Init(void)
{
	/*
	 * Bit 7: EOSC (Enable Oscillator) - Set to 0 to enable the oscillator
	 * Bit 6: BBSQW (Battery-Backed Square-Wave Enable) - Set to 0 to disable square-wave output when running on battery
	 * Bit 5: CONV (Convert Temperature) - Set to 0 for normal operation
	 * Bit 4: RS2 (Rate Select 2) - Set to 0 for 1Hz square-wave output, not used in this case
	 * Bit 3: RS1 (Rate Select 1) - Set to 0 for 1Hz square-wave output, not used in this case
	 * Bit 2: INTCN (Interrupt Control) - Set to 0 to enable square-wave output, set to 1 to enable interrupt output, not used in this case
	 * Bit 1: A2IE (Alarm 2 Interrupt Enable) - Set to 0 to disable Alarm 2 interrupt
	 * Bit 0: A1IE (Alarm 1 Interrupt Enable) - Set to 0 to disable Alarm 1 interrupt
	 */
	uint8_t controlReg = 0b00000000; // Control register value to set
	/*
	 * Bit 7: OSF (Oscillator Stop Flag) - Read-only bit, indicates if the oscillator has stopped
	 * Bit 3: EN32kHz (Enable 32kHz Output) - Set to 0 to disable 32kHz output
	 * Bit 2: BSY (Busy) - Read-only bit, indicates if the device is busy with a temperature conversion
	 * Bit 1: A2F (Alarm 2 Flag) - Read-only bit, indicates if Alarm 2 has triggered
	 * Bit 0: A1F (Alarm 1 Flag) - Read-only bit, indicates if Alarm 1 has triggered
	 */
	uint8_t statusReg = 0b00000000; // Status register value to set

	if (HAL_I2C_Mem_Write(&hi2c1, DS3231_ADDRESS << 1, DS3231_REG_CONTROL, I2C_MEMADD_SIZE_8BIT, &controlReg, 1, HAL_MAX_DELAY) != HAL_OK)
	{
		Error_Handler();
	}
	if (HAL_I2C_Mem_Write(&hi2c1, DS3231_ADDRESS << 1, DS3231_REG_STATUS, I2C_MEMADD_SIZE_8BIT, &statusReg, 1, HAL_MAX_DELAY) != HAL_OK)
	{
		Error_Handler();
	}
}

void DS3231_SetTime(General_Time* time)
{
	DS3231_Time ds3231Time;
	GeneralTimeToDS3231Time(time, &ds3231Time);
	if (HAL_I2C_Mem_Write(&hi2c1, DS3231_ADDRESS << 1, DS3231_REG_SECONDS, I2C_MEMADD_SIZE_8BIT, (uint8_t*)&ds3231Time, sizeof(DS3231_Time), HAL_MAX_DELAY) != HAL_OK)
	{
		Error_Handler();
	}
}
void DS3231_GetTime(General_Time* time)
{
	DS3231_Time ds3231Time = {0};
	if (HAL_I2C_Mem_Read(&hi2c1, DS3231_ADDRESS << 1, DS3231_REG_SECONDS, I2C_MEMADD_SIZE_8BIT, (uint8_t*)&ds3231Time, sizeof(DS3231_Time), HAL_MAX_DELAY) != HAL_OK)
	{
		Error_Handler();
	}
	DS3231TimeToGeneralTime(&ds3231Time, time);
}

float DS3231_ReadTemperature(void)
{
	uint8_t raw[2] = {0};
	if (HAL_I2C_Mem_Read(&hi2c1, DS3231_ADDRESS << 1, DS3231_REG_TEMP_MSB, I2C_MEMADD_SIZE_8BIT, raw, 2, HAL_MAX_DELAY) != HAL_OK)
	{
		Error_Handler();
	}
	int16_t tempRaw = (raw[0] << 8) | raw[1];
	tempRaw >>= 6; // Shift to get the 10-bit temperature value
	float temperature = tempRaw * 0.25f; // Each bit represents 0.25 degrees Celsius
	return temperature;
}
void RTC_SetTime(General_Time* time)
{
	RTC_TimeTypeDef sTime;
	RTC_DateTypeDef sDate;

	sTime.Hours = time->hours;
	sTime.Minutes = time->minutes;
	sTime.Seconds = time->seconds;
	sTime.SubSeconds = 0;
	sTime.DayLightSaving = RTC_DAYLIGHTSAVING_NONE;
	sTime.StoreOperation = RTC_STOREOPERATION_RESET;

	sDate.WeekDay = time->day;
	sDate.Month = time->month;
	sDate.Date = time->date;
	sDate.Year = time->year;

	if(HAL_RTC_SetTime(&hrtc, &sTime, RTC_FORMAT_BIN) != HAL_OK)
	{
		Error_Handler();
	}
	if(HAL_RTC_SetDate(&hrtc, &sDate, RTC_FORMAT_BIN) != HAL_OK)
	{
		Error_Handler();
	}
}

void RTC_SetTime_From_DS3231()
{
	General_Time time;
	DS3231_GetTime(&time);
	RTC_SetTime(&time);
}

void RTC_GetTime(General_Time* time)
{
	RTC_TimeTypeDef sTime;
	RTC_DateTypeDef sDate;

	if(HAL_RTC_GetTime(&hrtc, &sTime, RTC_FORMAT_BIN) != HAL_OK)
	{
		Error_Handler();
	}
	if(HAL_RTC_GetDate(&hrtc, &sDate, RTC_FORMAT_BIN) != HAL_OK)
	{
		Error_Handler();
	}

	time->hours = sTime.Hours;
	time->minutes = sTime.Minutes;
	time->seconds = sTime.Seconds;
	time->day = sDate.WeekDay;
	time->date = sDate.Date;
	time->month = sDate.Month;
	time->year = sDate.Year;
}
uint32_t RTC_GetCurrentTimestamp(void)
{
    RTC_TimeTypeDef sTime = {0};
    RTC_DateTypeDef sDate = {0};
    if (HAL_RTC_GetTime(&hrtc, &sTime, RTC_FORMAT_BIN) != HAL_OK)
    {
        Error_Handler();
    }
    if (HAL_RTC_GetDate(&hrtc, &sDate, RTC_FORMAT_BIN) != HAL_OK)
    {
        Error_Handler();
    }

    uint16_t year = 2000 + sDate.Year; // Assuming the year is stored as an offset from 2000

    static const uint8_t daysPerMonth[] =
        {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    uint32_t days = 0;

    // Complete years since 2000
    for (uint16_t y = 2000; y < year; y++)
    {
        days += ((y % 4 == 0 && y % 100 != 0) || y % 400 == 0) ? 366 : 365;
    }

    // Complete months of current year
    for (uint8_t m = 1; m < sDate.Month; m++)
    {
        days += daysPerMonth[m - 1];

        // Add a day for leap years if February has passed
        if (m == 2 &&
            ((year % 4 == 0 && year % 100 != 0) || year % 400 == 0))
        {
            days++;
        }
    }

    days += sDate.Date - 1;

    return days * 86400UL
         + sTime.Hours * 3600UL
         + sTime.Minutes * 60UL
         + sTime.Seconds;
}
void TimestampToGeneralTime(uint32_t timestamp, General_Time* time)
{
	uint32_t secondsInDay = timestamp % 86400;
	time->hours = secondsInDay / 3600;
	time->minutes = (secondsInDay % 3600) / 60;
	time->seconds = secondsInDay % 60;

	uint32_t daysSinceEpoch = timestamp / 86400;

	// Calculate the date
	uint16_t year = 2000;
	while (1)
	{
		uint16_t daysInYear = ((year % 4 == 0 && year % 100 != 0) || year % 400 == 0) ? 366 : 365;
		if (daysSinceEpoch >= daysInYear)
		{
			daysSinceEpoch -= daysInYear;
			year++;
		}
		else
		{
			break;
		}
	}

	static const uint8_t daysPerMonth[] =
		{31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

	uint8_t month = 1;
	while (1)
	{
		uint8_t daysInMonth = daysPerMonth[month - 1];
		// Adjust for leap year in February
		if (month == 2 && ((year % 4 == 0 && year % 100 != 0) || year % 400 == 0))
		{
			daysInMonth++;
		}

		if (daysSinceEpoch >= daysInMonth)
		{
			daysSinceEpoch -= daysInMonth;
			month++;
		}
		else
		{
			break;
		}
	}

	time->year = year - 2000; // Store as offset from the year 2000
	time->month = month;
	time->date = daysSinceEpoch + 1; // Days are counted from zero
	time->day = ((timestamp / 86400) + 5) % 7 + 1; // Monday=1, ..., Sunday=7
}
void GeneralTimeToDS3231Time(const General_Time* generalTime, DS3231_Time* ds3231Time)
{
	ds3231Time->seconds = ((generalTime->seconds / 10) << 4) | (generalTime->seconds % 10);
	ds3231Time->minutes = ((generalTime->minutes / 10) << 4) | (generalTime->minutes % 10);
	ds3231Time->hours = ((generalTime->hours / 10) << 4) | (generalTime->hours % 10); // We assume 24-hour format, so no need to handle AM/PM
	ds3231Time->day = generalTime->day % 7U + 1U; // Convert Monday=1..Sunday=7 to DS3231 Sunday=1..Saturday=7
	ds3231Time->date = ((generalTime->date / 10) << 4) | (generalTime->date % 10);
	ds3231Time->month = ((generalTime->month / 10) << 4) | (generalTime->month % 10); // We ignore century bit for simplicity
	ds3231Time->year = ((generalTime->year / 10) << 4) | (generalTime->year % 10);
}
void DS3231TimeToGeneralTime(const DS3231_Time* ds3231Time, General_Time* generalTime)
{
	generalTime->seconds = ((ds3231Time->seconds >> 4) & 0x07U) * 10U + (ds3231Time->seconds & 0x0FU);
	generalTime->minutes = ((ds3231Time->minutes >> 4) & 0x07U) * 10U + (ds3231Time->minutes & 0x0FU);
	if (ds3231Time->hours & 0x40U)
	{
		uint8_t hour12 = ((ds3231Time->hours >> 4) & 0x01U) * 10U + (ds3231Time->hours & 0x0FU);
		generalTime->hours = (hour12 % 12U) + ((ds3231Time->hours & 0x20U) ? 12U : 0U);
	}
	else
	{
		generalTime->hours = ((ds3231Time->hours >> 4) & 0x03U) * 10U + (ds3231Time->hours & 0x0FU);
	}
	generalTime->day = ((ds3231Time->day & 0x07U) + 5U) % 7U + 1U;
	generalTime->date = ((ds3231Time->date >> 4) & 0x03U) * 10U + (ds3231Time->date & 0x0FU);
	generalTime->month = ((ds3231Time->month >> 4) & 0x01U) * 10U + (ds3231Time->month & 0x0FU);
	generalTime->year = ((ds3231Time->year >> 4) & 0x0FU) * 10U + (ds3231Time->year & 0x0FU);
}
