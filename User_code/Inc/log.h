/*
 * log.h
 *
 *  Created on: 17 gru 2026
 *      Author: sebaw
 */

#ifndef INC_LOG_H_
#define INC_LOG_H_

#include "stdint.h"

#define LOG_ENTRY_SIZE 32 // Size of each log entry in bytes

typedef enum {
	LOG_LEVEL_DEBUG,
	LOG_LEVEL_INFO,
	LOG_LEVEL_WARN,
	LOG_LEVEL_ERROR
} LogLevel;

typedef enum {
	LOG_TYPE_EMPTY,
	LOG_TYPE_POWER_CUT,
	LOG_TYPE_EMERGENCY_STOP_TRIGGERED
	// Add other log types here
} LogType;

typedef enum {
	SOURCE_TYPE_H7_ALARM,
	SOURCE_TYPE_H7_REQUEST,
	SOURCE_TYPE_G4_ALARM,
	SOURCE_TYPE_G4_REQUEST,
	SOURCE_TYPE_SAFETY_CONTROLLER,
	SOURCE_TYPE_DC24V_LINE,
	SOURCE_TYPE_AC230V_LINE
} SourceType;

typedef struct {
	uint8_t data[20];
} log_empty_t;

typedef struct {
	SourceType source;
	uint32_t additional_info; // Optional field for additional information about the power cut
} log_power_cut_t;

typedef struct {
	uint32_t sequence_number;
	uint32_t timestamp;
	uint8_t log_level;
	uint8_t log_type;
	uint8_t reserved[2]; // Padding to align the union
	union {
		log_empty_t empty;
		log_power_cut_t power_cut;
	};
} log_entry_t;

_Static_assert(sizeof(log_entry_t) == LOG_ENTRY_SIZE, "Wrong log entry size");

void log_init(void);
void log_write(log_entry_t *entry);
log_entry_t log_read(uint32_t address);
void log_send_all_entries(void);
void log_send_count(uint32_t count);
void log_clear_all_entries(void);

#endif /* INC_LOG_H_ */
