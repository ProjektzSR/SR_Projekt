/*
 * joystick.h
 *
 *  Created on: Dec 4, 2026
 *      Author: Maciej Pasterz
 */

#ifndef INC_JOYSTICK_H_
#define INC_JOYSTICK_H_


#include "main.h"


/* Typ wyliczeniowy reprezentujący kierunki joysticka */
typedef enum {
    JOYSTICK_NONE = 0,
    JOYSTICK_CENTER,
    JOYSTICK_LEFT,
    JOYSTICK_RIGHT,
    JOYSTICK_UP,
    JOYSTICK_DOWN
} JoyDir_t;

/* Publiczne funkcje modułu */
void Joystick_Init(void);
JoyDir_t Joystick_GetEvent(void);
const char* Joystick_GetName(JoyDir_t dir);
uint8_t Joystick_IsPressed(void);

#endif /* INC_JOYSTICK_H_ */
