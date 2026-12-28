#include "BSP_GPIO_LoRa.h"

/**
 * @brief  lora_gpio_init
 * @note   初始化LoRa MD0引脚，以便进行参数设置。
 * @param  无
 * @retval 无
 */
void lora_gpio_init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    RCC_APB2PeriphClockCmd(LORA_MD0_CLK, ENABLE);
    GPIO_InitStructure.GPIO_Pin = LORA_MD0_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(LORA_MD0_PORT, &GPIO_InitStructure);
}
