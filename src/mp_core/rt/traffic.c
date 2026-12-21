#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void rt_reset_traffic_stats(void);
extern void rt_count_traffic(u32, u32, u32);
/* --- end of declarations from other files --- */

extern DmeStatistics rt_traffic_stats;
extern DmeTime rt_traffic_start_time;
extern s32 dme_timer_start(DmeTime *);

/* localdecomp:start rt_reset_traffic_stats */
/* rt_reset_traffic_stats: Clear packet and byte rates and peaks in both directions. Start the
 * sample interval and save the initial timestamp. */
void rt_reset_traffic_stats(void)
{
    DmeStatistics *stats = &rt_traffic_stats;

    stats->counters[0].total = 0;
    stats->counters[0].rate = 0.0f;
    stats->counters[0].peakRate = 0.0f;
    stats->counters[1].total = 0;
    stats->counters[1].rate = 0.0f;
    stats->counters[1].peakRate = 0.0f;
    stats->counters[2].total = 0;
    stats->counters[2].rate = 0.0f;
    stats->counters[2].peakRate = 0.0f;
    stats->counters[3].total = 0;
    stats->counters[3].rate = 0.0f;
    stats->counters[3].peakRate = 0.0f;
    dme_timer_start(&stats->timer);
    rt_traffic_start_time = stats->timer;
}
/* localdecomp:end rt_reset_traffic_stats */

extern DmeStatistics rt_traffic_stats;
extern void rt_update_traffic_rates(void);

/* localdecomp:start rt_count_traffic */
/* rt_count_traffic: Count a packet for each nonzero sent or received length. Add the supplied
 * header bytes and refresh the rate sample. */
void rt_count_traffic(u32 sent, u32 received, u32 headerBytes) {
    if (sent != 0) {
        rt_traffic_stats.counters[0].total++;
        rt_traffic_stats.counters[1].total += sent + headerBytes;
    }
    if (received != 0) {
        rt_traffic_stats.counters[2].total++;
        rt_traffic_stats.counters[3].total += received + headerBytes;
    }
    rt_update_traffic_rates();
}
/* localdecomp:end rt_count_traffic */

extern DmeStatistics rt_traffic_stats;
extern s32 dme_elapsed_milliseconds(DmeTime *, u32 *);
extern void rt_sample_traffic_counter(DmeCounter *, u32);
extern s32 dme_timer_start(DmeTime *);

/* localdecomp:start rt_update_traffic_rates */
/* rt_update_traffic_rates: Sample all four traffic rates once the interval exceeds one second,
 * then restart the clock. */
void rt_update_traffic_rates(void) {
    DmeStatistics *stats = &rt_traffic_stats;
    u32 elapsed;

    dme_elapsed_milliseconds(&stats->timer, &elapsed);
    if (elapsed <= 1000U) {
        return;
    }

    rt_sample_traffic_counter(&stats->counters[0], elapsed);
    rt_sample_traffic_counter(&stats->counters[1], elapsed);
    rt_sample_traffic_counter(&stats->counters[2], elapsed);
    rt_sample_traffic_counter(&stats->counters[3], elapsed);
    dme_timer_start(&stats->timer);
}
/* localdecomp:end rt_update_traffic_rates */
