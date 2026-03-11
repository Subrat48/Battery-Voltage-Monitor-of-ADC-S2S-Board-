/*
 * bat_mon.c
 *
 * Created on: Mar 11, 2026
 * Author: Antarikchya
 */

#include "bat_mon.h"

// Memory address where ST stores the factory calibration for VREFINT at 3.3V
#define VREFINT_CAL_ADDR ((uint16_t*) (0x1FFF7A2A))

void BAT_MON_Read(ADC_HandleTypeDef *hadc, BAT_ProcessedData *bat_data)
{
    ADC_ChannelConfTypeDef sConfig = {0};
    uint32_t vref_raw = 0;

    /* =================================================================
     * STEP 1: ADAPTIVE VREFINT - READ TRUE BOARD VOLTAGE
     * ================================================================= */
    sConfig.Channel = ADC_CHANNEL_VREFINT;
    sConfig.Rank = 1;
    sConfig.SamplingTime = ADC_SAMPLETIME_480CYCLES; // VREFINT needs a long sample time
    HAL_ADC_ConfigChannel(hadc, &sConfig);

    HAL_ADC_Start(hadc);
    if (HAL_ADC_PollForConversion(hadc, 100) == HAL_OK) {
        vref_raw = HAL_ADC_GetValue(hadc);
    }
    HAL_ADC_Stop(hadc);

    // Calculate True VDDA (Board's actual power rail voltage)
    float true_vdda = SYSTEM_VREF; // Fallback to 3.3V
    if (vref_raw > 0) {
        uint16_t vrefint_cal = *VREFINT_CAL_ADDR;
        true_vdda = 3.3f * ((float)vrefint_cal / (float)vref_raw);
    }

    /* =================================================================
     * STEP 2: READ BATTERY PIN (CHANNEL 5)
     * ================================================================= */
    sConfig.Channel = ADC_CHANNEL_5;
    sConfig.Rank = 1;
    sConfig.SamplingTime = ADC_SAMPLETIME_144CYCLES;
    HAL_ADC_ConfigChannel(hadc, &sConfig);

    uint32_t adc_sum = 0;
    int num_samples = 50;

    for (int i = 0; i < num_samples; i++) {
        HAL_ADC_Start(hadc);
        if (HAL_ADC_PollForConversion(hadc, 10) == HAL_OK) {
            adc_sum += HAL_ADC_GetValue(hadc);
        }
        HAL_ADC_Stop(hadc);
        HAL_Delay(2); // Short delay
    }

    bat_data->raw_val = adc_sum / num_samples;

    /* =================================================================
     * STEP 3: CALCULATE EXACT ADAPTIVE VOLTAGE
     * ================================================================= */
    // Calculate pin voltage using the TRUE board voltage, not a hardcoded 3.3V!
    float pin_voltage = ((float)bat_data->raw_val / 4095.0f) * true_vdda;

    // Apply hardware multiplier + a tiny offset (Change the 0.0f if it is consistently off by 0.01V)
    bat_data->voltage = (pin_voltage * BAT_MON_MULTIPLIER) + 0.0f;
}
