#include "App_MQTT.h"

/**
  * @brief  xmqtt_cmd_parse
  * @note   解析MQTT命令，该函数被外部调用。
  * @param  topic：订阅的主题字符串
  * @retval emqtt_cmd_t：解析得到的命令枚举值
  */
mqtt_cmd_t mqtt_cmd_parse(char *topic)
{
    if (mqtt_subscribe(topic, "{\"cmd\":{\"led\":\"on\"}}") == true)
    {
        return MQTT_CMD_LED_ON;
    }
    else if (mqtt_subscribe(topic, "{\"cmd\":{\"led\":\"off\"}}") == true)
    {
        return MQTT_CMD_LED_OFF;
    }
    else if (mqtt_subscribe(topic, "{\"cmd\":{\"fan\":\"on\"}}") == true)
    {
        return MQTT_CMD_FAN_ON;
    }
    else if (mqtt_subscribe(topic, "{\"cmd\":{\"fan\":\"off\"}}") == true)
    {
        return MQTT_CMD_FAN_OFF;
    }
    else if (mqtt_subscribe(topic, "{\"cmd\":{\"humidifier\":\"on\"}}") == true)
    {
        return MQTT_CMD_HUMIDIFIER_ON;
    }
    else if (mqtt_subscribe(topic, "{\"cmd\":{\"humidifier\":\"off\"}}") == true)
    {
        return MQTT_CMD_HUMIDIFIER_OFF;
    }
    else if (mqtt_subscribe(topic, "{\"cmd\":{\"anto_control\":\"on\"}}") == true)
    {
        return MQTT_CMD_AUTOCONTROL_ON;
    }
    else if (mqtt_subscribe(topic, "{\"cmd\":{\"anto_control\":\"off\"}}") == true)
    {
        return MQTT_CMD_AUTOCONTROL_OFF;
    }
    return MQTT_CMD_UNKNOWN; // 未识别的命令
}

char *mqtt_build_node1_sensors_json(uint8_t temperature, uint8_t humidity)
{
    /* 根对象：{"product_id": "...", "mode": "...", "msg": [...]} */
    cJSON *root = cJSON_CreateObject();
    cJSON_AddStringToObject(root, "product_id", PRODUCT_ID);
    cJSON_AddStringToObject(root, "mode", MODE);

    /* msg 数组：只有一个元素 {"node": [...]} */
    cJSON *msg = cJSON_AddArrayToObject(root, "msg");

    /* ================= 节点 1：Node_001 ================= */
    cJSON *node = cJSON_CreateObject();
    cJSON_AddItemToArray(msg, node);
    cJSON_AddStringToObject(node, "node_id", "1");

    /* sensors 数组 */
    cJSON *sensors = cJSON_AddArrayToObject(node, "sensors");
    cJSON *item = cJSON_CreateObject();
    cJSON_AddStringToObject(item, "id", "temperature");
    cJSON_AddNumberToObject(item, "value", temperature);
    cJSON_AddItemToArray(sensors, item);
    item = cJSON_CreateObject();
    cJSON_AddStringToObject(item, "id", "humidity");
    cJSON_AddNumberToObject(item, "value", humidity);
    cJSON_AddItemToArray(sensors, item);
    char *json_str = cJSON_PrintUnformatted(root);
    cJSON_Delete(root);
    return json_str;
}

char *mqtt_build_node1_executors_json(bool light_state, bool fan_state, bool humidifier_state)
{
    /* 根对象：{"product_id": "...", "mode": "...", "msg": [...]} */
    cJSON *root = cJSON_CreateObject();
    cJSON_AddStringToObject(root, "product_id", PRODUCT_ID);
    cJSON_AddStringToObject(root, "mode", MODE);

    /* msg 数组：只有一个元素 {"node": [...]} */
    cJSON *msg = cJSON_AddArrayToObject(root, "msg");

    /* ================= 节点 1：Node_001 ================= */
    cJSON *node = cJSON_CreateObject();
    cJSON_AddItemToArray(msg, node);
    cJSON_AddStringToObject(node, "node_id", "1");

    /* executors 数组 */
    cJSON *executors = cJSON_AddArrayToObject(node, "executors");
    cJSON *item = cJSON_CreateObject();
    cJSON_AddStringToObject(item, "id", "light");
    cJSON_AddStringToObject(item, "value", light_state ? "on" : "off");
    cJSON_AddItemToArray(executors, item);
    item = cJSON_CreateObject();
    cJSON_AddStringToObject(item, "id", "fan");
    cJSON_AddStringToObject(item, "value", fan_state ? "on" : "off");
    cJSON_AddItemToArray(executors, item);
    item = cJSON_CreateObject();
    cJSON_AddStringToObject(item, "id", "humidifier");
    cJSON_AddStringToObject(item, "value", humidifier_state ? "on" : "off");
    cJSON_AddItemToArray(executors, item);
    
    char *json_str = cJSON_PrintUnformatted(root);
    cJSON_Delete(root);
    return json_str;
}

