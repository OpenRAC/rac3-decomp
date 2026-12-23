#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_18.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_18.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L18_00322F80 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_00322F80;
extern s32 sphere_in_view(void *, void *, f32);
extern void blast_pieces_spawn(void *, void *, void *, f32, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern u8 *explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* Explosion at a point (the moby's position when at is null): flying pieces, fewer the farther
   it is from view and none when off screen, plus the fireball itself. */
void vehicle_shot_l18_explode(u8 *moby, void *direction, void *at, f32 a, f32 b) {
    V_00322F80 *center = at;
    V_00322F80 sphere;
    f32 view_distance;
    s32 pieces_a, pieces_b, pieces_c;

    if (center == 0) {
        center = (V_00322F80 *)(moby + 0x10);
    }
    sphere = *center;
    sphere.w = a;
    if (sphere_in_view(&sphere, &view_distance, 128.0f) >= 0) {
        pieces_a = 10;
        pieces_b = 3;
        pieces_c = 9;
        if (64.0f < view_distance) {
            pieces_a = 0;
            pieces_b = 1;
            pieces_c = 1;
        } else if (32.0f < view_distance) {
            pieces_a = 5;
            pieces_c = 1;
        }
        blast_pieces_spawn(moby, direction, center, a, b, 4.0f, 2.0f, 9.0f, 1.0f, 15.0f, pieces_a, pieces_b, pieces_c, 0, 1, 1, -1, 0, 0x1010001);
    }
    explosion_spawn(center, 0, 3, 3, 6, 10, 3, 0, 1.5f, 0.0f, 0.0f, 2.0f,
                      0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                      0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
}
/* localdecomp:end func_L18_00322F80 */

/* localdecomp:start func_L18_00323178 */
typedef struct {
    u8 p0[0x20]; u8 b20; u8 p21[0x89]; s16 hAA;
} VehicleShotHitMoby;
extern VehicleShotHitMoby *coll_hit_moby __attribute__((section(".data")));
extern void (**class_vtable_get(s32, s32, s32))(void);
extern void moby_list_coll_on(void);
extern void moby_list_coll_off(void);
extern s32 coll_line(void *, void *, s32, void *, s32);

/* Line collision test with the listed mobys included, run between the two hooks of class 0x1E6F.
   A hit on moby class 0x186D puts it in state 4. Returns what the line test returns. */
s32 vehicle_shot_l18_coll_line(s32 a0, void *a1, void *a2, s32 a3, void *a4, s32 a5) {
    void (**hooks)(void) = class_vtable_get(0x1E6F, 0, 0xC);
    s32 hit;
    if (hooks != 0) {
        hooks[1]();
    }
    moby_list_coll_on();
    hit = coll_line(a1, a2, a3, a4, a5);
    if (hit != 0) {
        VehicleShotHitMoby *hit_moby = coll_hit_moby;
        if (hit_moby != 0 && hit_moby->hAA == 0x186D && hit_moby->b20 != 2 && hit_moby->b20 != 5) {
            hit_moby->b20 = 4;
        }
    }
    moby_list_coll_off();
    if (hooks != 0) {
        hooks[2]();
    }
    return hit;
}
/* localdecomp:end func_L18_00323178 */

/* localdecomp:start func_L18_00323278 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_00323278;
typedef struct {
    u8 p0[0x10]; V_00323278 v10; V_00323278 v20; u8 *w30; s32 w34; f32 f38; f32 f3C; f32 f40; f32 f44;
    f32 f48; f32 f4C; f32 f50; f32 f54; u8 p58[4]; f32 f5C; s32 w60; s32 w64;
} VehicleShotVars;
typedef struct { u8 p0[0x24]; f32 f24; } VehicleShotClass;
typedef struct {
    u8 p0[0x10]; V_00323278 pos; u8 b20; u8 p21[3]; VehicleShotClass *cls; u8 p28[4]; f32 f2C; u8 b30; u8 b31; s16 h32;
    u8 p34[0x34]; VehicleShotVars *vars; u8 p6C[0x88]; f32 fF4; f32 fF8;
} VehicleShotMoby;
typedef struct { u8 p0[0x10]; V_00323278 pos; } VehicleShotHeroMoby;
typedef struct { u8 p0[0x25C0]; VehicleShotHeroMoby *body_moby; } VehicleShotHeroData;
typedef struct { u8 p0[0x18]; VehicleShotHeroMoby *w18; u8 p1C[4]; V_00323278 v20; u8 p30[0x10]; V_00323278 v40; } VehicleShotCollResult;
extern VehicleShotHeroData hero;
extern VehicleShotCollResult collision_result;
extern VehicleShotMoby *moby_spawn(s32, s32);
extern f32 rand_range(f32, f32);
extern void moby_update_bounds(void *);
extern s32 moby_play_sound(s32, s32, void *);
extern s32 vehicle_shot_l18_coll_line(s32, void *, void *, s32, void *, s32);
extern void dir_from_angles(void *, f32, f32, f32);
extern void vec_reflect(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void vehicle_shot_l18_explode(u8 *, void *, void *, f32, f32);
extern void moby_remove(void *);

/* Spawns the spiral shot (class 0x15A5) at position at, aimed at to, with random spin rates and
   phases. If something already stands between the hero and the muzzle it explodes at once and 0
   is returned; otherwise returns the moby. */
VehicleShotMoby *vehicle_shot_l18_spawn(u8 *owner, V_00323278 *at, V_00323278 *to, s32 extra_word, s32 extra_word2, f32 f12, f32 f13, f32 f14, f32 f15) {
    VehicleShotMoby *moby;
    VehicleShotVars *pvars;
    V_00323278 from_hero;
    V_00323278 forward;
    V_00323278 bounce_dir;
    VehicleShotCollResult *collision;

    moby = moby_spawn(0x15A5, 0x80);
    if (moby == 0) {
        return 0;
    }
    moby->b30 = 0xFF;
    moby->fF8 = f12;
    moby->fF4 = f13;
    moby->h32 = 0xFF;
    moby->b31 = 1;
    moby->b20 = 0;
    moby->f2C = moby->cls->f24 * 0.25f;
    pvars = moby->vars;
    pvars->w30 = owner;
    pvars->w64 = extra_word2;
    moby->pos = *at;
    pvars->v20 = *at;
    pvars->v10 = *to;
    pvars->f50 = rand_range(-0.007736f, 0.007736f);
    pvars->f54 = rand_range(-0.019248f, 0.019248f);
    pvars->f38 = f14;
    pvars->f5C = f15;
    pvars->f3C = 0;
    pvars->f40 = 0;
    pvars->f44 = 0;
    pvars->f48 = rand_range(-0.785398f, 0.785398f);
    pvars->f4C = rand_range(-0.785398f, 0.785398f);
    pvars->w60 = extra_word;
    pvars->w34 = 0xD0;
    moby_update_bounds(moby);
    moby_play_sound(0, 0, moby);
    from_hero = hero.body_moby->pos;
    from_hero.z = at->z;
    if (vehicle_shot_l18_coll_line(-1, &from_hero, at, 0, pvars->w30, 0) != 0) {
        collision = &collision_result;
        if (collision->w18 == 0 || (collision->w18 != hero.body_moby && collision->w18 != (VehicleShotHeroMoby *)pvars->w30)) {
            moby->pos = collision->v20;
            dir_from_angles(&forward, pvars->f38, moby->fF8, -moby->fF4);
            vec_reflect(&bounce_dir, &forward, &collision->v40);
            vec_set_length(&bounce_dir, &bounce_dir, 0.0400000028f);
            vehicle_shot_l18_explode((u8 *)moby, &bounce_dir, 0, 0.0f, 0.0f);
            moby_remove(moby);
            return 0;
        }
    }
    return moby;
}
/* localdecomp:end func_L18_00323278 */

/* localdecomp:start func_L18_00323518 */
#include "vu0.h"
typedef struct { u8 p0[0x38]; f32 f38; } P_00323518;
typedef struct { u8 p0[0x10]; vu0_v4 pos; u8 p20[0x48]; P_00323518 *vars; } M_00323518;
extern u8 *vehicle_shot_trail_texture __attribute__((section(".data")));
extern f32 rand_range(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern void vec_set_length(void *, void *, f32);
extern s32 func_0013D3E0(void);
extern s32 rand_int(s32, s32);
extern u8 *particle_spawn_ember(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);

/* Emits one particle of the shot's trail somewhere along dir behind the moby, randomly either a
   dark large one or a lighter smaller one. */
void vehicle_shot_l18_emit_trail(M_00323518 *moby, vu0_v4 *forward) {
    P_00323518 *pvars = moby->vars;
    vu0_v4 velocity;
    vu0_v4 pos;
    f32 size;
    s32 ember_arg;
    s32 alpha;
    s32 color;
    u8 *ember;

    size = rand_range(200.0f, 1000.0f);
    ember_arg = rand_range_signed(1.0f, 3.0f);
    pos = (vu0_v4){0};
    pos.x = rand_range(-1.0f, 1.0f);
    pos.y = rand_range(-1.0f, 1.0f);
    pos.z = rand_range(-1.0f, 1.0f);
    velocity = pos;
    vec_set_length(&velocity, &velocity, rand_range(0.1f, 0.2f) * 0.0200000014f);
    vec_set_length(&pos, forward, -rand_range(0.002f, 0.0200000014f));
    vec_add_ba(&velocity, &velocity, &pos);
    vec_set_length(&pos, forward, rand_range(0.0f, 1.0f) * pvars->f38);
    vec_add_ba(&pos, &pos, &moby->pos);
    if (func_0013D3E0() & 1) {
        alpha = 0x40;
        color = 0;
        size += size;
    } else {
        color = 0x406080;
        alpha = 0x7F;
    }
    ember = particle_spawn_ember(&pos, &velocity, (rand_int(0x1C, 0x28) * 5 + 2) / 6, alpha, color, ember_arg, 273000.0f, size, 1.0f, 0.0f, 0.0f);
    if (ember != 0) {
        ember[2] = *vehicle_shot_trail_texture;
        ember[3] = alpha == 0x7F ? 0x48 : 0x44;
    }
}
/* localdecomp:end func_L18_00323518 */

/* localdecomp:start func_L18_00323760 */
#include "vu0.h"
typedef int u128_t __attribute__((mode(TI)));
typedef struct { u8 pad0[0xAA]; s16 xAA; } VehicleShotTargetMoby;
typedef struct { u8 pad0[0x24]; f32 x24; } U_00323760;
typedef struct {
    u8 pad0[0x10]; u128_t x10; u128_t x20; VehicleShotTargetMoby *x30; u8 x34[4]; f32 x38; f32 x3C; f32 x40; f32 x44;
    u8 pad48[0x5C - 0x48]; f32 x5C; s32 x60;
} VehicleShotUpdateVars;
typedef struct {
    u8 pad0[0x10]; u128_t x10; u8 pad20[4]; U_00323760 *x24; u8 pad28[4]; f32 x2C; u8 pad30; u8 x31; u8 pad32[0x68 - 0x32];
    VehicleShotUpdateVars *x68; u8 pad6C[0xAA - 0x6C]; u16 xAA; u8 padAC[0xF4 - 0xAC]; f32 xF4; f32 xF8;
} VehicleShotUpdateMoby;
typedef struct {
    u128_t x0; void *x10; s32 x14; u8 x18; u8 x19; u16 x1A; f32 x1C; s32 x20; u8 pad24[4]; s32 x28; u8 pad2C[4];
} VehicleShotDamageInfo;
typedef struct { u8 pad0[0x18]; VehicleShotTargetMoby *x18; s32 x1C; u128_t x20; u8 pad30[0x10]; u128_t x40; } G_00323760;
__asm__(".extern D_L18_001DC7A4, 4");
__asm__(".extern D_L18_001DC7A8, 4");
__asm__(".extern D_L18_001DC7AC, 4");
__asm__(".extern D_L18_001DC7B0, 4");
extern f32 vehicle_shot_speed;
extern f32 vehicle_shot_turn_damping;
extern f32 vehicle_shot_turn_accel;
extern f32 vehicle_shot_turn_max_speed;
extern void vehicle_shot_l18_draw_glow(u8 *);
extern void draw_callback_add(void *, void *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_spring_step(f32, f32, f32, f32, f32, f32 *);
extern f32 vec_length_xy(void *);
extern f32 vec_length(void *);
extern void dir_from_angles(void *, f32, f32, f32);
extern void set_vector_length_xy(void *, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern void moby_remove(void *);
extern s32 timer_tick(void *);

/* Update of the spiral shot: turns towards its aim point, advances, and tests the path with a
   damaging line check. It explodes when it hits something and is removed when it leaves the
   world or its time runs out. */
void vehicle_shot_l18_update(VehicleShotUpdateMoby *moby) {
    VehicleShotUpdateVars *pvars;
    u128_t segment[2];
    vu0_v4 to_aim;
    VehicleShotDamageInfo damage_info;
    vu0_v4 bounce_dir;
    s32 hit;
    VehicleShotTargetMoby *hit_moby;
    VehicleShotTargetMoby *hit_moby2;
    u128_t *hit_pos;
    vu0_v4 *bounce_ptr;
    u128_t *pos;
    f32 blast_size;

    if (moby == 0 || (pvars = moby->x68) == 0) {
        return;
    }
    moby->x2C += (moby->x24->x24 - moby->x2C) * 0.0600000024f;
    pvars->x38 += (vehicle_shot_speed - pvars->x38) * 0.120000005f * 1.44f;
    draw_callback_add(vehicle_shot_l18_draw_glow, moby);
    vec_sub_ba(&to_aim, &pvars->x10, &moby->x10);
    moby->xF8 = angle_spring_step(moby->xF8, fast_atan2(to_aim.x, to_aim.y),
                               vehicle_shot_turn_accel, vehicle_shot_turn_damping, vehicle_shot_turn_max_speed, &pvars->x3C);
    moby->xF4 = angle_spring_step(moby->xF4, -fast_atan2(vec_length_xy(&to_aim), to_aim.z),
                               vehicle_shot_turn_accel, vehicle_shot_turn_damping, vehicle_shot_turn_max_speed, &pvars->x40);
    vec_sub_ab(&to_aim, &pvars->x10, &pvars->x20);
    if (vec_length(&to_aim) < 6.0f) {
        pvars->x44 *= vec_length(&to_aim) / 6.0f;
    } else {
        pvars->x44 += 0.120000005f;
    }
    dir_from_angles(&segment[1], pvars->x38, moby->xF8, -moby->xF4);
    if (moby->x31 != 0) {
        vehicle_shot_l18_emit_trail((M_00323518 *)moby, (vu0_v4 *)&segment[1]);
    }
    pos = &moby->x10;
    segment[0] = moby->x10;
    vec_add_ab(&pvars->x20, &pvars->x20, &segment[1]);
    moby->x10 = pvars->x20;
    if (((f32 *)&moby->x10)[0] < 0.0f || ((f32 *)&moby->x10)[1] < 0.0f || ((f32 *)&moby->x10)[2] < 0.0f) {
        moby_remove(moby);
        return;
    }
    damage_info.x10 = moby;
    damage_info.x14 = 0x1030001;
    damage_info.x1C = pvars->x5C;
    damage_info.x20 = 1;
    damage_info.x0 = segment[1];
    set_vector_length_xy(&damage_info, &damage_info, 1.0f);
    ((f32 *)&damage_info.x0)[2] = 1.0f;
    ((f32 *)&damage_info.x0)[3] = 5627.9248f;
    damage_info.x18 = 3;
    damage_info.x19 = 3;
    damage_info.x1A = moby->xAA;
    damage_info.x28 = pvars->x60;
    hit = vehicle_shot_l18_coll_line(-1, segment, pos, 0, pvars->x30, (s32)&damage_info);
    if (hit != 0) {
        hit_moby = ((G_00323760 *)&collision_result)->x18;
        if ((hit_moby != 0 && hit_moby != pvars->x30 && hit_moby->xAA != 0x15A5) || ((G_00323760 *)&collision_result)->x1C > 0) {
            hit_pos = &((G_00323760 *)&collision_result)->x20;
            moby->x10 = *hit_pos;
            dir_from_angles(&segment[1], pvars->x38, moby->xF8, -moby->xF4);
            bounce_ptr = &bounce_dir;
            vec_reflect((f32 *)bounce_ptr, (f32 *)&segment[1], (f32 *)&((G_00323760 *)&collision_result)->x40);
            vec_set_length(bounce_ptr, bounce_ptr, 0.0400000028f);
            blast_size = 1.5f;
            hit_moby2 = ((G_00323760 *)&collision_result)->x18;
            if (hit_moby2 != 0 && hit_moby2 != pvars->x30 && hit_moby2->xAA != 0x15A5) {
                blast_size = 2.5f;
            }
            vehicle_shot_l18_explode((u8 *)pvars->x30, bounce_ptr, pos, blast_size, pvars->x5C);
            moby_remove(moby);
            return;
        }
    }
    if (timer_tick(pvars->x34) != 0) {
        moby_remove(moby);
    }
}
/* localdecomp:end func_L18_00323760 */
