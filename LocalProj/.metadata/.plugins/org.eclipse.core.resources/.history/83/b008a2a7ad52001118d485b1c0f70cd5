

#include <stdint.h>

#include "stm32f10x_conf.h"
#include "stm32f10x.h"

void CLK_config(void);
void GPIO_config(void);
void TIM3_config(void);
void NVIC_config(void);


void CLK_config(){
	RCC->CR |= 0x01;	//select HSI
	while((RCC->CR & 0x01) == RESET);	//wait for HSI ready

	RCC->CFGR &= ~0x03;	//HSI used for system clock to switch
	while((RCC->CFGR & 0x03) != 0);	//wait for HSI used as system clock source

	RCC->CFGR &= ~(0x0F<<4);	//AHB clock = SYSCLK not divided

	RCC->CFGR &= ~(0x07<<8);	//clear bits
	//RCC->CFGR |= 0x05<<8;		//APB1 = AHB/4 = 2MHz ==> TIM3CLK = 4MHz

	RCC->APB1ENR |= 0x02;	//enable peripheral clock for TIM3

	RCC->APB2ENR |= 1<<2;	//enable PA clock
}

void TIM3_config(){
	//reset to default value first here
	//

	//------------CCMR1
	//CC1S: capture selection
	TIM3->CCMR1 &= ~0x03;	//clear bits
	TIM3->CCMR1 |= 0x01;	//IC1 is mapped on TI1

	//IC1PCS: input capture prescaler
	TIM3->CCMR1 &= ~(0x03<<2);	//no prescaler

	//IC1F: input capture filter
	TIM3->CCMR1 &= ~(0x0F<<4);	//clear bits and use no filter, sampling is done ad f_DTS
	//-------------

	TIM3->DIER &= ~0x03;
	TIM3->DIER |= 0x02;	//enable update interrupt and enable capture interrupt CH1

	TIM3->CCER |= 0x02;	//capture with falling edge
	TIM3->CCER |= 0x01; //enable capture


	//TIM3->PSC = 1;	//CLK_CNT = f_CLK_PSC/(1+1) = 4MHz/2 = 2MHz
	TIM3->PSC = 0;
	TIM3->ARR = 0xFFFF;	//set counter = max 16bit value

	TIM3->CR1 |= 0x01;	//start counting
}

void GPIO_config(){
	//TIM3_CH1 PA6
	GPIOA->CRL &= ~(0x0F<<24);	//clear bits
	GPIOA->CRL |= 1<<26;	//floating input

	//output PA4
	GPIOA->CRL &= ~(0x0F<<16);	//clear bits
	GPIOA->CRL |= 0x03<<16;	//push-pull, max 50MHz
}

void NVIC_config(void){
	NVIC_InitTypeDef NVIC_InitStructure;

	/* Enable the TIM3 global Interrupt */
	NVIC_InitStructure.NVIC_IRQChannel = TIM3_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStructure);
}



int main(void){
	CLK_config();
	GPIO_config();
	NVIC_config();
	TIM3_config();


	while(1);

}






//#include "stm32f10x.h"
//
//volatile uint32_t msTicks;                       /* timeTicks counter */
//
//void SysTick_Handler(void) {
//  msTicks++;                                     /* increment timeTicks counter */
//}
//
//__INLINE static void Delay (uint32_t dlyTicks) {
//  uint32_t curTicks = msTicks;
//
//  while ((msTicks - curTicks) < dlyTicks);
//}
//
//__INLINE static void LED_Config(void) {
//  ;                                              /* Configure the LEDs */
//}
//
//__INLINE static void LED_On (uint32_t led) {
//
//	GPIOA->BRR |= 1<<8;                                              /* Turn On  LED */
//}
//
//__INLINE static void LED_Off (uint32_t led) {
//	GPIOA->BSRR |= 1<<8;                                             /* Turn Off LED */
//}
//
//
//void GPIO_config(){
//	RCC->APB2ENR |= 0x01 << 2;	//enable PA clock
//
//	GPIOA->CRH &= ((uint32_t)~0x0F) << 0;	//clear
//
//	//output push-pull
//	GPIOA->CRH |= 0x03;	//max 50MHz
//}
//
//
//void NVIC_config(void){
//	NVIC_InitTypeDef NVIC_InitStructure;
//
//	/* Enable the TIM3 global Interrupt */
//	NVIC_InitStructure.NVIC_IRQChannel = TIM3_IRQn;
//	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
//	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
//	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
//	NVIC_Init(&NVIC_InitStructure);
//}
//
//
//int main (void) {
//	GPIO_config();
//
//  if (SysTick_Config (SystemCoreClock / 1000)) { /* Setup SysTick for 1 msec interrupts */
//    ;                                            /* Handle Error */
//    while (1);
//  }
//
//  LED_Config();                                  /* configure the LEDs */
//
//  while(1) {
//    LED_On (0x100);                              /* Turn  on the LED   */
//    Delay (100);                                 /* delay  100 Msec    */
//    LED_Off (0x100);                             /* Turn off the LED   */
//    Delay (100);                                 /* delay  100 Msec    */
//  }
//}

