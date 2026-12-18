/*
 * uart_pc.c
 *
 *  Created on: 16 gru 2026
 *      Author: sebaw
 */

#include "uart_pc.h"
#include "main.h"
#include "log.h" // Include the log header for logging functionality
#include <string.h>

uint8_t uart_pc_rx_buffer[UART_PC_RX_BUFFER_SIZE]; // Buffer to hold received data

static void send_handshake_response(void);

void UART_PC_ProcessReceivedData(uint16_t received_size)
{
	if (received_size < sizeof(uint8_t) || received_size > UART_PC_RX_BUFFER_SIZE)
	{
		return;
	}

	UART_PC_Message_t message = {0};
	memcpy(&message, uart_pc_rx_buffer, received_size);

	switch(message.command)
	{
		case UART_PC_CMD_HANDSHAKE:
			send_handshake_response(); // Send handshake response
			break;
		case UART_PC_CMD_SEND_LOGS:
			log_send_all_entries(); // Call function to send all log entries
			break;
		case UART_PC_CMD_CLEAR_LOGS:
			log_clear_all_entries(); // Call function to clear all log entries
			break;
		case UART_PC_CMD_SEND_LOGS_COUNT:
			if (received_size < 4U + sizeof(message.send_logs_count))
			{
				return;
			}
			log_send_count(message.send_logs_count.log_count); // Send the requested number of log entries
			break;
		default:
			// Handle unknown command or do nothing
			break;
	}
}

void UART_PC_SendData(uint8_t *data, uint16_t length)
{
	if (HAL_UART_Transmit(&huart2, data, length, HAL_MAX_DELAY) != HAL_OK)
	{
		Error_Handler();
	}
}

static void send_handshake_response(void)
{
	uint8_t handshake = (uint8_t)UART_PC_CMD_HANDSHAKE;
	UART_PC_SendData(&handshake, sizeof(handshake)); // Send handshake response
}
