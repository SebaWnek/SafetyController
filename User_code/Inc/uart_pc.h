/*
 * uart_pc.h
 *
 *  Created on: 16 gru 2026
 *      Author: sebaw
 */

#ifndef INC_UART_PC_H_
#define INC_UART_PC_H_

#include "stdint.h"

#define UART_PC_RX_BUFFER_SIZE 16 // Define the size of the receive buffer

enum {
	UART_PC_CMD_NONE,
	UART_PC_CMD_HANDSHAKE,
	UART_PC_CMD_SEND_LOGS,
	UART_PC_CMD_SEND_LOGS_COUNT,
	UART_PC_CMD_CLEAR_LOGS
	// Add other commands here
};

typedef struct {
	uint8_t reserved[12]; // Reserved bytes for alignment
} UART_PC_EmptyData;

typedef struct {
	uint32_t log_count; // Number of log entries to send
} UART_PC_SendLogsCountData;

typedef struct {
	uint8_t command;
	uint8_t reserved[3]; // Reserved bytes for alignment
	union {
		UART_PC_EmptyData empty;
		UART_PC_SendLogsCountData send_logs_count;
	};
} UART_PC_Message_t;

_Static_assert(sizeof(UART_PC_Message_t) == UART_PC_RX_BUFFER_SIZE, "UART_PC_Message size must be 16 bytes");

extern uint8_t uart_pc_rx_buffer[UART_PC_RX_BUFFER_SIZE]; // Buffer to hold received data

void UART_PC_ProcessReceivedData(uint16_t received_size);
void UART_PC_SendData(uint8_t *data, uint16_t length); // Function to send data over UART PC

#endif /* INC_UART_PC_H_ */
