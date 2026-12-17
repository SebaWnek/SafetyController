/*
 * uart_h7.c
 *
 *  Created on: 16 gru 2026
 *      Author: sebaw
 */

#include "uart_h7.h"
#include "power.h" // Include the power header for power control functionality
#include "time.h" // Include the time header for RTC functionality
#include <string.h>

uint8_t uart_h7_rx_buffer[UART_H7_RX_BUFFER_SIZE]; // Buffer to hold received data

void UART_H7_ProcessReceivedData(uint16_t received_size)
{
	if (received_size < sizeof(uint8_t) || received_size > UART_H7_RX_BUFFER_SIZE)
	{
		return;
	}

	UART_H7_Message_t message = {0};
	memcpy(&message, uart_h7_rx_buffer, received_size);

	switch(message.command)
	{
		case UART_H7_CMD_WRITE_LOG:
			if (received_size < 4U + sizeof(message.write_log))
			{
				return;
			}
			log_entry_t entry = {0};
			entry.log_level = message.write_log.log_level;
			entry.log_type = message.write_log.log_type;
			for(int i = 0; i < 20; i++)
			{
				entry.empty.data[i] = message.write_log.data[i]; // Copy the log data from the message to the log entry
			}
			log_write(&entry); // Write the log entry to the log system
			break;
		case UART_H7_CMD_CUT_POWER:
			if (received_size < 4U + sizeof(message.cut_power))
			{
				return;
			}
			Power_Cut(message.cut_power.source, message.cut_power.reason_code); //Cut the power by switching relay
			break;
		case UART_H7_CMD_SET_TIME:
			if (received_size < 4U + sizeof(message.set_time))
			{
				return;
			}
			General_Time time;
			time.hours = message.set_time.hours;
			time.minutes = message.set_time.minutes;
			time.seconds = message.set_time.seconds;
			time.day = message.set_time.day;
			time.date = message.set_time.date;
			time.month = message.set_time.month;
			time.year = message.set_time.year; // Year as an offset from 2000
			RTC_SetTime(&time); // Set the RTC time
			DS3231_SetTime(&time); // Set the DS3231 time
			break;
		default:
			// Handle unknown command or do nothing
			break;
	}
}
