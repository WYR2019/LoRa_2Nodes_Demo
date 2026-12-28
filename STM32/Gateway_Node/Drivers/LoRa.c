#include "LoRa.h"
#include "FreeRTOS.h"
#include "task.h"

circular_buffer_t lora_buffer = {0};

/**
  * @brief  串口3接收中断处理函数
  * @note   接收串口中断发送的每帧数据到串口消息队列中，以便后续处理数据。
  * @param  None
  * @retval None
  */
void loRa_irq_handler(void)
{
#if ENABLE_FREERTOS_API_QUEUE_USART3_IRQ
    if (USART_GetITStatus(USART3, USART_IT_RXNE) == SET)
    {
        uint8_t rx_data = (uint8_t)USART_ReceiveData(USART3);
        BaseType_t xHigherPriorityTaskWoken = pdFALSE;
        xQueueSendFromISR(queueUsart3IrqHdlr, &rx_data, &xHigherPriorityTaskWoken);
        /* 问题根源：请求上下文切换 */ 
        portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
        USART_ClearITPendingBit(USART3, USART_IT_RXNE);
    }
#else
    uint8_t rx_data;
    if (USART_GetITStatus(USART3, USART_IT_RXNE) == SET)
    {
        rx_data = USART_ReceiveData(USART3);
        write_to_buffer(&lora_buffer, rx_data);
        // trace_from_irq(rx_data);                                                               // 打印到指定串口调试
    }
    if (USART_GetITStatus(USART3, USART_IT_IDLE) == SET)                                    // 数据帧接收完毕
    {
        rx_data = USART_ReceiveData(USART3);                                                 // 由软件序列清除中断标志位(先读USART_SR，然后读USART_DR)
    }
#endif
}

void lora_packet_header_send(uint8_t node_id)
{
    switch (node_id)
    {
    case LORA_NODE1_IDENTIFIER:
        lora_hex_num_transmit((uint8_t *)&loRaNodeConfig.Node1Cfg_t, 3);
        break;

    case LORA_NODE2_IDENTIFIER:
        lora_hex_num_transmit((uint8_t *)&loRaNodeConfig.Node2Cfg_t, 3);
        break;

    default:
        lora_hex_num_transmit((uint8_t *)&loRaNodeConfig.GateCfg_t, 3);
        break;
    }
}

// 可抽象成：prev 上个状态 next 下个状态

/*
 * @brief  receive_nodes_packets
 * @note   解析LoRa节点发送的数据，该函数被外部调用。
 * 该函数的作用是接收LoRa节点发送的数据，并解析出传感器和执行器的数据，存储在lora_recv_data结构体中，以便后续处理。
 * 缓冲区内容举例：
 * [0] [1] [2] [3] [4] [5] [6] [7] [8] [9] [10] [11] [12] [13] [14] [15] [16] [17]
 * AA  A1  B1  1D  39  C1  00  13  AB  AA   A1   B1   1C   3C   C1   00   15   AB
 * AA : 帧头
 * A1 : 节点标识符
 * B1 : 传感器DHT11标识符
 * 1D : 温度数据
 * 39 : 湿度数据
 * C1 : 执行器LED标识符
 * 00 : 执行器LED状态数据，00表示关闭，01表示开启
 * 13 : 校验和
 * AB : 帧尾
 * 状态机实现原理：先找到帧头AA和帧尾AB，将这段报文复制到buffer中并进行校验，若校验值正确则进行下一步的判断。
 * 然后根据节点标识符A1，找到对应的传感器和执行器数据，最后根据校验和验证数据的完整性。
 * 如何找到帧头AA：使用strrchr函数从缓冲区中查找最后一个AA的位置，确保获取到最新的一帧数据。
 * 如何根据节点标识符A1找到对应的传感器和执行器数据：根据节点标识符A1，判断是哪个节点的数据，然后根据传感器和执行器的标识符，提取对应的数据。
 * 如何根据校验和验证数据的完整性：将数据帧中除校验和外的所有字节相加并取最后两位，得到的结果与校验和进行比较，如果相等，则数据完整，否则数据有误。
 */
void receive_nodes_packets(lora_recv_packets_t *lora_recv_data)
{
    uint8_t receive_from_buffer[16];
    memset(receive_from_buffer, 0, sizeof(receive_from_buffer));
    read_protocol_from_buffer(&lora_buffer, receive_from_buffer, 0xAA, 0xAB);
    for (int i = 0; i < 16; i++)
    {
        printf("[INFO] receive_from_buffer[%d] = %02X\r\n", i, receive_from_buffer[i]);
    }
    
    uint8_t frame_length = sizeof(receive_from_buffer) / sizeof(receive_from_buffer[0]);
    printf("[INFO] receive_from_buffer length = %d\r\n", frame_length);
    uint8_t checksum = 0;
    for (uint8_t i = 0; i < 11; i++)                                                                  // 校验和计算，排除帧头和帧尾
    {
        checksum += (uint8_t)receive_from_buffer[i];
    }
    printf("[INFO] checksum = %02X\r\n", checksum);
    if (checksum == receive_from_buffer[11])
    {
        for (uint8_t i = 0; i < 10; i++)                                                              // 排除帧头和帧尾
        {
            if ((uint8_t)receive_from_buffer[i] == LORA_NODE1_IDENTIFIER)                                           // 节点1
            {
                lora_recv_data->node_online_state_t.node1_online_state = true;
                for (uint8_t j = 0; j < 9; j++)                                                      // 排除帧头、帧尾和校验和
                {
                    if ((uint8_t)receive_from_buffer[j] == SENSORID_DHT11)                                          // 传感器标识符
                    {
                        lora_recv_data->sensor_packet_t.temperature = (uint8_t)receive_from_buffer[j + 1];          // 温度数据
                        lora_recv_data->sensor_packet_t.humidity = (uint8_t)receive_from_buffer[j + 2];             // 湿度数据
                    }
                    if ((uint8_t)receive_from_buffer[j] == EXECUTORID_LED)                                          // 执行器标识符
                    {
                        lora_recv_data->executor_packet_t.light_status = (uint8_t)receive_from_buffer[j + 1];       // LED状态数据
                    }
                    if ((uint8_t)receive_from_buffer[j] == EXECUTORID_FAN)                                          // 执行器标识符
                    {
                        lora_recv_data->executor_packet_t.fan_status = (uint8_t)receive_from_buffer[j + 1];         // 风扇状态数据
                    }
                    if ((uint8_t)receive_from_buffer[j] == EXECUTORID_HUMIDIFIER)                                   // 执行器标识符
                    {
                        lora_recv_data->executor_packet_t.humidifier_status = (uint8_t)receive_from_buffer[j + 1];  // 加湿器状态数据
                    }
                }
            } 
            else if ((uint8_t)receive_from_buffer[i] == LORA_NODE2_IDENTIFIER)                                      // 节点2
            {
                lora_recv_data->node_online_state_t.node2_online_state = true;
                for (uint8_t j = 0; j < 9; j++)                                                      // 排除帧头、帧尾和校验和
                {
                    if ((uint8_t)receive_from_buffer[j] == SENSORID_MQ2)
                    {
                        /* code */
                    }
                }
            }
        }
    } else
    {
        printf("[ERROR] Protocol calculate failed!\r\n");
    }
}
