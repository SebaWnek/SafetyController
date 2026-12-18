/*
 * uart_h7.h
 *
 *  Created on: 16 gru 2026
 *      Author: sebaw
 */

#ifndef INC_UART_H7_H_
#define INC_UART_H7_H_

#include "stdint.h"
#include "log.h" // Include the log header for logging functionality

#define UART_H7_RX_BUFFER_SIZE 64 // Define the size of the receive buffer

extern uint8_t uart_h7_rx_buffer[UART_H7_RX_BUFFER_SIZE]; // Buffer to hold received data

enum {
	UART_H7_CMD_NONE,
	UART_H7_CMD_WRITE_LOG,
	UART_H7_CMD_CUT_POWER,
	UART_H7_CMD_SET_TIME
	// Add other commands here
};

typedef struct {
	uint8_t reserved[60]; // Reserved bytes for alignment
} UART_H7_EmptyData;

typedef struct {
	SourceType source; // Source of the power cut request
	uint32_t reason_code; // Reason code for cutting power
} UART_H7_CutPowerData;

typedef struct {
	uint8_t log_level;        // Log level (e.g., DEBUG, INFO, WARN, ERROR)
	uint8_t log_type;         // Log type (e.g., POWER_CUT, EMERGENCY_STOP_TRIGGERED)
	uint8_t reserved[2];      // Reserved bytes for alignment
	union {
		uint8_t data[20];
		log_empty_t empty;
		log_text_t text;
		log_power_cut_t power_cut;
		log_ip_address_t ip_address;
		log_udp_server_t udp_server;
		log_udp_endpoint_t udp_endpoint;
		log_status_t status;
		general_time_t synchronized_time;
		log_g4_i2c_error_t g4_i2c_error;
		log_g4_encoder_magnet_status_t g4_encoder_magnet_status;
		log_g4_unknown_fdcan_message_t g4_unknown_fdcan_message;
		log_g4_invalid_mux_channel_t g4_invalid_mux_channel;
	};
} UART_H7_WriteLogData;

_Static_assert(sizeof(UART_H7_WriteLogData) == 24U, "UART_H7_WriteLogData must be 24 bytes");

typedef struct {
	uint8_t hours;
	uint8_t minutes;
	uint8_t seconds;
	uint8_t day;
	uint8_t date;
	uint8_t month;
	uint8_t year; // Year as an offset from 2000
} UART_H7_SetTimeData;

typedef struct {
	uint8_t command;
	uint8_t reserved[3]; // Reserved bytes for alignment
	union {
		UART_H7_EmptyData empty;
		UART_H7_CutPowerData cut_power;
		UART_H7_WriteLogData write_log;
		UART_H7_SetTimeData set_time;
	};
} UART_H7_Message_t;

_Static_assert(sizeof(UART_H7_Message_t) == UART_H7_RX_BUFFER_SIZE, "UART_H7_Message size must be 64 bytes");

void UART_H7_ProcessReceivedData(uint16_t received_size);

#endif /* INC_UART_H7_H_ */
