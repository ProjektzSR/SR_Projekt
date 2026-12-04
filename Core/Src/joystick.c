/*
 * joystick.c
 *
 *  Created on: Dec 4, 2026
 *      Author: Maciej Pasterz
 */


#include "joystick.h"

#define DEBOUNCE_DELAY_MS 200U

/* Prywatna zmienna przechowująca ostatnie zdarzenie z przerwania */
static volatile JoyDir_t last_event = JOYSTICK_NONE;

/**
 * @brief Inicjalizacja stanu modułu joysticka
 */
void Joystick_Init(void) {
    last_event = JOYSTICK_NONE;
}

/**
 * @brief Pobiera i kasuje ostatnie wciśnięcie joysticka (wywoływać w pętli głównej)
 * @return Kierunek joysticka lub JOY_NONE, jeśli brak nowego zdarzenia
 */
JoyDir_t Joystick_GetEvent(void) {
    JoyDir_t event = last_event;
    if (event != JOYSTICK_NONE) last_event = JOYSTICK_NONE;

    return event;
}

/**
 * @brief Zwraca krótką nazwę kierunku (przydatne do wyświetlania na LCD lub UART)
 */
const char* Joystick_GetName(JoyDir_t dir) {
    switch (dir) {
        case JOYSTICK_CENTER:	return "CENTER";
        case JOYSTICK_LEFT:		return "LEFT";
        case JOYSTICK_RIGHT:	return "RIGHT";
        case JOYSTICK_UP:		return "UP";
        case JOYSTICK_DOWN:		return "DOWN";
        default:				return "NONE";
    }
}

uint8_t Joystick_IsPressed(void) {
	if (HAL_GPIO_ReadPin(JOY_CENTER_GPIO_Port,	JOY_CENTER_Pin)	== GPIO_PIN_SET ||
		HAL_GPIO_ReadPin(JOY_LEFT_GPIO_Port,	JOY_LEFT_Pin)	== GPIO_PIN_SET ||
		HAL_GPIO_ReadPin(JOY_RIGHT_GPIO_Port,	JOY_RIGHT_Pin)	== GPIO_PIN_SET ||
	    HAL_GPIO_ReadPin(JOY_UP_GPIO_Port,		JOY_UP_Pin)		== GPIO_PIN_SET ||
	    HAL_GPIO_ReadPin(JOY_DOWN_GPIO_Port,	JOY_DOWN_Pin)	== GPIO_PIN_SET)
	{ return 1; } else return 0;
}

/**
 * @brief Przechwycenie przerwania EXTI od pinów joysticka z eliminacją drgań styków
 */
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin) {
    static uint32_t previous_time = 0;
    uint32_t current_time = HAL_GetTick();

    if ((current_time - previous_time) < DEBOUNCE_DELAY_MS) return;

    switch (GPIO_Pin) {
        case JOY_CENTER_Pin:
            last_event = JOYSTICK_CENTER;
            previous_time = current_time;
            break;

        case JOY_LEFT_Pin:
            last_event = JOYSTICK_LEFT;
            previous_time = current_time;
            break;

        case JOY_RIGHT_Pin:
            last_event = JOYSTICK_RIGHT;
            previous_time = current_time;
            break;

        case JOY_UP_Pin:
            last_event = JOYSTICK_UP;
            previous_time = current_time;
            break;

        case JOY_DOWN_Pin:
            last_event = JOYSTICK_DOWN;
            previous_time = current_time;
            break;

        default: break;
    }
}
