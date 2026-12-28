#include "stm32f10x.h"                  // Device header
#include "BSP_Delay.h"
#include "BSP_LED.h"
#include "BSP_USART.h"
#include "ESP8266.h"
#include "LoRa.h"
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "App_MQTT.h"
#include "cJSON.h"
#include "cJSON_malloc_port.h"

/* 创建一个新任务，需要创建任务句柄,任务句柄与任务函数一一对应。 */
TaskHandle_t task_work_status_led_handler;
TaskHandle_t task_network_init_handler;
TaskHandle_t task_mqtt_publish_handler;
TaskHandle_t task_mqtt_subscribe_handler;
TaskHandle_t task_lora_receive_nodes_packets_handler;

/* 创建队列句柄 */
QueueHandle_t queue_usart1_irq_handler;
QueueHandle_t queue_usart2_irq_handler;
QueueHandle_t queue_usart3_irq_handler;

QueueHandle_t queue_recv_packets_handler;

/**
  * @brief  状态指示LED任务
  * @note   通过控制PC13引脚的LED灯，实现系统状态的指示功能。
  * @param  *parameters 任务参数，若没有特定的参数则设置为空指针
  * @retval None
  */
void task_work_status_led(void *parameters)
{
    while (1)
    {
        pc13_led_on();
        vTaskDelay(1000);
        pc13_led_off();
        vTaskDelay(1000);
    }
}

/**
  * @brief  初始化Wi-Fi模块网络任务
  * @note   通过ESP8266模块初始化MQTT协议连接。
  * @param  *parameters 任务参数，若没有特定的参数则设置为空指针
  * @retval None
  */
void task_network_init(void *parameters)
{
    esp8266_reset();
    esp8266_at_test();
    while (1)
    {
        if (!esp8266_net_mode_check(STA))
        {
            printf("[ERROR] Failed to set ESP8266 net mode.\r\n");
            continue;
        }
        printf("[INFO] ESP8266 net mode has been set successfully.\r\n");
        if (!esp8266_join_wifi_ap(ESP8266_APSSID, ESP8266_APPWD))
        {
            printf("[ERROR] Failed to join Wi-Fi AP.\r\n");
            continue;
        }
        else
        {
            printf("[INFO] ESP8266 AP has been connected.\r\n");
        }
        if (esp8266_mqtt_init(ESP8266_ALIYUN_MQTT_USERNAME, ESP8266_ALIYUN_MQTT_PASSWORD, ESP8266_ALIYUN_MQTT_CLIENT_ID, 
            ESP8266_ALIYUN_MQTT_IP, ESP8266_ALIYUN_MQTT_PORT, ESP8266_ALIYUN_MQTT_SUBSCRIBE_TOPIC))
        {
            printf("[INFO] Aliyun MQTT has been initialized.\r\n");
            /* 通知MQTT发布任务 */
            xTaskNotifyGive(task_mqtt_publish_handler);
            xTaskNotifyGive(task_mqtt_subscribe_handler);
            // xTaskNotifyGive(task_lora_receive_nodes_packets_handler);
            vTaskDelete(NULL);
        } 
        else
        {
            continue;
        }
    }
}

/**
  * @brief  MQTT发布测试任务
  * @note   通过ESP8266模块向MQTT服务器发布测试消息。
  * @param  *parameters 任务参数，若没有特定的参数则设置为空指针
  * @retval None
  */
