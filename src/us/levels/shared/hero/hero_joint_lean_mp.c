#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/mp_hero.h"
#include "structs/hero_types.h"

/* localdecomp:start func_L39_006314B0 */
#include "vu0.h"

extern u8 hero_value_decode_table_us[];
extern s32 pad_pressed_within(s32, s32, s32, s32);
extern s32 hero_held_item_mp(void *);
extern f32 hero_local_heading_mp(void *, void *, s32);
extern f32 angle_sub_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern f32 fast_sin_us(f32);
extern f32 fast_cos_us(f32);
extern f32 approach_float_us(f32 *, f32, f32);
extern void hero_root_spring_set_gains_mp(struct MpHero *, f32, f32);
extern void hero_waist_spring_set_gains_mp(struct MpHero *, f32, f32);
extern void hero_chest_spring_set_gains_mp(struct MpHero *, f32, f32);
extern void hero_neck_spring_set_gains_mp(struct MpHero *, f32, f32);

/* reads an obfuscated 32-bit state stored as an index byte at q */
static __inline__ s32 get_state_00633CF8(u8 *q) {
    HeroValueDecodeBuffer buf;
    u8 *b;
    s32 m;
    s32 k;
    s32 n;
    s32 i;
    long t;

    t = *q;
    if (t == 0) {
        return 0;
    }
    n = *q;
    m = n + 1;
    k = ((s32)q - n) & 7;
    b = buf.b;
    for (i = 0; i < 40; i += 5) {
        *b++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
    }
    buf.w[0] ^= (u32)q;
    buf.w[1] ^= buf.w[0];
    return buf.w[1];
}

/* reads an obfuscated 8-bit flag stored as an index byte at q */
static __inline__ s32 get_flag_00633CF8(u8 *q) {
    HeroValueDecodeBuffer buf;
    u8 *b;
    s32 m;
    s32 k;
    s32 n;
    s32 i;
    u32 a;
    u32 c;
    long t;

    t = *q;
    if (t == 0) {
        return 0;
    }
    n = *q;
    m = n + 1;
    k = ((s32)q - n) & 7;
    b = buf.b;
    for (i = 0; i < 24; i += 3) {
        *b++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)q;
    c = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = (c >> 16) / (((c ^ (c >> 16)) << 16) + 1);
    return buf.b[4];
}

/* Sets the lean and twist targets of four of the hero's body joints according to his state: from
   the turn rate, the stick and the vertical speed. While strafing with the stick pushed it only
   sets an aim twist. */
