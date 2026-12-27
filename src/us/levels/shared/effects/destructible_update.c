#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_41.h"
#include "names/us/levels/shared.h"
#include "structs/globals_effects.h"
#include "structs/effects_types.h"

/*
 * NTSC-U version of `destructible_update` in
 * src/levels/shared/effects/destructible_burst_effects.c: 30/60 frame counts for 25/50, level data
 * +0x180, `net_time_us`.
 */
/* localdecomp:start func_L41_0041BE78 */
typedef struct {
    /* 0x00 */ u8 bytes[8];
} __attribute__((packed)) B8_0041BE78;


typedef struct {
    u8 p[0x10];
    f32 pos[4];
    u8 state;
    u8 unk_21[3];
    DestructibleClass *cl;
    u8 unk_28[4];
    f32 scale;
    u8 update_dist;
    u8 unk_31;
    u16 distance;
    u16 flags;
    u8 unk_36[0x32];
    DestructibleUpdateDestructibleVars *vars;
    u8 unk_6C[0x2C];
    void *collision;
    u8 unk_9C[0xC];
    u8 hit;
    u8 unk_A9[0x57];
} DestructibleMoby;


/* the moby table pointer at 0x2487DC in level 41, read here both through $gp (this alias:
   gp + 0x69C in level 41) and with %hi/%lo (`moby_array_base_l41_us`) */
extern DestructibleMoby *D_L41_002487DC_0041BE78;
__asm__(".extern D_L41_002487DC_0041BE78, 4");
extern DestructibleMoby *moby_array_base_l41_us;
extern u8 zero_vector_l41_us[] __attribute__((section(".sdata")));
extern B8_0041BE78 destructible_debris_life_range_us[];
extern B8_0041BE78 destructible_debris_size_range_us[];
extern DestructibleUpdateView D_L41_00247980;
extern struct CameraShakeRecord camera_shake_record_l41_us;
extern s32 net_time_us[];
extern s32 D_L41_0024145C;
__asm__(".extern D_L41_0024145C, 16");

extern void tie_show_nearest(DestructibleMoby *, s32);
extern void tie_hide_nearest(DestructibleMoby *, s32);
extern DestructibleHit *destructible_hit_get(DestructibleMoby *);
extern s32 mem_equal(void *, void *, s32);
extern void destructible_burst_effects(DestructibleMoby *);
extern void smoke_plume_emit_us(void *, s32, u32, f32);
extern void linked_pair_trigger_ready(DestructibleMoby *, s32);
extern void unit_send_timer_message_us(DestructibleMoby *, s32);
extern s32 point_in_view(f32 *, f32);
extern void moby_burst_debris_us(DestructibleMoby *, void *, void *, void *, s32, s32, s32, s32, s32, s32, s32);
extern void moby_bangle_sphere(DestructibleMoby *, s32, f32 *);
extern void debris_and_smoke_burst(f32 *, s32, f32, f32, f32);
extern void moby_class_bangles(DestructibleMoby *, s32 *, s32 *);
extern void ambient_sound_start(s32, s32, DestructibleMoby *, s32);
extern void moby_remove_us(DestructibleMoby *);

/* Update of a destructible machine (a level building with a damage model): state 0 hides it and
   hooks the linked part's light; state 1 takes the hits the linked part queues
   (destructible_hit_get), one every 25 frames, takes the damage off the health (pVar +0x14,
   maximum +0x10), bursts effects at 60 % and 30 % and at 0 starts the break
   (`unit_send_timer_message` and `linked_pair_trigger_ready`). After the break timer it plays the
   level's break sound, throws debris from the part's bangles (`moby_burst_debris`), shakes the
   screen, swaps in the broken collision and removes the part. @param moby the machine */
