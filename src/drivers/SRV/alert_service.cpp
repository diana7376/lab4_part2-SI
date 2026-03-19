/**
 * @file alert_service.cpp
 * @brief SRV Service - Implementare detectie prag cu hysterezis
 *
 * Algoritm hysterezis + antibouncing:
 *   - Daca valoare > threshold+hyst → candidat alerta ON
 *   - Daca valoare < threshold-hyst → candidat alerta OFF
 *   - Zona [threshold-hyst, threshold+hyst] → mentine starea anterioara
 *   - Schimbarea starii se confirma dupa ALERT_CONFIRM_COUNT esantioane consecutive
 */

#include "drivers/SRV/alert_service.h"

void ALERT_Init(AlertState_t* state) {
    state->alertActive    = false;
    state->value          = 0.0f;
    state->confirmCounter = 0;
    state->prevAlertState = false;
}

bool ALERT_EvaluateHigh(AlertState_t* state, float value,
                         float threshold, float hyst) {
    state->value = value;

    bool candidateAlert;

    if (value > (threshold + hyst)) {
        candidateAlert = true;
    } else if (value < (threshold - hyst)) {
        candidateAlert = false;
    } else {
        // Zona de incertitudine: mentine starea curenta
        return state->alertActive;
    }

    // Antibouncing cu contor
    if (candidateAlert == state->prevAlertState) {
        state->confirmCounter++;
        if (state->confirmCounter >= ALERT_CONFIRM_COUNT) {
            state->alertActive    = candidateAlert;
            state->confirmCounter = ALERT_CONFIRM_COUNT; // Plafon
        }
    } else {
        // Resetare contor la schimbare de directie
        state->confirmCounter = 0;
        state->prevAlertState = candidateAlert;
    }

    return state->alertActive;
}

bool ALERT_EvaluateRange(AlertState_t* state, float value,
                          float threshHigh, float threshLow, float hyst) {
    state->value = value;

    bool candidateAlert;

    if (value > (threshHigh + hyst) || value < (threshLow - hyst)) {
        candidateAlert = true;
    } else if (value < (threshHigh - hyst) && value > (threshLow + hyst)) {
        candidateAlert = false;
    } else {
        return state->alertActive;
    }

    if (candidateAlert == state->prevAlertState) {
        state->confirmCounter++;
        if (state->confirmCounter >= ALERT_CONFIRM_COUNT) {
            state->alertActive    = candidateAlert;
            state->confirmCounter = ALERT_CONFIRM_COUNT;
        }
    } else {
        state->confirmCounter = 0;
        state->prevAlertState = candidateAlert;
    }

    return state->alertActive;
}
