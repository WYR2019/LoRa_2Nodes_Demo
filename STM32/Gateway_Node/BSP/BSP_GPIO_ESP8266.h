#ifndef __BSP_GPIO_ESP8266_H__
#define __BSP_GPIO_ESP8266_H__

#define ESP8266_CH_PD_CLK                   RCC_APB2Periph_GPIOA
#define ESP8266_CH_PD_PORT                  GPIOA
#define ESP8266_CH_PD_PIN                   GPIO_Pin_5
#define ESP8266_RST_CLK                     RCC_APB2Periph_GPIOA
#define ESP8266_RST_PORT                    GPIOA
#define ESP8266_RST_PIN                     GPIO_Pin_6

#include "stm32f10x.h"                      // Device header

void esp8266_gpio_init(void);
void esp8266_ch_pd_enable(void);
void esp8266_ch_pd_disable(void);
void esp8266_gpio_rst_high(void);
void esp8266_gpio_rst_low(void);

#endif
