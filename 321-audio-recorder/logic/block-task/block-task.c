#include "block-task/block-task.h"
#include "platform/platform.h"
#include <stddef.h>
static block_task_callback_t callback;
static uint32_t size;
bool block_task_start(uint32_t count, block_task_callback_t on_block)
{
    if (callback || !on_block || !platform_block_start(count)) return false;
    size=count; callback=on_block; return true;
}
void block_task_handle(void)
{
    if (!callback || !platform_block_done()) return;
    block_task_callback_t cb=callback; callback=NULL;
    const uint16_t *data=platform_block_samples();
    uint32_t time=platform_block_time_us();
    platform_block_release();
    cb(data,size,time);
}
