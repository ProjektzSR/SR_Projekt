#include "wyswietlacz.h"


void Wyswietlacz_Init(void) {
	BSP_LCD_GLASS_Init();
	BSP_LCD_GLASS_Contrast(LCD_CONTRASTLEVEL_7); // Podniesienie napięcia kontrastu do ~3.51V
	BSP_LCD_GLASS_Clear();
}

void Wyswietlacz_Print(const char *msg) {
	BSP_LCD_GLASS_Clear();
	BSP_LCD_GLASS_DisplayString((uint8_t *)msg);
}

void Wyswietlacz_Clear(void) {
	BSP_LCD_GLASS_Clear();
}
