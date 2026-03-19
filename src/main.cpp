/**
 * ============================================================================
 * @file main.cpp (lab4_varianta_c.ino)
 * @brief Laborator 4 - Varianta C (100%) - Doi Senzori + Afisare LCD
 * @details
 *   Sistem modular de monitorizare cu doi senzori:
 *   - Senzor ANALOGIC:  Potentiometru (A0) → valoare % cu lant conditionare
 *   - Senzor DIGITAL:   DHT11 (pin 2)  → temperatura + umiditate
 *
 *   Arhitectura software pe nivele:
 *   ┌─────────────────────────────────────────────┐
 *   │  APP - Aplicatie (main.cpp)                 │
 *   │   ├── Task Achizitie POT  (50ms)            │
 *   │   ├── Task Achizitie DHT  (500ms)           │
 *   │   ├── Task Conditionare   (50ms)            │
 *   │   └── Task Afisare        (500ms)           │
 *   ├─────────────────────────────────────────────┤
 *   │  SRV - Servicii                             │
 *   │   ├── signal_conditioning (filtre)          │
 *   │   └── alert_service (prag + hysterezis)     │
 *   ├─────────────────────────────────────────────┤
 *   │  ECAL - Drivere Componente                  │
 *   │   ├── potentiometer_driver                  │
 *   │   ├── dht11_driver                          │
 *   │   ├── lcd_driver                            │
 *   │   └── led_driver                            │
 *   └─────────────────────────────────────────────┘
 *
 *   Conexiuni hardware:
 *   - Potentiometru: VCC=5V, GND=GND, OUT=A0
 *   - DHT11:         VCC=5V, GND=GND, DATA=pin2 (cu rezistenta pull-up 10K)
 *   - LCD I2C:       VCC=5V, GND=GND, SDA=pin20, SCL=pin21 (Mega I2C)
 *   - LED Verde:     pin7 → rezistenta 220Ω → LED → GND
 *   - LED Rosu:      pin8 → rezistenta 220Ω → LED → GND
 *
 * @author  Student SEI - Lab4 Varianta C
 * @date    2025
 * ============================================================================
 */

// ─── Include-uri drivere ECAL ────────────────────────────────────────────────
#include "drivers/ECAL/potentiometer_driver.h"
#include "drivers/ECAL/dht11_driver.h"
#include "drivers/ECAL/lcd_driver.h"
#include "drivers/ECAL/led_driver.h"

// ─── Include-uri servicii SRV ────────────────────────────────────────────────
#include "drivers/SRV/signal_conditioning.h"
#include "drivers/SRV/alert_service.h"

// ─── Include configuratie aplicatie ──────────────────────────────────────────
#include "app/app_config.h"

// ─── Variabile globale de stare (partajate intre task-uri) ───────────────────
volatile PotState_t g_pot;
volatile DHTState_t g_dht;

// ─── Stari alerte ─────────────────────────────────────────────────────────────
static AlertState_t potAlert;
static AlertState_t dhtTempAlert;

// ─── Timere task-uri ─────────────────────────────────────────────────────────
static unsigned long lastAcqPot     = 0;
static unsigned long lastAcqDHT     = 0;
static unsigned long lastCond       = 0;
static unsigned long lastDisplay    = 0;

// ─── Valori anterioare pentru filtrul exponential ────────────────────────────
static float prevExpPot     = 0.0f;
static float prevExpDHTtemp = 25.0f;
static float prevExpDHThum  = 50.0f;

// ─── Stare afisaj LCD (pentru alternare intre senzori) ───────────────────────
static bool lcdShowDHT = false;

// =============================================================================
// TASK 1: Achizitie Potentiometru (la 50ms)
// =============================================================================
void Task_AcquirePot(void) {
    // Citire RAW de la ECAL driver
    int raw = POT_ReadRaw();

    // Stocare valori brute in starea globala
    g_pot.raw     = raw;
    g_pot.voltage = POT_RawToVoltage(raw);
    g_pot.percent = POT_RawToPercent(raw);
}

// =============================================================================
// TASK 2: Achizitie DHT11 (la 500ms - limita hardware senzor)
// =============================================================================
void Task_AcquireDHT(void) {
    DHT11_Data_t data = DHT11_Read();

    g_dht.temperature = data.temperature;
    g_dht.humidity    = data.humidity;
    g_dht.valid       = data.valid;
}

