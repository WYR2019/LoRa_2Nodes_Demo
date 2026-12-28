#ifndef __CIRCULAR_BUFFER_C__
#define __CIRCULAR_BUFFER_C__

#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

#define BUFFER_MAX_LENGTH                                                                       512

/**
 * @brief 循环缓冲区结构体
 * @note 包含缓冲区数组和读写指针
 */
typedef struct 
{
    char buffer[BUFFER_MAX_LENGTH];
    int write_index, read_index;
}circular_buffer_t;

void init_buffer(circular_buffer_t *circular_buffer);
bool is_empty(circular_buffer_t *circular_buffer);
bool is_full(circular_buffer_t *circular_buffer);
void write_to_buffer(circular_buffer_t *circular_buffer, char data);
char read_one_byte_from_buffer(circular_buffer_t *circular_buffer);
char *read_bytes_from_buffer(circular_buffer_t *circular_buffer, char *str, int length);
char *read_all_string_from_buffer(circular_buffer_t *circular_buffer, char *str);
uint8_t *read_protocol_from_buffer(circular_buffer_t *circular_buffer, uint8_t *str, uint8_t header, uint8_t tail);
#endif
