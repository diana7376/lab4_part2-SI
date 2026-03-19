#ifndef POTENTIOMETER_DRIVER_H
#define POTENTIOMETER_DRIVER_H

/**
 * @file potentiometer_driver.h
 * @brief ECAL Driver - Senzor Analogic: Potentiometru
 * @details Nivel ECAL (Electronic Component Abstraction Layer)
 *          Interfata hardware-software pentru citirea potentiometrului
 *          prin ADC (10-bit, 0-1023).
 */

#include <Arduino.h>

// ─── Configurare Hardware ────────────────────────────────────────────────────
#define POT_PIN         A0      // Pin analogic potentiometru
#define POT_ADC_MIN     0       // Valoare minima ADC
#define POT_ADC_MAX     1023    // Valoare maxima ADC (10-bit)
#define POT_VOLT_MIN    0.0f    // Tensiune minima [V]
#define POT_VOLT_MAX    5.0f    // Tensiune maxima [V]  (Vref = 5V)
#define POT_PHYS_MIN    0.0f   // Valoare fizica minima (ex: 0%)
#define POT_PHYS_MAX    100.0f  // Valoare fizica maxima (ex: 100%)

// ─── API Driver ──────────────────────────────────────────────────────────────

/**
 * @brief Initializare driver potentiometru
 */
void POT_Init(void);

/**
 * @brief Citire valoare bruta ADC
 * @return Valoare RAW [0-1023]
 */
int POT_ReadRaw(void);

/**
 * @brief Conversie RAW -> Tensiune [V]
 * @param raw Valoare ADC bruta
 * @return Tensiune in Volti [0.0 - 5.0]
 */
float POT_RawToVoltage(int raw);

/**
 * @brief Conversie RAW -> Valoare procentuala [%]
 * @param raw Valoare ADC bruta
 * @return Procentaj [0.0 - 100.0]
 */
float POT_RawToPercent(int raw);

#endif // POTENTIOMETER_DRIVER_H
