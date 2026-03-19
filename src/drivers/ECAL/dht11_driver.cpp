/**
 * @file dht11_driver.cpp
 * @brief ECAL Driver - Implementare DHT11
 */

#include "drivers/ECAL/dht11_driver.h"

// Instanta globala a senzorului DHT
static DHT dht(DHT_PIN, DHT_TYPE);

void DHT11_Init(void) {
    dht.begin();
}

DHT11_Data_t DHT11_Read(void) {
    DHT11_Data_t data;

    // DHT11 necesita min 1s intre citiri - incearca de 3 ori
    for (int attempt = 0; attempt < 3; attempt++) {
        data.temperature = dht.readTemperature();
        data.humidity    = dht.readHumidity();

        if (!isnan(data.temperature) && !isnan(data.humidity)) {
            data.valid = true;
            return data;
        }
        delay(500); // asteapta inainte de retry
    }

    // Toate tentativele au esuat
    data.temperature = 0.0f;
    data.humidity    = 0.0f;
    data.valid       = false;
    return data;
}