void hero_joint_lean_mp_us(struct MpHero *o) {
    f32 v;
    f32 d1;
    f32 g1;
    f32 d3;
    f32 f;
    f32 f2;
    f32 f3;
    f32 f4;
    f32 f5;
    f32 e1;
    f32 e2;
    f32 e3;
    s32 a;
    s32 c;

    if (o->lockon_strafing != 0 ||
        (o->look_cam_mode == 1 && pad_pressed_within(0x28, 2, 0, (s32)o->pad) != 0 &&
        hero_held_item_mp(o) != 0xA)) {
        if ((get_state_00633CF8(&o->state) ^ 0x10) != 0 && o->stick_mag > 0.15f) {
            if ((get_state_00633CF8(&o->state) ^ 0xB) != 0 && o->lockon_strafe_back == 0) {
                f32 g;
                o->unk_804 = 0.037f;
                o->unk_808 = 0.27f;
                o->unk_8B4 = 0.025f;
                o->unk_8B8 = 0.27f;
                if (o->gravity_mode != 0) {
                    g = hero_local_heading_mp(o, &o->flip_move_dir2, 0);
                } else {
                    g = angle_sub_us(o->lockon_strafe_heading, o->rotation.z);
                }
                o->unk_7C8 = g;
                o->unk_878 = -g;
                return;
            }
        }
    }
    if ((get_state_00633CF8(&o->state) ^ 2) == 0) {
        hero_root_spring_set_gains_mp(o, 0.04f, 0.2f);
        hero_waist_spring_set_gains_mp(o, 0.04f, 0.2f);
        hero_chest_spring_set_gains_mp(o, 0.04f, 0.2f);
        hero_neck_spring_set_gains_mp(o, 0.02f, 0.2f);
        if ((get_state_00633CF8(o->substate) ^ 1) == 0) {
            f = o->yaw_rate * 17.0f;
            if (f > 1.4f) {
                f = 1.4f;
            } else if (f < -1.4f) {
                f = -1.4f;
            }
            if (fabs_asm(o->yaw_error) * 3.0f < f) {
                f = fabs_asm(o->yaw_error) * 3.0f;
            } else if (f < -fabs_asm(o->yaw_error) * 3.0f) {
                f = -fabs_asm(o->yaw_error) * 3.0f;
            }
            if (o->skid != 0) {
                if (f > 1.1f) {
                    f = 1.1f;
                } else if (f < -1.1f) {
                    f = -1.1f;
                }
                hero_waist_spring_set_gains_mp(o, 0.055f, 0.3f);
                hero_neck_spring_set_gains_mp(o, 0.07f, 0.3f);
                if (fabs_asm(o->yaw_error) < f) {
                    f = fabs_asm(o->yaw_error);
                } else if (f < -fabs_asm(o->yaw_error)) {
                    f = -fabs_asm(o->yaw_error);
                }
            }
            d1 = -f * 0.11f;
            o->lean = d1;
            if (o->skid != 0) {
                o->lean = d1 * 0.25f;
            }
            e1 = o->flat_speed / 0.095f;
            if (e1 > 1.0f) {
                e1 = 1.0f;
            }
            if (e1 < 0.0f) {
                e1 = 0.0f;
            }
            o->lean = o->lean * e1;
            o->unk_878 = f * 0.31f;
            if (o->skid != 0) {
                o->unk_878 = 0.0f;
            }
            g1 = f * -0.15f;
            o->unk_9D4 = fabs_asm(f) * -0.15f;
            o->unk_9D8 = f * 0.7f;
            o->unk_9D0 = fabs_asm(f) * 0.16f;
            o->twist = g1;
        } else {
            v = o->yaw_error;
            if (o->stick_mag < 0.8f && o->state_timer < 0x28) {
                approach_float_us(&v, 0.0f, (f32)(0x28 - o->state_timer) * DEG_TO_RAD(5.0f));
            }
            f2 = v * 0.5f;
            if (f2 > 0.8f) {
                f2 = 0.8f;
            } else if (f2 < -0.8f) {
                f2 = -0.8f;
            }
            f2 = f2 * fabs_asm(f2) * 1.25f;
            o->unk_878 = f2;
            o->unk_9D8 = f2;
            o->unk_9D4 = fabs_asm(f2) * 0.25f;
        }
    } else {
        if ((get_state_00633CF8(&o->state) ^ 8) == 0) {
            hero_root_spring_set_gains_mp(o, 0.008f, 0.08f);
            hero_waist_spring_set_gains_mp(o, 0.015f, 0.08f);
            hero_chest_spring_set_gains_mp(o, 0.015f, 0.08f);
            hero_neck_spring_set_gains_mp(o, 0.008f, 0.1f);
            f3 = o->yaw_error * 1.6f;
            if (f3 > 1.25f) {
                f3 = 1.25f;
            } else if (f3 < -1.25f) {
                f3 = -1.25f;
            }
            o->lean = -f3 * 0.52f;
            if (o->lean > 0.28f) {
                o->lean = 0.28f;
            } else if (o->lean < -0.28f) {
                o->lean = -0.28f;
            }
            o->unk_9D8 = f3 * 1.2f;
            o->unk_878 = f3 * 0.58f;
            o->twist = f3 * -0.28f;
            if (o->unk_9D8 > 0.6f) {
                o->unk_9D8 = 0.6f;
            } else if (o->unk_9D8 < -0.6f) {
                o->unk_9D8 = -0.6f;
            }
            o->unk_9D4 = fabs_asm(f3) * 0.2f;
            if (o->unk_9D4 > 0.2f) {
                o->unk_9D4 = 0.2f;
            } else if (o->unk_9D4 < -0.2f) {
                o->unk_9D4 = -0.2f;
            }
            o->unk_9D0 = fabs_asm(f3) * 0.16f;
        } else {
            if ((get_state_00633CF8(&o->state) ^ 0x84) == 0) {
                hero_root_spring_set_gains_mp(o, 0.017f, 0.33f);
                hero_waist_spring_set_gains_mp(o, 0.015f, 0.25f);
                hero_chest_spring_set_gains_mp(o, 0.015f, 0.25f);
                hero_neck_spring_set_gains_mp(o, 0.008f, 0.25f);
                f4 = o->yaw_error * 0.7f;
                if (f4 > 1.2f) {
                    f4 = 1.2f;
                } else if (f4 < -1.2f) {
                    f4 = -1.2f;
                }
                o->lean = -f4 * 0.52f;
                if (o->lean > 0.28f) {
                    o->lean = 0.28f;
                } else if (o->lean < -0.28f) {
                    o->lean = -0.28f;
                }
                o->unk_9D8 = f4 * 1.2f;
                o->unk_878 = f4 * 0.58f;
                o->twist = f4 * -0.28f;
                if (o->unk_9D8 > 0.6f) {
                    o->unk_9D8 = 0.6f;
                } else if (o->unk_9D8 < -0.6f) {
                    o->unk_9D8 = -0.6f;
                }
                o->unk_9D0 = fabs_asm(f4) * 0.16f;
                o->unk_7C4 = angle_add_us(o->unk_7C4, -DEG_TO_RAD(7.0f));
                if (o->stick_mag > 0.1f) {
                    e2 = angle_sub_us(o->move_yaw, o->rotation.z);
                    d3 = o->stick_mag * DEG_TO_RAD(35.0f);
                    o->lean = -fast_sin_us(e2) * d3;
                    o->unk_7C4 = angle_add_us(o->unk_7C4, fast_cos_us(e2) * d3);
                    if (o->lean > DEG_TO_RAD(27.0f)) {
                        o->lean = DEG_TO_RAD(27.0f);
                    } else if (o->lean < -DEG_TO_RAD(27.0f)) {
                        o->lean = -DEG_TO_RAD(27.0f);
                    }
                    if (o->unk_7C4 > DEG_TO_RAD(27.0f)) {
                        o->unk_7C4 = DEG_TO_RAD(27.0f);
                    } else if (o->unk_7C4 < -DEG_TO_RAD(27.0f)) {
                        o->unk_7C4 = -DEG_TO_RAD(27.0f);
                    }
                }
                o->unk_D84 = 0.025f;
                o->unk_D88 = 0.37f;
                o->unk_E34 = 0.025f;
                o->unk_E38 = 0.37f;
                a = 1;
                c = 1;
                if ((get_flag_00633CF8(o->unk_1A17) ^ 1) == 0) {
                    c = 0;
                } else if ((get_flag_00633CF8(o->unk_1A17) ^ 2) == 0) {
                    a = 0;
                    c = 0;
                }
                e3 = angle_add_us(o->outside_push.z * 5.0f, DEG_TO_RAD(17.0f));
                if (a != 0) {
                    o->unk_D40 = -e3;
                    o->unk_D48 = -DEG_TO_RAD(20.0f);
                    if (o->unk_D40 > DEG_TO_RAD(35.0f)) {
                        o->unk_D40 = DEG_TO_RAD(35.0f);
                    } else if (o->unk_D40 < -DEG_TO_RAD(35.0f)) {
                        o->unk_D40 = -DEG_TO_RAD(35.0f);
                    }
                }
                if (c != 0) {
                    o->fall_tilt = e3;
                    o->unk_DF8 = DEG_TO_RAD(20.0f);
                    if (o->fall_tilt > DEG_TO_RAD(35.0f)) {
                        o->fall_tilt = DEG_TO_RAD(35.0f);
                    } else if (o->fall_tilt < -DEG_TO_RAD(35.0f)) {
                        o->fall_tilt = -DEG_TO_RAD(35.0f);
                    }
                }
                o->unk_9D4 = -o->outside_push.z * 7.7f;
                if (o->unk_9D4 > DEG_TO_RAD(37.0f)) {
                    o->unk_9D4 = DEG_TO_RAD(37.0f);
                } else if (o->unk_9D4 < -DEG_TO_RAD(37.0f)) {
                    o->unk_9D4 = -DEG_TO_RAD(37.0f);
                }
            } else {
                if ((get_state_00633CF8(o->state_type) ^ 2) == 0 || (get_state_00633CF8(o->state_type) ^ 4) == 0) {
                    hero_root_spring_set_gains_mp(o, 0.04f, 0.2f);
                    hero_waist_spring_set_gains_mp(o, 0.04f, 0.2f);
                    hero_chest_spring_set_gains_mp(o, 0.04f, 0.2f);
                    hero_neck_spring_set_gains_mp(o, 0.02f, 0.2f);
                    f5 = o->yaw_error;
                    if (f5 > 1.4f) {
                        f5 = 1.4f;
                    } else if (f5 < -1.4f) {
                        f5 = -1.4f;
                    }
                    o->unk_878 = f5 * 0.29f;
                    o->twist = f5 * -0.27f;
                    o->unk_9D8 = f5 * 0.87f;
                }
            }
        }
    }
}
/* localdecomp:end func_L39_006314B0 */