// =============================================================================
// TASK 3: Conditionare Semnal (la 50ms)
//   Lant: RAW -> [Saturare] -> [Median] -> [Mediere Ponderata] -> [Exponential]
// =============================================================================
void Task_Conditioning(void) {

    // ── Conditionare Potentiometru (semnal analogic %) ────────────────────────
    ConditionedSignal_t potResult = SIG_ProcessAnalog(
        g_pot.percent,          // Valoarea de conditionat [%]
        POT_PHYS_MIN,           // Limita min saturare [0%]
        POT_PHYS_MAX,           // Limita max saturare [100%]
        0,                      // Buffer ID pentru potentiometru
        prevExpPot              // Valoarea anterioara filtru exp
    );

    g_pot.saturated       = potResult.saturated;
    g_pot.filtered_median = potResult.median;
    g_pot.filtered_wavg   = potResult.weighted_avg;
    g_pot.filtered_exp    = potResult.exponential;
    prevExpPot            = potResult.exponential;

    // Detectie alerta prag POT: alerta daca > 75% sau < 25%
    bool potAlertResult = ALERT_EvaluateRange(
        &potAlert,
        g_pot.filtered_exp,
        POT_ALERT_HIGH,     // 75%
        POT_ALERT_LOW,      // 25%
        POT_HYSTERESIS      // ±3%
    );
    g_pot.alertActive = potAlertResult;

    // ── Conditionare DHT11 Temperatura (semnal digital) ───────────────────────
    if (g_dht.valid) {
        ConditionedSignal_t dhtResult = SIG_ProcessAnalog(
            g_dht.temperature,
            DHT_TEMP_MIN,   // 0°C
            DHT_TEMP_MAX,   // 50°C
            1,              // Buffer ID pentru DHT temp
            prevExpDHTtemp
        );

        g_dht.temp_saturated       = dhtResult.saturated;
        g_dht.temp_filtered_median = dhtResult.median;
        g_dht.temp_filtered_wavg   = dhtResult.weighted_avg;
        g_dht.temp_filtered_exp    = dhtResult.exponential;
        prevExpDHTtemp             = dhtResult.exponential;

        // Conditionare umiditate (filtru exp simplu)
        g_dht.hum_filtered_exp = SIG_ExponentialFilter(
            g_dht.humidity, prevExpDHThum, EXP_ALPHA
        );
        prevExpDHThum = g_dht.hum_filtered_exp;

        // Detectie alerta temperatura DHT > 30°C
        bool dhtAlertResult = ALERT_EvaluateHigh(
            &dhtTempAlert,
            g_dht.temp_filtered_exp,
            DHT_TEMP_ALERT_HIGH,    // 30°C
            DHT_TEMP_HYSTERESIS     // ±1°C
        );
        g_dht.alertActive = dhtAlertResult;
    }

    // ── Control LED-uri ────────────────────────────────────────────────────────
    // LED rosu = alerta activa pe oricare senzor
    bool anyAlert = g_pot.alertActive || g_dht.alertActive;
    LED_SetAlert(anyAlert);
}

