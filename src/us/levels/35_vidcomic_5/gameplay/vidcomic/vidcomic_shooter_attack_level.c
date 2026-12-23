#include "common.h"
#include "names/us/levels/level_35.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L35_003A45A0 (src/levels/35_vidcomic_5/L35_003A29A8.c) */
/* localdecomp:start func_L35_003A2CA0 */
#include "vu0.h"
extern f32 vidcomic_rocket_shooter_left_yaw_us;
__asm__(".extern D_L35_001DEA28, 4");
extern f32 D_L35_001DEA2C_003A2CA0;
__asm__(".extern D_L35_001DEA2C_003A2CA0, 4");
extern s32 D_L35_001DEA30_003A2CA0;
__asm__(".extern D_L35_001DEA30_003A2CA0, 4");
extern s32 D_L35_001DEA34_003A2CA0;
__asm__(".extern D_L35_001DEA34_003A2CA0, 4");
extern f32 vidcomic_rocket_shooter_facing_tolerance_us;
__asm__(".extern D_L35_001DEA48, 4");
extern f32 vidcomic_rocket_shooter_aim_anim_speed_us;
__asm__(".extern D_L35_001DEA4C, 4");
extern f32 D_L35_001DEA50;
__asm__(".extern D_L35_001DEA50, 4");
extern f32 D_L35_001DEA80;
__asm__(".extern D_L35_001DEA80, 4");
extern f32 D_L35_001DEA8C;
__asm__(".extern D_L35_001DEA8C, 4");
extern f32 D_L35_001DEA98;
__asm__(".extern D_L35_001DEA98, 4");
extern u8 hero_position_us[];
extern s32 vidcomic_rocket_shooter_gravity_us;
__asm__(".extern D_L35_001E1E00, 16");

extern void vidcomic_shooter_set_state(u8 *, s32);
extern s32 moby_state_entered(u8 *);
extern f32 moby_anim_frame_number(u8 *);
extern s32 func_00388398(void *);
extern f32 func_003893C8(f32, f32);
extern void func_003BDA38(u8 *, s32, void *);
extern void func_0039FE80(s32, s32, u8 *);
extern s32 vidcomic_rocket_spawn(f32 *, f32);
extern void vidcomic_rocket_shooter_pick_attack_us(u8 *);
extern s32 vidcomic_is_facing_hero(u8 *, f32, f32, f32);
extern s32 point_in_shape_group(void *, s32);
extern s32 anim_frame_reached_us(u8 *, f32);
extern void func_003BE4F0(u8 *, s32, s32, s32);
extern void sphere_move_collide(u8 *, u8 *, u8 *, void *, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32);
typedef struct { u8 pad[0x1C]; s32 mode; } Row;
typedef struct { u8 pad[0x100]; Row rows[4]; } State;

/* Steps a moby that works through a table of rows: counts timers, plays animation 4 and a sound at
 * the step frame, spawns an effect at its point, and switches state through `vidcomic_shooter_set_state` when
 * the row index is invalid or its target is gone. */
void vidcomic_shooter_attack_level(u8 *obj) {
    u8 *s = *(u8 **)(obj + 0x68);
    u8 *row;
    s32 closer = 1;
    f32 a, b;
    f32 vec[4];

    a = fabs_asm(func_003893C8(vidcomic_rocket_shooter_left_yaw_us, *(f32 *)(obj + 0xF8)));
    b = fabs_asm(func_003893C8(D_L35_001DEA2C_003A2CA0, *(f32 *)(obj + 0xF8)));
    closer = a < b;
    if (moby_state_entered(obj)) {
        *(s32 *)(s + 0xF8) = 0;
    }
    if (*(s32 *)(s + 0x180) < 0 || *(s32 *)(s + 0x180) >= *(s32 *)(s + 0x188)) {
        vidcomic_shooter_set_state(obj, 5);
        return;
    }
    row = s + 0x100 + *(s32 *)(s + 0x180) * 32;
    if (func_00388398(s + 0x198) && !func_00388398(s + 0x19C)) {
        if (func_00388398(s + 0xF8)) {
            f32 d = moby_anim_frame_number(obj);
            *(s32 *)(s + 0xF8) = *(s32 *)(row + 0x10);
            if ((*(long *)(obj + 0x40) & 0xFFFF0000) == 0x4040000 && d < D_L35_001DEA50) {
                func_003BDA38(obj, 0, vec);
                vec[1] = *(f32 *)(hero_position_us + 4);
                func_0039FE80(0, 0, obj);
                vidcomic_rocket_spawn(vec, closer ? 3.14159274f : 0.0f);
            }
            func_003BE4F0(obj, 4, 0, D_L35_001DEA34_003A2CA0);
            *(f32 *)(obj + 0x48) = vidcomic_rocket_shooter_aim_anim_speed_us;
        }
        if ((*(long *)(obj + 0x40) & 0xFFFF0000) == 0x4040000) {
            if (anim_frame_reached_us(obj, D_L35_001DEA50)) {
                func_003BDA38(obj, 0, vec);
                vec[1] = *(f32 *)(hero_position_us + 4);
                func_0039FE80(0, 0, obj);
                vidcomic_rocket_spawn(vec, closer ? 3.14159274f : 0.0f);
            }
        }
    } else if (*(long *)(s + 0x198) == 0) {
        *(s32 *)(s + 0x198) = *(s32 *)(row + 0x14);
        vidcomic_rocket_shooter_pick_attack_us(obj);
        if (!vidcomic_is_facing_hero(obj, vidcomic_rocket_shooter_left_yaw_us, D_L35_001DEA2C_003A2CA0, vidcomic_rocket_shooter_facing_tolerance_us)) {
            vidcomic_shooter_set_state(obj, 8);
        } else if (*(s32 *)(s + 0x18C) != -1 && !point_in_shape_group(hero_position_us, *(s32 *)(s + 0x18C))) {
            vidcomic_shooter_set_state(obj, 2);
        } else if (((State *)s)->rows[*(s32 *)(s + 0x180)].mode == 2) {
            vidcomic_shooter_set_state(obj, 7);
        } else {
            vidcomic_shooter_set_state(obj, 6);
        }
    }
    if (obj[0x60] & 2) {
        if (obj[0x43] != 0) {
            func_003BE4F0(obj, 0, 0, D_L35_001DEA30_003A2CA0);
        }
        *(f32 *)(obj + 0x48) = vidcomic_rocket_shooter_aim_anim_speed_us;
    }
    sphere_move_collide(obj, obj + 0x10, s + 0xE0, &vidcomic_rocket_shooter_gravity_us, D_L35_001DEA80, D_L35_001DEA80, D_L35_001DEA8C, 0.0f, 0.0f,
                      D_L35_001DEA98, 1, 1, 1, 0);
}
/* localdecomp:end func_L35_003A2CA0 */
