#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "Key.h"
#include "Timer.h"
#include "LED.h"
#include "Menu.h"
#include "Encoder.h"

uint16_t Num1,Num2;
extern uint8_t Direction;

int Num;
int main(void)
{
	OLED_Init();
	Key_Init();
	Timer_Init();
	LED_Init();
	menu_control(17);//第一次初始化
	Encoder_Init();
	Time_Update();
	
	int16_t Encoder_Val;
	while (1)
	{
		if (Key_Check(KEY_1,KEY_SINGLE)|| Key_Check(KEY_1,KEY_REPEAT)){
			menu_control(17);
			Time_Update();
		}
		if (Key_Check(KEY_2,KEY_SINGLE)|| Key_Check(KEY_2,KEY_REPEAT)){
			menu_control(34);
			Time_Update();
		}
		if (Key_Check(KEY_3,KEY_SINGLE)){
			menu_control(51);
		}
		if (Key_Check(KEY_4,KEY_SINGLE)){
			menu_control(68);
		}
	
		
    Encoder_Val = Encoder_Get(); // 每轮循环只获取一次数值

    if (Encoder_Val > 0){
        menu_control(34); // 向下
		Time_Update();
    }
    else if (Encoder_Val < 0){ // 使用 else if 效率更高
        menu_control(17); // 向上
		Time_Update();
}
//		OLED_ShowNum(1,6,Num1,5);
//		OLED_ShowNum(2,6,Num2,5);
	}
	/*显示静态字符串*/
//	OLED_ShowString(1, 1, "Num:");			//1行1列显示字符串Num:
//	
//	while (1)
//	{
						
//		OLED_ShowSignedNum(1, 5, Num, 5);	
//	}
}

void TIM2_IRQHandler(void)
{
	if (TIM_GetITStatus(TIM2, TIM_IT_Update) == SET)
	{
		Key_Tick();
		LED_Tick(Direction);
		TIM_ClearITPendingBit(TIM2, TIM_IT_Update);
	}
}






