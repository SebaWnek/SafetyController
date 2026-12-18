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
	LOG_LEVEL_DEBUG = 0U,
	LOG_LEVEL_INFO = 1U,
	LOG_LEVEL_WARN = 2U,
	LOG_LEVEL_ERROR = 3U
} LogLevel;

typedef enum {
	LOG_TYPE_EMPTY = 0U,
	LOG_TYPE_POWER_CUT = 1U,
	LOG_TYPE_TEXT = 2U,
	LOG_TYPE_EMERGENCY_STOP_TRIGGERED = 3U,
	LOG_TYPE_IP_ADDRESS_SET_FAILED = 4U,
	LOG_TYPE_UDP_SOCKET_BIND_FAILED = 5U,
	LOG_TYPE_UDP_SOCKET_RECEIVE_FAILED = 6U,
	LOG_TYPE_CM7_STARTED = 7U,
	LOG_TYPE_IP_ADDRESS_ACQUIRED = 8U,
	LOG_TYPE_UDP_SOCKET_CREATE_FAILED = 9U,
	LOG_TYPE_UDP_SERVER_STARTED = 10U,
	LOG_TYPE_UDP_PEER_CAPTURED = 11U,
	LOG_TYPE_SNTP_SERVER_RESOLVED = 12U,
	LOG_TYPE_SNTP_START_FAILED = 13U,
	LOG_TYPE_SNTP_CLIENT_STARTED = 14U,
	LOG_TYPE_SNTP_TIME_UPDATE_FAILED = 15U,
	LOG_TYPE_RTC_SYNCHRONIZED = 16U,
	LOG_TYPE_CM4_STARTED = 17U,
	LOG_TYPE_G4_I2C_ERROR = 18U,
	LOG_TYPE_G4_ENCODER_MAGNET_STATUS = 19U,
	LOG_TYPE_G4_UNKNOWN_FDCAN_MESSAGE = 20U,
	LOG_TYPE_G4_INVALID_MUX_CHANNEL = 21U
} LogType;

typedef enum {
	G4_I2C_OPERATION_MUX_SELECT = 0U,
	G4_I2C_OPERATION_ENCODER_INIT = 1U,
	G4_I2C_OPERATION_ENCODER_STATUS_READ = 2U,
	G4_I2C_OPERATION_ENCODER_DEBUG_READ = 3U,
	G4_I2C_OPERATION_ENCODER_ANGLE_READ = 4U
} G4_I2C_Operation;

typedef struct {
	uint8_t operation;
	uint8_t axis;
	uint8_t mux_channel;
	uint8_t hal_status;
	uint32_t hal_error;
} log_g4_i2c_error_t;

typedef struct {
	uint8_t axis;
	uint8_t status;
} log_g4_encoder_magnet_status_t;

typedef struct {
	uint32_t identifier;
} log_g4_unknown_fdcan_message_t;

typedef struct {
	uint8_t channel;
} log_g4_invalid_mux_channel_t;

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
	uint8_t seconds;
	uint8_t minutes;
	uint8_t hours;
	uint8_t day;
	uint8_t date;
	uint8_t month;
	uint8_t year;
} general_time_t;

typedef struct {
	uint8_t data[20];
} log_empty_t;

typedef struct {
	char text[20];
} log_text_t;

typedef struct {
	SourceType source;
	uint32_t additional_info; // Optional field for additional information about the power cut
} log_power_cut_t;

typedef struct {
	uint8_t octets[4];
} log_ip_address_t;

typedef struct {
	uint16_t port;
} log_udp_server_t;

typedef struct {
	uint8_t address[4];
	uint16_t port;
} log_udp_endpoint_t;

typedef struct {
	uint32_t status;
} log_status_t;

typedef struct {
	uint32_t sequence_number;
	uint32_t timestamp;
	uint8_t log_level;
	uint8_t log_type;
	uint8_t reserved[2]; // Padding to align the union
	union {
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
} log_entry_t;

_Static_assert(sizeof(log_entry_t) == LOG_ENTRY_SIZE, "Wrong log entry size");
_Static_assert(sizeof(general_time_t) == 7U, "Unexpected synchronized time payload size");
_Static_assert(sizeof(log_udp_endpoint_t) == 6U, "Unexpected UDP endpoint payload size");
_Static_assert(sizeof(log_g4_i2c_error_t) == 8U, "Unexpected G4 I2C log payload size");
_Static_assert(sizeof(log_g4_encoder_magnet_status_t) == 2U, "Unexpected G4 magnet log payload size");
_Static_assert(sizeof(log_g4_unknown_fdcan_message_t) == 4U, "Unexpected G4 FDCAN log payload size");
_Static_assert(sizeof(log_g4_invalid_mux_channel_t) == 1U, "Unexpected G4 mux log payload size");

void log_init(void);
void log_write(log_entry_t *entry);
log_entry_t log_read(uint32_t address);
void log_send_all_entries(void);
void log_send_count(uint32_t count);
void log_clear_all_entries(void);

#endif /* INC_LOG_H_ */
