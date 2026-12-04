#ifndef INC_WYSWIETLACZ_H_
#define INC_WYSWIETLACZ_H_

#include "stm32l476g_discovery_glass_lcd.h"


void Wyswietlacz_Init(void);

void Wyswietlacz_Print(const char *msg);

void Wyswietlacz_Clear(void);



#endif /* INC_WYSWIETLACZ_H_ */
