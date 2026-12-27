#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/enemy.h"

/* localdecomp:start func_L01_004479A8 */
extern s32 timer_tick_short_us(struct ColourPulse *);
extern void moby_set_colour(void *, s32, s32, s32);

/* Fades a colour between two RGB values over a timer: ticks the timer, flips to the reverse fade
 * when it expires, and applies the blended colour to the owner with moby_set_colour. */
void moby_colour_pulse_update_us(void *owner, struct ColourPulse *obj) {
    s32 r, g, b;
    f32 limit, f;
    if (obj->timer == 0) return;
    if (timer_tick_short_us(obj) != 0) {
        if (obj->fading_back != 0) {
            moby_set_colour(owner, obj->from[0], obj->from[1], obj->from[2]);
            return;
        }
        obj->fading_back = 1;
        obj->timer = obj->fade_out_frames;
    }
    if (obj->fading_back == 0) {
        limit = (f32)obj->fade_in_frames;
        f = (limit - (f32)obj->timer) / limit;
        r = obj->to[0] ? (s32)((f32)obj->from[0] + (f32)(obj->to[0] - obj->from[0]) * f) : obj->from[0];
        g = obj->to[1] ? (s32)((f32)obj->from[1] + (f32)(obj->to[1] - obj->from[1]) * f) : obj->from[1];
        b = obj->to[2] ? (s32)((f32)obj->from[2] + (f32)(obj->to[2] - obj->from[2]) * f) : obj->from[2];
    } else {
        limit = (f32)obj->fade_out_frames;
        f = (limit - (f32)obj->timer) / limit;
        r = obj->to[0] ? (s32)((f32)obj->to[0] + (f32)(obj->from[0] - obj->to[0]) * f) : obj->from[0];
        g = obj->to[1] ? (s32)((f32)obj->to[1] + (f32)(obj->from[1] - obj->to[1]) * f) : obj->from[1];
        b = obj->to[2] ? (s32)((f32)obj->to[2] + (f32)(obj->from[2] - obj->to[2]) * f) : obj->from[2];
    }
    moby_set_colour(owner, r, g, b);
}
/* localdecomp:end func_L01_004479A8 */
