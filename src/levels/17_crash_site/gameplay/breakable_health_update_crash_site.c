#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_17.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L17_003B4B88 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3B4B88;
typedef struct { u8 p0[0x20]; s32 attacker; u8 p24[8]; f32 damage; } CrashSiteBreakableHit;
extern s32 hero_moby[];
extern void moby_class_bangles(u8 *, u16 *, s32 *);
extern void moby_set_state(u8 *, s32, s32);
extern s32 timer_tick(void *);
extern CrashSiteBreakableHit *damage_queue_get(u8 *, s32, s32);
extern s32 moby_bangles_break_by_health(u8 *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void func_L01_00451FE0(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32,
                          f32, f32, f32, f32, f32, f32, f32, f32);
extern void moby_remove(u8 *);

/* Update of a breakable moby with health in its pvars: takes queued damage (the hero's scaled by
   a pvar factor), waits out a cooldown after each hit, breaks off bangles as health falls, and
   at zero throws its pieces and is deleted. */
void breakable_health_update_crash_site(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    CrashSiteBreakableHit *hit;
    f32 damage;
    u8 *bangle_state;
    u8 *health;
    V4_3B4B88 velocity;
    V4_3B4B88 *velocity_ptr;

    if (moby[0x20] == 0) {
        u16 bangle_mask;
        s32 bangle_count;
        moby_class_bangles(moby, &bangle_mask, &bangle_count);
        *(u16 *)(moby + 0x7C) = bangle_mask | 0x8000;
        if (*(f32 *)(pvars + 0x30) <= 0.0f) *(f32 *)(pvars + 0x30) = 30.0f;
        if (*(s16 *)(pvars + 0x34) <= 0) *(f32 *)(pvars + 0x30) = 30.0f;
        moby_set_state(moby, 1, -1);
    }
    damage = 0.0f;
    if (timer_tick(pvars + 0x158) == 0) return;
    hit = damage_queue_get(moby, 0x10000, 0);
    if (hit == 0) return;
    if (hit->damage != damage) {
        if (hit->attacker == hero_moby[0]) hit->damage = hit->damage * *(f32 *)(pvars + 0x154);
        damage += hit->damage;
    }
    moby[0xA8] = 0xFF;
    if (0.0f < damage) {
        *(f32 *)(pvars + 0x30) -= damage;
        health = pvars + 0x30;
        bangle_state = pvars + 0x130;
        *(s32 *)(pvars + 0x158) = (*(s32 *)(pvars + 0x150) * 5 + 2) / 6;
        if (bangle_state != 0) moby_bangles_break_by_health(moby, bangle_state, health);
    }
    if (*(f32 *)(pvars + 0x30) <= 0.0f) {
        velocity_ptr = &velocity;
        *velocity_ptr = *(V4_3B4B88 *)(moby + 0xE0);
        vec_set_length(velocity_ptr, velocity_ptr, 0.040000003f);
        func_L01_00451FE0(moby, *(u16 *)(moby + 0x7C), velocity_ptr, 0xFF, 0xB4, 0, 0, 0x23, 0, 3,
                          3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f);
        moby_remove(moby);
    }
}
/* localdecomp:end func_L17_003B4B88 */
