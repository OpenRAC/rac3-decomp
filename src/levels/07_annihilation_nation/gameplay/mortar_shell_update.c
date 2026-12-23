#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_07.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "names/variants/levels/07_annihilation_nation/gameplay/mortar_shell_update.h"

/* localdecomp:start func_L07_003D3938 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003D3938;
typedef struct {
    u8 p0[0x10];
    V4_003D3938 pos;
    u8 state;
    u8 p21[3];
    u8 *cls;
    u8 p28[8];
    u8 p30[4];
    u16 flags;
    u8 p36[0x32];
    u8 *vars;
    u8 p6C[0x2C];
    s32 w98;
    u8 p9C[0xE];
    s16 oclass;
    u8 pAC[0xC];
    u8 *owner;
    u8 pBC[4];
    u8 mtx[0x30];
    f32 rot[4];
} MortarShellMoby;
typedef struct {
    V4_003D3938 v;
    u8 *owner;
    s32 w14;
    u8 b18;
    u8 b19;
    s16 h1A;
    f32 f1C;
    s32 w20;
    f32 f24;
    u8 p28[8];
} MortarShellDamage;

extern void vec_set_length(void *, void *, f32);
extern void dir_turn_towards(void *, void *, void *, s32, f32);
extern f32 angle_add(f32, f32);
extern s32 timer_tick(void *);
extern void moby_sounds_stop(void *, s32);
extern s32 mortar_shell_pick_landing_003D3938(void *, void *);
extern void moby_remove(void *);
extern s32 moby_play_sound(s32, s32, void *);
extern s32 sound_start(u8 *, s32, s32, s32, s32);
extern void draw_callback2_add(void (*)(void *), void *);
extern void mortar_shell_draw_marker(void *);
extern s32 moby_state_entered(void *);
extern void moby_list_coll_on(void);
extern s32 coll_line(void *, void *, s32, s32, s32);
extern void moby_list_coll_off(void);
extern s32 coll_sphere_push(void *, s32, f32, void *);
extern s32 ball_damage(void *, s32, f32, void *, void *);
extern void moby_set_triggered(void *, s32);
extern s32 explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern f32 vec_length(void *);
extern f32 fast_atan2(f32, f32);
extern f32 vec_length_xy(void *);
extern void mat3_from_euler_vu0(void *, void *);
extern void moby_set_state(void *, s32, s32);
extern void megabot_mortar_exhaust(void *, void *);
extern s32 rand_below(s32);
extern s16 D_L07_001DE7C0;
extern s16 D_L07_001DE7C2;
extern u8 world_up_vector[];
extern u8 *annihilation_line_hit_moby[];
extern s32 sphere_hit_mobys_l07[];
extern u8 hero[];

/* Update for a lobbed mortar shell. It flies up (state 1), hides (2), marks a landing spot on
   the ground (3, 4), falls back onto it and explodes (5 to 7); shells with kind bit 2 (value 4)
   explode at the end of the first flight instead. */
