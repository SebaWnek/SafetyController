/*
 * log.c
 *
 *  Created on: 17 gru 2026
 *      Author: sebaw
 */

#include "log.h"
#include "MB85RC256V.h"
#include "time.h"
#include "UART_PC.h"
#include <string.h>

#define CHUNK_SIZE 1024 // Size of each chunk in bytes
#define TOTAL_CHUNKS ((MB85RC256V_MAX_ADDRESS + 1) / CHUNK_SIZE) // Total number of chunks
#define LOGS_IN_CHUNK (CHUNK_SIZE / LOG_ENTRY_SIZE) // Number of log entries in each chunk
#define TOTAL_LOG_ENTRIES (TOTAL_CHUNKS * LOGS_IN_CHUNK) // Total number of log entries

static uint32_t current_sequence_number = 0;
static uint32_t current_log_address = 0;

static void find_next_empty_entry(void);

void log_init(void)
{
	find_next_empty_entry();
}

void log_write(log_entry_t *entry)
{
	entry->sequence_number = current_sequence_number;
	entry->timestamp = RTC_GetCurrentTimestamp();

	MB85RC256V_WritePage(current_log_address, (uint8_t *)entry, LOG_ENTRY_SIZE);

	current_sequence_number++;
	current_log_address += LOG_ENTRY_SIZE;

	if(current_log_address > MB85RC256V_MAX_ADDRESS)
	{
		current_log_address = 0;
	}
}

log_entry_t log_read(uint32_t address)
{
	log_entry_t entry = {0};
	if(address > MB85RC256V_MAX_ADDRESS)
	{
		return entry; // Return empty entry if address is out of bounds
	}
	if(address % LOG_ENTRY_SIZE != 0)
	{
		return entry; // Return empty entry if address is not aligned to log entry size
	}
	MB85RC256V_ReadPage(address, (uint8_t *)&entry, LOG_ENTRY_SIZE);
	return entry;
}

void log_send_all_entries(void)
{
	uint32_t address = current_log_address;
	log_entry_t entry = {0};
	for(uint16_t log_index = 0; log_index < TOTAL_LOG_ENTRIES; log_index++)
	{
		entry = log_read(address);
		UART_PC_SendData((uint8_t *)&entry, LOG_ENTRY_SIZE);

		address += LOG_ENTRY_SIZE;
		if(address > MB85RC256V_MAX_ADDRESS)
		{
			address = 0;
		}
	}
}

static void find_next_empty_entry(void)
{
	uint8_t buffer[CHUNK_SIZE];
	uint32_t largest_sequence_number = 0;
	uint32_t largest_sequence_address = 0;
	uint8_t found_entry = 0;

	for(uint8_t chunk_index = 0; chunk_index < TOTAL_CHUNKS; chunk_index++)
	{
		uint16_t chunk_address = chunk_index * CHUNK_SIZE;

		MB85RC256V_ReadPage(chunk_address, buffer, CHUNK_SIZE);

		for(uint16_t entry_index = 0; entry_index < LOGS_IN_CHUNK; entry_index++)
		{
			uint32_t sequence_number;
			uint32_t address = chunk_address + entry_index * LOG_ENTRY_SIZE;
			memcpy(&sequence_number, buffer + entry_index * LOG_ENTRY_SIZE, sizeof(sequence_number));

			if(sequence_number > largest_sequence_number)
			{
				largest_sequence_number = sequence_number;
				largest_sequence_address = address;
				found_entry = 1;
			}
		}
	}

	if (found_entry)
	{
		current_log_address = largest_sequence_address + LOG_ENTRY_SIZE;
		if (current_log_address > MB85RC256V_MAX_ADDRESS)
		{
			current_log_address = 0;
		}
		current_sequence_number = largest_sequence_number + 1U;
	}
	else
	{
		current_log_address = 0;
		current_sequence_number = 1;
	}
}

void log_clear_all_entries()
{
	// Clear the entire FRAM by writing 0x00 to all addresses.
	uint8_t clear_buffer[CHUNK_SIZE];
	for(uint16_t i = 0; i < CHUNK_SIZE; i++)
	{
		clear_buffer[i] = 0U; // Set all bytes to 0x00 to clear the log entries
	}

	for(uint8_t chunk_index = 0; chunk_index < TOTAL_CHUNKS; chunk_index++)
	{
		uint16_t chunk_address = chunk_index * CHUNK_SIZE;
		MB85RC256V_WritePage(chunk_address, clear_buffer, CHUNK_SIZE);
	}

	current_sequence_number = 1;
	current_log_address = 0;
}

void log_send_count(uint32_t count)
{
	uint32_t address;
	if(count > TOTAL_LOG_ENTRIES)
	{
		count = TOTAL_LOG_ENTRIES; // Limit count to the total number of log entries
	}
	if(count == 0)
	{
		return; // No logs to send
	}
	const uint32_t capacity = MB85RC256V_MAX_ADDRESS + 1U;
	// Send the requested slots immediately before the next write position.
	address = (current_log_address + capacity - count * LOG_ENTRY_SIZE) % capacity;

	log_entry_t entry = {0};
	for(uint16_t log_index = 0; log_index < count; log_index++)
	{
		entry = log_read(address);
		UART_PC_SendData((uint8_t *)&entry, LOG_ENTRY_SIZE);

		address += LOG_ENTRY_SIZE;
		if(address > MB85RC256V_MAX_ADDRESS)
		{
			address = 0;
		}
	}
}
