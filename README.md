# Lab 4 – Varianta C (100%) | SEI – Senzori: Achiziție și Condiționare Semnal

## Componente utilizate
- Arduino Mega 2560
- Potentiometru 10kΩ (senzor analogic)
- DHT11 (senzor digital – temperatură + umiditate)
- LCD 16x2 cu adaptor I2C
- LED Verde + LED Roșu
- Rezistențe: 2× 220Ω (LED), 1× 10kΩ (pull-up DHT11)
- Breadboard + fire jumper

---

## Schema de conectare

```
POTENTIOMETRU
  Pin stânga  → GND
  Pin mijloc  → A0 (Arduino Mega)
  Pin dreapta → 5V

DHT11
  VCC  → 5V
  GND  → GND
  DATA → Pin 2  (cu rezistență pull-up 10kΩ între DATA și 5V)

LCD 16x2 (I2C)
  VCC → 5V
  GND → GND
  SDA → Pin 20 (SDA pe Mega)
  SCL → Pin 21 (SCL pe Mega)
  (adresa I2C implicita: 0x27 – daca nu merge, incearca 0x3F)

LED Verde  → Pin 7  → rezistenta 220Ω → LED → GND
LED Rosu   → Pin 8  → rezistenta 220Ω → LED → GND
```

---

## Structura proiectului

```
lab4_varianta_c/
├── platformio.ini
├── include/
│   ├── app/
│   │   └── app_config.h          ← Configuratie globala + structuri partajate
│   └── drivers/
│       ├── ECAL/
│       │   ├── potentiometer_driver.h   ← Driver senzor analogic
│       │   ├── dht11_driver.h           ← Driver senzor digital
│       │   ├── lcd_driver.h             ← Driver afisaj LCD I2C
│       │   └── led_driver.h             ← Driver LED-uri stare
│       └── SRV/
│           ├── signal_conditioning.h    ← Serviciu filtrare semnal
│           └── alert_service.h          ← Serviciu detectie prag + hysterezis
└── src/
    ├── main.cpp                         ← Aplicatie principala (4 task-uri)
    └── drivers/
        ├── ECAL/
        │   ├── potentiometer_driver.cpp
        │   ├── dht11_driver.cpp
        │   ├── lcd_driver.cpp
        │   └── led_driver.cpp
        └── SRV/
            ├── signal_conditioning.cpp
            └── alert_service.cpp
```

---

## Arhitectura pe nivele

```
┌──────────────────────────────────────────────────┐
│  APP – Aplicatie (main.cpp)                      │
│  ┌──────────────┐ ┌──────────────┐               │
│  │ Task AcqPOT  │ │ Task AcqDHT  │  (achizitie)  │
│  │    50ms      │ │   500ms      │               │
│  └──────────────┘ └──────────────┘               │
│  ┌──────────────┐ ┌──────────────┐               │
│  │ Task Cond.   │ │ Task Display │  (procesare)  │
│  │    50ms      │ │   500ms      │               │
│  └──────────────┘ └──────────────┘               │
├──────────────────────────────────────────────────┤
│  SRV – Servicii                                  │
│   signal_conditioning  │  alert_service           │
│   (saturare, median,   │  (prag + hysterezis +   │
│    wavg, exponential)  │   antibouncing)          │
├──────────────────────────────────────────────────┤
│  ECAL – Drivere Componente                       │
│   potentiometer_driver │ dht11_driver             │
│   lcd_driver           │ led_driver               │
└──────────────────────────────────────────────────┘
```

---

## Lantul de conditionare semnal

```
RAW (ADC 0-1023)
    │
    ▼
[POT_RawToPercent]  →  valoare [0-100%]
    │
    ▼
[Saturare]          →  clamp intre MIN si MAX
    │
    ▼
[Filtru Median]     →  elimina zgomot impulsionar (salt & pepper)
    │                   fereastra: 5 esantioane, mediana din buffer circular
    ▼
[Mediere Ponderata] →  elimina zgomot uniform
    │                   ponderi: [50, 25, 15, 10]
    ▼
[Filtru Exponential]→  trece-jos ordinul 1
                        Vf(n) = 0.2*Vnew + 0.8*Vf(n-1)
```

---

## Praguri de alertă

| Senzor       | Conditie              | Hysterezis | Antibouncing |
|--------------|-----------------------|------------|--------------|
| Potentiometru| > 75% sau < 25%       | ± 3%       | 3 esantioane |
| DHT11 Temp   | > 30°C                | ± 1°C      | 3 esantioane |

---

## Comportament LED-uri

| Stare                  | LED Verde | LED Rosu |
|------------------------|-----------|----------|
| Toate valorile normale | ON        | OFF      |
| Oricare alerta activa  | OFF       | ON       |

---

## Afisaj LCD (alterneaza la 500ms)

**Ecran 1 – Potentiometru:**
```
POT: 42.3%
V:2.11V  OK
```
sau daca alerta:
```
POT: 82.5%
ALERT:82%>25/75
```

**Ecran 2 – DHT11:**
```
T:24.5C H:58%
DHT11 OK
```
sau daca alerta:
```
T:32.1C H:61%
TEMP ALERT!>30C
```

---

## Raport Serial (la 500ms, 115200 baud)

```
========================================
[POT] RAW=512 V=2.50V  %=50.0%
      SAT=50.0%  MED=49.8%  WAVG=50.1%  EXP=50.0%
      ALERT=nu
[DHT] T_raw=24.5C  H_raw=58.0%
      T_sat=24.5  T_med=24.4  T_wavg=24.5  T_exp=24.5C  H_exp=57.8%
      ALERT=nu
========================================
```

---

## Instalare si utilizare

### PlatformIO (recomandat)
1. Deschide folderul `lab4_varianta_c` in VS Code cu extensia PlatformIO
2. Librariile se instaleaza automat din `platformio.ini`
3. Compileaza: `Ctrl+Alt+B`
4. Incarca pe placa: `Ctrl+Alt+U`
5. Monitor serial: `Ctrl+Alt+S`

### Arduino IDE
1. Instaleaza manual librariile:
   - `DHT sensor library` (Adafruit)
   - `Adafruit Unified Sensor`
   - `LiquidCrystal_I2C` (marcoschwartz)
2. Copiaza fisierele `.h` in folderul sketch-ului
3. Copiaza continutul `main.cpp` in fisierul `.ino`

---

## Depanare frecventa

| Problema               | Cauza posibila              | Solutie                          |
|------------------------|-----------------------------|----------------------------------|
| LCD nu afiseaza nimic  | Adresa I2C gresita          | Schimba `0x27` cu `0x3F`         |
| DHT11 ERR mereu        | Lipsa rezistenta pull-up    | Adauga 10kΩ intre DATA si 5V    |
| Valori ADC instabile   | Fir A0 prost conectat       | Verifica contactul pe breadboard |
| LED-urile nu se aprind | Rezistenta lipsa/polaritate | Verifica directia LED si 220Ω   |
