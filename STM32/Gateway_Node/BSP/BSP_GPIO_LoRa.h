#ifndef __BSP_GPIO_LORA_H__
#define __BSP_GPIO_LORA_H__

#define LORA_MD0_CLK                        RCC_APB2Periph_GPIOA
#define LORA_MD0_PORT                       GPIOA
#define LORA_MD0_PIN                        GPIO_Pin_4

#include "stm32f10x.h"                      // Device header

void lora_gpio_init(void);


#endif
