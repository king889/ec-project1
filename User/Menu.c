#include "stm32f10x.h"                  // Device header
#include "OLED.h"
#include "stdio.h"
#include "string.h"

#define MAX_STACK 10

#define SPEED_CONTROL 1
#define LED_DIR 2
#define KP 3
#define KI 4
#define KD 5

#define W 17 //11
#define S 34 //22
#define A 51 //33
#define D 68 //44
#define Q 85 //55
#define Mode_Change 102 //66

double Ki=0.1;
double Kp=0.1;
double Kd=0.1;
uint8_t Direction=0;
uint8_t Speed=0;

typedef struct Menu_Item
{
    char title[32];
    struct Menu* next_menu;
    int val;
    int canmod;
}Menu_Item;

typedef struct Menu
{
    char title[32];
    uint16_t item_num;
    Menu_Item items[10];
}Menu;

typedef struct {
    Menu* menu;    
    uint16_t pointer;    
} MenuHistory;

MenuHistory menu_stack[MAX_STACK];  
int8_t stack_top = -1;                 

// 全局变量，用于跟踪当前状态
static Menu* current_menu = NULL;
static uint8_t pointer = 0;
static uint8_t mode = 0;

void save_menu_state(Menu* menu, uint8_t pointer) {
    if (stack_top < MAX_STACK - 1) {
        stack_top++;
        menu_stack[stack_top].menu = menu;
        menu_stack[stack_top].pointer = pointer;
    }
}

MenuHistory restore_menu_state() {
    MenuHistory result = {NULL, 0};
    if (stack_top >= 0) {
        result.menu = menu_stack[stack_top].menu;
        result.pointer = menu_stack[stack_top].pointer;
        stack_top--;
    }
    return result;
}

uint8_t can_go_back() {
    return (stack_top >= 0);
}

// 修正后的移动函数
uint8_t down(uint8_t now_pos, uint8_t length){
    if (now_pos == length - 1) {
        return 0;  // 到达底部，回到顶部
    } else {
        return now_pos + 1;  // 正常向下
    }
}

uint8_t up(uint8_t now_pos, uint8_t length){
    if (now_pos == 0) {
        return length - 1;  // 到达顶部，回到底部
    } else {
        return now_pos - 1;  // 正常向上
    }
}

uint8_t display(Menu* menu, uint8_t pointer, uint8_t mode){
    OLED_Clear();
    if(mode==0){
        
    }
    else if(mode==1){
        OLED_ShowString(1,16,"E");
    }
    if (strcmp("Main Menu",menu->title)!=0)OLED_ShowString(1,1,menu->title);
    if (strcmp("Main Menu",menu->title)==0)
	{
		for(uint8_t i=0; i < menu->item_num; ++i){
        if (i==pointer){
            OLED_ShowString(i+1,1,"->");
            OLED_ShowString(i+1,3,menu->items[i].title);
			
        }
        else{
            OLED_ShowString(i+1,1,"  ");  
            OLED_ShowString(i+1,3,menu->items[i].title);
        }
    }
		return 0;
	}
	//子菜单有标题
	for(uint8_t i=0; i < menu->item_num; ++i){
        if (i==pointer){
            OLED_ShowString(i+2,1,"->");
            OLED_ShowString(i+2,3,menu->items[i].title);
			if(menu->items[i].val==KP){
				char buffer[20];
				sprintf(buffer, "%.1f", Kp);
				OLED_ShowString(i+2,14,buffer);
				memset(buffer, 0, sizeof(buffer));
			
			}
			else if(menu->items[i].val==KI){
				char buffer[20];
				sprintf(buffer, "%.1f", Ki);
				OLED_ShowString(i+2,14,buffer);
				memset(buffer, 0, sizeof(buffer));
			
			
			}
			else if(menu->items[i].val==KD){
				char buffer[20];
				sprintf(buffer, "%.1f", Kd);
				OLED_ShowString(i+2,14,buffer);
				memset(buffer, 0, sizeof(buffer));
			
			
			}
			else if(menu->items[i].val==LED_DIR){
				char buffer[20];
				sprintf(buffer, "%d", Direction);
				OLED_ShowString(i+2,16,buffer);
				memset(buffer, 0, sizeof(buffer));
			
			
			}
			else if(menu->items[i].val==SPEED_CONTROL){
				char buffer[20];
				sprintf(buffer, "%d", Speed);
				OLED_ShowString(i+2,16,buffer);
				memset(buffer, 0, sizeof(buffer));
			
			
			}	
			
        }
        else{
            OLED_ShowString(i+2,1,"  ");  
            OLED_ShowString(i+2,3,menu->items[i].title);
			if(menu->items[i].val==KP){
				char buffer[20];
				sprintf(buffer, "%.1f", Kp);
				OLED_ShowString(i+2,14,buffer);
				memset(buffer, 0, sizeof(buffer));
			
			}
			else if(menu->items[i].val==KI){
				char buffer[20];
				sprintf(buffer, "%.1f", Ki);
				OLED_ShowString(i+2,14,buffer);
				memset(buffer, 0, sizeof(buffer));
			
			
			}
			else if(menu->items[i].val==KD){
				char buffer[20];
				sprintf(buffer, "%.1f", Kd);
				OLED_ShowString(i+2,14,buffer);
				memset(buffer, 0, sizeof(buffer));
			
			
			}
			else if(menu->items[i].val==LED_DIR){
				char buffer[20];
				sprintf(buffer, "%d", Direction);
				OLED_ShowString(i+2,16,buffer);
				memset(buffer, 0, sizeof(buffer));
			
			
			}
			else if(menu->items[i].val==SPEED_CONTROL){
				char buffer[20];
				sprintf(buffer, "%d", Speed);
				OLED_ShowString(i+2,16,buffer);
				memset(buffer, 0, sizeof(buffer));
			
			
			}			
        }
    }
    return 0;
}

