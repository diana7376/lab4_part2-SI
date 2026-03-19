#ifndef DHT11_DRIVER_H
#define DHT11_DRIVER_H

/**
 * @file dht11_driver.h
 * @brief ECAL Driver - Senzor Digital: DHT11 (Temperatura + Umiditate)
 * @details Nivel ECAL. Interfata hardware-software pentru senzorul DHT11
 *          prin protocolul 1-Wire. Returneaza temperatura [°C] si umiditatea [%].
 *          Necesita biblioteca DHT de la Adafruit.
 */

#include <Arduino.h>
#include <DHT.h>

// ─── Configurare Hardware ────────────────────────────────────────────────────
#define DHT_PIN         22      // Pin digital DHT11
#define DHT_TYPE        DHT11   // Tipul senzorului

// ─── Limite valide senzor (din datasheet DHT11) ──────────────────────────────
#define DHT_TEMP_MIN    0.0f    // Temperatura minima [°C]
#define DHT_TEMP_MAX    50.0f   // Temperatura maxima [°C]
#define DHT_HUM_MIN     20.0f   // Umiditate minima [%]
#define DHT_HUM_MAX     90.0f   // Umiditate maxima [%]

// ─── Structura de date senzor ────────────────────────────────────────────────
typedef struct {
    float temperature;  // [°C]
    float humidity;     // [%]
    bool  valid;        // true = citire valida, false = eroare
} DHT11_Data_t;

// ─── API Driver ──────────────────────────────────────────────────────────────

/**
 * @brief Initializare driver DHT11
 */
void DHT11_Init(void);

/**
 * @brief Citire date brute de la senzor
 * @return Structura cu temperatura, umiditate si flag de validitate
 */
DHT11_Data_t DHT11_Read(void);

#endif // DHT11_DRIVER_H
