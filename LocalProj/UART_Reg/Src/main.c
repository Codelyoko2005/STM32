

#include <stdint.h>

#include "stm32f10x.h"


void CLK_Config(void);
void SystemTick_Config(void);
void GPIO_Config(void);
void USART2_Config(void);

void Delay_Ms(uint32_t ms);


void CLK_Config(){
	RCC->CR |= 0x00000001;
	while(!(RCC->CR & 0x00000002));

	RCC->CFGR &= (uint32_t)~(0x03<<0);	//HSI selected as system clock
	RCC->CR &= (uint32_t)~(1<<16);	//disable HSE
	RCC->CFGR &= (uint32_t)~(0x07<<24);	//no MCO
	RCC->CFGR &= (uint32_t)~(0x0F<<4);	//AHB=SYSCLK
	RCC->CFGR &= (uint32_t)~(0x0F<<8);	//APB1=AHB

	RCC->APB1ENR |= 1<<17;	//enable USART2 clock
	RCC->APB2ENR |= 1<<2;	//enable GPIOA
}

void GPIO_Config(){
	GPIOA->CRL &= (uint32_t)~(0x0F<<8);
	GPIOA->CRL |= 0x0B<<8;	//A2 mode alternate function push-pull max 50MHz
	GPIOA->CRL &= (uint32_t)~(0x0F<<12);
	GPIOA->CRL |= 0x04<<12;	//A3 mode input floating
}

void USART2_Config(){
	uint32_t mantissa = 0x34;
	uint32_t fraction = 1;
	USART2->BRR = ((mantissa<<4) | fraction);
	USART2->CR1 &= (uint32_t)~(1<<12);	//8bit data
	USART2->CR1 &= (uint32_t)~(1<<10);	//non parity
	USART2->CR1 |= 0x03<<2;	//enable Tx, Rx
	USART2->CR2 &= (uint32_t)~(0x03<<12);	//1 stop bit

	USART2->CR1 |= 1<<13;	//enable USART
}

void SystemTick_Config(){
	SysTick->VAL = 0;
	SysTick->LOAD = 8000;	//1ms reload
	SysTick->CTRL |= 0x05;	//enable counter, clock source from AHB
}

void Delay_Ms(uint32_t ms){
	while(ms--){
		while(!(SysTick->CTRL & 0x00010000));	//wait for counting to zero
	}
}

int main(){

	CLK_Config();
	GPIO_Config();
	USART2_Config();
	SystemTick_Config();


	uint8_t i=0;

	while(1){
		if(i>20){
			i=0;
		}

		USART2->DR = (0x01FF & (i+'0'));
		while(!(USART2->SR & 0x00000040));	//wait for transmission complete

		++i;
		Delay_Ms(500);
	}

}
