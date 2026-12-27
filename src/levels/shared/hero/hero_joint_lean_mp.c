#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/mp_hero.h"
#include "structs/hero_types.h"

/* localdecomp:start func_L39_00633CF8 */
#include "vu0.h"

extern u8 hero_value_decode_table[];
extern s32 pad_pressed_within(s32, s32, s32, s32);
extern s32 hero_held_item_mp(void *);
extern f32 hero_local_heading_mp(void *, void *, s32);
extern f32 angle_sub(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 fast_sin(f32);
extern f32 fast_cos(f32);
extern f32 approach_float(f32 *, f32, f32);
extern void hero_root_spring_set_gains_mp(struct MpHero *, f32, f32);
extern void hero_waist_spring_set_gains_mp(struct MpHero *, f32, f32);
extern void hero_chest_spring_set_gains_mp(struct MpHero *, f32, f32);
extern void hero_neck_spring_set_gains_mp(struct MpHero *, f32, f32);

/* reads an obfuscated 32-bit state stored as an index byte at q */
static __inline__ s32 get_state_00633CF8(u8 *handle) {
    HeroValueDecodeBuffer buf;
    u8 *out;
    s32 offset;
    s32 start;
    s32 index;
    s32 i;
    long t;

    t = *handle;
    if (t == 0) {
        return 0;
    }
    index = *handle;
    offset = index + 1;
    start = ((s32)handle - index) & 7;
    out = buf.b;
    for (i = 0; i < 40; i += 5) {
        *out++ = hero_value_decode_table[offset + ((start + i) & 7) * 255];
    }
    buf.w[0] ^= (u32)handle;
    buf.w[1] ^= buf.w[0];
    return buf.w[1];
}

/* reads an obfuscated 8-bit flag stored as an index byte at q */
static __inline__ s32 get_flag_00633CF8(u8 *handle) {
    HeroValueDecodeBuffer buf;
    u8 *out;
    s32 offset;
    s32 start;
    s32 index;
    s32 i;
    u32 word0;
    u32 word1;
    long t;

    t = *handle;
    if (t == 0) {
        return 0;
    }
    index = *handle;
    offset = index + 1;
    start = ((s32)handle - index) & 7;
    out = buf.b;
    for (i = 0; i < 24; i += 3) {
        *out++ = hero_value_decode_table[offset + ((start + i) & 7) * 255];
    }
    word0 = buf.w[0] ^ (u32)handle;
    word1 = buf.w[1] ^ word0;
    buf.w[0] = word0;
    buf.w[1] = (word1 >> 16) / (((word1 ^ (word1 >> 16)) << 16) + 1);
    return buf.b[4];
}

/* Sets the lean and twist targets of four of the hero's body joints according to his state: from
   the turn rate, the stick and the vertical speed. While strafing with the stick pushed it only
   sets an aim twist. */
void hero_joint_lean_mp(struct MpHero *ratchet) {
    f32 turn_rate;
    f32 lean;
    f32 twist;
    f32 lean_amount;
    f32 f;
    f32 f2;
    f32 f3;
    f32 f4;
    f32 f5;
    f32 speed_factor;
    f32 stick_angle;
    f32 fall_tilt;
    s32 set_first;
    s32 set_second;

    if (ratchet->lockon_strafing != 0 ||
        (ratchet->look_cam_mode == 1 && pad_pressed_within(0x28, 2, 0, (s32)ratchet->pad) != 0 &&
        hero_held_item_mp(ratchet) != 0xA)) {
        if ((get_state_00633CF8(&ratchet->state) ^ 0x10) != 0 && ratchet->stick_mag > 0.15f) {
            if ((get_state_00633CF8(&ratchet->state) ^ 0xB) != 0 && ratchet->lockon_strafe_back == 0) {
                f32 g;
                ratchet->unk_804 = 0.053280003f;
                ratchet->unk_808 = 0.38880002f;
                ratchet->unk_8B4 = 0.036000002f;
                ratchet->unk_8B8 = 0.38880002f;
                if (ratchet->gravity_mode != 0) {
                    g = hero_local_heading_mp(ratchet, &ratchet->flip_move_dir2, 0);
                } else {
                    g = angle_sub(ratchet->lockon_strafe_heading, ratchet->rotation.z);
                }
                ratchet->unk_7C8 = g;
                ratchet->unk_878 = -g;
                return;
            }
        }
    }
    if ((get_state_00633CF8(&ratchet->state) ^ 2) == 0) {
        hero_root_spring_set_gains_mp(ratchet, 0.04f, 0.2f);
        hero_waist_spring_set_gains_mp(ratchet, 0.04f, 0.2f);
        hero_chest_spring_set_gains_mp(ratchet, 0.04f, 0.2f);
        hero_neck_spring_set_gains_mp(ratchet, 0.02f, 0.2f);
        if ((get_state_00633CF8(ratchet->substate) ^ 1) == 0) {
            f = ratchet->yaw_rate * 17.0f;
            if (f > 1.4f) {
                f = 1.4f;
            } else if (f < -1.4f) {
                f = -1.4f;
            }
            if (fabs_asm(ratchet->yaw_error) * 3.0f < f) {
                f = fabs_asm(ratchet->yaw_error) * 3.0f;
            } else if (f < -fabs_asm(ratchet->yaw_error) * 3.0f) {
                f = -fabs_asm(ratchet->yaw_error) * 3.0f;
            }
            if (ratchet->skid != 0) {
                if (f > 1.1f) {
                    f = 1.1f;
                } else if (f < -1.1f) {
                    f = -1.1f;
                }
                hero_waist_spring_set_gains_mp(ratchet, 0.0792f, 0.43200004f);
                hero_neck_spring_set_gains_mp(ratchet, 0.10080001f, 0.43200004f);
                if (fabs_asm(ratchet->yaw_error) < f) {
                    f = fabs_asm(ratchet->yaw_error);
                } else if (f < -fabs_asm(ratchet->yaw_error)) {
                    f = -fabs_asm(ratchet->yaw_error);
                }
            }
            lean = -f * 0.11f;
            ratchet->lean = lean;
            if (ratchet->skid != 0) {
                ratchet->lean = lean * 0.25f;
            }
            speed_factor = ratchet->flat_speed / 0.11400001f;
            if (speed_factor > 1.0f) {
                speed_factor = 1.0f;
            }
            if (speed_factor < 0.0f) {
                speed_factor = 0.0f;
            }
            ratchet->lean = ratchet->lean * speed_factor;
            ratchet->unk_878 = f * 0.31f;
            if (ratchet->skid != 0) {
                ratchet->unk_878 = 0.0f;
            }
            twist = f * -0.15f;
            ratchet->unk_9D4 = fabs_asm(f) * -0.15f;
            ratchet->unk_9D8 = f * 0.7f;
            ratchet->unk_9D0 = fabs_asm(f) * 0.16f;
            ratchet->twist = twist;
        } else {
            turn_rate = ratchet->yaw_error;
            if (ratchet->stick_mag < 0.8f && ratchet->state_timer < 0x21) {
                approach_float(&turn_rate, 0.0f, (f32)(0x21 - ratchet->state_timer) * 0.08726646f);
            }
            f2 = turn_rate * 0.5f;
            if (f2 > 0.8f) {
                f2 = 0.8f;
            } else if (f2 < -0.8f) {
                f2 = -0.8f;
            }
            f2 = f2 * fabs_asm(f2) * 1.25f;
            ratchet->unk_878 = f2;
            ratchet->unk_9D8 = f2;
            ratchet->unk_9D4 = fabs_asm(f2) * 0.25f;
        }
    } else {
        if ((get_state_00633CF8(&ratchet->state) ^ 8) == 0) {
            hero_root_spring_set_gains_mp(ratchet, 0.008f, 0.08f);
            hero_waist_spring_set_gains_mp(ratchet, 0.015f, 0.08f);
            hero_chest_spring_set_gains_mp(ratchet, 0.015f, 0.08f);
            hero_neck_spring_set_gains_mp(ratchet, 0.008f, 0.1f);
            f3 = ratchet->yaw_error * 1.6f;
            if (f3 > 1.25f) {
                f3 = 1.25f;
            } else if (f3 < -1.25f) {
                f3 = -1.25f;
            }
            ratchet->lean = -f3 * 0.52f;
            if (ratchet->lean > 0.28f) {
                ratchet->lean = 0.28f;
            } else if (ratchet->lean < -0.28f) {
                ratchet->lean = -0.28f;
            }
            ratchet->unk_9D8 = f3 * 1.2f;
            ratchet->unk_878 = f3 * 0.58f;
            ratchet->twist = f3 * -0.28f;
            if (ratchet->unk_9D8 > 0.6f) {
                ratchet->unk_9D8 = 0.6f;
            } else if (ratchet->unk_9D8 < -0.6f) {
                ratchet->unk_9D8 = -0.6f;
            }
            ratchet->unk_9D4 = fabs_asm(f3) * 0.2f;
            if (ratchet->unk_9D4 > 0.2f) {
                ratchet->unk_9D4 = 0.2f;
            } else if (ratchet->unk_9D4 < -0.2f) {
                ratchet->unk_9D4 = -0.2f;
            }
            ratchet->unk_9D0 = fabs_asm(f3) * 0.16f;
        } else {
            if ((get_state_00633CF8(&ratchet->state) ^ 0x84) == 0) {
                hero_root_spring_set_gains_mp(ratchet, 0.017f, 0.33f);
                hero_waist_spring_set_gains_mp(ratchet, 0.015f, 0.25f);
                hero_chest_spring_set_gains_mp(ratchet, 0.015f, 0.25f);
                hero_neck_spring_set_gains_mp(ratchet, 0.008f, 0.25f);
                f4 = ratchet->yaw_error * 0.7f;
                if (f4 > 1.2f) {
                    f4 = 1.2f;
                } else if (f4 < -1.2f) {
                    f4 = -1.2f;
                }
                ratchet->lean = -f4 * 0.52f;
                if (ratchet->lean > 0.28f) {
                    ratchet->lean = 0.28f;
                } else if (ratchet->lean < -0.28f) {
                    ratchet->lean = -0.28f;
                }
                ratchet->unk_9D8 = f4 * 1.2f;
                ratchet->unk_878 = f4 * 0.58f;
                ratchet->twist = f4 * -0.28f;
                if (ratchet->unk_9D8 > 0.6f) {
                    ratchet->unk_9D8 = 0.6f;
                } else if (ratchet->unk_9D8 < -0.6f) {
                    ratchet->unk_9D8 = -0.6f;
                }
                ratchet->unk_9D0 = fabs_asm(f4) * 0.16f;
                ratchet->unk_7C4 = angle_add(ratchet->unk_7C4, -0.12217305f);
                if (ratchet->stick_mag > 0.1f) {
                    stick_angle = angle_sub(ratchet->move_yaw, ratchet->rotation.z);
                    lean_amount = ratchet->stick_mag * 0.61086524f;
                    ratchet->lean = -fast_sin(stick_angle) * lean_amount;
                    ratchet->unk_7C4 = angle_add(ratchet->unk_7C4, fast_cos(stick_angle) * lean_amount);
                    if (ratchet->lean > 0.47123888f) {
                        ratchet->lean = 0.47123888f;
                    } else if (ratchet->lean < -0.47123888f) {
                        ratchet->lean = -0.47123888f;
                    }
                    if (ratchet->unk_7C4 > 0.47123888f) {
                        ratchet->unk_7C4 = 0.47123888f;
                    } else if (ratchet->unk_7C4 < -0.47123888f) {
                        ratchet->unk_7C4 = -0.47123888f;
                    }
                }
                ratchet->unk_D84 = 0.025f;
                ratchet->unk_D88 = 0.37f;
                ratchet->unk_E34 = 0.025f;
                ratchet->unk_E38 = 0.37f;
                set_first = 1;
                set_second = 1;
                if ((get_flag_00633CF8(ratchet->unk_1A17) ^ 1) == 0) {
                    set_second = 0;
                } else if ((get_flag_00633CF8(ratchet->unk_1A17) ^ 2) == 0) {
                    set_first = 0;
                    set_second = 0;
                }
                fall_tilt = angle_add(ratchet->outside_push.z * 5.0f, 0.29670596f);
                if (set_first != 0) {
                    ratchet->unk_D40 = -fall_tilt;
                    ratchet->unk_D48 = -0.34906584f;
                    if (ratchet->unk_D40 > 0.61086524f) {
                        ratchet->unk_D40 = 0.61086524f;
                    } else if (ratchet->unk_D40 < -0.61086524f) {
                        ratchet->unk_D40 = -0.61086524f;
                    }
                }
                if (set_second != 0) {
                    ratchet->fall_tilt = fall_tilt;
                    ratchet->unk_DF8 = 0.34906584f;
                    if (ratchet->fall_tilt > 0.61086524f) {
                        ratchet->fall_tilt = 0.61086524f;
                    } else if (ratchet->fall_tilt < -0.61086524f) {
                        ratchet->fall_tilt = -0.61086524f;
                    }
                }
                ratchet->unk_9D4 = -ratchet->outside_push.z * 7.7f;
                if (ratchet->unk_9D4 > 0.6457718f) {
                    ratchet->unk_9D4 = 0.6457718f;
                } else if (ratchet->unk_9D4 < -0.6457718f) {
                    ratchet->unk_9D4 = -0.6457718f;
                }
            } else {
                if ((get_state_00633CF8(ratchet->state_type) ^ 2) == 0 || (get_state_00633CF8(ratchet->state_type) ^ 4) == 0) {
                    hero_root_spring_set_gains_mp(ratchet, 0.04f, 0.2f);
                    hero_waist_spring_set_gains_mp(ratchet, 0.04f, 0.2f);
                    hero_chest_spring_set_gains_mp(ratchet, 0.04f, 0.2f);
                    hero_neck_spring_set_gains_mp(ratchet, 0.02f, 0.2f);
                    f5 = ratchet->yaw_error;
                    if (f5 > 1.4f) {
                        f5 = 1.4f;
                    } else if (f5 < -1.4f) {
                        f5 = -1.4f;
                    }
                    ratchet->unk_878 = f5 * 0.29f;
                    ratchet->twist = f5 * -0.27f;
                    ratchet->unk_9D8 = f5 * 0.87f;
                }
            }
        }
    }
}
/* localdecomp:end func_L39_00633CF8 */
