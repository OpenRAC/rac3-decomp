#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "common.h"
extern s32 D_L01_001DFBC0_005010B8;
#include "vu0.h"
extern struct Hero hero_us;
#include "vu0.h"
#include "structs/vector.h"
#include "structs/hero_types.h"
extern int hero_play_sound(int, int);
extern void func_L01_004FC518_005010B8(s32, s32);
extern void func_L01_004FC518_005010B8(s32 a0, s32 a1);

/* localdecomp:start func_L01_005010B8 */
extern s32 D_L01_001DFBC0_005010B8; /* the frame counter */
extern f32 coll_hit_point_us_l01[]; /* the last probe's hit point */
extern void func_L01_004EB918_005010B8(Vec4f *from, Vec4f *to, s32 a2, f32 length, f32 height);
extern s32 coll_line_us(void *, void *, s32, s32, s32);
extern s32 collision_hit_material_us(void);
extern s32 hero_play_sound(s32 a0, s32 a1);
extern s32 func_L01_004FC518_005010B8_005003D0(s32, s32);

/* from rac2-decomp's func_L00_002C8E10 */
/*
 * Puts a hero in water into surface idle (54), or surfaces one rising under it; every 16 frames, a
 * hero over ground he can't stand on under the water sinks (51).
 */
s32 hero_enter_water_us(void) {
    s32 gets_in;
    f32 slack;
    Vec4f from;
    Vec4f to;
    f32 length;

    if (hero_us.state == 121 || hero_us.state == 108) {
        return 0;
    }
    gets_in = 0;
    if (hero_us.in_puddle != 0) {
        if (hero_us.state_type == 17) {
            /* under water: surfaces rising within 0.4 u of the top */
            if (hero_us.substate != 1 && hero_us.vel.z > 0.0f &&
                hero_us.water_height - 0.4f < hero_us.pos.z) {
                gets_in = 1;
            }
        } else if (hero_us.state_type != 18 && hero_us.state_type != 3) {
            /* 0.2 u of slack, or this frame's fall and 0.07 u */
            slack = 0.2f;
            if (slack < __builtin_fabsf(hero_us.intended_vel.z) + 0.07f) {
                slack = __builtin_fabsf(hero_us.intended_vel.z) + 0.07f;
            }
            /* falling with his feet about 0.45 u under in water over 0.8 u deep */
            if (__builtin_fabsf(hero_us.water_height - (hero_us.pos.z + 0.45f)) < slack &&
                (hero_us.state_type != 4 || hero_us.past_jump_apex != 0) &&
                hero_us.water_depth > 0.8f && hero_us.vel.z < 0.0f) {
                gets_in = 1;
            }
            /* or more than 0.8 u under */
            if (hero_us.pos.z < hero_us.water_height - 0.8f &&
                (hero_us.state_type != 4 || hero_us.past_jump_apex != 0)) {
                gets_in = 1;
            }
        }
    }
    /* a clamp whose result nothing reads (rac2's func_L00_002C8E10 has it too, with a call) */
    slack = 0.27f;
    if (slack < __builtin_fabsf(hero_us.intended_vel.z) + 0.07f) {
        slack = __builtin_fabsf(hero_us.intended_vel.z) + 0.07f;
    }
    /* a water jump back down, 0.7 u under */
    if (hero_us.state == 18 && hero_us.past_jump_apex != 0 &&
        hero_us.pos.z < hero_us.water_height - 0.7f) {
        gets_in = 1;
    }
    if (hero_us.state_type != 17 && hero_us.state_type != 18 &&
        hero_us.state_type != 7 && hero_us.state != 18 &&
        (D_L01_001DFBC0_005010B8 & 0xF) == 0) {
        length = 4.0f;
        if (D_L01_001DFBC0_005010B8 % 63 == 0) {
            length = 16.0f;
        }
        func_L01_004EB918_005010B8(&from, &to, 0, length, 1.3f);
        if (coll_line_us(&from, &to, 2, (s32)hero_us.body_moby, 0) != 0 && collision_hit_material_us() == 0) {
            from.z = coll_hit_point_us_l01[2] - 0.01f;
            if (coll_line_us(&from, &to, 2, (s32)hero_us.body_moby, 0) == 0) {
                if (hero_us.state_type == 20 || hero_us.health == 0) {
                    func_L01_004FC518_005010B8(108, 1);
                } else {
                    func_L01_004FC518_005010B8(51, 1);
                }
                return 1;
            }
        }
    }
    if (gets_in != 0) {
        if (hero_us.state_type == 20 || hero_us.health == 0) {
            if (((s32 (*)(s32, s32))func_L01_004FC518_005010B8_005003D0)(108, 3) != 0) {
                (*(HeroWaterEntryView *)&(*(struct Hero *)&hero_us)).drown_counter = 70;
            }
        } else {
            func_L01_004FC518_005010B8(54, 1);
        }
        hero_play_sound(3, 0);
    }
    return gets_in;
}
/* localdecomp:end func_L01_005010B8 */
