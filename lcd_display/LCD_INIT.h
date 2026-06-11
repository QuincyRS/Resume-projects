#include <string.h>

static GPIO_TypeDef *D0_PORT; static uint16_t D0_PIN;
static GPIO_TypeDef *D1_PORT; static uint16_t D1_PIN;
static GPIO_TypeDef *D2_PORT; static uint16_t D2_PIN;
static GPIO_TypeDef *D3_PORT; static uint16_t D3_PIN;
static GPIO_TypeDef *D4_PORT; static uint16_t D4_PIN;
static GPIO_TypeDef *D5_PORT; static uint16_t D5_PIN;
static GPIO_TypeDef *D6_PORT; static uint16_t D6_PIN;
static GPIO_TypeDef *D7_PORT; static uint16_t D7_PIN;

static GPIO_TypeDef *E_PORT;  static uint16_t E_PIN;
static GPIO_TypeDef *RS_PORT; static uint16_t RS_PIN;


void LCD_init_8_bit(GPIO_TypeDef* GPIO_D0, uint16_t PIN_0, GPIO_TypeDef* GPIO_D1, uint16_t PIN_1, GPIO_TypeDef* GPIO_D2, uint16_t PIN_2, GPIO_TypeDef* GPIO_D3, uint16_t PIN_3, GPIO_TypeDef* GPIO_D4, uint16_t PIN_4, GPIO_TypeDef* GPIO_D5, uint16_t PIN_5, GPIO_TypeDef* GPIO_D6, uint16_t PIN_6, GPIO_TypeDef* GPIO_D7, uint16_t PIN_7, GPIO_TypeDef* GPIO_E, uint16_t PIN_E, GPIO_TypeDef* GPIO_RS, uint16_t PIN_RS){

    D0_PORT = GPIO_D0; D0_PIN = PIN_0;
    D1_PORT = GPIO_D1; D1_PIN = PIN_1;
    D2_PORT = GPIO_D2; D2_PIN = PIN_2;
    D3_PORT = GPIO_D3; D3_PIN = PIN_3;
    D4_PORT = GPIO_D4; D4_PIN = PIN_4;
    D5_PORT = GPIO_D5; D5_PIN = PIN_5;
    D6_PORT = GPIO_D6; D6_PIN = PIN_6;
    D7_PORT = GPIO_D7; D7_PIN = PIN_7;
    E_PORT  = GPIO_E;  E_PIN  = PIN_E;
    RS_PORT = GPIO_RS; RS_PIN = PIN_RS;


  HAL_GPIO_WritePin(RS_PORT,RS_PIN,GPIO_PIN_RESET);//rs = 0
  HAL_GPIO_WritePin(E_PORT,E_PIN,GPIO_PIN_RESET); // en = 0
  

  HAL_GPIO_WritePin(D7_PORT,D7_PIN,GPIO_PIN_RESET);//d7 = 0
  HAL_GPIO_WritePin(D6_PORT,D6_PIN,GPIO_PIN_RESET);//d6 = 0
  HAL_GPIO_WritePin(D5_PORT,D5_PIN,GPIO_PIN_SET);//d5 = 1
  HAL_GPIO_WritePin(D4_PORT,D4_PIN,GPIO_PIN_SET);//d4 = 1
  HAL_GPIO_WritePin(D3_PORT,D3_PIN,GPIO_PIN_SET);//d3 = 1
  HAL_GPIO_WritePin(D2_PORT,D2_PIN,GPIO_PIN_RESET);//d2 = 0
  HAL_GPIO_WritePin(D1_PORT,D1_PIN,GPIO_PIN_RESET);//d1 = 0
  HAL_GPIO_WritePin(D0_PORT,D0_PIN,GPIO_PIN_RESET);//d0 = 0
  HAL_GPIO_WritePin(E_PORT,E_PIN,GPIO_PIN_SET);//en = 1
  HAL_Delay(1);
  HAL_GPIO_WritePin(E_PORT,E_PIN,GPIO_PIN_RESET); // en = 0

  HAL_GPIO_WritePin(D7_PORT,D7_PIN,GPIO_PIN_RESET);//d7 = 0
  HAL_GPIO_WritePin(D6_PORT,D6_PIN,GPIO_PIN_RESET);//d6 = 0
  HAL_GPIO_WritePin(D5_PORT,D5_PIN,GPIO_PIN_RESET);//d5 = 0
  HAL_GPIO_WritePin(D4_PORT,D4_PIN,GPIO_PIN_RESET);//d4 = 0
  HAL_GPIO_WritePin(D3_PORT,D3_PIN,GPIO_PIN_SET);//d3 = 1
  HAL_GPIO_WritePin(D2_PORT,D2_PIN,GPIO_PIN_SET);//d2 = 1
  HAL_GPIO_WritePin(D1_PORT,D1_PIN,GPIO_PIN_RESET);//d1 = 0
  HAL_GPIO_WritePin(D0_PORT,D0_PIN,GPIO_PIN_RESET);//d0 = 0
  HAL_GPIO_WritePin(E_PORT,E_PIN,GPIO_PIN_SET);//en = 1
  HAL_Delay(1);
  HAL_GPIO_WritePin(E_PORT,E_PIN,GPIO_PIN_RESET); // en = 0

  HAL_GPIO_WritePin(D7_PORT,D7_PIN,GPIO_PIN_RESET);//d7 = 0
  HAL_GPIO_WritePin(D6_PORT,D6_PIN,GPIO_PIN_RESET);//d6 = 0
  HAL_GPIO_WritePin(D5_PORT,D5_PIN,GPIO_PIN_RESET);//d5 = 0
  HAL_GPIO_WritePin(D4_PORT,D4_PIN,GPIO_PIN_RESET);//d4 = 0
  HAL_GPIO_WritePin(D3_PORT,D3_PIN,GPIO_PIN_RESET);//d3 = 0
  HAL_GPIO_WritePin(D2_PORT,D2_PIN,GPIO_PIN_SET);//d2 = 1
  HAL_GPIO_WritePin(D1_PORT,D1_PIN,GPIO_PIN_SET);//d1 = 1
  HAL_GPIO_WritePin(D0_PORT,D0_PIN,GPIO_PIN_RESET);//d0 = 0
  HAL_GPIO_WritePin(E_PORT,E_PIN,GPIO_PIN_SET);//en = 1
  HAL_Delay(1);
  HAL_GPIO_WritePin(E_PORT,E_PIN,GPIO_PIN_RESET); // en = 0

  HAL_GPIO_WritePin(D7_PORT,D7_PIN,GPIO_PIN_RESET);//d7 = 0
  HAL_GPIO_WritePin(D6_PORT,D6_PIN,GPIO_PIN_RESET);//d6 = 0
  HAL_GPIO_WritePin(D5_PORT,D5_PIN,GPIO_PIN_RESET);//d5 = 0
  HAL_GPIO_WritePin(D4_PORT,D4_PIN,GPIO_PIN_RESET);//d4 = 0
  HAL_GPIO_WritePin(D3_PORT,D3_PIN,GPIO_PIN_RESET);//d3 = 0
  HAL_GPIO_WritePin(D2_PORT,D2_PIN,GPIO_PIN_RESET);//d2 = 0
  HAL_GPIO_WritePin(D1_PORT,D1_PIN,GPIO_PIN_RESET);//d1 = 0
  HAL_GPIO_WritePin(D0_PORT,D0_PIN,GPIO_PIN_SET);//d0 = 1
  HAL_GPIO_WritePin(E_PORT,E_PIN,GPIO_PIN_SET);//en = 1
  HAL_Delay(2);
  HAL_GPIO_WritePin(E_PORT,E_PIN,GPIO_PIN_RESET); // en = 0
  
}

