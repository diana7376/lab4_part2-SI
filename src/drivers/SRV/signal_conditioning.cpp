/**
 * @file signal_conditioning.cpp
 * @brief SRV Service - Implementare conditionare semnal
 *
 * Lant conditionare:
 *   RAW -> [Saturare] -> [Filtru Median] -> [Mediere Ponderata] -> [Exp Filter]
 */

#include "drivers/SRV/signal_conditioning.h"
#include <string.h> // pentru memcpy

// ─── Buffere interne ─────────────────────────────────────────────────────────
// 3 buffere: [0]=POT, [1]=DHT_temp, [2]=DHT_hum

static float  medianBuf[3][MEDIAN_WINDOW_SIZE];
static int    medianIdx[3];
static bool   medianFull[3];

static float  wavgBuf[3][WAVG_WINDOW_SIZE];
static int    wavgIdx[3];
static bool   wavgFull[3];

// ─── Initializare ────────────────────────────────────────────────────────────

void SIG_Init(void) {
    for (int i = 0; i < 3; i++) {
        medianIdx[i]  = 0;
        medianFull[i] = false;
        wavgIdx[i]    = 0;
        wavgFull[i]   = false;

        for (int j = 0; j < MEDIAN_WINDOW_SIZE; j++) medianBuf[i][j] = 0.0f;
        for (int j = 0; j < WAVG_WINDOW_SIZE;  j++) wavgBuf[i][j]   = 0.0f;
    }
}

// ─── Saturare ────────────────────────────────────────────────────────────────

float SIG_Saturate(float value, float minVal, float maxVal) {
    if (value < minVal) return minVal;
    if (value > maxVal) return maxVal;
    return value;
}

// ─── Filtru Median ───────────────────────────────────────────────────────────

// Helper: insertion sort pentru fereastra mica
static float getMedian(float* arr, int size) {
    float sorted[MEDIAN_WINDOW_SIZE];
    memcpy(sorted, arr, size * sizeof(float));

    // Insertion sort
    for (int i = 1; i < size; i++) {
        float key = sorted[i];
        int j = i - 1;
        while (j >= 0 && sorted[j] > key) {
            sorted[j + 1] = sorted[j];
            j--;
        }
        sorted[j + 1] = key;
    }
    return sorted[size / 2];
}

float SIG_MedianFilter(float newValue, int bufferId) {
    // Adauga noua valoare in buffer circular
    medianBuf[bufferId][medianIdx[bufferId]] = newValue;
    medianIdx[bufferId] = (medianIdx[bufferId] + 1) % MEDIAN_WINDOW_SIZE;

    if (medianIdx[bufferId] == 0) medianFull[bufferId] = true;

    int size = medianFull[bufferId] ? MEDIAN_WINDOW_SIZE : medianIdx[bufferId];
    if (size == 0) return newValue;

    return getMedian(medianBuf[bufferId], size);
}

// ─── Mediere Ponderata ───────────────────────────────────────────────────────

float SIG_WeightedAvgFilter(float newValue, int bufferId) {
    // Adauga noua valoare in buffer circular
    wavgBuf[bufferId][wavgIdx[bufferId]] = newValue;
    wavgIdx[bufferId] = (wavgIdx[bufferId] + 1) % WAVG_WINDOW_SIZE;

    if (wavgIdx[bufferId] == 0) wavgFull[bufferId] = true;

    int size = wavgFull[bufferId] ? WAVG_WINDOW_SIZE : wavgIdx[bufferId];
    if (size == 0) return newValue;

    // Calculul mediei ponderate
    // Valoarea cea mai recenta are ponderea cea mai mare (WAVG_WEIGHTS[0])
    float weightedSum = 0.0f;
    float weightTotal = 0.0f;

    for (int i = 0; i < size; i++) {
        // Indexul cel mai recent e (wavgIdx[bufferId] - 1 + WAVG_WINDOW_SIZE) % size
        int bufIdx = ((wavgIdx[bufferId] - 1 - i) + WAVG_WINDOW_SIZE) % WAVG_WINDOW_SIZE;
        float w = (i < WAVG_WINDOW_SIZE) ? WAVG_WEIGHTS[i] : 1.0f;
        weightedSum += wavgBuf[bufferId][bufIdx] * w;
        weightTotal += w;
    }

    return (weightTotal > 0.0f) ? (weightedSum / weightTotal) : newValue;
}

// ─── Filtru Exponential ──────────────────────────────────────────────────────

float SIG_ExponentialFilter(float newValue, float previousValue, float alpha) {
    // Vfiltrat(n) = alpha * Vnew(n) + (1 - alpha) * Vfiltrat(n-1)
    return alpha * newValue + (1.0f - alpha) * previousValue;
}

// ─── Lant complet conditionare ───────────────────────────────────────────────

ConditionedSignal_t SIG_ProcessAnalog(float raw, float minVal, float maxVal,
                                       int bufferId, float prevExp) {
    ConditionedSignal_t result;

    result.raw          = raw;
    result.saturated    = SIG_Saturate(raw, minVal, maxVal);
    result.median       = SIG_MedianFilter(result.saturated, bufferId);
    result.weighted_avg = SIG_WeightedAvgFilter(result.median, bufferId);
    result.exponential  = SIG_ExponentialFilter(result.weighted_avg, prevExp, EXP_ALPHA);

    return result;
}
