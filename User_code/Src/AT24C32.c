/*
 * AT24C32.c
 *
 *  Created on: 16 gru 2026
 *      Author: sebaw
 */

#include "AT24C32.h"
#include "main.h" // Include the main.h file to access the I2C handle

// @TODO: Solder A0 pin to change address, due to conflict with FRAM
#define AT24C32_ADDRESS 0b1010001 // 7-bit address for AT24C32

void AT24C32_Init(void)
{
	// TBD, there isn't much to initialize for AT24C32
}
void AT24C32_WriteByte(uint16_t address, uint8_t data)
{
	if (HAL_I2C_Mem_Write(&hi2c1, AT24C32_ADDRESS << 1, address, I2C_MEMADD_SIZE_16BIT, &data, 1, HAL_MAX_DELAY) != HAL_OK)
	{
		Error_Handler();
	}
}
void AT24C32_WritePage(uint16_t address, uint8_t* data, uint16_t length)
{
	if (length > 32) {
		// Handle error: length exceeds page size
		return;
	}
	if (address % 32 + length > 32) {
		// Handle error: data exceeds page boundary
		return;
	}
	if (HAL_I2C_Mem_Write(&hi2c1, AT24C32_ADDRESS << 1, address, I2C_MEMADD_SIZE_16BIT, data, length, HAL_MAX_DELAY) != HAL_OK)
	{
		Error_Handler();
	}
}
void AT24C32_WriteSequential(uint16_t address, uint8_t* data, uint16_t length)
{
	if (length < 32 && address % 32 + length <= 32) {
		AT24C32_WritePage(address, data, length);
	}
	else
	{
		// First chunk that may not be aligned to page boundary
		uint8_t firstChunkSize = 32 - (address % 32);
		AT24C32_WritePage(address, data, firstChunkSize);
		// Write remaining data in chunks of 32 bytes
		for (uint16_t i = firstChunkSize; i < length; i += 32) {
			uint16_t chunkSize = (length - i > 32) ? 32 : (length - i);
			AT24C32_WritePage(address + i, data + i, chunkSize);
		}
	}
}
uint8_t AT24C32_ReadByte(uint16_t address)
{
	uint8_t data = 0;
	if (HAL_I2C_Mem_Read(&hi2c1, AT24C32_ADDRESS << 1, address, I2C_MEMADD_SIZE_16BIT, &data, 1, HAL_MAX_DELAY) != HAL_OK)
	{
		Error_Handler();
	}
	return data;
}
void AT24C32_ReadSequential(uint16_t address, uint8_t* buffer, uint16_t length)
{
	if (HAL_I2C_Mem_Read(&hi2c1, AT24C32_ADDRESS << 1, address, I2C_MEMADD_SIZE_16BIT, buffer, length, HAL_MAX_DELAY) != HAL_OK)
	{
		Error_Handler();
	}
}
