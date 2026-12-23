#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_0025f740.h"

/* localdecomp:start func_L39_00541F78 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_00541F78;
typedef struct { u8 p0[0x14]; s32 x14; u8 x18; u8 x19; u16 x1A; u8 p1C[0xC]; s32 x28; u8 p2C[0x4]; } EnergyBoltDamageRecord;
typedef struct { V_00541F78 v; s32 owner; f32 damage; u8 p18[0xC]; s32 age; s32 x28; s32 damage_flags; s32 shooter_id; u8 p34[4]; f32 x38; f32 x3C; } EnergyBoltVars;
typedef struct { u8 p0[0x10]; V_00541F78 pos; u8 b20; u8 p21[0x89]; u16 xAA; u8 pAC[0x14]; u8 xC0[0x10]; u8 xD0[0x10]; u8 xE0[0x10]; } EnergyBoltMoby;
typedef struct { u8 p0[0x18]; s32 x18; u8 p1C[4]; u8 x20[0x10]; } EnergyBoltCollResult;
extern u8 *mp_local_player;
extern EnergyBoltCollResult coll_result;
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void player_moby_lists_coll_on(s32);
extern s32 coll_line(void *, void *, s32, void *, void *);
extern void player_moby_lists_coll_off(void);
extern void vec_scale(void *, void *, f32);
extern void ball_damage(void *, s32, void *, void *, f32);
extern void moby_set_state(void *, s32, s32);
extern void moby_remove(void *);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern void draw_callback_add(void *, void *);
extern void energy_bolt_burst(f32, void *, u32, u32, u32, u32, u32);
extern void energy_bolt_draw(void);

/* Update of an energy bolt: moves it, damages what it hits (skipping its owner when a shooter id
   is set), bursts in state 1, and removes it after 57 frames. */
void energy_l39_bolt_update(EnergyBoltMoby *moby) {
    EnergyBoltVars *pvars = *(EnergyBoltVars **)((u8 *)moby + 0x68);
    u8 *skip_moby = (u8 *)moby;
    V_00541F78 next_pos; EnergyBoltDamageRecord damage_record; V_00541F78 push; EnergyBoltDamageRecord hit_record;
    s32 hit, a;
    void *p;

    if ((u32)pvars->shooter_id != 0xFFFFFFFF) {
        skip_moby = (u8 *)pvars->owner;
    }
    pvars->age = pvars->age + 1;
    if (pvars->age >= 0x3A) {
        moby_remove(moby);
        return;
    }
    switch (moby->b20) {
    case 0:
        pvars->x38 = pvars->x38 + pvars->x3C;
        vec_add_ba(&next_pos, &moby->pos, pvars);
        damage_info_fill(&damage_record, moby, pvars->damage_flags, pvars->damage, pvars);
        damage_record.x1A = moby->xAA;
        damage_record.x28 = pvars->shooter_id;
        damage_record.x18 = 0;
        damage_record.x19 = 1;
        a = -1; if (mp_local_player != 0) { a = *(s32 *)(mp_local_player + 0x2548); }
        player_moby_lists_coll_on(a);
        hit = coll_line(&moby->pos, &next_pos, 0, skip_moby, &damage_record);
        player_moby_lists_coll_off();
        if (hit != 0) {
            if (coll_result.x18 != 0) {
                if (coll_result.x18 != pvars->owner) {
                    push = pvars->v;
                    vec_scale(&push, &push, 2.0f);
                    skip_moby = coll_result.x20;
                    push.w = 5627.9248f;
                    damage_info_fill(&hit_record, moby, pvars->damage_flags, pvars->damage, &push);
                    hit_record.x19 = 1;
                    hit_record.x1A = moby->xAA;
                    hit_record.x14 = 0x10001;
                    hit_record.x18 = 0;
                    hit_record.x28 = pvars->shooter_id;
                    a = -1; if (mp_local_player != 0) { a = *(s32 *)(mp_local_player + 0x2548); }
                    player_moby_lists_coll_on(a);
                    ball_damage(skip_moby, 0, moby, &hit_record, 1.0f);
                    player_moby_lists_coll_off();
                    moby_set_state(moby, 1, -1);
                    return;
                }
            } else {
                push = pvars->v;
                vec_scale(&push, &push, 3.0f);
                p = coll_result.x20;
                push.w = 5627.9248f;
                damage_info_fill(&hit_record, moby, pvars->damage_flags, pvars->damage, &push);
                hit_record.x19 = 1;
                hit_record.x1A = moby->xAA;
                hit_record.x18 = 0;
                hit_record.x28 = pvars->shooter_id;
                a = -1; if (mp_local_player != 0) { a = *(s32 *)(mp_local_player + 0x2548); }
                player_moby_lists_coll_on(a);
                ball_damage(p, 0, skip_moby, &hit_record, 2.0f);
                player_moby_lists_coll_off();
                moby_set_state(moby, 1, -1);
                return;
            }
        }
        moby->pos = next_pos;
        vec_scale(&push, pvars, -0.5f);
        qzero(&hit_record);
        break;
    case 1:
        energy_bolt_burst(5.85f, (u8 *)moby + 0x10, 0x803B0612, 0x80DA5615, 0x64FFFFFF, 0x507030FF, 0x320000FF);
        moby_remove(moby);
        return;
    default:
        break;
    }
    vec_rotate_axis(moby->xE0, moby->xE0, moby->xD0, 0.0f);
    vec_rotate_axis(moby->xC0, moby->xC0, moby->xD0, 0.0f);
    draw_callback_add(energy_bolt_draw, moby);
}
/* localdecomp:end func_L39_00541F78 */

