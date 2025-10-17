#include "stm32f10x.h"                  // Device header
#include "Menu.h"
uint8_t LED1_Mode;
uint8_t LED2_Mode;

uint16_t LED1_Count;
uint16_t LED2_Count;

uint16_t Time,Temp_Time;
uint8_t Now_Pin=12;
extern uint8_t Direction;
extern uint8_t Speed;


void LED_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_12 | GPIO_Pin_13 | GPIO_Pin_14 | GPIO_Pin_15;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStructure);
	GPIO_SetBits(GPIOB,GPIO_Pin_13 | GPIO_Pin_14 | GPIO_Pin_15);
	GPIO_ResetBits(GPIOB, GPIO_Pin_12);
}


void Time_Update()
{
	if(Speed==0){
		Time = 500;
		Temp_Time =500;
	}
	else if(Speed==1){
		Time = 1000;
		Temp_Time =1000;
	}
	else if(Speed==2){
		Time = 200;
		Temp_Time =200;
	}	

	
}

void LED_OFF(uint8_t Pin)
{
	switch(Pin){
		case 12:
			GPIO_SetBits(GPIOB, GPIO_Pin_12);
			break;
		case 13:
			GPIO_SetBits(GPIOB, GPIO_Pin_13);
		    break;
		case 14:
			GPIO_SetBits(GPIOB, GPIO_Pin_14);
			break;
		case 15:
			GPIO_SetBits(GPIOB, GPIO_Pin_15);
			break;
	}
}

void LED_ON(uint8_t Pin)
{
	switch(Pin){
		case 12:
			GPIO_ResetBits(GPIOB, GPIO_Pin_12);
			break;
		case 13:
			GPIO_ResetBits(GPIOB, GPIO_Pin_13);
			break;
		case 14:
			GPIO_ResetBits(GPIOB, GPIO_Pin_14);
			break;
		case 15:
			GPIO_ResetBits(GPIOB, GPIO_Pin_15);
			break;
	}
}

void LED_Tick(uint8_t Direct)
{
    static uint8_t count = 0;
    
    if(Temp_Time > 0) {
        Temp_Time--;
    }
    if(Temp_Time == 0) {
        Temp_Time = Time;
        
        // 关闭当前LED
        LED_OFF(Now_Pin);
        
        // 计算下一个LED
        if(Direct == 0) {  // 正向流动
            if(Now_Pin < 15) {
                Now_Pin++;
            } else {
                Now_Pin = 12;
            }
        } else {  // 反向流动
            if(Now_Pin > 12) {
                Now_Pin--;
            } else {
                Now_Pin = 15;
            }
        }
        
        // 点亮新LED
        LED_ON(Now_Pin);
    }
}