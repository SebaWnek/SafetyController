/*
 * MB85RC256V.h
 *
 *  Created on: 16 gru 2026
 *      Author: sebaw
 */

#ifndef INC_MB85RC256V_H_
#define INC_MB85RC256V_H_

#include "stdint.h"

#define MB85RC256V_MAX_ADDRESS 0x7FFF // Maximum address for the MB85RC256V EEPROM (32KB)

void MB85RC256V_Init(void);
void MB85RC256V_WriteByte(uint16_t address, uint8_t data);
void MB85RC256V_WritePage(uint16_t address, uint8_t *data, uint16_t length);
void MB85RC256V_ReadByte(uint16_t address, uint8_t *data);
void MB85RC256V_ReadPage(uint16_t address, uint8_t *data, uint16_t length);

#endif /* INC_MB85RC256V_H_ */
