#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void rt_sample_traffic_counter(DmeCounter *, u32);
/* --- end of declarations from other files --- */

/* localdecomp:start rt_sample_traffic_counter */
/* rt_sample_traffic_counter: Convert the counter total to a rate per second over the elapsed
 * milliseconds. Update the peak and clear the total. */
void rt_sample_traffic_counter(DmeCounter *counter, u32 elapsedMs) {
    if (elapsedMs != 0) {
        counter->rate = (f32)counter->total / ((f32)elapsedMs / 1000.0f);
    } else {
        counter->rate = 0.0f;
    }
    if (counter->rate > counter->peakRate) {
        counter->peakRate = counter->rate;
    }
    counter->total = 0;
}
/* localdecomp:end rt_sample_traffic_counter */
TEXT_FILL(1);
