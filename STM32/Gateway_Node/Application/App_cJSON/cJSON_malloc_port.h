#ifndef __CJSON_MALLOC_PORT_H__
#define __CJSON_MALLOC_PORT_H__

#include "FreeRTOS.h"
#include "portable.h"
#include "cJSON.h"

static void *cjson_freertos_malloc(size_t size);
static void cjson_freertos_free(void *ptr);
void cjson_use_freertos_heap(void);

#endif /* __CJSON_MALLOC_PORT_H__ */
