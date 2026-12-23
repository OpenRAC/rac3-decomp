#include "common.h"
#include "names/us/levels/level_22.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L22_003BCFF8 (src/levels/22_mylon/L22_003BCF38.c) */
#include "vu0.h"

/* localdecomp:start func_L22_003BB6E8 */
__asm__(".extern D_L22_001DE704, 4");
__asm__(".extern D_L22_001DE708, 4");
__asm__(".extern D_L22_001DE70C, 4");
__asm__(".extern D_L22_001DE710, 4");
__asm__(".extern D_L22_001DE714, 4");
extern f32 mylon_turret_shot_speed_us;
extern s32 mylon_turret_shot_damage_us;
extern f32 mylon_turret_shot_turn_rate_us;
extern s32 mylon_turret_shot_color_us;
extern f32 mylon_turret_shot_scale_us;
extern s32 hero_moby[];
extern u8 hero_position_us[];
extern u8 hero_us[];
__asm__(".extern D_001D545C, 16");
extern s32 level_current_us;
extern s32 func_0037E0F0(void *, s32, s32);
extern void draw_callback2_add(void *, void *);
extern void mylon_turret_red_flash_draw_us(u8 *);
extern void mylon_turret_init(void *);
extern s32 moby_state_entered(void *);
extern void func_003BE418(void *, s32, s32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern f32 func_00388A28(f32, f32);
extern void joint_layer_drive(void *, void *, s32, f32, f32);
extern s32 func_00388398(void *);
extern void func_003BD9A0(void *, s32, void *);
extern void func_00388830(void *, void *, f32);
extern u8 *homing_projectile_spawn_us(void *, void *, void *, s32, s32, s32, f32, f32);
typedef struct { u8 pad[0x134]; s32 x134; } MylonTurretVars;

/* Steps a five-state moby on Mylon: tracks the hero with a joint-driven turn, waits on animations,
 * and in state 4 spawns a projectile from a joint along its direction; also registers a draw
 * callback while active. */
void mylon_turret_update_us(u8 *a0) {
    u8 *st = *(u8 **)(a0 + 0x68);
    vu0_v4 m[4];
    vu0_v4 p2, p1, d;
    u8 *hero;
    if (*(s32 *)(st + 0x138) != -1 && *(s32 *)(st + 0x130) == 0) {
        hero = hero_position_us;
        if (func_0037E0F0(hero, *(s32 *)(st + 0x138), 0) != 0 && hero[0x2564] != 3) {
            *(s32 *)(st + 0x170) = 0;
            *(s32 *)(st + 0x178) = 1;
            *(s32 *)(st + 0x130) = 1;
        }
    }
    if (*(s32 *)(st + 0x130) != 0 && *(s32 *)(st + 0x138) != -1) {
        if (func_0037E0F0(hero_position_us, *(s32 *)(st + 0x138), 0) == 0) {
            *(s32 *)(st + 0x130) = 0;
            *(s32 *)(st + 0x13C) = 0;
        }
    }
    if (*(s32 *)(st + 0x130) != 0 || *(s32 *)(st + 0x170) != 0) {
        if (*(s32 *)(st + 0x130) == 0 && *(s32 *)(st + 0x178) != -1) *(s32 *)(st + 0x178) = -1;
        draw_callback2_add(mylon_turret_red_flash_draw_us, a0);
    }
    switch (a0[0x20]) {
    case 0:
        mylon_turret_init(a0);
        moby_set_state(a0, 1, -1);
        break;
    case 1:
        if (moby_state_entered(a0) != 0) func_003BE418(a0, 0, 0);
        if (*(s32 *)(st + 0x130) != 0) moby_set_state(a0, 2, -1);
        break;
    case 2:
        if (moby_state_entered(a0) != 0 && a0[0x43] != 1) func_003BE4F0(a0, 1, 0, 6);
        if (*(s32 *)(st + 0x130) == 0) moby_set_state(a0, 5, -1);
        if (a0[0x60] & 2) {
            func_003BE418(a0, 2, 0);
            moby_set_state(a0, 3, -1);
        }
        break;
    case 3:
        if (moby_state_entered(a0) != 0) {
            ((MylonTurretVars *)st)->x134 = 0x84;
            if (level_current_us == 0x16 && *(s32 *)(st + 0x13C) != 0) ((MylonTurretVars *)st)->x134 = 0x3c;
            func_003BE418(a0, 2, 0);
        }
        if (*(s32 *)(st + 0x130) == 0) moby_set_state(a0, 5, -1);
        {
        u8 *h = hero_us;
        *(f32 *)(st + 0x118) = func_00388A28(*(f32 *)(h + 0x80) - *(f32 *)(a0 + 0x10), *(f32 *)(h + 0x84) - *(f32 *)(a0 + 0x14)) - (*(f32 *)(a0 + 0xF8) - 1.5707964f);
        }
        joint_layer_drive(a0, st + 0xB0, 0, 0.03f, 0.3f);
        if (func_00388398(st + 0x134) != 0) moby_set_state(a0, 4, -1);
        break;
    case 4:
        if (moby_state_entered(a0) != 0) {
            *(s32 *)(st + 0x13C) = 1;
            if (a0[0x43] != 3) func_003BE4F0(a0, 3, 0, 6);
            func_003BD9A0(a0, 1, m);
            func_00388830(&p1, &m[1], -2.0f);
            vec_add_ba(&p1, &p1, &m[3]);
            func_00388830(&p2, &m[1], -120.0f);
            vec_add_ba(&p2, &p2, &m[3]);
            vec_sub_ab(&d, &p2, &m[3]);
            func_00388830(&d, &d, mylon_turret_shot_speed_us);
            homing_projectile_spawn_us(a0, &m[3], &d, mylon_turret_shot_damage_us, mylon_turret_shot_color_us, hero_moby[0], mylon_turret_shot_scale_us, mylon_turret_shot_turn_rate_us);
        }
        if (a0[0x60] & 2) moby_set_state(a0, 3, -1);
        break;
    case 5:
        if (moby_state_entered(a0) != 0 && a0[0x43] != 4) func_003BE4F0(a0, 4, 0, 6);
        if (*(s32 *)(st + 0x130) != 0) moby_set_state(a0, 2, -1);
        if (a0[0x60] & 2) moby_set_state(a0, 1, -1);
        break;
    }
}
/* localdecomp:end func_L22_003BB6E8 */
