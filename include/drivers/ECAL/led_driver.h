#ifndef LED_DRIVER_H
#define LED_DRIVER_H

/**
 * @file led_driver.h
 * @brief ECAL Driver - LED-uri de stare (Verde si Rosu)
 * @details Nivel ECAL. Control LED verde (normal) si rosu (alerta).
 */

#include <Arduino.h>

// ─── Configurare Hardware ────────────────────────────────────────────────────
#define LED_GREEN_PIN   7   // LED verde - stare normala
#define LED_RED_PIN     8   // LED rosu - stare alerta

// ─── API Driver ──────────────────────────────────────────────────────────────

void LED_Init(void);
void LED_Green_Set(bool on);
void LED_Red_Set(bool on);

/**
 * @brief Seteaza starea ambelor LED-uri simultan
 * @param alert true = alerta (rosu ON, verde OFF)
 *              false = normal (verde ON, rosu OFF)
 */
void LED_SetAlert(bool alert);

#endif // LED_DRIVER_H
