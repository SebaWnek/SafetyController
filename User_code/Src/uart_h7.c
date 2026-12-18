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
			switch (entry.log_type)
			{
				case LOG_TYPE_EMPTY:
				case LOG_TYPE_EMERGENCY_STOP_TRIGGERED:
				case LOG_TYPE_CM7_STARTED:
				case LOG_TYPE_CM4_STARTED:
				case LOG_TYPE_SNTP_CLIENT_STARTED:
					memcpy(&entry.empty, &message.write_log.empty, sizeof(entry.empty));
					break;
				case LOG_TYPE_TEXT:
					memcpy(&entry.text, &message.write_log.text, sizeof(entry.text));
					break;
				case LOG_TYPE_POWER_CUT:
					memcpy(&entry.power_cut, &message.write_log.power_cut, sizeof(entry.power_cut));
					break;
				case LOG_TYPE_IP_ADDRESS_ACQUIRED:
				case LOG_TYPE_SNTP_SERVER_RESOLVED:
					memcpy(&entry.ip_address, &message.write_log.ip_address, sizeof(entry.ip_address));
					break;
				case LOG_TYPE_UDP_SERVER_STARTED:
					memcpy(&entry.udp_server, &message.write_log.udp_server, sizeof(entry.udp_server));
					break;
				case LOG_TYPE_UDP_PEER_CAPTURED:
					memcpy(&entry.udp_endpoint, &message.write_log.udp_endpoint,
							sizeof(entry.udp_endpoint));
					break;
				case LOG_TYPE_IP_ADDRESS_SET_FAILED:
				case LOG_TYPE_UDP_SOCKET_CREATE_FAILED:
				case LOG_TYPE_UDP_SOCKET_BIND_FAILED:
				case LOG_TYPE_UDP_SOCKET_RECEIVE_FAILED:
				case LOG_TYPE_SNTP_START_FAILED:
				case LOG_TYPE_SNTP_TIME_UPDATE_FAILED:
					memcpy(&entry.status, &message.write_log.status, sizeof(entry.status));
					break;
				case LOG_TYPE_RTC_SYNCHRONIZED:
					memcpy(&entry.synchronized_time, &message.write_log.synchronized_time,
							sizeof(entry.synchronized_time));
					break;
				case LOG_TYPE_G4_I2C_ERROR:
					memcpy(&entry.g4_i2c_error, &message.write_log.g4_i2c_error,
							sizeof(entry.g4_i2c_error));
					break;
				case LOG_TYPE_G4_ENCODER_MAGNET_STATUS:
					memcpy(&entry.g4_encoder_magnet_status,
							&message.write_log.g4_encoder_magnet_status,
							sizeof(entry.g4_encoder_magnet_status));
					break;
				case LOG_TYPE_G4_UNKNOWN_FDCAN_MESSAGE:
					memcpy(&entry.g4_unknown_fdcan_message,
							&message.write_log.g4_unknown_fdcan_message,
							sizeof(entry.g4_unknown_fdcan_message));
					break;
				case LOG_TYPE_G4_INVALID_MUX_CHANNEL:
					memcpy(&entry.g4_invalid_mux_channel,
							&message.write_log.g4_invalid_mux_channel,
							sizeof(entry.g4_invalid_mux_channel));
					break;
				default:
					memcpy(entry.empty.data, message.write_log.data,
							sizeof(entry.empty.data));
					break;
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
