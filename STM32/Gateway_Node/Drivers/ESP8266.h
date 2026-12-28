#ifndef __ESP8266_SAMPLE_H__
#define	__ESP8266_SAMPLE_H__

/* ESP8266 函数宏定义 */
#define esp8266_irq_handler(void)           USART2_IRQHandler(void)
#define esp8266_data_transmit(string)       usart_send_string(USART2, string)

#define ESP8266_RST_MODE                    1

// #define ESP8266_APSSID                      "CMCC-5bjx"                                                                                                 // 要连接的热点的名称
// #define ESP8266_APPWD                       "jp7qpqn3"                                                                                                  // 要连接的热点的密钥
#define ESP8266_APSSID                      "ExplorationPC"                                                                                     // 要连接的热点的名称
#define ESP8266_APPWD                       "12345678"                                                                                          // 要连接的热点的密钥
#define ESP8266_ALIYUN_MQTT_IP              "iot-06z00by9al78fmz.mqtt.iothub.aliyuncs.com"
#define ESP8266_ALIYUN_MQTT_PORT            1883
#define ESP8266_ALIYUN_MQTT_PRODUCTKEY      "k11ilf46LJ0"
#define ESP8266_ALIYUN_MQTT_DEVICENAME      "stm32"
#define ESP8266_ALIYUN_MQTT_PASSWORD        "bd30fbe2b5595f0378594a66158a9e5938d0254ce84d8046627293881c6691a8"
#define ESP8266_ALIYUN_MQTT_CLIENT_ID        ESP8266_ALIYUN_MQTT_PRODUCTKEY"."ESP8266_ALIYUN_MQTT_DEVICENAME \
                                                            "|securemode=2\\,signmethod=hmacsha256\\,timestamp=1772730809576|"
#define ESP8266_ALIYUN_MQTT_USERNAME        ESP8266_ALIYUN_MQTT_DEVICENAME"&"ESP8266_ALIYUN_MQTT_PRODUCTKEY
#define ESP8266_ALIYUN_MQTT_SUBSCRIBE_TOPIC "/"ESP8266_ALIYUN_MQTT_PRODUCTKEY"/"ESP8266_ALIYUN_MQTT_DEVICENAME"/user/get"
#define ESP8266_ALIYUN_MQTT_PUBLISH_TOPIC   "/"ESP8266_ALIYUN_MQTT_PRODUCTKEY"/"ESP8266_ALIYUN_MQTT_DEVICENAME"/user/update" 

#include "stm32f10x.h"
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include "BSP_Delay.h"
#include "BSP_GPIO_ESP8266.h"
#include "BSP_USART.h"
#include "App_CircularBuffer.h"

/******************************* ESP8266 数据类型定义 *********************************/
typedef enum
{
    STA,
    AP,
    STA_AP
} NetMode_t;

/* ESP8266 函数声明 */
void esp8266_reset(void);
bool is_at_command_exists(char *cmd, char *ack_1, char *ack_2, uint32_t waitTime);
void esp8266_at_test(void);
bool esp8266_net_mode_check(NetMode_t mode);
bool esp8266_join_wifi_ap(char *ssid, char *password);
bool esp8266_mqtt_init(char *mqtt_username, char *mqtt_password, char *mqttClientId, char *mqtt_server_ip, uint16_t mqtt_server_port, char *mqttSubscribeTopic);
bool mqtt_publish(char *topic, char *message);
bool mqtt_subscribe(char *topic, char *message);

/* 外部全局变量 */

#endif /* __ESP8266_H */
