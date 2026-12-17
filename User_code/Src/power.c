/*
 * power.c
 *
 *  Created on: 17 gru 2026
 *      Author: sebaw
 */

#include "power.h"
#include "main.h"

static void log_power_cut(SourceType source, uint32_t data);

void Power_Cut(SourceType source, uint32_t data)
{
	HAL_GPIO_WritePin(RELAY_GPIO_Port, RELAY_Pin, GPIO_PIN_SET); //Cut the power by switching relay
	log_power_cut(source, data); // Log the power cut event
}

void E_Stop_Pressed(void)
{
	log_entry_t entry = {0};
	entry.log_level = LOG_LEVEL_ERROR;
	entry.log_type = LOG_TYPE_EMERGENCY_STOP_TRIGGERED;

	log_write(&entry); // Log the emergency stop event
}

static void log_power_cut(SourceType source, uint32_t data)
{
	log_entry_t entry = {0};
	entry.log_level = (uint8_t)LOG_LEVEL_ERROR;
	entry.log_type = (uint8_t)LOG_TYPE_POWER_CUT;
	entry.power_cut.source = source;
	entry.power_cut.additional_info = data;

	log_write(&entry);
}
