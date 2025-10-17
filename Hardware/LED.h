#ifndef __LED_H
#define __LED_H

void LED_Init(void);
void LED1_SetMode(uint8_t Mode);
void LED2_SetMode(uint8_t Mode);
void LED_Tick();
void Init_Time(uint16_t Set_Time);
void Time_Update();
#endif
