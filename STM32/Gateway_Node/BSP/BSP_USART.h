#ifndef __USART_H__
#define __USART_H__

#define USART1_GPIO_CLOCK                                                       RCC_APB2Periph_GPIOA
#define USART2_GPIO_CLOCK                                                       RCC_APB2Periph_GPIOA
#define USART3_GPIO_CLOCK                                                       RCC_APB2Periph_GPIOB
#define USART1_GPIO_PORT                                                        GPIOA
#define USART2_GPIO_PORT                                                        GPIOA
#define USART3_GPIO_PORT                                                        GPIOB
#define USART1_GPIO_PIN_TX                                                      GPIO_Pin_9
#define USART1_GPIO_PIN_RX                                                      GPIO_Pin_10
#define USART2_GPIO_PIN_TX                                                      GPIO_Pin_2
#define USART2_GPIO_PIN_RX                                                      GPIO_Pin_3
#define USART3_GPIO_PIN_TX                                                      GPIO_Pin_10
#define USART3_GPIO_PIN_RX                                                      GPIO_Pin_11

/* 是否使用FREERTOS。 */
#define ENABLE_FREERTOS                                                         0

#if ENABLE_FREERTOS
    #include "FreeRTOS.h"
    #include "queue.h"
    #define ENABLE_FREERTOS_API_QUEUE_USART1_IRQ                                0
    #define ENABLE_FREERTOS_API_QUEUE_USART2_IRQ                                0
    #define ENABLE_FREERTOS_API_QUEUE_USART3_IRQ                                0
#else

#endif

#include "stm32f10x.h"                                                                                  // Device header
#include <stdio.h>
#include <stdarg.h>
#include <string.h>

#if ENABLE_FREERTOS_API_QUEUE_USART1_IRQ
    extern QueueHandle_t queue_usart1_irq_handler;
#endif
#if ENABLE_FREERTOS_API_QUEUE_USART2_IRQ
    extern QueueHandle_t queue_usart2_irq_handler;
#endif
#if ENABLE_FREERTOS_API_QUEUE_USART3_IRQ
    extern QueueHandle_t queue_usart3_irq_handler;
#endif

#define usart1_irq_handler(void)                                                      USART1_IRQHandler(void)
#define trace_from_irq(rx_data)                                                     USART_SendData(USART1, rx_data)

void usart_init(USART_TypeDef *usart_id, uint32_t baudrate);
void usart_send_byte(USART_TypeDef *usart_id, uint8_t byte);
void usart_send_array(USART_TypeDef *usart_id, uint8_t *array, uint16_t length);
void usart_send_string(USART_TypeDef *usart_id, char *string);
void usartPrintf(USART_TypeDef *usart_id, char *format, ...);

#endif
