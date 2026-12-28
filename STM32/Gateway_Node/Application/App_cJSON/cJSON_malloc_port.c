#include "cJSON_malloc_port.h"

static void *cjson_freertos_malloc(size_t size)
{
    return pvPortMalloc(size);
}

static void cjson_freertos_free(void *ptr)
{
    if (ptr != NULL) {
        vPortFree(ptr);
    }
}

void cjson_use_freertos_heap(void)
{
    cJSON_Hooks hooks;

    hooks.malloc_fn = cjson_freertos_malloc;
    hooks.free_fn = cjson_freertos_free;

    cJSON_InitHooks(&hooks);
}
