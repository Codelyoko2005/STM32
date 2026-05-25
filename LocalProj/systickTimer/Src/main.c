

#include <stdint.h>

#include "stm32f10x.h"

void CLK_Config(void);
void Systick_Config(void);
void GPIO_Config(void);
void Delay_Ms(uint32_t);

void CLK_Config(void){
	RCC->APB2ENR |= (uint32_t)(1<<2);
}
void Systick_Config(void){
	SysTick->VAL = 0;
	SysTick->LOAD = 8000;
	SysTick->CTRL |= (uint32_t)(1<<2);
	SysTick->CTRL |= (uint32_t)0x01;
}
void GPIO_Config(void){
	GPIOA->CRL &= (uint32_t)~(0x0F<<8);
	GPIOA->CRL |= (uint32_t)(0x03<<8);
}

void Delay_Ms(uint32_t ms){
	while(ms--){
		while((SysTick->CTRL & (1<<16)) == RESET);
	}
}

int main(void){

	CLK_Config();
	Systick_Config();
	GPIO_Config();

	while(1){
		GPIOA->BSRR |= (uint32_t)(1<<2);
		Delay_Ms(500);
		GPIOA->BRR	|= (uint32_t)(1<<2);
		Delay_Ms(500);
	}

}
