/*
 * MB85RC256V.c
 *
 *  Created on: 16 gru 2026
 *      Author: sebaw
 */

#include "MB85RC256V.h"
#include "main.h"

#define MB85RC256V_ADDRESS 0b1010000 // I2C address of the MB85RC256V EEPROM

void MB85RC256V_Init(void)
{
	// Noting to do here
}
void MB85RC256V_WriteByte(uint16_t address, uint8_t data)
{
	if (HAL_I2C_Mem_Write(&hi2c1, MB85RC256V_ADDRESS << 1, address, I2C_MEMADD_SIZE_16BIT, &data, 1, HAL_MAX_DELAY) != HAL_OK)
	{
		Error_Handler();
	}
}
void MB85RC256V_WritePage(uint16_t address, uint8_t *data, uint16_t length)
{
	if (HAL_I2C_Mem_Write(&hi2c1, MB85RC256V_ADDRESS << 1, address, I2C_MEMADD_SIZE_16BIT, data, length, HAL_MAX_DELAY) != HAL_OK)
	{
		Error_Handler();
	}
}
void MB85RC256V_ReadByte(uint16_t address, uint8_t *data)
{
	if (HAL_I2C_Mem_Read(&hi2c1, MB85RC256V_ADDRESS << 1, address, I2C_MEMADD_SIZE_16BIT, data, 1, HAL_MAX_DELAY) != HAL_OK)
	{
		Error_Handler();
	}
}
void MB85RC256V_ReadPage(uint16_t address, uint8_t *data, uint16_t length)
{
	if (HAL_I2C_Mem_Read(&hi2c1, MB85RC256V_ADDRESS << 1, address, I2C_MEMADD_SIZE_16BIT, data, length, HAL_MAX_DELAY) != HAL_OK)
	{
		Error_Handler();
	}
}
