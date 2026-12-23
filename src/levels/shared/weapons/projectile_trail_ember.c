#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_0025f740.h"

/* declared by functions of L39_00528D28.c, which this file was cut from */
typedef int u128_t __attribute__((mode(TI)));
extern f32 rand_range_mp(f32, f32);

/* localdecomp:start func_L39_00528EE8 */
#include "vu0.h"
extern f32 rand_range_signed_mp(f32, f32);
extern s32 rand_int_mp(s32, s32);
extern void vec_set_length(void *, void *, f32);
extern s32 mp_rand(void);
extern u8 *particle_spawn_ember(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern u8 *trail_ember_texture_mp[];
typedef struct { u8 pad0[0x38]; f32 x38; } TrailEmberProjectileVars;
typedef struct { u8 pad0[0x10]; f32 pos[4]; u8 pad20[0x68 - 0x20]; TrailEmberProjectileVars *x68; } TrailEmberProjectile;

/* Spawns one drifting ember behind a projectile, at a random point along its last movement; half
   the time dark and fast, otherwise colored. */
void projectile_trail_ember(void *arg, void *arg2) {
    TrailEmberProjectile *projectile = arg;
    f32 *move = arg2;
    f32 velocity[4] __attribute__((aligned(16)));
    f32 point[4] __attribute__((aligned(16)));
    TrailEmberProjectileVars *pvars = projectile->x68;
    f32 speed;
    s32 n;
    s32 a;
    s32 color;
    s32 cnt;
    u8 *particle;

    speed = rand_range_mp(200.0f, 1000.0f);
    n = (s32)rand_range_signed_mp(1.0f, 3.0f);
    *(u128_t *)point = 0;
    point[0] = rand_range_mp(-1.0f, 1.0f);
    point[1] = rand_range_mp(-1.0f, 1.0f);
    point[2] = rand_range_mp(-1.0f, 1.0f);
    *(u128_t *)velocity = *(u128_t *)point;
    vec_set_length(velocity, velocity, rand_range_mp(0.1f, 0.2f) * 0.020000001f);
    vec_set_length(point, move, -rand_range_mp(0.002f, 0.020000001f));
    vec_add_ab(velocity, velocity, point);
    vec_set_length(point, move, rand_range_mp(0.0f, 1.0f) * pvars->x38);
    vec_add_ab(point, point, projectile->pos);
    if (mp_rand() & 1) {
        a = 0x40;
        color = 0;
        speed += speed;
    } else {
        a = 0x7F;
        color = 0x406080;
    }
    cnt = rand_int_mp(0x1C, 0x28);
    particle = particle_spawn_ember(point, velocity, (cnt * 5 + 2) / 6, a, color, n, 273000.0f, speed, 1.0f, 0.0f, 0.0f);
    if (particle != 0) {
        particle[2] = *trail_ember_texture_mp[0];
        particle[3] = (a == 0x7F) ? 0x48 : 0x44;
    }
}
/* localdecomp:end func_L39_00528EE8 */

/* localdecomp:start func_L39_00529130 */
typedef struct { u8 pad0[0xAA]; s16 xAA; } HomingShotTargetMoby;
typedef struct { u8 pad0[0x24]; f32 x24; } U_00529130;
typedef struct {
    u8 pad0[0x10]; u128_t x10; u128_t x20; HomingShotTargetMoby *x30; u8 x34[4]; f32 x38; f32 x3C; f32 x40; f32 x44;
    u8 pad48[0x5C - 0x48]; f32 x5C; s32 x60;
} HomingShotVars;
typedef struct {
    u8 pad0[0x10]; u128_t x10; u8 pad20[4]; U_00529130 *x24; u8 pad28[4]; f32 x2C; u8 pad30; u8 x31; u8 pad32[0x68 - 0x32];
    HomingShotVars *x68; u8 pad6C[0xAA - 0x6C]; u16 xAA; u8 padAC[0xF4 - 0xAC]; f32 xF4; f32 xF8;
} HomingShotMoby;
typedef struct {
    u128_t x0; void *x10; s32 x14; u8 x18; u8 x19; u16 x1A; f32 x1C; s32 x20; u8 pad24[4]; s32 x28; u8 pad2C[4];
} HomingShotDamageInfo;
typedef struct { u8 pad0[0x18]; HomingShotTargetMoby *x18; s32 x1C; u128_t x20; u8 pad30[0x10]; u128_t x40; } HomingShotCollResult;
__asm__(".extern D_L39_0024CE1C, 16");
__asm__(".extern D_L39_0024112C, 16");
extern u8 *mp_local_player;
extern s32 frame_count_mp;
extern HomingShotCollResult coll_result;
__asm__(".extern D_001D5A10_sda, 4");
__asm__(".extern D_L39_0024AA78, 4");
__asm__(".extern D_L39_0024AA7C, 4");
__asm__(".extern D_L39_0024AA80, 4");
extern s32 *D_001D5A10_sda;
extern f32 homing_l39_turn_damping;
extern f32 homing_l39_turn_accel;
extern f32 homing_l39_turn_max_speed;
extern void vehicle_shot_l18_draw_glow(u8 *);
extern void draw_callback_add(void *, void *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_spring_step(f32, f32, f32, f32, f32, f32 *);
extern f32 vec_length_xy(void *);
extern f32 vec_length(void *);
extern void dir_from_angles(void *, f32, f32, f32);
extern void projectile_trail_ember(void *, void *);
extern void set_vector_length_xy(void *, void *, f32);
extern void player_moby_lists_coll_on(s32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern void player_moby_lists_coll_off(void);
extern void vec_reflect(f32 *, f32 *, f32 *);
extern void vec_set_length(void *, void *, f32);
extern void explosion_spawn_lod_mp(HomingShotTargetMoby *, void *, void *, f32, f32);
extern void moby_remove(void *);
extern s32 timer_tick(void *);

/* Update of the homing projectile: grows it, eases its speed and turns it toward its target
   point, moves it and tests the path for a hit, exploding on a moby or a flagged surface. It is
   removed on impact, when a coordinate goes negative or when its timer runs out. */
void homing_l39_projectile_update(HomingShotMoby *moby) {
    HomingShotVars *pvars;
    u128_t path[2];
    vu0_v4 v;
    HomingShotDamageInfo hit_record;
    vu0_v4 w;
    s32 hit;
    s32 a;
    HomingShotTargetMoby *t;
    HomingShotTargetMoby *tgt;
    HomingShotTargetMoby *t2;
    u128_t *src;
    vu0_v4 *pw;
    u128_t *pos;
    f32 k;

    if (moby == 0 || (pvars = moby->x68) == 0) {
        return;
    }
    moby->x2C += (moby->x24->x24 - moby->x2C) * 0.0600000024f;
    pvars->x38 += (1.2f - pvars->x38) * 0.120000005f * 1.44f;
    draw_callback_add(vehicle_shot_l18_draw_glow, moby);
    vec_sub_ba(&v, &pvars->x10, &moby->x10);
    moby->xF8 = angle_spring_step(moby->xF8, fast_atan2(v.x, v.y),
                               homing_l39_turn_accel, homing_l39_turn_damping, homing_l39_turn_max_speed, &pvars->x3C);
    moby->xF4 = angle_spring_step(moby->xF4, -fast_atan2(vec_length_xy(&v), v.z),
                               homing_l39_turn_accel, homing_l39_turn_damping, homing_l39_turn_max_speed, &pvars->x40);
    vec_sub_ab(&v, &pvars->x10, &pvars->x20);
    if (vec_length(&v) < 6.0f) {
        pvars->x44 *= vec_length(&v) / 6.0f;
    } else {
        pvars->x44 += 0.120000005f;
    }
    dir_from_angles(&path[1], pvars->x38, moby->xF8, -moby->xF4);
    if (moby->x31 != 0 && (*D_001D5A10_sda < 3 || (frame_count_mp & 1))) {
        projectile_trail_ember(moby, &path[1]);
    }
    pos = &moby->x10;
    path[0] = moby->x10;
    vec_add_ab(&pvars->x20, &pvars->x20, &path[1]);
    moby->x10 = pvars->x20;
    if (((f32 *)&moby->x10)[0] < 0.0f || ((f32 *)&moby->x10)[1] < 0.0f || ((f32 *)&moby->x10)[2] < 0.0f) {
        moby_remove(moby);
        return;
    }
    hit_record.x10 = moby;
    hit_record.x14 = 0x1030001;
    hit_record.x1C = pvars->x5C;
    hit_record.x20 = 1;
    hit_record.x0 = path[1];
    set_vector_length_xy(&hit_record, &hit_record, 1.0f);
    ((f32 *)&hit_record.x0)[2] = 1.0f;
    ((f32 *)&hit_record.x0)[3] = 5627.9248f;
    hit_record.x18 = 3;
    hit_record.x19 = 3;
    hit_record.x1A = moby->xAA;
    hit_record.x28 = pvars->x60;
    a = -1;
    tgt = pvars->x30;
    if (mp_local_player != 0) {
        a = *(s32 *)(mp_local_player + 0x2548);
    }
    player_moby_lists_coll_on(a);
    hit = coll_line(path, pos, 0, tgt, (s32)&hit_record);
    player_moby_lists_coll_off();
    if (hit != 0) {
        t = coll_result.x18;
        if ((t != 0 && t != pvars->x30 && t->xAA != 0x15A5) || coll_result.x1C > 0) {
            src = &coll_result.x20;
            moby->x10 = *src;
            dir_from_angles(&path[1], pvars->x38, moby->xF8, -moby->xF4);
            pw = &w;
            vec_reflect((f32 *)pw, (f32 *)&path[1], (f32 *)&coll_result.x40);
            vec_set_length(pw, pw, 0.0400000028f);
            k = 1.5f;
            t2 = coll_result.x18;
            if (t2 != 0 && t2 != pvars->x30 && t2->xAA != 0x15A5) {
                k = 2.5f;
            }
            explosion_spawn_lod_mp(pvars->x30, pw, pos, k, pvars->x5C);
            moby_remove(moby);
            return;
        }
    }
    if (timer_tick(pvars->x34) != 0) {
        moby_remove(moby);
    }
}
/* localdecomp:end func_L39_00529130 */
