#ifndef __APP_MQTT_H__
#define __APP_MQTT_H__

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "ESP8266.h"
#include "cJSON.h"

#define PRODUCT_ID                                                  "LoRaEnvAssistant"
#define MODE                                                        "MQTT"

typedef enum
{
    /* data */
    MQTT_CMD_LED_ON = 0,
    MQTT_CMD_LED_OFF,
    MQTT_CMD_FAN_ON,
    MQTT_CMD_FAN_OFF,
    MQTT_CMD_HUMIDIFIER_ON,
    MQTT_CMD_HUMIDIFIER_OFF,
    MQTT_CMD_AUTOCONTROL_ON,
    MQTT_CMD_AUTOCONTROL_OFF,
    MQTT_CMD_AC_TEMPERATURE,
    MQTT_CMD_AC_HUMIDITY,
    MQTT_CMD_UNKNOWN = -1,
} mqtt_cmd_t;

mqtt_cmd_t mqtt_cmd_parse(char *topic);

char *mqtt_build_node1_sensors_json(uint8_t temperature, uint8_t humidity);
char *mqtt_build_node1_executors_json(bool light_state, bool fan_state, bool humidifier_state);
char *mqtt_build_node1_functions_json(bool env_control_state, uint8_t temp_min, uint8_t temp_max, uint8_t humi_min, uint8_t humi_max);
char *mqtt_build_node2_sensors_json(uint8_t smoke);
char *mqtt_build_node2_executors_json(bool beep_state, bool windows_state);
char *mqtt_build_node2_functions_json(bool safety_control_state, uint16_t smoke_threshold);

// char *mqtt_build_env_node1_json(void);
// char *mqtt_build_env_node2_json(void);

#endif /* __APP_MQTT_H__ */
