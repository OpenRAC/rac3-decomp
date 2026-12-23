#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_003DBC80 (src/levels/shared/L01_003D9510.c). */
#include "common.h"
#include "vu0.h"
extern s32 hero_moby[];
#include "vu0.h"
extern u8 *ball_touched_mobys_us[];
#include "vu0.h"
#include "vu0.h"

/* localdecomp:start func_L01_003DA0B0 */
typedef struct {
    vu0_v4 position;
    u8 pad10[8];
    u8 kind, pad19;
    u16 cls;
    s32 pad1C;
    u32 flags;
    u8 pad24[12];
} HomingShotDamage;
typedef struct {
    vu0_q direction;
    f32 life;
    s32 ticks, flag, state;
    f32 length;
    s32 lead, target;
} HomingShotVars;
typedef struct {
    u8 pad0[0xD0]; u8 active; u8 padD1[11]; u8 *owner;
} Handle_003DBC80;
extern u8 sound_slots_base_us[];
extern u8 *ball_touched_mobys_us[];
extern s32 hero_moby[];
extern f32 homing_shot_cruise_speed_us;
extern f32 homing_shot_accel_us;
extern f32 D_L01_001DF548_003DA0B0;
extern s32 homing_shot_near_life_min_us;
extern s32 D_L01_001DF550_003DA0B0;
extern f32 homing_shot_hit_radius_us;
extern f32 homing_shot_roll_rate_us;
extern s32 homing_shot_loop_sound_end_us;
extern s32 homing_shot_hit_sound_next_us;
extern s32 homing_shot_hit_sound_interval_us;
extern s32 D_L01_001DFBC0_003DA0B0;
__asm__(".extern D_L01_001DF540, 4");
__asm__(".extern D_L01_001DF544, 4");
__asm__(".extern D_L01_001DF548_003DA0B0, 4");
__asm__(".extern D_L01_001DF54C, 4");
__asm__(".extern D_L01_001DF550_003DA0B0, 4");
__asm__(".extern D_L01_001DF554, 4");
__asm__(".extern D_L01_001DF55C, 4");
__asm__(".extern D_L01_001DF570, 4");
__asm__(".extern D_L01_001DF574, 4");
__asm__(".extern D_L01_001DF568, 4");
static __inline__ s32 weak_003DBC80(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    return *(s32 *)(vars + 0xE8) > *(s32 *)(vars + 0xE4);
}
void homing_shot_update(void *object) {
    extern s32 func_0039FE80(s32, s32, void *);
    extern void func_0039FB08(s32);
    extern f32 func_00389380(f32, f32);
    extern f32 func_003893C8(f32, f32);
    extern void homing_shot_steer(void *, void *);
    extern void homing_shot_particles(u8 *, u8 *, void *);
    extern void damage_info_fill(void *, void *, u32, f32, void *);
    extern void damage_queue(void *, void *);
    extern f32 func_0037E2A8(void);
    extern f32 func_00388960(f32);
    extern f32 func_00388978(f32);
    extern void func_003886E8(void *, void *, f32);
    extern s32 func_003CF790(void *, s32, f32, void *, s32);
    extern s32 func_0037E208(s32, s32);
    extern s32 func_00388398(void *);
    extern void func_003BD360(u8 *);
    extern s32 particle_spawn_on_moby(void *, void *, u32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);
    extern void *func_L01_0032FE90(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
        s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
    struct { vu0_q next; HomingShotDamage hit; vu0_v4 temp; HomingShotDamage special; } w;
    Handle_003DBC80 *handle;
    f32 desired;
    u8 *self;
    HomingShotVars *v;
    s32 count, i;
    s32 weak;
    u8 **list;
    u8 *other;
    u8 *owner;
    f32 range;
    u32 color;
    f32 scale;
    s32 now;
    self = object;
    v = *(HomingShotVars **)(self + 0x68);
    if (v->lead) {
        if (v->target == -1) goto acquire;
        handle = (Handle_003DBC80 *)(sound_slots_base_us + (v->target << 7));
        if (handle->owner == self && handle->active != 0) goto acquired;
acquire:
        v->target = func_0039FE80(0, 4, self);
    acquired:;

    }
    desired = homing_shot_cruise_speed_us;
    if (v->length < desired) {
        v->length += homing_shot_accel_us;
        if (v->length > desired) v->length = desired;
    } else if (v->length > desired) {
        v->length -= D_L01_001DF548_003DA0B0;
        desired = homing_shot_cruise_speed_us;
    if (v->length < desired) v->length = homing_shot_cruise_speed_us;
    }
    if (*(u16 *)(self + 0xB2) & 1) *(f32 *)(self + 0xF0) = func_00389380(*(f32 *)(self + 0xF0), homing_shot_roll_rate_us);
    else *(f32 *)(self + 0xF0) = func_003893C8(*(f32 *)(self + 0xF0), homing_shot_roll_rate_us);
    homing_shot_steer(self, v);
    vec_add_ba(&w.next, self + 0x10, &v->direction);
    damage_info_fill(&w.hit, *(void **)(self + 0xB8), 0x20000001, v->life, v);
    w.hit.kind = 3;
    w.hit.cls = *(u16 *)(self + 0xAA);
    w.hit.position.x = func_00388960(func_0037E2A8()) * 3.33333349f;
    w.hit.position.y = func_00388978(func_0037E2A8()) * 3.33333349f;
    w.hit.position.z = 0.0f;
    w.hit.position.w = 5627.9248046875f;
    w.hit.flags |= 1;
    if (v->ticks > D_L01_001DF550_003DA0B0 && !v->flag) {
        if (!weak_003DBC80(*(u8 **)(self + 0xB8))) {
            range = (f32)(D_L01_001DF550_003DA0B0 + 15);
            func_003886E8(&w.temp, v, range);
            vec_add_ab(&w.temp, &w.temp, self + 0x10);
            if (func_003CF790(self + 0x10, 0x11, homing_shot_hit_radius_us * 1.5f, *(void **)(self + 0xB8), 0)) {
                v->ticks = func_0037E208(homing_shot_near_life_min_us, D_L01_001DF550_003DA0B0);
            } else {
                func_003886E8(&w.temp, v, range * 0.5f);
                vec_add_ab(&w.temp, &w.temp, self + 0x10);
                if (func_003CF790(self + 0x10, 0x11, homing_shot_hit_radius_us * 1.5f, *(void **)(self + 0xB8), 0))
                    v->ticks = func_0037E208(homing_shot_near_life_min_us, D_L01_001DF550_003DA0B0) / 2;
            }
        }
    }
    count = func_003CF790(self + 0x10, 0x11, homing_shot_hit_radius_us, *(void **)(self + 0xB8), 0);
    if (count == 0 && func_00388398(&v->ticks) == 0) goto no_collision;
    {
        weak = weak_003DBC80(*(u8 **)(self + 0xB8));
        for (i = 0; i < count; i++) {
            other = ball_touched_mobys_us[i];
            if (*(s16 *)(other + 0xAA) == 0x1AE6) {
                if (weak) {
                    damage_info_fill(&w.special, *(void **)(self + 0xB8), 1, 9999.0f, v);
                    w.special.kind = 3;
                    w.special.cls = *(u16 *)(self + 0xAA);
                    damage_queue(other, &w.special);
                }
            } else damage_queue(other, &w.hit);
        }
        func_L01_0032FE90(self + 0x10, 0, 20, 15, 15, 15, 35, 0, 1.75f, 0.0f, 0.0f, 2.0f,
            0, 0, 0, 0, 0, 1, 0x01010000, 0, 0x00388EF7, 0x63F7, 0x00407FFF, 0x20FF, 0x8FFF, 0x003064FF,
            0x7F60A0FF, 0x280000FF, 0x003064FF, 0);
        if (v->target != -1) {
            handle = (Handle_003DBC80 *)(sound_slots_base_us + (v->target << 7));
            if (handle->owner == self && handle->active) func_0039FB08(v->target);
        }
        now = D_L01_001DFBC0_003DA0B0;
        v->target = -1;
        if (now + homing_shot_hit_sound_interval_us < homing_shot_hit_sound_next_us) homing_shot_loop_sound_end_us = -1;
        if (homing_shot_hit_sound_next_us < now || count) {
            func_0039FE80(1, 0, self);
            homing_shot_hit_sound_next_us = D_L01_001DFBC0_003DA0B0 + homing_shot_hit_sound_interval_us;
        }
        func_003BD360(self);
        return;
    }
no_collision:
    {
        if (!v->state) {
            if (v->flag && v->flag == hero_moby[0]) { color = 0x7F0000FF; scale = 3.0f; }
            else { color = 0x7F10203F; scale = 2.25f; }
            qzero(&w.temp);
            w.temp.x = -1.2f;
            v->state = particle_spawn_on_moby(&w.temp, self, color, -1, 1, -1, 0, *(s16 *)(self + 0x32), 0, 0, scale * 210000.0f, -0.1f, 1.0f);
        }
        homing_shot_particles(self, (u8 *)v, &w.next);
        *(vu0_q *)(self + 0x10) = w.next;
    }
}
/* localdecomp:end func_L01_003DA0B0 */