void task_mqtt_publish(void *parameters)
{
    /* 任务通知接收函数 */
    ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
    BaseType_t get_temperature = 0L, get_humidity = 0L, get_light_status = 0L, get_fan_status = 0L, get_humidifier_status = 0L;
    uint8_t temperature = 0, humidity = 0, light_status = 0, fan_status = 0, humidifier_status = 0;
    char *mqtt_publish_node1_sensors_msg = NULL;
    char *mqtt_publish_node1_executors_msg = NULL;
    // char *mqtt_publish_node1_functions_msg = NULL;
    // char *mqtt_publish_node2_sensors_msg = NULL;
    // char *mqtt_publish_node2_executors_msg = NULL;
    // char *mqtt_publish_node2_functions_msg = NULL;
    while (1)
    {
        get_temperature = xQueueReceive(queue_recv_packets_handler, &temperature, portMAX_DELAY);
        get_humidity = xQueueReceive(queue_recv_packets_handler, &humidity, portMAX_DELAY);
        get_light_status = xQueueReceive(queue_recv_packets_handler, &light_status, portMAX_DELAY);
        get_fan_status = xQueueReceive(queue_recv_packets_handler, &fan_status, portMAX_DELAY);
        get_humidifier_status = xQueueReceive(queue_recv_packets_handler, &humidifier_status, portMAX_DELAY);
        if (get_temperature != NULL && get_humidity != NULL && get_light_status != NULL && get_fan_status != NULL && get_humidifier_status != NULL)
        {
            printf("[INFO] MQTT temperature:%d C, humidity:%d%%\r\n", temperature, humidity);
            printf("[INFO] MQTT lightStatus:%d, fanStatus:%d, humidifierStatus:%d\r\n", light_status, fan_status, humidifier_status);
        }
        else
        {
            printf("[ERROR] MQTT get temperature and humidity error!\r\n");
            return;
        }
        vTaskDelay(300);
        printf("[INFO] Free heap before JSON: %u\r\n", (unsigned)xPortGetFreeHeapSize());
        printf("[INFO] Minimum ever free heap: %u\r\n", (unsigned)xPortGetMinimumEverFreeHeapSize());
        mqtt_publish_node1_sensors_msg = mqtt_build_node1_sensors_json(temperature, humidity);
        mqtt_publish_node1_executors_msg = mqtt_build_node1_executors_json(light_status, fan_status, humidifier_status);
        // mqtt_publish_node1_functions_msg = mqtt_build_node1_functions_json();
        // mqtt_publish_node2_sensors_msg = mqtt_build_node2_sensors_json();
        // mqtt_publish_node2_executors_msg = mqtt_build_node2_executors_json();
        // mqtt_publish_node2_functions_msg = mqtt_build_node2_functions_json();
        if (mqtt_publish_node1_sensors_msg != NULL
            || mqtt_publish_node1_executors_msg != NULL )
            // || mqtt_publish_node1_functions_msg != NULL) 
        {
            printf("%s\r\n", mqtt_publish_node1_sensors_msg);
            printf("%s\r\n", mqtt_publish_node1_executors_msg);
            // printf("%s\r\n", mqtt_publish_node1_functions_msg);
            cJSON_free(mqtt_publish_node1_sensors_msg);
            cJSON_free(mqtt_publish_node1_executors_msg);
            // cJSON_free(mqtt_publish_node1_functions_msg);
        }
        // if (mqtt_publish_node2_sensors_msg != NULL || mqtt_publish_node2_executors_msg != NULL || mqtt_publish_node2_functions_msg != NULL) 
        // {
        //     printf("%s\r\n", mqtt_publish_node2_sensors_msg);
        //     printf("%s\r\n", mqtt_publish_node2_executors_msg);
        //     printf("%s\r\n", mqtt_publish_node2_functions_msg);
        //     cJSON_free(mqtt_publish_node2_sensors_msg);
        //     cJSON_free(mqtt_publish_node2_executors_msg);
        //     cJSON_free(mqtt_publish_node2_functions_msg);
        // }
        bool status1_sensors = pdFALSE, status1_executors = pdFALSE;
        //     , status1_functions = pdFALSE;
        // bool status2_sensors = pdFALSE, status2_executors = pdFALSE, status2_functions = pdFALSE;
        status1_sensors = mqtt_publish(ESP8266_ALIYUN_MQTT_PUBLISH_TOPIC, mqtt_publish_node1_sensors_msg);
        vTaskDelay(100);
        status1_executors = mqtt_publish(ESP8266_ALIYUN_MQTT_PUBLISH_TOPIC, mqtt_publish_node1_executors_msg);
        vTaskDelay(100);
        // status1_functions = mqtt_publish(ESP8266_ALIYUN_MQTT_PUBLISH_TOPIC, mqtt_publish_node1_functions_msg);
        // vTaskDelay(100);
        // status2_sensors = mqtt_publish(ESP8266_ALIYUN_MQTT_PUBLISH_TOPIC, mqtt_publish_node2_sensors_msg);
        // vTaskDelay(100);
        // status2_executors = mqtt_publish(ESP8266_ALIYUN_MQTT_PUBLISH_TOPIC, mqtt_publish_node2_executors_msg);
        // vTaskDelay(100);
        // status2_functions = mqtt_publish(ESP8266_ALIYUN_MQTT_PUBLISH_TOPIC, mqtt_publish_node2_functions_msg);
        // vTaskDelay(100);
        if (status1_sensors == pdTRUE 
            && status1_executors == pdTRUE)
            // && status1_functions == pdTRUE)
            // && status2_sensors == pdTRUE && status2_executors == pdTRUE && status2_functions == pdTRUE)
        {
            printf("[INFO] MQTT Publish Successfully.\r\n");
        }
    }
}

