#include "common.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"

/* declared by functions of L40_00430928.c, which this file was cut from */
extern struct EventRecord *moby_guber_event_find(s32, s32, s32);

/* localdecomp:start func_L40_004313A0 */
extern struct EventRecord *moby_guber_event_find(s32 a0, s32 a1, s32 a2);
extern s32 moby_guber_event_new(s32 a0, s32 a1, s32 a2, s32 a3);
extern void guber_event_write(struct EventRecord *a0, s32 a1, s32 a2);
extern void guber_event_set_times(struct EventRecord *a0, s32 a1, s32 a2);

/*
 * Adds damage to a moby's damage event: rewrites the pending kind-1 event's float and 8 per-player
 * bytes, or makes a new one (delay 250); the event goes out at once when the damage is at least a
 * tenth of the moby's health maximum (s16 at pVar +0x34), else after 250 ticks. (The caller passes
 * the accumulated values.)
 * @param moby the moby
 * @param by_player 8 bytes
 * @param damage the damage so far.
 */
void damage_event_add(struct Moby *moby, s32 by_player, f32 damage) {
    struct BaseCoreThinkVars *vars = moby->pvar;
    struct EventRecord *event;

    event = moby_guber_event_find((s32)moby, 1, 1);
    if (event != 0) {
        f32 t0;

        event->unk_54 = 0;
        t0 = damage;
        guber_event_write(event, (s32)&t0, 4);
        guber_event_write(event, by_player, 8);
    } else {
        f32 t1;

        event = moby_guber_event_new((s32)moby, 1, 0, 250);
        t1 = damage;
        guber_event_write(event, (s32)&t1, 4);
        guber_event_write(event, by_player, 8);
    }
    if (vars->unk_34 * 0.1f <= damage) {
        guber_event_set_times(event, 0, 250);
    } else {
        guber_event_set_times(event, 250, 250);
    }
}
/* localdecomp:end func_L40_004313A0 */