// =============================================================================
// TASK 4: Afisare si Raportare (la 500ms)
//   - LCD: alterneaza intre POT si DHT la fiecare ciclu
//   - Serial: raport structurat cu toate valorile intermediare
// =============================================================================
void Task_Display(void) {
    char line1[17], line2[17];

    // ── LCD: alternare afisare POT / DHT ─────────────────────────────────────
    if (!lcdShowDHT) {
        // Ecran 1: Potentiometru
        // Linia 1: "POT: 42% 2.1V"
        int pct = (int)g_pot.filtered_exp;
        int v_int = (int)g_pot.voltage;
        int v_dec = (int)((g_pot.voltage - v_int) * 10);
        snprintf(line1, sizeof(line1), "POT:%3d%% %d.%dV", pct, v_int, v_dec);
        // Linia 2: stare
        if (g_pot.alertActive) {
            snprintf(line2, sizeof(line2), "!! ALERTA POT !!");
        } else {
            snprintf(line2, sizeof(line2), "Status: OK");
        }
    } else {
        // Ecran 2: DHT11
        if (g_dht.valid) {
            // Linia 1: "T:24.5C H:58%"
            int t_int = (int)g_dht.temp_filtered_exp;
            int t_dec = (int)((g_dht.temp_filtered_exp - t_int) * 10);
            int h = (int)g_dht.hum_filtered_exp;
            snprintf(line1, sizeof(line1), "T:%d.%dC H:%d%%", t_int, t_dec, h);
            // Linia 2: stare
            if (g_dht.alertActive) {
                snprintf(line2, sizeof(line2), "!! TEMP MARE !!");
            } else {
                snprintf(line2, sizeof(line2), "DHT: OK");
            }
        } else {
            snprintf(line1, sizeof(line1), "DHT11: EROARE");
            snprintf(line2, sizeof(line2), "Verif conexiune");
        }
    }
    LCD_SetLine1(line1);
    LCD_SetLine2(line2);
    lcdShowDHT = !lcdShowDHT;

    // ── Raport Serial Structurat ──────────────────────────────────────────────
    Serial.println(F("========================================"));
    Serial.print(F("[POT] RAW="));     Serial.print(g_pot.raw);
    Serial.print(F(" V="));            Serial.print(g_pot.voltage, 2);
    Serial.print(F("V  %="));          Serial.print(g_pot.percent, 1);
    Serial.println(F("%"));

    Serial.print(F("      SAT="));     Serial.print(g_pot.saturated, 1);
    Serial.print(F("%  MED="));        Serial.print(g_pot.filtered_median, 1);
    Serial.print(F("%  WAVG="));       Serial.print(g_pot.filtered_wavg, 1);
    Serial.print(F("%  EXP="));        Serial.print(g_pot.filtered_exp, 1);
    Serial.println(F("%"));
    Serial.print(F("      ALERT="));
    Serial.println(g_pot.alertActive ? F("DA!") : F("nu"));

    if (g_dht.valid) {
        Serial.print(F("[DHT] T_raw="));     Serial.print(g_dht.temperature, 1);
        Serial.print(F("C  H_raw="));        Serial.print(g_dht.humidity, 1);
        Serial.println(F("%"));
        Serial.print(F("      T_sat="));     Serial.print(g_dht.temp_saturated, 1);
        Serial.print(F("  T_med="));         Serial.print(g_dht.temp_filtered_median, 1);
        Serial.print(F("  T_wavg="));        Serial.print(g_dht.temp_filtered_wavg, 1);
        Serial.print(F("  T_exp="));         Serial.print(g_dht.temp_filtered_exp, 1);
        Serial.print(F("C  H_exp="));        Serial.print(g_dht.hum_filtered_exp, 1);
        Serial.println(F("%"));
        Serial.print(F("      ALERT="));
        Serial.println(g_dht.alertActive ? F("DA! Temp prea mare!") : F("nu"));
    } else {
        Serial.println(F("[DHT] EROARE citire senzor!"));
    }
    Serial.println(F("========================================"));
}

// =============================================================================
// SETUP
// =============================================================================
void setup() {
    Serial.begin(115200);
    Serial.println(F("[SEI Lab4 Varianta C] Initializare..."));

    // Initializare drivere ECAL
    POT_Init();
    LCD_Init();
    LED_Init();

    // DHT11 necesita 2s dupa pornire
    LCD_SetLine1("SEI Lab4 VarC");
    LCD_SetLine2("Init DHT11...");
    DHT11_Init();
    delay(2000);

    // Initializare servicii SRV
    SIG_Init();
    ALERT_Init(&potAlert);
    ALERT_Init(&dhtTempAlert);

    // Initializare stare globala
    g_pot.raw             = 0;
    g_pot.voltage         = 0.0f;
    g_pot.percent         = 0.0f;
    g_pot.saturated       = 0.0f;
    g_pot.filtered_median = 0.0f;
    g_pot.filtered_wavg   = 0.0f;
    g_pot.filtered_exp    = 0.0f;
    g_pot.alertActive     = false;

    g_dht.temperature          = 0.0f;
    g_dht.humidity             = 0.0f;
    g_dht.temp_saturated       = 0.0f;
    g_dht.temp_filtered_median = 0.0f;
    g_dht.temp_filtered_wavg   = 0.0f;
    g_dht.temp_filtered_exp    = 0.0f;
    g_dht.hum_filtered_exp     = 0.0f;
    g_dht.valid                = false;
    g_dht.alertActive          = false;

    LCD_SetLine2("Gata!");
    delay(500);
    LCD_Clear();

    Serial.println(F("[SEI Lab4 Varianta C] Gata. Monitorizare activa."));
}

// =============================================================================
// LOOP PRINCIPAL - Scheduler cooperativ bazat pe timere
// =============================================================================
void loop() {
    unsigned long now = millis();

    // Task 1: Achizitie Potentiometru (50ms)
    if (now - lastAcqPot >= TASK_ACQ_POT_MS) {
        lastAcqPot = now;
        Task_AcquirePot();
    }

    // Task 2: Achizitie DHT11 (500ms)
    if (now - lastAcqDHT >= TASK_ACQ_DHT_MS) {
        lastAcqDHT = now;
        Task_AcquireDHT();
    }

    // Task 3: Conditionare semnal (50ms)
    if (now - lastCond >= TASK_COND_MS) {
        lastCond = now;
        Task_Conditioning();
    }

    // Task 4: Afisare LCD + raport Serial (500ms)
    if (now - lastDisplay >= TASK_DISPLAY_MS) {
        lastDisplay = now;
        Task_Display();
    }
}