/**
  * @brief  MQTT订阅任务
  * @note   通过ESP8266模块订阅MQTT主题并处理接收到的命令。
  * @param  *parameters 任务参数，若没有特定的参数则设置为空指针
  * @retval None
  */
void task_mqtt_subscribe(void *parameters)
{
    ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
    while (1)
    {
        if (mqtt_cmd_parse(ESP8266_ALIYUN_MQTT_SUBSCRIBE_TOPIC) == MQTT_CMD_LED_ON)
        {
            printf("[INFO] Lights on.\r\n");
        }
        else if (mqtt_cmd_parse(ESP8266_ALIYUN_MQTT_SUBSCRIBE_TOPIC) == MQTT_CMD_LED_OFF)
        {
            printf("[INFO] Lights off.\r\n");
        }
        else if (mqtt_cmd_parse(ESP8266_ALIYUN_MQTT_SUBSCRIBE_TOPIC) == MQTT_CMD_FAN_ON)
        {
            printf("[INFO] Fan on.\r\n");
        }
        else if (mqtt_cmd_parse(ESP8266_ALIYUN_MQTT_SUBSCRIBE_TOPIC) == MQTT_CMD_FAN_OFF)
        {
            printf("[INFO] Fan off.\r\n");
        }
        else if (mqtt_cmd_parse(ESP8266_ALIYUN_MQTT_SUBSCRIBE_TOPIC) == MQTT_CMD_HUMIDIFIER_ON)
        {
            printf("[INFO] Humidifier on.\r\n");
        }
        else if (mqtt_cmd_parse(ESP8266_ALIYUN_MQTT_SUBSCRIBE_TOPIC) == MQTT_CMD_HUMIDIFIER_OFF)
        {
            printf("[INFO] Humidifier off.\r\n");
        }
        else if (mqtt_cmd_parse(ESP8266_ALIYUN_MQTT_SUBSCRIBE_TOPIC) == MQTT_CMD_AUTOCONTROL_ON)
        {
            printf("[INFO] Auto control on.\r\n");
        }
        else if (mqtt_cmd_parse(ESP8266_ALIYUN_MQTT_SUBSCRIBE_TOPIC) == MQTT_CMD_AUTOCONTROL_OFF)
        {
            printf("[INFO] Auto control off.\r\n");
        }
        vTaskDelay(1000);
    }
}

void task_lora_receive_nodes_packets(void *parameters)
{
    // ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
    lora_recv_packets_t lora_recv_packet = {0};
    uint8_t temperature = 0, humidity = 0;
    bool get_node1_online_state = false, get_node2_online_state = false;
    while (1)
    {
        receive_nodes_packets(&lora_recv_packet);
        vTaskDelay(300);
        get_node1_online_state = lora_recv_packet.node_online_state_t.node1_online_state;
        get_node2_online_state = lora_recv_packet.node_online_state_t.node2_online_state;
        if (get_node1_online_state)
        {
            printf("[INFO] Node1 is online.\r\n");
        } 
        else
        {
            printf("[INFO] Node1 is offline.\r\n");
        }
        if (get_node2_online_state)
        {
            printf("[INFO] Node2 is online.\r\n");
        } 
        else
        {
            printf("[INFO] Node2 is offline.\r\n");
        }
        temperature = lora_recv_packet.sensor_packet_t.temperature;
        humidity = lora_recv_packet.sensor_packet_t.humidity;
        printf("[INFO] temperature:%d C, humidity:%d%%\r\n", lora_recv_packet.sensor_packet_t.temperature, lora_recv_packet.sensor_packet_t.humidity);
        switch (lora_recv_packet.executor_packet_t.light_status)
        {
            case 0:
                printf("[INFO] lightStatus:off\r");
                break;
            case 1:
                printf("[INFO] lightStatus:on\r");
                break;
            default:
                printf("[ERROR] lightStatus:unknown\r");
                break;
        }
        switch (lora_recv_packet.executor_packet_t.fan_status)
        {
            case 0:
                printf("[INFO] fanStatus:off\r\n");
                break;
            case 1:
                printf("[INFO] fanStatus:on\r\n");
                break;
            default:
                printf("[ERROR] fanStatus:unknown\r\n");
                break;
        }
        xQueueSend(queue_recv_packets_handler, &temperature, portMAX_DELAY);
        xQueueSend(queue_recv_packets_handler, &humidity, portMAX_DELAY);
        xQueueSend(queue_recv_packets_handler, &lora_recv_packet.executor_packet_t.light_status, portMAX_DELAY);
        xQueueSend(queue_recv_packets_handler, &lora_recv_packet.executor_packet_t.fan_status, portMAX_DELAY);
        xQueueSend(queue_recv_packets_handler, &lora_recv_packet.executor_packet_t.humidifier_status, portMAX_DELAY);
    }
}

