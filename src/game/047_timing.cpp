#include <windows.h>
#include <math.h>
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "input.h"
#include "orig.h"
#include "orig_auto.h"
#include "lifted_auto.h"
#include "imports_auto.h"
#include "globals_auto.h"

#include "hybrid/047_timing.h"

/* 0x427260 */
uint32_t fn_427260_GetTickCount(void)
{
    AM_TRACE(0x427260);
    return imp_GetTickCount();
}

/* 0x427270 */
uint32_t NetConnection::Timing_UpdateTickStats(void)
{
    struct NetConnection * self_ = this;
    AM_TRACE(0x427270);

    uint32_t sum = 0;
    int i = 0x1e;
    uint32_t *ptr = (unsigned int *)(&self_->field_0x094);
    do {
        sum += *ptr;
        ptr++;
        i--;
    } while (i != 0);

    uint32_t stored_tick = self_->tick_ring[self_->field_0x014];

    uint32_t tick = imp_GetTickCount();

    uint32_t diff = tick - stored_tick;

    if (diff == 0) {
        return 0;
    }

    uint32_t result = (sum * 125u) << 3;
    result /= diff;

    self_->send_rate_sample_count++;

    if (result > self_->max_send_bytes_per_sec) {
        self_->max_send_bytes_per_sec = result;
    }

    if (result > 0xb40) {
        self_->send_rate_over_2880_count++;
    }

    return result;
}

/* 0x4272f0 */
uint32_t NetConnection::Timing_RatePerSecondFromTickRing(void)
{
    struct NetConnection * self = this;
    AM_TRACE(0x4272f0);

    uint32_t sum = 0;
    uint32_t i;
    uint32_t now = imp_GetTickCount();
    uint32_t elapsed;
    uint32_t rate;

    for (i = 0; i < 30; ++i) {
        sum += self->received_size_ring_buffer[i];
    }

    elapsed = now - self->received_tick_ring_buffer[self->field_0x018];
    if (elapsed == 0) {
        return 0;
    }

    rate = (sum * 1000u) / elapsed;
    self->receive_rate_sample_count += 1;
    if (rate > (uint32_t)self->max_receive_bytes_per_sec) {
        self->max_receive_bytes_per_sec = (int32_t)rate;
    }
    if (rate > 0xb40u) {
        self->receive_rate_over_2880_count += 1;
    }

    return rate;
}

/* 0x427370 */
uint32_t CMainFrame::Timing_EventsPerSecondFromOldestTick(void)
{
    struct CMainFrame * arg_1 = this;
    AM_TRACE(0x427370);

    uint32_t tick = imp_GetTickCount();
    uint32_t min_val = tick;
    uint32_t *ptr = (unsigned int *)(&arg_1->records_marked);
    int32_t i = 30;

    do {
        uint32_t val = *ptr;
        if (val < min_val) {
            min_val = val;
        }
        ptr++;
        i--;
    } while (i != 0);

    uint32_t diff = tick - min_val;
    if (diff == 0) {
        return 0;
    }

    return 0x7530 / diff;
}

#if !AM_HYBRID
#define imp_GetTickCount GetTickCount
#endif

/* 0x4273b0 */
uint32_t ObjUntyped::FrameTimes_CalcFramesPerSecondFromRing_4273b0(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x4273b0);
    struct NetConnection *connection = (struct NetConnection *)arg_1;
    uint32_t sample = connection->tick_ring[connection->field_0x014];
    uint32_t elapsed = imp_GetTickCount() - sample;
    return elapsed == 0 ? 0 : 30000u / elapsed;
}

/* 0x4273e0 */
int32_t ObjUntyped::Obj4b4188_CountZeroSlots(void)
{
    void * arg_1 = (void *)this;
    AM_TRACE(0x4273e0);

    int32_t result = 4;
    if (g_game->net_role != 0) {
        const struct NetConnection *record = (const struct NetConnection *)arg_1;
        if (record->army_slot_used_by_army[0] != 0)
                result--;
        if (record->army_slot_used_by_army[1] != 0)
            result--;
        if (record->army_slot_used_by_army[2] != 0)
            result--;
        if (record->army_slot_used_by_army[3] != 0)
            result--;
    }

    return result;
}