/* localdecomp:start func_L39_005422E8 */
typedef int u128_t __attribute__((mode(TI)));
extern u8 *moby_spawn(s32, s32);
extern f32 vec_length(void *);
extern f32 vec_length_xy(void *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern void mat3_from_euler_vu0(void *, void *);
extern f32 rand_range_mp(f32, f32);
extern u8 *particle_spawn_sparkle(u8 *position, s32 life, f32 size, f32 start_size, s32 colour, s32 roll_kind, s32 spin, void *velocity, f32 unk, s32 delay);
extern s32 moby_play_sound_mp(s32, s32, s32);
extern u8 zero_vector[8];
__asm__(".extern D_L39_0024AE8C, 4");
__asm__(".extern D_L39_0024AE90, 4");
__asm__(".extern D_L39_0024AE94, 4");
__asm__(".extern D_L39_0024AE98, 4");
extern s32 D_L39_0024AE8C;
extern s32 D_L39_0024AE90;
extern s32 D_L39_0024AE94;
extern s32 D_L39_0024AE98;

/* Fires an energy bolt (class 0xEA7) from a position with a velocity, turned to face along it,
   with two sparkles and the class's sound 0; returns the moby, or 0. color_set 1 picks the
   second pair of trail colors. */
u8 *energy_bolt_spawn(u8 *source, f32 damage, f32 *velocity, u128_t *position, s32 damage_flags, s32 shooter_id, s32 a5, s32 color_set) {
    u8 *bolt;
    u8 *pvars;
    f32 flash_size;
    f32 h;
    s32 n;
    f32 z;
    unsigned long t;

    n = 10;
    bolt = moby_spawn(0xEA7, 0x80);
    if (bolt != 0) {
        bolt[0x30] = 0xFF;
        *(s16 *)(bolt + 0x32) = 0xFF;
        bolt[0x31] = 1;
        bolt[0x20] = 0;
        pvars = *(u8 **)(bolt + 0x68);
        t = *(unsigned long *)(source + 0x38);
        *(unsigned long *)(bolt + 0x38) = t;
        *(u128_t *)(bolt + 0x10) = *position;
        *(u128_t *)pvars = *(u128_t *)velocity;
        *(u8 **)(pvars + 0x10) = source;
        *(f32 *)(pvars + 0x14) = damage;
        *(f32 *)(pvars + 0x20) = 0.15f;
        *(u16 *)(bolt + 0x34) |= 0x208;
        *(s32 *)(pvars + 0x2C) = damage_flags;
        *(s32 *)(pvars + 0x30) = shooter_id;
        pvars[0x34] = a5;
        h = vec_length(velocity) * 0.8f;
        *(f32 *)(pvars + 0x3C) = h;
        *(f32 *)(pvars + 0x38) = -h;
        *(f32 *)(bolt + 0xF8) = angle_add(fast_atan2(velocity[0], velocity[1]), 1.5707964f);
        *(f32 *)(bolt + 0xF0) = -fast_atan2(vec_length_xy(velocity), velocity[2]);
        mat3_from_euler_vu0(bolt + 0xC0, bolt + 0xF0);
        *(u16 *)(bolt + 0x34) |= 0x100;
        bolt[0x23] = 0x80;
        *(f32 *)(bolt + 0x2C) = 0.0725f;
        *(s32 *)(pvars + 0x24) = 0;
        flash_size = rand_range_mp(1.5f, 3.0f);
        switch (color_set) {
        case 1: {
            s32 x = D_L39_0024AE94;
            s32 y = D_L39_0024AE98;
            *(s32 *)(pvars + 0x40) = x;
            *(s32 *)(pvars + 0x44) = y;
            *(s32 *)(pvars + 0x48) = x;
            break;
        }
        case 0:
        default: {
            s32 c0 = D_L39_0024AE8C;
            s32 c1 = D_L39_0024AE90;
            *(s32 *)(pvars + 0x40) = c0;
            *(s32 *)(pvars + 0x44) = c1;
            *(s32 *)(pvars + 0x48) = 0x80803010;
            break;
        }
        }
        *(s32 *)(pvars + 0x4C) = color_set;
        z = 0.0f;
        particle_spawn_sparkle(bolt + 0x10, 12, flash_size * 0.3f, flash_size, *(s32 *)(pvars + 0x48), 0, n, zero_vector, z, 0);
        particle_spawn_sparkle(bolt + 0x10, 12, flash_size * 0.04f, flash_size * 0.4f, -1, 1, -n, zero_vector, z, 0);
        moby_play_sound_mp(0, 0, (s32)bolt);
    }
    return bolt;
}
/* localdecomp:end func_L39_005422E8 */
