#ifndef SIGNAL_CONDITIONING_H
#define SIGNAL_CONDITIONING_H

/**
 * @file signal_conditioning.h
 * @brief SRV Service - Conditionare semnal digital
 * @details Nivel SRV (Service Layer). Ofera servicii de conditionare
 *          pentru semnale analogice:
 *          - Saturare (clamp)
 *          - Filtru median (eliminare zgomot impulsionar - salt & pepper)
 *          - Mediere ponderata (eliminare zgomot uniform)
 *          - Filtru exponential (trece-jos de ordinul 1)
 */

#include <Arduino.h>

// ─── Configurare filtre ──────────────────────────────────────────────────────
#define MEDIAN_WINDOW_SIZE  5       // Fereastra filtru median (valori impare)
#define WAVG_WINDOW_SIZE    4       // Fereastra mediere ponderata
#define EXP_ALPHA           0.2f    // Factor filtru exponential [0.0-1.0]

// Ponderi pentru medierea ponderata (suma = 100)
// Valori recente au pondere mai mare
static const float WAVG_WEIGHTS[WAVG_WINDOW_SIZE] = {50.0f, 25.0f, 15.0f, 10.0f};

// ─── Structura de date conditionare ─────────────────────────────────────────
typedef struct {
    float raw;          // Valoare bruta ADC convertita
    float saturated;    // Dupa saturare
    float median;       // Dupa filtru median
    float weighted_avg; // Dupa mediere ponderata
    float exponential;  // Dupa filtru exponential
} ConditionedSignal_t;

// ─── API Service ─────────────────────────────────────────────────────────────

/**
 * @brief Initializare bufferele interne de filtrare
 */
void SIG_Init(void);

/**
 * @brief Saturare valoare intre limite
 * @param value  Valoarea de intrare
 * @param minVal Limita minima
 * @param maxVal Limita maxima
 * @return Valoarea saturata
 */
float SIG_Saturate(float value, float minVal, float maxVal);

/**
 * @brief Filtru median - elimina zgomot impulsionar (salt & pepper)
 * @param newValue Noua valoare de intrare
 * @param bufferId ID buffer (0 = POT, 1 = DHT_temp, 2 = DHT_hum)
 * @return Mediana ferestrei curente
 */
float SIG_MedianFilter(float newValue, int bufferId);

/**
 * @brief Mediere ponderata - elimina zgomot uniform
 * @param newValue Noua valoare de intrare
 * @param bufferId ID buffer (0 = POT, 1 = DHT_temp, 2 = DHT_hum)
 * @return Media ponderata
 */
float SIG_WeightedAvgFilter(float newValue, int bufferId);

/**
 * @brief Filtru exponential (trece-jos ordinul 1)
 * @param newValue      Noua valoare de intrare
 * @param previousValue Valoarea filtrata anterioara
 * @param alpha         Factor de filtrare [0.0-1.0]
 * @return Valoarea filtrata
 */
float SIG_ExponentialFilter(float newValue, float previousValue, float alpha);

/**
 * @brief Aplica lantul complet de conditionare pe un semnal analogic
 * @param raw      Valoarea bruta de intrare
 * @param minVal   Limita minima saturare
 * @param maxVal   Limita maxima saturare
 * @param bufferId ID buffer intern (0 = POT, 1 = DHT)
 * @param prevExp  Valoarea anterioara pentru filtrul exponential
 * @return Structura cu toate valorile intermediare
 */
ConditionedSignal_t SIG_ProcessAnalog(float raw, float minVal, float maxVal,
                                       int bufferId, float prevExp);

#endif // SIGNAL_CONDITIONING_H
