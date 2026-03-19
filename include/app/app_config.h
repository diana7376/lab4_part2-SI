#ifndef APP_CONFIG_H
#define APP_CONFIG_H

/**
 * @file app_config.h
 * @brief APP - Configuratie globala aplicatie si structuri de date partajate
 * @details Starea partajata intre task-urile de achizitie, conditionare si afisare.
 *          Variabilele volatile protejeaza accesul concurent in contextul Arduino
 *          (loop + ISR sau mai multe module cu recurrente diferite).
 */

#include <Arduino.h>

// ─── Recurente task-uri [ms] ─────────────────────────────────────────────────
#define TASK_ACQ_POT_MS      50     // Achizitie potentiometru: la 50ms
#define TASK_ACQ_DHT_MS     500     // Achizitie DHT11: la 500ms (limita senzor)
#define TASK_COND_MS         50     // Conditionare semnal: la 50ms
#define TASK_DISPLAY_MS     500     // Afisare LCD + raport serial: la 500ms

// ─── Structura stare potentiometru ──────────────────────────────────────────
typedef struct {
    int   raw;              // Valoare bruta ADC [0-1023]
    float voltage;          // Tensiune [V]
    float percent;          // Procent [%]
    float saturated;        // Dupa saturare [%]
    float filtered_median;  // Dupa filtru median [%]
    float filtered_wavg;    // Dupa mediere ponderata [%]
    float filtered_exp;     // Dupa filtru exponential [%]
    bool  alertActive;      // Stare alerta
} PotState_t;

// ─── Structura stare DHT11 ───────────────────────────────────────────────────
typedef struct {
    float temperature;          // Temperatura bruta [°C]
    float humidity;             // Umiditate bruta [%]
    float temp_saturated;       // Temperatura dupa saturare
    float temp_filtered_median; // Temperatura dupa filtru median
    float temp_filtered_wavg;   // Temperatura dupa mediere ponderata
    float temp_filtered_exp;    // Temperatura dupa filtru exponential
    float hum_filtered_exp;     // Umiditate dupa filtru exponential
    bool  valid;                // Citire valida
    bool  alertActive;          // Alerta temperatura
} DHTState_t;

// ─── Variabile globale partajate (definite in main.cpp) ─────────────────────
extern volatile PotState_t g_pot;
extern volatile DHTState_t g_dht;

#endif // APP_CONFIG_H
