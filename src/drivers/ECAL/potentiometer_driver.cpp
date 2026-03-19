/**
 * @file potentiometer_driver.cpp
 * @brief ECAL Driver - Implementare Potentiometru
 */

#include "drivers/ECAL/potentiometer_driver.h"

void POT_Init(void) {
    // Pinul analogic nu necesita configurare explicita pe Arduino
    // pinMode este optional pentru intrari analogice
}

int POT_ReadRaw(void) {
    return analogRead(POT_PIN);
}

float POT_RawToVoltage(int raw) {
    // Formula: V = RAW * Vref / ADC_MAX
    return (float)raw * (POT_VOLT_MAX / (float)POT_ADC_MAX);
}

float POT_RawToPercent(int raw) {
    // Conversie liniara prin doua puncte:
    // (RAW_MIN, PHYS_MIN) si (RAW_MAX, PHYS_MAX)
    return POT_PHYS_MIN +
           ((POT_PHYS_MAX - POT_PHYS_MIN) * (float)(raw - POT_ADC_MIN))
           / (float)(POT_ADC_MAX - POT_ADC_MIN);
}