void LCD_clear(){

  HAL_GPIO_WritePin(D7_PORT,D7_PIN,GPIO_PIN_RESET);//d7 = 0
  HAL_GPIO_WritePin(D6_PORT,D6_PIN,GPIO_PIN_RESET);//d6 = 0
  HAL_GPIO_WritePin(D5_PORT,D5_PIN,GPIO_PIN_RESET);//d5 = 0
  HAL_GPIO_WritePin(D4_PORT,D4_PIN,GPIO_PIN_RESET);//d4 = 0
  HAL_GPIO_WritePin(D3_PORT,D3_PIN,GPIO_PIN_RESET);//d3 = 0
  HAL_GPIO_WritePin(D2_PORT,D2_PIN,GPIO_PIN_RESET);//d2 = 0
  HAL_GPIO_WritePin(D1_PORT,D1_PIN,GPIO_PIN_RESET);//d1 = 0
  HAL_GPIO_WritePin(D0_PORT,D0_PIN,GPIO_PIN_SET);//d0 = 1
  HAL_GPIO_WritePin(E_PORT,E_PIN,GPIO_PIN_SET);//en = 1
  HAL_Delay(2);
  HAL_GPIO_WritePin(E_PORT,E_PIN,GPIO_PIN_RESET); // en = 0

}

