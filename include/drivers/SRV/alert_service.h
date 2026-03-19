#ifndef ALERT_SERVICE_H
#define ALERT_SERVICE_H

/**
 * @file alert_service.h
 * @brief SRV Service - Detectie prag cu hysterezis
 * @details Nivel SRV. Implementeaza detectia depasirii pragurilor configurabile
 *          cu hysterezis si antibouncing (contor de confirmare).
 *          Previne oscilatiile alertei la valori aflate in proximitatea pragului.
 */

#include <Arduino.h>

// ─── Configurare praguri ─────────────────────────────────────────────────────

// Prag pentru potentiometru [%]
#define POT_ALERT_HIGH      75.0f   // Alerta daca > 75%
#define POT_ALERT_LOW       25.0f   // Alerta daca < 25%
#define POT_HYSTERESIS      3.0f    // Zona de hysterezis ±3%

// Prag pentru DHT11 temperatura [°C]
#define DHT_TEMP_ALERT_HIGH 26.0f   // Alerta daca temperatura > 26°C
#define DHT_TEMP_HYSTERESIS 1.0f    // Hysterezis ±1°C

// Antibouncing: numar de confirmare stare stabila
#define ALERT_CONFIRM_COUNT 3       // Min. 3 esantioane consecutive pentru schimbare

// ─── Structura stare alerta ──────────────────────────────────────────────────
typedef struct {
    bool  alertActive;      // true = alerta activa
    float value;            // Valoarea care a declansat alerta
    int   confirmCounter;   // Contor antibouncing
    bool  prevAlertState;   // Starea anterioara pentru tranzitie
} AlertState_t;

// ─── API Service ─────────────────────────────────────────────────────────────

/**
 * @brief Initializare structura de alerta
 * @param state Pointer la structura AlertState_t
 */
void ALERT_Init(AlertState_t* state);

/**
 * @brief Evaluare prag HIGH cu hysterezis si antibouncing
 * @param state     Structura de stare alerta (in/out)
 * @param value     Valoarea curenta de evaluat
 * @param threshold Pragul de alerta
 * @param hyst      Zona de hysterezis
 * @return true daca alerta este activa (stabila)
 */
bool ALERT_EvaluateHigh(AlertState_t* state, float value,
                         float threshold, float hyst);

/**
 * @brief Evaluare prag HIGH sau LOW cu hysterezis si antibouncing
 * @param state      Structura de stare alerta (in/out)
 * @param value      Valoarea curenta
 * @param threshHigh Prag superior
 * @param threshLow  Prag inferior
 * @param hyst       Zona de hysterezis
 * @return true daca alerta este activa
 */
bool ALERT_EvaluateRange(AlertState_t* state, float value,
                          float threshHigh, float threshLow, float hyst);

#endif // ALERT_SERVICE_H
