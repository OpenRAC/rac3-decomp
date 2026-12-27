#include "common.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"
#include "pvars/florana.h"
#include "structs/moby.h"
#include "structs/florana_records.h"
#include "structs/stream.h"

/* localdecomp:start func_L02_0034E6B0 */
/*
 * NTSC-U version of `florana_thrower_pre_update` in
 * src/levels/02_florana/gameplay/drop_ahead_check.c. Constants changed from PAL to NTSC-U: 100 ->
 * 120.
 */
extern s32 florana_thrower_init_us(void *);
extern void moby_attach_to_joint(void *, s32, s32, s32);
extern void florana_thrower_die(void *);
extern struct MobyHit *damage_queue_get(void *, s32, s32);
extern s32 enemy_take_hit_us(void *, void *, s32, s32, s32);
extern s32 func_00382468(s32);
extern void enemy_group_alert_same_class(void *);
extern s32 enemy_find_target(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern void hud_l01_health_gauge_show(s32, s32, f32);
extern StreamState sound_stream_state_us;
__asm__(".extern D_001CCFD0, 16");

/* Per-frame enemy update: runs the hit and death checks, applies a damage-sensitive slowdown to a
 * nearby target, handles a hit with probably enemy_take_hit, calls enemy_find_target, and updates a
 * health display; returns 1 when it dies or is removed. */
s32 florana_thrower_pre_update_us(struct Moby *a0)
{
    struct FloranaThrowerVars *p;
    struct MobyHit *q;
    s32 v;

    p = a0->pvar;
    if (a0->state == 0) {
        if (florana_thrower_init_us(a0) != 0) return 1;
    }
    if (p->part_938 != 0) moby_attach_to_joint(a0, p->part_938, 2, 0);
    if (p->damage.life_state == 2) {
        florana_thrower_die(a0);
        return 1;
    }
    if (p->part_2EC != 0 && a0->class_byte == 0) moby_attach_to_joint(a0, p->part_2EC, 0, 0);
    q = damage_queue_get(a0, 0x10000, 0);
    if (q != 0 && ((struct FloranaThrowerPreRecord *)q)->unk_20 != 0) {
        s32 h = ((struct Moby *)((struct FloranaThrowerPreRecord *)q)->unk_20)->oclass;
        if (h == 0x18BE || h == 0x184F) {
            ((struct FloranaThrowerPreRecord *)q)->unk_2C *= 0.75f;
        }
    }
    if (p->unk_2CC > 0.0f) {
        if (enemy_take_hit_us(a0, &p->reaction, 0, 0, 0) != 0) {
            if (p->reaction.timer == 0) p->reaction.timer = 120;
            if (p->unk_A3C == 0 && sound_stream_state_us.channels[1].handle == 0 && sound_stream_state_us.voice_request == -1
                && sound_stream_state_us.channels[2].handle == 0 && p->damage.health > 0.0f) {
                func_00382468(4);
                p->unk_A3C = 1;
            }
            enemy_group_alert_same_class(a0);
        }
    }
    enemy_find_target(a0, p->zone, 0, 0, 0, 0, 1, 0, 0, 0, p->scale, 10.0f, 1.0f);
    if ((u8)(a0->behavior - 2) < 2) {
        v = (s32)p->damage.health;
        if (v < 0) v = 0;
        hud_l01_health_gauge_show(10, 0, (f32)v / (f32)p->damage.max_health);
    }
    return 0;
}
/* localdecomp:end func_L02_0034E6B0 */
