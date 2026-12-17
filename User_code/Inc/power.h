/*
 * power.h
 *
 *  Created on: 17 gru 2026
 *      Author: sebaw
 */

#ifndef INC_POWER_H_
#define INC_POWER_H_

#include "log.h" // Include the log header for logging functionality

void Power_Cut(SourceType source, uint32_t data); // Function to cut power and log the event
void E_Stop_Pressed(); // Function to handle emergency stop press and log the event

#endif /* INC_POWER_H_ */
