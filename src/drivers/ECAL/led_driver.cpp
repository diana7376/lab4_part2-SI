/**
 * @file led_driver.cpp
 * @brief ECAL Driver - Implementare LED-uri de stare
 */

#include "drivers/ECAL/led_driver.h"

void LED_Init(void) {
    pinMode(LED_GREEN_PIN, OUTPUT);
    pinMode(LED_RED_PIN,   OUTPUT);
    digitalWrite(LED_GREEN_PIN, LOW);
    digitalWrite(LED_RED_PIN,   LOW);
}

void LED_Green_Set(bool on) {
    digitalWrite(LED_GREEN_PIN, on ? HIGH : LOW);
}

void LED_Red_Set(bool on) {
    digitalWrite(LED_RED_PIN, on ? HIGH : LOW);
}

void LED_SetAlert(bool alert) {
    LED_Green_Set(!alert);
    LED_Red_Set(alert);
}
