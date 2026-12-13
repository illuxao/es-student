#include "stream-task/stream-task.h"
#include "platform/platform.h"
#include <stddef.h>
static stream_state_t state;
static stream_task_callback_t callback;
static uint8_t bits;
static uint32_t frames, samples;
_Static_assert(sizeof(stream_header_t)==6,"frame header must be 6 bytes");
void stream_task_init(stream_task_callback_t cb) { callback=cb; state=STREAM_STATE_IDLE; }
bool stream_task_start(uint8_t n)
{
    if (!callback || state==STREAM_STATE_RUN || !platform_stream_start(n)) return false;
    bits=n; frames=samples=0; state=STREAM_STATE_RUN; return true;
}
void stream_task_stop(void) { platform_stream_stop(); state=STREAM_STATE_IDLE; }
void stream_task_handle(void)
{
    if (state!=STREAM_STATE_RUN) return;
    uint32_t n;
    const uint8_t *data=platform_stream_next(&n);
    if (!data) return;
    stream_header_t header={STREAM_SYNC_WORD,(uint16_t)frames,(uint16_t)n};
    callback(&header,data,n*(bits/8));
    platform_stream_release(); ++frames; samples+=n;
}
stream_state_t stream_task_get_state(void) { return state; }
uint8_t stream_task_get_bits(void) { return bits; }
uint32_t stream_task_get_frames(void) { return frames; }
uint32_t stream_task_get_samples(void) { return samples; }
uint32_t stream_task_get_overruns(void) { return platform_stream_overruns(); }
