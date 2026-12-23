#include "common.h"
#include "names/levels/data_07.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"

typedef struct { f32 f0; s16 h4; } P_003BB1F0;

typedef struct S_003BB7A8 {
    u8 pad[0xA4];
    u16 flags;
} S_003BB7A8;

/* declared by functions of L07_003BB360.c, which this file was cut from */
extern s32 sound_stream_queue_add_003BB840(s32, s32, s32, s32) __asm__("func_L07_003A2380");

/* localdecomp:start func_L07_003BC4D8 */
typedef int Q_003BC4D8 __attribute__((mode(TI)));
extern void moby_set_class(void *, s32);
extern s32 arena_get_mode(void);
extern f32 annihilation_mode_scale(s32);
extern void moby_class_change(void *, s32, s32);
extern void arena_l07_hover_enemy_reset(void *);
/* localdecomp:start func_L07_003BC4D8 */
/* Sets up the hovering enemy: class 0x19D2, stats scaled by the challenge mode, saved spawn
   transform and walker tuning, then resets it. */
void arena_l07_hover_enemy_init(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    u8 *stats;
    u8 *walker;
    u8 *hit_config;
    s32 arena_mode;
    f32 scale;
    moby_set_class(moby, 0x19D2);
    stats = vars + 0x120;
    arena_mode = arena_get_mode();
    scale = annihilation_mode_scale(arena_mode);
    *(s16 *)(stats + 4) = (s16)(*(s16 *)(vars + 0x124) * scale);
    *(f32 *)(vars + 0x120) = *(s16 *)(stats + 4);
    stats[0x14] = (u8)(vars[0x134] * scale);
    stats[0x15] = (u8)(vars[0x135] * scale);
    stats[0x16] = (u8)(vars[0x136] * scale);
    if (arena_mode == 1 || arena_mode == 3) moby_class_change(moby, 0x1D88, 0x19D2);
    stats[0x28] = 20;
    stats[0x2A] = 14;
    *(f32 *)(stats + 0x10) = 0.25f;
    stats[9] = 0;
    *(Q_003BC4D8 *)(vars + 0x240) = *(Q_003BC4D8 *)(moby + 0x10);
    *(Q_003BC4D8 *)(vars + 0x250) = *(Q_003BC4D8 *)(moby + 0xF0);
    hit_config = vars + 0x160;
    hit_config[0x10] = 7;
    hit_config[0x48] = 255;
    hit_config[0x11] = 255;
    hit_config[0x12] = 255;
    walker = vars + 0x30;
    *(f32 *)(vars + 0x30) = 0.8f;
    *(u32 *)(walker + 0x38) |= 0x404;
    *(f32 *)(walker + 4) = -0.3f;
    *(f32 *)(walker + 0x34) = 0.3f;
    *(f32 *)(walker + 0x2C) = 0.003920000046491623f;
    *(f32 *)(walker + 0xB4) = 0.1256637126f;
    *(f32 *)(walker + 0x14) = 0.005026548635214567f;
    *(f32 *)(walker + 0x18) = 0.005026548635214567f;
    *(s32 *)(walker + 0xEC) = 0;
    moby[0x62] = 0;
    arena_l07_hover_enemy_reset(moby);
}
/* localdecomp:end func_L07_003BC4D8 */
/* localdecomp:end func_L07_003BC4D8 */

