/*
 * wyswietlacz.c
 *
 *  Created on: Dec 2, 2026
 *      Author: Maciej Pasterz
 */


#include "wyswietlacz.h"


void Wyswietlacz_print(char *msg, uint8_t speed) {
	BSP_LCD_GLASS_Clear();
	BSP_LCD_GLASS_ScrollSentence((uint8_t *)msg, 2, speed);
	BSP_LCD_GLASS_Clear();
}
