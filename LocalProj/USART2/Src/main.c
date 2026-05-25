

#include <stdint.h>


#include "stm32f10x.h"
#include "stm32f10x_conf.h"

void CLK_Config(void);
void GPIO_Config(void);
void USART_Config(void);

static void Delay_1_Ms(void);
static void DelayMs(uint32_t);




void CLK_Config(void){
	RCC->CFGR &= ~(0x03<<0);	//HSI selected as system clock
	RCC->CFGR &= ~(0x0F<<4);	//AHB = SYSCLK/0
	RCC->CFGR &= ~(0x07<<8);	//APB1 = HCLK/0

	RCC->APB2ENR |= 1<<2;	//enable PA clock
	RCC->APB1ENR |= 1<<17;	//enable USART2
}
void GPIO_Config(void){
	GPIOA->CRL &= ~(0x0F<<8);
	GPIOA->CRL |= 0x0B<<8;	//AF output push-pull
}
void USART_Config(void){
	USART_InitTypeDef usartInit;
	usartInit.USART_BaudRate = 9600;
	usartInit.USART_Parity = USART_Parity_No;
	usartInit.USART_StopBits = USART_StopBits_1;
	usartInit.USART_Mode = USART_Mode_Tx | USART_Mode_Rx;
	usartInit.USART_WordLength = USART_WordLength_8b;

	USART_Init(USART2, &usartInit);

	USART2->CR1 |= 1<<13;
}

static void Delay_1_Ms(void){
	SysTick->LOAD = 8 * 1000 - 1;
	SysTick->VAL = 0;
	SysTick->CTRL = 5;
	while (!(SysTick->CTRL & (1 << 16))) {
	}
}

static void DelayMs(uint32_t ms){
	while(ms--){
		Delay_1_Ms();
	}
}

int main(void){
	CLK_Config();
	GPIO_Config();
	USART_Config();

	uint16_t i=0;
	while(1){
		if(i>20){
			i=0;
		}
		USART_SendData(USART2, i+'0');
		while((USART2->SR & (1<<7))==RESET);
		++i;

		DelayMs(500);
	}

}