/* localdecomp:start func_L07_003BC6C0 */
extern u8 annihilation_camera[];
extern u8 zero_vector[] __attribute__((section(".sdata")));
extern s32 annihilation_frame_counter;
__asm__(".extern D_L07_001DEF40, 16");
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern u8 *damage_queue_get(void *, s32, s32);
extern s32 func_L01_00452FB0(void *, void *, s32, s32, s32);
extern f32 vec3_dot(void *, void *);
extern f32 vec_length_xy(void *);
extern f32 fast_atan2(f32, f32);
extern void dir_from_angles(void *, f32, f32, f32);
extern void arena_l07_hover_enemy_set_state(void *, s32);
extern s32 explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void moby_killed(void *, s32, s32);
extern void arena_l07_hover_enemy_reset(void *);
extern s32 enemy_infection_update(void *, void *, s32);
extern void enemy_roster_add(void *, s32);
extern void enemy_find_target(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Handles the hovering enemy's hits, death, infection and target search each frame. A killing
   hit with a knockback direction sends it flying (state 14); otherwise it explodes at once. */
void arena_hover_enemy_common_update(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    u8 *hit;
    u8 *push;
    f32 pitch;
    f32 yaw;
    s32 ia;
    f32 fa;

    if (moby[0x31] != 0) {
        if (vec_distance_squared(annihilation_camera, moby + 0x10) < 576.0f) {
            moby_ground_probe(moby);
            moby[0x6F] = 0x16;
        }
    }
    hit = damage_queue_get(moby, 0x10000, 0);
    if (func_L01_00452FB0(moby, vars + 0x160, 0, 0, 0) != 0) {
        if (hit != 0) {
            push = hit + 0x10;
            if (0.0f < vec3_dot(push, push)) {
                pitch = -fast_atan2(vec_length_xy(push), *(f32 *)(hit + 0x18));
                if (pitch > 0.34906584f) {
                    pitch = 0.34906584f;
                } else if (pitch < 0.0f) {
                    pitch = 0.0f;
                }
                yaw = fast_atan2(*(f32 *)(hit + 0x10), *(f32 *)(hit + 0x14));
                dir_from_angles(vars + 0xD0, 1.2f, yaw, pitch);
                arena_l07_hover_enemy_set_state(moby, 0xE);
                return;
            }
        }
        explosion_spawn(moby + 0x10, 0, 5, 10, 10, 3, 20, 0, 0.3f, 0.0f, 0.0f, 2.0f,
                          0, 0, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                          0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        func_L01_00451FE0(moby, 0x1F, zero_vector, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        moby_killed(moby, 0, 3);
        arena_l07_hover_enemy_reset(moby);
        return;
    }
    if (vars[0x14E] != 0 || vars[0x150] != 0 || vars[0x12E] == 2) {
        moby_killed(moby, 0, 3);
        arena_l07_hover_enemy_reset(moby);
        return;
    }
    enemy_infection_update(moby, vars + 0x120, 0);
    if (vars[0x14F] != 0) {
        enemy_roster_add(moby, 5);
        if ((annihilation_frame_counter & 0xF) == (((s32)moby >> 8) & 0xF)) {
            ia = moby[0x20] >= 7 ? *(s32 *)(vars + 0x288) : *(s32 *)(vars + 0x280);
            fa = moby[0x20] >= 7 ? *(f32 *)(vars + 0x28C) : *(f32 *)(vars + 0x284);
            enemy_find_target(moby, ia, 0, 0, 0, 0, 3, 0, 0, 0, fa, 10.0f, 1.0f);
        }
    } else {
        enemy_roster_add(moby, 3);
        if ((annihilation_frame_counter & 0xF) == (((s32)moby >> 8) & 0xF)) {
            ia = moby[0x20] >= 7 ? *(s32 *)(vars + 0x288) : *(s32 *)(vars + 0x280);
            fa = moby[0x20] >= 7 ? *(f32 *)(vars + 0x28C) : *(f32 *)(vars + 0x284);
            enemy_find_target(moby, ia, 0, 0, 0, 0, 1, 0, 0, 0, fa, 10.0f, 1.0f);
        }
    }
    if (moby[0x31] != 0) {
        if (vec_distance_squared(annihilation_camera, moby + 0x10) < 576.0f) {
            moby_ground_probe(moby);
            moby[0x6F] = 0x16;
        }
    }
}
/* localdecomp:end func_L07_003BC6C0 */

/* localdecomp:start func_L07_003BCB10 */
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);

/* Sets the hovering enemy's state and starts the matching animation. */
void arena_l07_hover_enemy_set_state(void *moby, s32 state) {
    switch (state) {
    case 1: case 2: case 3: case 4: case 5:
    case 6: case 7: case 8: case 9: case 10:
        if (((u8 *)moby)[0x43] != 0) moby_anim_blend(moby, 0, 0, 7);
        break;
    case 11:
        if (((u8 *)moby)[0x43] != 1) moby_anim_blend(moby, 1, 0, 7);
        break;
    case 12:
        if (((u8 *)moby)[0x43] != 3) moby_anim_blend(moby, 3, 0, 7);
        break;
    case 13: case 14:
        if (((u8 *)moby)[0x43] != 3) moby_anim_blend(moby, 3, 0, 7);
        break;
    }
    moby_set_state(moby, state, -1);
}
/* localdecomp:end func_L07_003BCB10 */
