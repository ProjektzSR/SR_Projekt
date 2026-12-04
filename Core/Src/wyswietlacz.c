#include "wyswietlacz.h"
#include <stdio.h>
#include <string.h>
#include <stdarg.h>


static char current_msg[LCD_CHAR_LIM - 1] = "";

static uint8_t tmp_active = 0;
static uint32_t tmp_tick = 0;
static uint32_t tmp_dur = 0;

void Wyswietlacz_Init(void) {
	BSP_LCD_GLASS_Init();
	BSP_LCD_GLASS_Contrast(LCD_CONTRASTLEVEL_7); // Podniesienie napięcia kontrastu do ~3.51V
	BSP_LCD_GLASS_Clear();
}

void Wyswietlacz_Clear(uint8_t clear_bar) {
	BSP_LCD_GLASS_Clear();
	if (clear_bar) BSP_LCD_GLASS_ClearBar(LCD_BAR_0 | LCD_BAR_1 | LCD_BAR_2 | LCD_BAR_3);

	current_msg[0] = '\0';
	tmp_active = 0;
}


void Wyswietlacz_Print(const char *msg) {
	if (msg == NULL) return;

	char safe_buf[LCD_CHAR_LIM + 1];
	strncpy(safe_buf, msg, LCD_CHAR_LIM);
	safe_buf[LCD_CHAR_LIM] = '\0';

	/* Aktualizuj ekran TYLKO jeśli nowy napis różni się od obecnego */
	if (strncmp(current_msg, safe_buf, LCD_CHAR_LIM) == 0) return;

//	BSP_LCD_GLASS_Clear();
	Wyswietlacz_Clear(0);
	BSP_LCD_GLASS_DisplayString((uint8_t *)safe_buf);
	strcpy(current_msg, safe_buf);
//	BSP_LCD_GLASS_Clear();
//	BSP_LCD_GLASS_DisplayString((uint8_t *)msg);
}



void Wyswietlacz_PrintTmp(const char *msg, uint32_t dur_ms) {
    Wyswietlacz_Print(msg);

    tmp_dur = dur_ms;
    tmp_tick = HAL_GetTick();
    tmp_active = 1;
}

void Wyswietlacz_PrintLong(const char *msg, uint8_t reps, uint8_t spd_ms) {
	if (msg == NULL) return;

//	BSP_LCD_GLASS_Clear();
//	current_msg[0] = '\0';
	Wyswietlacz_Clear(0);
	BSP_LCD_GLASS_ScrollSentence((uint8_t *)msg, reps, spd_ms);
}

void Wyswietlacz_SetBar(uint8_t level) {
    BSP_LCD_GLASS_ClearBar(LCD_BAR_0 | LCD_BAR_1 | LCD_BAR_2 | LCD_BAR_3);

    uint32_t bars = 0;
    if (level >= 1) bars |= LCD_BAR_0;
    if (level >= 2) bars |= LCD_BAR_1;
    if (level >= 3) bars |= LCD_BAR_2;
    if (level >= 4) bars |= LCD_BAR_3;

    if (bars != 0) BSP_LCD_GLASS_DisplayBar(bars);
}

void Wyswietlacz_ResetTimer(void) {
	if (tmp_active) tmp_tick = HAL_GetTick();
}

void Wyswietlacz_CheckTmpClear(void) {
	if (tmp_active && ((HAL_GetTick() - tmp_tick) >= tmp_dur)) {
		tmp_active = 0;
	    Wyswietlacz_Clear(0);
	}
}
