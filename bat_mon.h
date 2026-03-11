/*
 * bat_mon.h
 *
 * Created on: Mar 11, 2026
 * Author: Antarikchya
 */

#ifndef INC_BAT_MON_H_
#define INC_BAT_MON_H_

#include "main.h"

// --- BATTERY DATA STRUCTURE ---
typedef struct {
    uint16_t raw_val;
    float voltage;
} BAT_ProcessedData;

// --- HARDWARE CALIBRATION ---
// Derived from NuttX math: (1100 + 931) / 931
#define BAT_MON_MULTIPLIER 2.1815f
#define SYSTEM_VREF        3.3f

// --- FUNCTION PROTOTYPES ---
void BAT_MON_Read(ADC_HandleTypeDef *hadc, BAT_ProcessedData *bat_data);

#endif /* INC_BAT_MON_H_ */
