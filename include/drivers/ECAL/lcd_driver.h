#ifndef LCD_DRIVER_H
#define LCD_DRIVER_H

/**
 * @file lcd_driver.h
 * @brief ECAL Driver - Afisaj LCD 16x2 (I2C)
 * @details Nivel ECAL. Interfata de afisare pe LCD 16x2 cu adaptor I2C.
 *          Necesita biblioteca LiquidCrystal_I2C.
 *          Daca nu ai adaptor I2C, schimba adresa si folosesti direct LiquidCrystal.
 */

#include <Arduino.h>
#include <LiquidCrystal_I2C.h>

// ─── Configurare Hardware ────────────────────────────────────────────────────
#define LCD_I2C_ADDR    0x27    // Adresa I2C a LCD (0x27 sau 0x3F)
#define LCD_COLS        16
#define LCD_ROWS        2

// ─── API Driver ──────────────────────────────────────────────────────────────

/**
 * @brief Initializare LCD
 */
void LCD_Init(void);

/**
 * @brief Scriere text pe randul 1 (index 0)
 * @param text Text de afisat (max 16 caractere)
 */
void LCD_SetLine1(const char* text);

/**
 * @brief Scriere text pe randul 2 (index 1)
 * @param text Text de afisat (max 16 caractere)
 */
void LCD_SetLine2(const char* text);

/**
 * @brief Stergere display
 */
void LCD_Clear(void);

/**
 * @brief Activare/dezactivare backlight
 */
void LCD_SetBacklight(bool on);

#endif // LCD_DRIVER_H
