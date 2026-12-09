#include "ch32fun.h"
#include <stdio.h>

//#define SAMPLES 256

//uint32_t tiempo[1]; 

int main() {
	SystemInit();
	funGpioInitAll();

	// AQUI SE HABILITAN TANTO EL TEMPORIZADOR1 COMO EL REGISTRO AFIO (ALTERNATE FUNCTION INPUT OUTPUT) PARA RECONFIGURAR LOS PINES 
	RCC->APB2PCENR |= RCC_APB2Periph_TIM1 | RCC_APB2Periph_AFIO;

	// PD3 ES UNA SALIDA DE 2MHZ
	//funPinMode(PD3, GPIO_CFGLR_OUT_2Mhz_PP);

	// EN EL REGISTRO DE CONTROL DE TIM1 SE HABILITA EL CONTADOR (COUNTER ENABLE) Y EL Auto-Reload Preload Enable
	TIM1->CTLR1 = TIM_ARPE | TIM_CEN;
	// DMA/interrupt enable register de TIM1 = (HABILITAR DMA con TIM_CC1DE) | (UPDATE DMA ENABLE, QUE PERMITE QUE CADA QUE OCURRA UN "UPDATE" [CUANDO EL CONTADOR SE DESBORDA] AVISE AL DMA)
	//TIM1->DMAINTENR = TIM_CC1DE | TIM_UDE;

	// SE ESPECIFICAN DIRECCIONES DE ORIGEN Y DESTINO, PADDR [PERIPHERIAL ADDRES] ES EL ORIGEN Y 
	// MADDR [MEMORY ADDRESS] ES EL DESTINO, EL DMA MOVERA LOS VALORES AUTOMATICAMENTE SIN QUE
	// PROCESADOR TENGA QUE HACERLO
	//DMA1_Channel2->MADDR = (uint32_t) tiempo;
	//DMA1_Channel2->PADDR = (uint32_t)&TIM1->CH1CVR;


	// CONFIGURACIO NDEL CANAL 2 DEL DMA1
	/*
	DMA1_Channel2->CFGR = 
		0                 |                  // PERIPHERAL to MEMORY
		0                 |                  // Low priority.
		DMA_CFGR1_MSIZE_0 |                  // 16-bit memory
		DMA_CFGR1_PSIZE_0 |                  // 16-bit periperal
		0				  |		//DMA_CFGR1_MINC    |                  // Increase memory.
		DMA_CFGR1_CIRC    |                  // Circular mode.
		0                 |                  // NO Half-trigger
		0                 |                  // NO Whole-trigger
		DMA_CFGR1_EN;                        // Enable
	*/
	// CNTR DETERMINA CUANTOS ELEMENTOS SE ENVIARAN
	// POR EL DMA ANTES DE QUE OCURRA UNA INTERRPCION
	//DMA1_Channel2->CNTR = 150;

	// PRESCALE, LA FRECUENCIA A LA QUE SE ACTUALIZARIA
	// EL CONTADOR. LA OPERACION ES
	//
	// 		Frenciuencia de conteo = (FRECUENCIA BASE DE TIM1 / TIM1->PSC + 1)
		TIM1->PSC = (uint16_t) 47999; 

		// ESTE ES EL NUMERO MAXIMO AL QUE LLEGARA EL CONTADOR
		TIM1->ATRLR =(uint16_t) 10;

	
	// define como entrada o como salida
	//TIM1->CHCTLR1 = TIM_CC1S_1;

	 
	//TIM1->CCER = TIM_CC1E;
	


	// initialize counter
	TIM1->SWEVGR = TIM_UG;
	

	while(1) {
		//printf("clock: %d\n", FUNCONF_SYSTEM_CORE_CLOCK);
		printf("Tiempo Real: %u\n", TIM1->CNT);
		//Delay_Ms(1000);
	}
	return 0;
}