void mortar_shell_update(MortarShellMoby *moby) {
    u8 *pvars = moby->vars;
    V4_003D3938 next_position;
    MortarShellDamage damage;
    V4_003D3938 direction;
    f32 scale;
    f32 gravity;
    s32 hit;
    s32 hit_count;
    s32 i;
    void *owner;
    u8 *other;

    switch (moby->state) {
    case 1:
        if (moby_state_entered(moby) && (pvars[0xC] & 4)) {
            *(s32 *)pvars = (*(s32 *)pvars >> 2) + rand_below(*(s32 *)pvars - (*(s32 *)pvars >> 2));
        }
        scale = (f32)*(s32 *)pvars / 100.0f;
        *(f32 *)((u8 *)moby + 0x2C) = *(f32 *)(moby->cls + 0x24) * 1.25f * scale;
        *(s16 *)(pvars + 0x38) = (f32)D_L07_001DE7C0 * scale;
        *(s16 *)(pvars + 0x3A) = (f32)D_L07_001DE7C2 * scale;
        vec_set_length(&direction, pvars + 0x10, 1.0f);
        dir_turn_towards(&direction, &direction, world_up_vector, 1, 0.0096f);
        vec_set_length(pvars + 0x10, &direction, vec_length(pvars + 0x10));
        moby->rot[2] = fast_atan2(*(f32 *)(pvars + 0x10), *(f32 *)(pvars + 0x14));
        moby->rot[1] = -fast_atan2(vec_length_xy(pvars + 0x10), *(f32 *)(pvars + 0x18));
        vec_add_ba(&next_position, &moby->pos, pvars + 0x10);
        moby->rot[0] = angle_add(moby->rot[0], 0.11170108f);
        mat3_from_euler_vu0(moby->mtx, moby->rot);
        moby->pos = next_position;
        megabot_mortar_exhaust(moby, pvars);
        if (timer_tick(pvars)) {
            if (pvars[0xC] & 4) {
                moby_set_state(moby, 6, -1);
                return;
            }
            moby_set_state(moby, 2, -1);
            moby->flags = (moby->flags | 0x41) & ~0x1000;
            moby->w98 = 0;
            moby_sounds_stop(moby, 1);
            if (pvars[0xC] & 2) {
                *(s32 *)pvars = 200;
            } else {
                *(s32 *)pvars = 8;
            }
        }
        break;
    case 2:
        if (timer_tick(pvars)) {
            moby_set_state(moby, 3, -1);
            if (mortar_shell_pick_landing_003D3938(moby, pvars) == 0) {
                moby_remove(moby);
                return;
            }
            *(s32 *)pvars = 50;
            sound_start(*(u8 **)(moby->cls + 0x28) + 0x20, 0, 0, (s32)(pvars + 0x20), 0x400);
        }
        break;
    case 3:
        draw_callback2_add(mortar_shell_draw_marker, moby);
        if (timer_tick(pvars)) {
            moby_set_state(moby, 4, -1);
            *(s32 *)pvars = 4;
        }
        break;
    case 4:
        draw_callback2_add(mortar_shell_draw_marker, moby);
        if (timer_tick(pvars)) {
            u8 *moby_class;
            u8 *velocity = pvars + 0x10;
            moby_set_state(moby, 5, -1);
            moby->flags &= ~0x41;
            moby_class = moby->cls;
            moby->flags |= *(u16 *)(moby_class + 0x44) & 0x1000;
            moby->w98 = *(s32 *)(moby_class + 0x10);
            qzero(velocity);
            *(f32 *)(pvars + 0x18) = -*(f32 *)(pvars + 0x8);
            moby->rot[2] = fast_atan2(*(f32 *)(pvars + 0x10), *(f32 *)(pvars + 0x14));
            moby->rot[1] = -fast_atan2(vec_length_xy(velocity), *(f32 *)(pvars + 0x18));
            mat3_from_euler_vu0(moby->mtx, moby->rot);
            *(vu0_q *)&moby->pos = *(vu0_q *)(pvars + 0x20);
            moby->pos.z += 20.0f;
            *(s32 *)pvars = 200;
        }
        break;
    case 5:
        draw_callback2_add(mortar_shell_draw_marker, moby);
        scale = *(f32 *)((u8 *)moby + 0x2C) / *(f32 *)(moby->cls + 0x24) + 0.037499998f;
        if (1.25f < scale) {
            scale = 1.25f;
        }
        *(f32 *)((u8 *)moby + 0x2C) = *(f32 *)(moby->cls + 0x24) * scale;
        scale = scale * 0.8f;
        gravity = 0.004f;
        *(s16 *)(pvars + 0x38) = (f32)D_L07_001DE7C0 * scale;
        *(s16 *)(pvars + 0x3A) = (f32)D_L07_001DE7C2 * scale;
        vec_add_ba(&next_position, &moby->pos, pvars + 0x10);
        *(f32 *)(pvars + 0x18) -= gravity;
        damage.w14 = 0x10001;
        qzero(&damage.v);
        damage.w20 = 0;
        damage.owner = moby->owner;
        damage.f1C = *(f32 *)(pvars + 0x4);
        damage.f24 = *(f32 *)(pvars + 0x4);
        damage.h1A = moby->oclass;
        vec_sub_ab(&damage.v, &moby->pos, moby->owner + 0x10);
        damage.v.z = 0.0f;
        vec_set_length(&damage.v, &damage.v, 2.0000002f);
        damage.b18 = 3;
        damage.v.w = 5627.925f;
        damage.w20 |= 1;
        owner = moby->owner;
        moby_list_coll_on();
        hit = coll_line(&moby->pos, &next_position, 0, (s32)owner, (s32)&damage);
        if (hit) {
            other = annihilation_line_hit_moby[0];
            if (other != 0 && *(s16 *)(other + 0xAA) == 0x186D && other[0x20] != 2 && other[0x20] != 5) {
                other[0x20] = 4;
            }
        }
        moby_list_coll_off();
        if (hit || coll_sphere_push(&moby->pos, 1, 0.2f, moby->owner) ||
            timer_tick(pvars)) {
            hit_count = ball_damage(&moby->pos, 0, 1.5f, moby->owner, &damage);
            for (i = 0; i < hit_count; i++) {
                s32 *hit_list = sphere_hit_mobys_l07;
                u8 *ratchet = hero;
                if (hit_list[i] == *(s32 *)(ratchet + 0x25C0)) {
                    moby_set_triggered(moby->owner, 1);
                }
            }
            moby_play_sound(0, 0, moby);
            explosion_spawn(&moby->pos, 0, 0, 6, 6, 3, 0, 0, 0.75f, 0.0f, 0.0f, 2.0f,
                              0, 0, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                              0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            moby->flags = (moby->flags | 0x41) & ~0x1000;
            moby->w98 = 0;
            moby_sounds_stop(moby, 1);
            moby_set_state(moby, 7, -1);
            return;
        }
        moby->pos = next_position;
        megabot_mortar_exhaust(moby, pvars);
        break;
    case 6:
        moby_play_sound(0, 0, moby);
        moby->flags = (moby->flags | 0x41) & ~0x1000;
        moby->w98 = 0;
        moby_sounds_stop(moby, 1);
        explosion_spawn(&moby->pos, 0, 0, 6, 6, 3, 0, 0, 0.75f, 0.0f, 0.0f, 2.0f,
                          0, 0, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                          0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        moby_set_state(moby, 7, -1);
        return;
    case 7:
        if (moby_state_entered(moby)) {
            *(s32 *)pvars = 50;
        }
        if (timer_tick(pvars)) {
            moby_remove(moby);
        }
        break;
    }
}
/* localdecomp:end func_L07_003D3938 */

/* localdecomp:start func_L07_003D41D8 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003D41D8;
extern u8 *moby_spawn(s32, s32);
extern void moby_lights_from_hero(u8 *);
extern f32 vec_length(void *);
extern void moby_set_state(void *, s32, s32);
extern f32 rand_angle(void);
extern f32 fast_atan2(f32, f32);
extern f32 vec_length_xy(void *);
extern void mat3_from_euler_vu0(void *, void *);
extern void copy_memory_aligned(void *, void *, s32);
extern void moby_update_bounds(void *);
extern u32 mortar_shell_exhaust_params[2];
__asm__(".extern D_L07_001DE7B8, 8");

/* Spawns a mortar shell (class 0x1C81) for owner at pos, launched with velocity dir. kind holds
   its behavior bits and speed is the fall-back speed kept for later. Returns the new moby, or 0
   if none could be spawned. */
u8 *mortar_shell_spawn(void *owner, V4_003D41D8 *pos, f32 *dir, u8 kind, f32 speed) {
    u8 *moby = moby_spawn(0x1C81, 0x80);
    u8 *pvars;

    if (moby != 0) {
        moby[0x30] = 0xFF;
        *(s16 *)(moby + 0x32) = 0xFF;
        moby[0x31] = 1;
        *(void **)(moby + 0xB8) = owner;
        moby[0x20] = 0;
        pvars = *(u8 **)(moby + 0x68);
        moby_lights_from_hero(moby);
        *(V4_003D41D8 *)(moby + 0x10) = *pos;
        *(V4_003D41D8 *)(pvars + 0x10) = *(V4_003D41D8 *)dir;
        *(f32 *)(pvars + 0x8) = vec_length(dir);
        *(f32 *)(pvars + 0x4) = speed;
        pvars[0xC] = kind;
        moby_set_state(moby, 1, -1);
        *(s32 *)pvars = 0x53;
        *(u16 *)(moby + 0x34) |= 0x100;
        *(f32 *)(moby + 0xF0) = rand_angle();
        *(f32 *)(moby + 0xF8) = fast_atan2(dir[0], dir[1]);
        *(f32 *)(moby + 0xF4) = -fast_atan2(vec_length_xy(dir), dir[2]);
        mat3_from_euler_vu0(moby + 0xC0, moby + 0xF0);
        *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * 1.25f;
        copy_memory_aligned(pvars + 0x30, mortar_shell_exhaust_params, 0x10);
        moby_update_bounds(moby);
    }
    return moby;
}
/* localdecomp:end func_L07_003D41D8 */

/* localdecomp:start func_L07_003D4330 */
#include "vu0.h"
typedef struct { u8 pad[0xC]; vu0_v4 *owner; } MortarShooterVars;
typedef struct { u8 pad[0x68]; MortarShooterVars *link; } MortarShooterMoby;
typedef struct { u8 pad[0xB8]; MortarShooterMoby *state; } MortarLandingShell;
typedef struct { u8 pad[0xC]; u8 flags; u8 padD[0x13]; vu0_v4 pos; } MortarLandingVars;
extern vu0_v4 annihilation_collision_hit_position;
extern f32 dist2_xy(void *, void *);
extern f32 ground_l04_height_below(void *);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern void vec_set_length(void *, void *, f32);
extern f32 rand_range(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 rand_angle(void);
extern s32 coll_line(void *, void *, s32, s32, s32);
/* Picks the point where a mortar shell will come down and stores it in the shell's pvars: the
   arena center if flag bit 0 is set and the spot is usable, otherwise up to 8 random points near
   the target (or around the center) that are more than 2 units from the shooter. Returns 1 when
   a point was stored, else 0. */
s32 mortar_shell_pick_landing(MortarLandingShell *moby, MortarLandingVars *out) {
    vu0_v4 pos, delta, best, offset;
    vu0_v4 *origin;
    u8 *target;
    s32 i;
    f32 height;
    origin = moby->state->link->owner;
    if (out->flags & 1) {
        pos = *origin;
        if (dist2_xy((u8 *)moby->state + 0x10, &pos) > 4.0f) {
            pos.z += 0.5f;
            if (ground_l04_height_below(&pos) >= origin->z + 64.0f) {
                pos.z = raycast_down_height_front(&pos, 0, 0, 0.0f);
                out->pos = pos;
                out->pos.z += 0.1f;
                return 1;
            }
        }
    }
    best.z = -1.0f;
    i = 0; do {
        target = *(u8 **)((u8 *)origin + 0x10);
        if (target) {
            f32 distance, angle;
            vec_set_length(&offset, target + 0xC0, -4.0f);
            distance = rand_range(0.0f, 15.0f);
            angle = angle_add(*(f32 *)(target + 0xF8), rand_range(-0.7853981853f, 0.7853981853f));
            pos.x = fast_cos(angle) * distance;
            pos.y = fast_sin(angle) * distance;
            pos.z = 0.0f;
            vec_add_ba(&pos, &offset, &pos);
            vec_add_ab(&pos, origin, &pos);
        } else {
            f32 angle = rand_angle();
            pos.x = fast_cos(angle) * 5.0f;
            pos.y = fast_sin(angle) * 5.0f;
            pos.z = 0.0f;
            vec_add_ab(&pos, &pos, origin);
        }
        if (dist2_xy((u8 *)moby->state + 0x10, &pos) < 4.0f) continue;
        if (coll_line(origin, &pos, 2, 0, 0)) {
            vec_sub_ab(&delta, &pos, origin);
            vec_set_length(&pos, &delta, -0.8f);
            vec_add_ab(&pos, &pos, &annihilation_collision_hit_position);
        }
        height = raycast_down_height_front(&pos, 0, 0, 0.0f);
        pos.z = height;
        if (origin->z - height > 2.5f && best.z < height) best = pos;
        out->pos = pos;
        out->pos.z += 0.1f;
        return 1;
    } while (++i < 8);
    if (best.z >= 0.0f) {
        out->pos = best;
        out->pos.z += 0.1f;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L07_003D4330 */