static Menu LED_Control;
static Menu PID;
static Menu Image;
static Menu Angle;
static Menu main_menu;

static Menu LED_Control = {
    .title = "LED Control",
    .item_num = 2,
    .items = {
        {"LED_speed",NULL,SPEED_CONTROL, 1},
		{"LED_dir",NULL,LED_DIR, 1}
    }
};

static Menu PID = {
    .title = "PID",
    .item_num = 3,
    .items = {
        {"kp", NULL,KP, 1},
		{"ki", NULL,KI, 1},
		{"kd", NULL,KD, 1},
    }
};

static Menu Image = {
    .title = "Image",
    .item_num = 1,
    .items = {
        {"Image", NULL,0,0},
    }
};

static Menu Angle = {
    .title = "Angle",
    .item_num = 1,
    .items = {
        {"Angle", NULL,0,0},
    }
};

static Menu main_menu = {
    .title = "Main Menu",
    .item_num = 4,
    .items = {
        {"LED Control",&LED_Control, 1, 3},
        {"PID", &PID,1,3},
        {"Image", &Image,1, 3},
		{"Angle", &Angle,1, 3},
    }
};

void menu_control(uint8_t key){
    static uint8_t initialized = 0;
    if (!initialized) {
        OLED_Init();
        current_menu = &main_menu;
        pointer = 0;
        mode = 0;
        display(current_menu, pointer, mode);
        initialized = 1;
        return;
    }

    else if(key == W){  // 向上移动 或 增加数值
        if(mode == 1){  // 编辑模式下，W键增加数值
            switch(current_menu->items[pointer].val){
                case KP:  // 修改Kp
                    Kp += 0.1f;
                    break;
                case KI:  // 修改Ki
                    Ki += 0.1f;
                    break;
                case KD:  // 修改Kd
                    Kd += 0.1f;
                    break;
                case SPEED_CONTROL:  // 修改速度
                    if(Speed < 2) Speed++;
                    break;
                case LED_DIR:  // 修改方向
                    Direction = !Direction;
                    break;
            }
            display(current_menu, pointer, mode);
        }
        else{  // 普通模式下，W键向上移动
            pointer = up(pointer, current_menu->item_num);
            display(current_menu, pointer, mode);
        }
    }
    
    else if(key == S){  // 向下移动 或 减少数值
        if(mode == 1){  // 编辑模式下，S键减少数值
            switch(current_menu->items[pointer].val){
                case KP:  // 修改Kp
                    if(Kp > 0.1f) Kp -= 0.1f;
                    break;
                case KI:  // 修改Ki
                    if(Ki > 0.1f) Ki -= 0.1f;
                    break;
                case KD:  // 修改Kd
                    if(Kd > 0.1f) Kd -= 0.1f;
                    break;
                case SPEED_CONTROL:  // 修改速度
                    if(Speed > 0) Speed--;
                    break;
                case LED_DIR:  // 修改方向
                    Direction = !Direction;
                    break;
            }
            display(current_menu, pointer, mode);
        }
        else{  // 普通模式下，S键向下移动
            pointer = down(pointer, current_menu->item_num);
            display(current_menu, pointer, mode);
        }
    }
    
    else if(key == A){  // 选择/进入
        if(current_menu->items[pointer].canmod == 3){
            // 保存当前状态
            save_menu_state(current_menu, pointer);
            // 进入子菜单
            current_menu = current_menu->items[pointer].next_menu;
            pointer = 0;  // 重置指针到子菜单第一项
            mode = 0;     // 进入新菜单时重置为普通模式
            display(current_menu, pointer, mode);
        }
        else if(current_menu->items[pointer].canmod == 1){  // 可以修改数值
            mode = !mode;  // 切换编辑模式
            display(current_menu, pointer, mode);
        }
    }
    
    else if(key == D){  // 返回
        if(can_go_back()){  // 如果可以返回上级菜单
            MenuHistory prev = restore_menu_state();
            if(prev.menu != NULL){
                current_menu = prev.menu;
                pointer = prev.pointer;
                mode = 0;  // 返回时重置为普通模式
                display(current_menu, pointer, mode);
            }
        }
    }
    
    else if(key == Mode_Change){  // 模式切换
        if(current_menu->items[pointer].canmod == 1){  // 只有可修改的项目才能切换编辑模式
            mode = !mode;
            display(current_menu, pointer, mode);
        }
    }
}