void destructible_update_us(DestructibleMoby *m) {
    B8_0041BE78 b1;
    B8_0041BE78 b2;
    DestructibleUpdateView b3;
    f32 pos[4] __attribute__((aligned(16)));
    s32 n1;
    s32 n2;
    DestructibleUpdateDestructibleVars *p = m->vars;
    DestructibleMoby *other;
    DestructibleHit *hit;
    s32 dead;
    s32 sound;
    f32 old;
    f32 low;
    f32 mid;

    if (m->state == 0) {
        p->delay = 0;
        p->index = -1;
        m->state = 1;
        m->update_dist = 255;
        m->distance = 255;
        if (p->other >= 0) {
            DestructibleMoby *initOther;

            initOther = &D_L41_002487DC_0041BE78[p->other];
            initOther->distance = 255;
            initOther->flags |= 0x4041;
            tie_show_nearest(initOther, p->otherArg);
        }
        m->collision = 0;
        m->flags |= 0x41;
        tie_hide_nearest(m, p->ownArg);
        p->max = p->health;
    }
    if (m->state == 1) {
        if (p->index == -1) {
            dead = 0;
            if (p->other >= 0) {
                other = &moby_array_base_l41_us[p->other];
                hit = destructible_hit_get(other);
                if (p->delay > 0) {
                    p->delay--;
                }
                if (hit && p->delay == 0) {
                    p->delay = 30;
                    if (!mem_equal(zero_vector_l41_us, hit, 16)) {
                        if (hit->damage >= 8.0f) {
                            destructible_burst_effects(m);
                        }
                        smoke_plume_emit_us(hit, 20, 0x80555E6A, 1.0f);
                    }
                    old = p->health;
                    mid = p->max * 0.6f;
                    low = p->max * 0.3f;
                    p->health = old - hit->damage;
                    if (old > mid && p->health <= mid) {
                        linked_pair_trigger_ready(m, 500);
                    }
                    if (old > low && p->health <= low) {
                        linked_pair_trigger_ready(m, 500);
                    }
                    if (p->health <= 0.0f) {
                        p->health = 0.0f;
                        dead = 1;
                    }
                }
                other->hit = 255;
            }
            if (dead) {
                unit_send_timer_message_us(m, 250);
                linked_pair_trigger_ready(m, 500);
                linked_pair_trigger_ready(m, 1000);
            }
        }
        if (p->index >= 0 && p->index < net_time_us[0] && p->other >= 0) {
            other = &D_L41_002487DC_0041BE78[p->other];
            if (point_in_view(m->pos, 64.0f)) {
                b1 = destructible_debris_life_range_us[0];
                b2 = destructible_debris_size_range_us[0];
                b3 = D_L41_00247980;
                moby_burst_debris_us(other, &b3, &b2, &b1, 65535, -1, -1, 1, 65535, 255, 0);
                moby_bangle_sphere(other, 0, pos);
                debris_and_smoke_burst(pos, 5, 1.0f, 6.0f, 12.0f);
                smoke_plume_emit_us(pos, 20, 0x80555E6A, 1.5f);
                moby_class_bangles(m, &n1, &n2);
                if (n2 >= 2) {
                    moby_bangle_sphere(other, 1, pos);
                    smoke_plume_emit_us(pos, 25, 0x80555E6A, 2.0f);
                }
                if (n2 >= 5) {
                    moby_bangle_sphere(other, 4, pos);
                    debris_and_smoke_burst(pos, 5, 1.0f, 8.0f, 12.0f);
                    smoke_plume_emit_us(pos, 20, 0x80555E6A, 1.5f);
                }
                if (n2 >= 8) {
                    moby_bangle_sphere(other, 7, pos);
                    debris_and_smoke_burst(pos, 5, 1.0f, 6.0f, 12.0f);
                    smoke_plume_emit_us(pos, 20, 0x80555E6A, 1.5f);
                }
                camera_shake_record_l41_us.scale = 0.15f;
                camera_shake_record_l41_us.duration = 60;
                camera_shake_record_l41_us.timer = 0;
            }
            sound = -1;
            switch (D_L41_0024145C) {
            case 41:
            case 51:
                sound = 19;
                break;
            case 42:
            case 52:
                sound = 18;
                break;
            case 45:
            case 55:
                sound = 17;
                break;
            }
            if (sound != -1) {
                ambient_sound_start(sound, 0, m, 0);
            }
            m->state = 2;
            tie_show_nearest(m, p->ownArg);
            if (p->other >= 0) {
                tie_hide_nearest(&D_L41_002487DC_0041BE78[p->other], p->otherArg);
            }
            m->collision = m->cl->collision;
            moby_remove_us(other);
        }
    }
}
/* localdecomp:end func_L41_0041BE78 */
