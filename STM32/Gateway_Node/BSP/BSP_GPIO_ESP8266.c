#include "BSP_GPIO_ESP8266.h"

void esp8266_gpio_init(void)
{
    /* 定义一个GPIO_InitTypeDef类型的结构体 */
    GPIO_InitTypeDef GPIO_InitStructure;
    /* 配置 CH_PD 引脚 */
    RCC_APB2PeriphClockCmd(ESP8266_CH_PD_CLK, ENABLE);
    GPIO_InitStructure.GPIO_Pin = ESP8266_CH_PD_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(ESP8266_CH_PD_PORT, &GPIO_InitStructure);
    /* 配置 RST 引脚 */
    RCC_APB2PeriphClockCmd(ESP8266_RST_CLK, ENABLE);
    GPIO_InitStructure.GPIO_Pin = ESP8266_RST_PIN;
    GPIO_Init(ESP8266_RST_PORT, &GPIO_InitStructure);
}

void esp8266_ch_pd_enable(void)
{
    GPIO_SetBits(ESP8266_CH_PD_PORT, ESP8266_CH_PD_PIN);
}

void esp8266_ch_pd_disable(void)
{
    GPIO_ResetBits(ESP8266_CH_PD_PORT, ESP8266_CH_PD_PIN);
}

void esp8266_gpio_rst_high(void)
{
    GPIO_SetBits(ESP8266_RST_PORT, ESP8266_RST_PIN);
}

void esp8266_gpio_rst_low(void)
{
    GPIO_ResetBits(ESP8266_RST_PORT, ESP8266_RST_PIN);
}
