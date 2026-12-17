/*
 * AT24C32.h
 *
 *  Created on: 16 gru 2026
 *      Author: sebaw
 */

#ifndef INC_AT24C32_H_
#define INC_AT24C32_H_

#include "stdint.h"

void AT24C32_Init(void);
void AT24C32_WriteByte(uint16_t address, uint8_t data);
void AT24C32_WritePage(uint16_t address, uint8_t* data, uint16_t length);
void AT24C32_WriteSequential(uint16_t address, uint8_t* data, uint16_t length);
uint8_t AT24C32_ReadByte(uint16_t address);
void AT24C32_ReadSequential(uint16_t address, uint8_t* buffer, uint16_t length);

#endif /* INC_AT24C32_H_ */
