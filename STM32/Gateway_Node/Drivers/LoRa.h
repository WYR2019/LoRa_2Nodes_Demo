#ifndef __LORA_H__
#define __LORA_H__

#include <stdbool.h>
#include "BSP_Delay.h"
#include "BSP_GPIO_LoRa.h"
#include "BSP_USART.h"
#include "App_CircularBuffer.h"
#include "LoRa_cfg.h"

/* LoRa的静态设置 */
#define loRa_irq_handler(void)                              USART3_IRQHandler(void)
#define lora_hex_num_transmit(array, length)                usart_send_array(USART3, array, length)
#define LORA_MD0_SETHIGHLVL()                               GPIO_SetBits(LORA_MD0_PORT, LORA_MD0_PIN)
#define LORA_MD0_SETLOWLVL()                                GPIO_ResetBits(LORA_MD0_PORT, LORA_MD0_PIN)

typedef struct
{
    struct
    {
        bool node1_online_state : 1;
        bool node2_online_state : 1;
        bool gate_online_state : 1;
    } node_online_state_t;
    struct
    {
        uint8_t temperature;
        uint8_t humidity;
    } sensor_packet_t;
    struct
    {
        uint8_t light_status;
        uint8_t fan_status;
        uint8_t humidifier_status;
        uint8_t temp_low;
        uint8_t temp_max;
        uint8_t humi_min;
        uint8_t humiMax;
    } executor_packet_t;
} lora_recv_packets_t;

void lora_packet_header_send(uint8_t node_id);
void receive_nodes_packets(lora_recv_packets_t *lora_recv_data);

#endif
