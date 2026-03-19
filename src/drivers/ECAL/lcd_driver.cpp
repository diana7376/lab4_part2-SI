/**
 * @file lcd_driver.cpp
 * @brief ECAL Driver - Implementare LCD 16x2 I2C
 */

#include "drivers/ECAL/lcd_driver.h"

static LiquidCrystal_I2C lcd(LCD_I2C_ADDR, LCD_COLS, LCD_ROWS);

void LCD_Init(void) {
    lcd.init();
    lcd.backlight();
    lcd.clear();
}

void LCD_SetLine1(const char* text) {
    lcd.setCursor(0, 0);
    // Padding cu spatii pentru a sterge caractere vechi
    char buf[17];
    snprintf(buf, sizeof(buf), "%-16s", text);
    lcd.print(buf);
}

void LCD_SetLine2(const char* text) {
    lcd.setCursor(0, 1);
    char buf[17];
    snprintf(buf, sizeof(buf), "%-16s", text);
    lcd.print(buf);
}

void LCD_Clear(void) {
    lcd.clear();
}

void LCD_SetBacklight(bool on) {
    if (on) lcd.backlight();
    else    lcd.noBacklight();
}