char *mqtt_build_node1_functions_json(bool env_control_state, uint8_t temp_min, uint8_t temp_max, uint8_t humi_min, uint8_t humi_max)
{
    /* 根对象：{"product_id": "...", "mode": "...", "msg": [...]} */
    cJSON *root = cJSON_CreateObject();
    cJSON_AddStringToObject(root, "product_id", PRODUCT_ID);
    cJSON_AddStringToObject(root, "mode", MODE);

    /* msg 数组：只有一个元素 {"node": [...]} */
    cJSON *msg = cJSON_AddArrayToObject(root, "msg");

    /* ================= 节点 1：Node_001 ================= */
    cJSON *node = cJSON_CreateObject();
    cJSON_AddItemToArray(msg, node);
    cJSON_AddStringToObject(node, "node_id", "1");

    /* functions 数组 */
    cJSON *functions = cJSON_AddArrayToObject(node, "functions");
    cJSON *func = cJSON_CreateObject();
    cJSON_AddItemToArray(functions, func);
    cJSON_AddStringToObject(func, "id", "env_control");
    cJSON_AddStringToObject(func, "value", env_control_state ? "on" : "off");
    cJSON *data = cJSON_AddObjectToObject(func, "data");
    cJSON_AddNumberToObject(data, "temp_min", temp_min);
    cJSON_AddNumberToObject(data, "temp_max", temp_max);
    cJSON_AddNumberToObject(data, "humi_min", humi_min);
    cJSON_AddNumberToObject(data, "humi_max", humi_max);

    char *json_str = cJSON_PrintUnformatted(root);
    cJSON_Delete(root);
    return json_str;
}

char *mqtt_build_node2_sensors_json(uint8_t smoke)
{
    /* 根对象：{"product_id": "...", "mode": "...", "msg": [...]} */
    cJSON *root = cJSON_CreateObject();
    cJSON_AddStringToObject(root, "product_id", PRODUCT_ID);
    cJSON_AddStringToObject(root, "mode", MODE);

    /* msg 数组：只有一个元素 {"node": [...]} */
    cJSON *msg = cJSON_AddArrayToObject(root, "msg");

    /* ================= 节点 2：Node_002 ================= */
    cJSON *node = cJSON_CreateObject();
    cJSON_AddItemToArray(msg, node);
    cJSON_AddStringToObject(node, "node_id", "2");

    /* sensors 数组 */
    cJSON *sensors = cJSON_AddArrayToObject(node, "sensors");
    cJSON *item = cJSON_CreateObject();
    cJSON_AddStringToObject(item, "id", "smoke");
    cJSON_AddNumberToObject(item, "value", smoke);
    cJSON_AddItemToArray(sensors, item);
    char *json_str = cJSON_PrintUnformatted(root);
    cJSON_Delete(root);
    return json_str;
}

char *mqtt_build_node2_executors_json(bool beep_state, bool windows_state)
{
    /* 根对象：{"product_id": "...", "mode": "...", "msg": [...]} */
    cJSON *root = cJSON_CreateObject();
    cJSON_AddStringToObject(root, "product_id", PRODUCT_ID);
    cJSON_AddStringToObject(root, "mode", MODE);

    /* msg 数组：只有一个元素 {"node": [...]} */
    cJSON *msg = cJSON_AddArrayToObject(root, "msg");

    /* ================= 节点 2：Node_002 ================= */
    cJSON *node = cJSON_CreateObject();
    cJSON_AddItemToArray(msg, node);
    cJSON_AddStringToObject(node, "node_id", "2");

    /* executors 数组 */
    cJSON *executors = cJSON_AddArrayToObject(node, "executors");
    cJSON *item = cJSON_CreateObject();
    cJSON_AddStringToObject(item, "id", "beep");
    cJSON_AddStringToObject(item, "value", beep_state ? "on" : "off");
    cJSON_AddItemToArray(executors, item);
    item = cJSON_CreateObject();
    cJSON_AddStringToObject(item, "id", "windows");
    cJSON_AddStringToObject(item, "value", windows_state ? "on" : "off");
    cJSON_AddItemToArray(executors, item);
    
    char *json_str = cJSON_PrintUnformatted(root);
    cJSON_Delete(root);
    return json_str;
}

char *mqtt_build_node2_functions_json(bool safety_control_state, uint16_t smoke_threshold)
{
    /* 根对象：{"product_id": "...", "mode": "...", "msg": [...]} */
    cJSON *root = cJSON_CreateObject();
    cJSON_AddStringToObject(root, "product_id", PRODUCT_ID);
    cJSON_AddStringToObject(root, "mode", MODE);

    /* msg 数组：只有一个元素 {"node": [...]} */
    cJSON *msg = cJSON_AddArrayToObject(root, "msg");

    /* ================= 节点 2：Node_002 ================= */
    cJSON *node = cJSON_CreateObject();
    cJSON_AddItemToArray(msg, node);
    cJSON_AddStringToObject(node, "node_id", "2");

    /* functions 数组 */
    cJSON *functions = cJSON_AddArrayToObject(node, "functions");
    cJSON *func = cJSON_CreateObject();
    cJSON_AddItemToArray(functions, func);
    cJSON_AddStringToObject(func, "id", "safety");
    cJSON_AddStringToObject(func, "value", safety_control_state ? "on" : "off");
    cJSON *data = cJSON_AddObjectToObject(func, "data");
    cJSON_AddNumberToObject(data, "smoke_threshold", smoke_threshold);

    char *json_str = cJSON_PrintUnformatted(root);
    cJSON_Delete(root);
    return json_str;
}
