#ifndef INC_WYSWIETLACZ_H_
#define INC_WYSWIETLACZ_H_

#include "stm32l476g_discovery_glass_lcd.h"
#include <stdint.h>


#define LCD_CHAR_LIM 6U


void Wyswietlacz_Init(void);

void Wyswietlacz_Clear(uint8_t clear_bar);

void Wyswietlacz_Print(const char *msg);

void Wyswietlacz_PrintTmp(const char *msg, uint32_t dur_ms);

void Wyswietlacz_PrintLong(const char *msg, uint8_t reps, uint8_t spd_ms);

void Wyswietlacz_SetBar(uint8_t level);

void Wyswietlacz_ResetTimer(void);

void Wyswietlacz_CheckTmpClear(void);




#endif /* INC_WYSWIETLACZ_H_ */