void LCD_line(int n){

  HAL_GPIO_WritePin(RS_PORT,RS_PIN,GPIO_PIN_RESET);//rs = 0
  HAL_GPIO_WritePin(E_PORT,E_PIN,GPIO_PIN_RESET); // en = 0

if(n == 1){
  HAL_GPIO_WritePin(D7_PORT,D7_PIN,GPIO_PIN_SET);//d7 = 1
  HAL_GPIO_WritePin(D6_PORT,D6_PIN,GPIO_PIN_RESET);//d6 = 0
  HAL_GPIO_WritePin(D5_PORT,D5_PIN,GPIO_PIN_RESET);//d5 = 0
  HAL_GPIO_WritePin(D4_PORT,D4_PIN,GPIO_PIN_RESET);//d4 = 0
  HAL_GPIO_WritePin(D3_PORT,D3_PIN,GPIO_PIN_RESET);//d3 = 0
  HAL_GPIO_WritePin(D2_PORT,D2_PIN,GPIO_PIN_RESET);//d2 = 0
  HAL_GPIO_WritePin(D1_PORT,D1_PIN,GPIO_PIN_RESET);//d1 = 0
  HAL_GPIO_WritePin(D0_PORT,D0_PIN,GPIO_PIN_RESET);//d0 = 0
  HAL_GPIO_WritePin(E_PORT,E_PIN,GPIO_PIN_SET);//en = 1
  HAL_Delay(1);
  HAL_GPIO_WritePin(E_PORT,E_PIN,GPIO_PIN_RESET); // en = 0
}
else if(n == 2){
  HAL_GPIO_WritePin(D7_PORT,D7_PIN,GPIO_PIN_SET);//d7 = 1
  HAL_GPIO_WritePin(D6_PORT,D6_PIN,GPIO_PIN_SET);//d6 = 1
  HAL_GPIO_WritePin(D5_PORT,D5_PIN,GPIO_PIN_RESET);//d5 = 0
  HAL_GPIO_WritePin(D4_PORT,D4_PIN,GPIO_PIN_RESET);//d4 = 0
  HAL_GPIO_WritePin(D3_PORT,D3_PIN,GPIO_PIN_RESET);//d3 = 0
  HAL_GPIO_WritePin(D2_PORT,D2_PIN,GPIO_PIN_RESET);//d2 = 0
  HAL_GPIO_WritePin(D1_PORT,D1_PIN,GPIO_PIN_RESET);//d1 = 0
  HAL_GPIO_WritePin(D0_PORT,D0_PIN,GPIO_PIN_RESET);//d0 = 1
  HAL_GPIO_WritePin(E_PORT,E_PIN,GPIO_PIN_SET);//en = 1
  HAL_Delay(1);
  HAL_GPIO_WritePin(E_PORT,E_PIN,GPIO_PIN_RESET); // en = 0
}

}

void LCD_write(char *str){

HAL_GPIO_WritePin(RS_PORT,RS_PIN,GPIO_PIN_SET);//rs = 1

int size = strlen(str);
int n, j, bin[8] = {0};

for(int i = 0; i < size; i++){

	memset(bin, 0, sizeof(bin));
	n = str[i];
	j = 0;
	
	while (n > 0){
		bin[j] = n % 2;
		n = n / 2;
		j++;
	}
	
	if(bin[7] == 1){
		HAL_GPIO_WritePin(D7_PORT,D7_PIN,GPIO_PIN_SET);//d7 = 1
	}
	else
		HAL_GPIO_WritePin(D7_PORT,D7_PIN,GPIO_PIN_RESET);//d7 = 0

	if(bin[6] == 1){
		HAL_GPIO_WritePin(D6_PORT,D6_PIN,GPIO_PIN_SET);//d6 = 1
	}
	else
		HAL_GPIO_WritePin(D6_PORT,D6_PIN,GPIO_PIN_RESET);//d6 = 0
	
	if(bin[5] == 1){
		HAL_GPIO_WritePin(D5_PORT,D5_PIN,GPIO_PIN_SET);//d5 = 1
	}
	else
		HAL_GPIO_WritePin(D5_PORT,D5_PIN,GPIO_PIN_RESET);//d5 = 0
	
	if(bin[4] == 1){
		HAL_GPIO_WritePin(D4_PORT,D4_PIN,GPIO_PIN_SET);//d4 = 1
	}
	else
		HAL_GPIO_WritePin(D4_PORT,D4_PIN,GPIO_PIN_RESET);//d4 = 0
	
	if(bin[3] == 1){
		HAL_GPIO_WritePin(D3_PORT,D3_PIN,GPIO_PIN_SET);//d3 = 1
	}
	else
		HAL_GPIO_WritePin(D3_PORT,D3_PIN,GPIO_PIN_RESET);//d3 = 0
	
	if(bin[2] == 1){
		HAL_GPIO_WritePin(D2_PORT,D2_PIN,GPIO_PIN_SET);//d2 = 1
	}
	else
		HAL_GPIO_WritePin(D2_PORT,D2_PIN,GPIO_PIN_RESET);//d2 = 0
	
	if(bin[1] == 1){
		HAL_GPIO_WritePin(D1_PORT,D1_PIN,GPIO_PIN_SET);//d1 = 1
	}
	else
		HAL_GPIO_WritePin(D1_PORT,D1_PIN,GPIO_PIN_RESET);//d1 = 0
	
	if(bin[0] == 1){
		HAL_GPIO_WritePin(D0_PORT,D0_PIN,GPIO_PIN_SET);//d0 = 1
	}
	else
		HAL_GPIO_WritePin(D0_PORT,D0_PIN,GPIO_PIN_RESET);//d0 = 0
		
	HAL_GPIO_WritePin(E_PORT,E_PIN,GPIO_PIN_SET);//en = 1
	HAL_Delay(1);
	HAL_GPIO_WritePin(E_PORT,E_PIN,GPIO_PIN_RESET); // en = 0

}

HAL_GPIO_WritePin(RS_PORT,RS_PIN,GPIO_PIN_RESET);//rs = 0

}