/** 
  * @brief  创建所有任务列表
  * @note   在此函数中创建所有需要的任务，并为每个任务分配适当的堆栈大小和优先级。
  * @param  None
  * @retval None
  */
void create_tasks(void)
{
    xTaskCreate(
               (TaskFunction_t        ) task_work_status_led,
               (char *                ) "TaskName_StateLed", 
               (configSTACK_DEPTH_TYPE) 128,
               (void *                ) NULL, 
               (UBaseType_t           ) 2,
               (TaskHandle_t *        ) &task_work_status_led_handler);
    xTaskCreate(
               (TaskFunction_t        ) task_network_init,
               (char *                ) "TaskName_WifiInitMQTT", 
               (configSTACK_DEPTH_TYPE) 1024,
               (void *                ) NULL,
               (UBaseType_t           ) 2,
               (TaskHandle_t *        ) &task_network_init_handler);
    xTaskCreate(
               (TaskFunction_t        ) task_mqtt_publish,
               (char *                ) "TaskName_mqtt_publish", 
               (configSTACK_DEPTH_TYPE) 512,
               (void *                ) NULL,
               (UBaseType_t           ) 2,
               (TaskHandle_t *        ) &task_mqtt_publish_handler);
    xTaskCreate(
               (TaskFunction_t        ) task_mqtt_subscribe,
               (char *                ) "TaskName_MqttSubscribe", 
               (configSTACK_DEPTH_TYPE) 512,
               (void *                ) NULL,
               (UBaseType_t           ) 2,
               (TaskHandle_t *        ) &task_mqtt_subscribe_handler);
    xTaskCreate(
               (TaskFunction_t        ) task_lora_receive_nodes_packets,
               (char *                ) "TaskName_LoRa_Receive_Nodes_Packets", 
               (configSTACK_DEPTH_TYPE) 512,
               (void *                ) NULL,
               (UBaseType_t           ) 2,
               (TaskHandle_t *        ) &task_lora_receive_nodes_packets_handler);
}

/**
  * @brief  创建所有队列列表
  * @note   在此函数中创建所有需要的队列，并为每个队列分配适当的长度和项大小。
  * @param  None
  * @retval None
  */
void create_queues(void)
{
#if (ENABLE_FREERTOS_API_QUEUE_USART1_IRQ == 1)
    queue_usart1_irq_handler = xQueueCreate(
                                           (UBaseType_t) 64,
                                           (UBaseType_t) sizeof(uint8_t *));
#endif
#if (ENABLE_FREERTOS_API_QUEUE_USART2_IRQ == 1)
    queue_usart2_irq_handler = xQueueCreate(
                                           (UBaseType_t) 1024,
                                           (UBaseType_t) sizeof(uint8_t *));
#endif
#if (ENABLE_FREERTOS_API_QUEUE_USART3_IRQ == 1)
    queue_usart3_irq_handler = xQueueCreate(
                                           (UBaseType_t) 64,
                                           (UBaseType_t) sizeof(uint8_t *));
#endif
    queue_recv_packets_handler = xQueueCreate(
                                             (UBaseType_t) 64,
                                             (UBaseType_t) sizeof(uint8_t));
}

/**
  * @brief  创建所有信号量列表
  * @note   在此函数中创建所有需要的信号量。
  * @param  None
  * @retval None
  */
void create_semaphores(void)
{
    
}

/**
  * @brief  主函数
  * @note   初始化系统各个模块，创建任务、队列和信号量，并启动调度器。
  * @param  None
  * @retval int
  */
int main(void)
{
    usart_init(USART1, 115200);
    usart_init(USART2, 115200);
    usart_init(USART3, 115200);
    delay_init();
    pc13_led_init();
    esp8266_gpio_init();
    cjson_use_freertos_heap();      // 启动调度器、创建任务前设置
    create_tasks();
    create_queues();
    create_semaphores();
    vTaskStartScheduler();
}
