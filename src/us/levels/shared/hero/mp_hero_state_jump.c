#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_0064C7E0 (src/levels/shared/L40_0051E8E0.c) */
typedef int q128_51E8E0 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } V4_51E8E0;

/* localdecomp:start func_L39_00649F38 */
extern u8 hero_value_decode_table_us[];
extern s32 coll_query_moby_list_us[];

extern s32 hero_anim_passed_frame_mp(f32, u8 *);
extern void hero_play_sound_mp(u8 *, s32, s32);
extern void hero_stick_move_mp(f32, u8 *, s32);
extern void hero_turn_towards_mp_us(f32, f32, f32, u8 *, s32);
extern s32 pad_pressed_within(s32, s32, s32, s32);
extern s32 hero_held_item_mp(u8 *);
extern void hero_set_velocity_mp(f32, u8 *);
extern void hero_approach_speed_mp(f32, f32, u8 *);
extern void hero_decay_momentum_mp(f32, u8 *);
extern void func_L31_004F0040_00649F38(f32, f32, u8 *);
extern void hero_add_forward_mp(f32, u8 *, void *, void *);
extern void hero_add_up_mp(f32, u8 *, void *, void *);
extern s32 func_003CE740(void *, void *, s32, s32, s32);
extern f32 hero_up_component_mp(u8 *, void *);
extern void update_moby_transform_history(u8 *, s32);
extern void hero_point_local_mp(f32, f32, f32, u8 *, void *, s32);
extern s32 func_003CF790(f32, void *, s32, s32, s32);
extern void func_003886E8(void *, void *, f32);
extern s32 moby_is_class_type_9_mp(s32);
extern void damage_queue_add(s32, s32, s32, void *, void *, f32);
extern void func_L39_0062C118(u8 *);
extern void func_L30_004EC258_00649F38(u8 *);
extern void func_L39_0062C710(u8 *);
extern void hero_joint_lean_mp(u8 *);

static inline u32 dec_51E8E0(u8 *p) {
    u32 x;
    if (*p == 0) {
        x = 0;
    } else {
        u32 buf[2];
        u8 *b;
        s32 i;
        s32 n = *p;
        s32 m = n + 1;
        s32 k = ((s32)p - n) & 7;
        b = (u8 *)buf;
        for (i = 0; i < 40; i += 5) {
            *b++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
        }
        buf[0] ^= (u32)p;
        buf[1] ^= buf[0];
        x = buf[1];
    }
    return x;
}

#define F32(p, o) (*(f32 *)((p) + (o)))
#define S32(p, o) (*(s32 *)((p) + (o)))
#define S16(p, o) (*(s16 *)((p) + (o)))
#define U8(p, o) (*(u8 *)((p) + (o)))

void mp_hero_state_jump_us(u8 *g) {
    if ((dec_51E8E0(g + 0x19E4) ^ 0x1B) == 0 && S16(g, 0x2480) == 0 && S32(g, 0x568) == 3 && hero_anim_passed_frame_mp(10.0f, g) != 0) {
        hero_play_sound_mp(g, 4, 0);
    }
    if (S16(g, 0x1538) != 0 && U8(g, 0x372) != 0) {
        F32(g, 0xFB0) = F32(g, 0xFB4);
    } else {
        if (U8(g, 0x14AC) != 0) {
            hero_stick_move_mp(0.120833337307f, g, 0);
        }
        hero_stick_move_mp(F32(g, 0x14B4), g, 0);
    }
    if (S32(g, 0x2F0) == S16(g, 0x14BC)) {
        *(q128_51E8E0 *)(g + 0x1470) = *(q128_51E8E0 *)(g + 0xA0);
    }
    if (U8(g, 0x14AC) != 0 || (S32(g, 0x2F0) < S16(g, 0x14BC) && (dec_51E8E0(g + 0x19E4) ^ 0xB) != 0 && (dec_51E8E0(g + 0x19E4) ^ 0x10) != 0 &&
                            (dec_51E8E0(g + 0x19E4) ^ 0xC) != 0 && (dec_51E8E0(g + 0x19E4) ^ 0x11) != 0 && (dec_51E8E0(g + 0x19E4) ^ 0x1B) != 0)) {
        f32 save;
        hero_turn_towards_mp_us(0.0149999996647f, 0.20000000298f, 0.250163882971f, g, 0);
        save = F32(g, 0xFB4);
        if (U8(g, 0x14AC) >= 2) {
            F32(g, 0xFB4) = save * 0.4f;
        }
        if ((S16(g, 0x3E4) != 0 || (S32(g, 0x1310) == 1 && pad_pressed_within(0x28, 2, 0, S32(g, 0x2534)) != 0 && hero_held_item_mp(g) != 0xA)) &&
            (dec_51E8E0(g + 0x19E4) ^ 0x10) != 0) {
            hero_set_velocity_mp(F32(g, 0x3E8), g);
        } else {
            hero_set_velocity_mp(99999.0f, g);
        }
        F32(g, 0xFB4) = save;
        if (U8(g, 0x14AC) != 1) {
            hero_approach_speed_mp(F32(g, 0x1510), F32(g, 0x1514), g);
        }
        if (U8(g, 0x14AC) != 0) {
            if (*(s32 *)(*(u8 **)(g + 0x2534) + 0x1D4) != 0 && S16(g, 0x2DA) != 0) {
                F32(g, 0xFB4) = 0.0f;
            }
            if (U8(g, 0x14AC) != 0) {
                hero_decay_momentum_mp(F32(g, 0x1514), g);
            }
        }
        func_L31_004F0040_00649F38(0.5f, 0.0333333350718f, g);
        if ((dec_51E8E0(g + 0x19E4) ^ 9) == 0) {
            s32 t = S32(g, 0x2F0);
            if (t < S16(g, 0x14BC) + 4) {
                hero_add_forward_mp((f32)t * 0.00444444455206f, g, g + 0x120, g + 0x120);
            }
        }
        if ((dec_51E8E0(g + 0x19E4) ^ 0xA) == 0) {
            s32 t = S32(g, 0x2F0);
            if (t < 0x22) {
                hero_add_forward_mp((f32)t * 0.0147222224623f, g, g + 0x120, g + 0x120);
            }
        }
        if (S32(g, 0x2F0) < 10 && F32(g, 0x2468) > 0.2f) {
            V4_51E8E0 a;
            V4_51E8E0 b;
            *(q128_51E8E0 *)&a = *(q128_51E8E0 *)(g + 0xA0);
            hero_add_up_mp(0.5f, g, &a, &a);
            hero_add_forward_mp(0.95f, g, &b, &a);
            if (func_003CE740(&a, &b, 4, S32(g, 0x2524), 0) != 0) {
                S16(g, 0x1534) = 1;
            }
        }
    } else {
        func_L39_0062C710(g);
    }
    if (F32(g, 0x2A8) > F32(g, 0x14A0)) {
        F32(g, 0x14A0) = F32(g, 0x14A0) + 0.100000008941f;
        if (F32(g, 0x14A0) > F32(g, 0x2A8)) {
            F32(g, 0x14A0) = F32(g, 0x2A8);
        }
    }
    if (F32(g, 0xA8) < F32(g, 0x14A0)) {
        F32(g, 0x14A0) = F32(g, 0xA8);
    }
    if (S16(g, 0x14BC) < S32(g, 0x2F0) && hero_up_component_mp(g, g + 0x120) < 0.001f && (U8(g, 0x14AD) == 0 || S32(g, 0x2F0) > S32(g, 0x1444))) {
        if ((dec_51E8E0(g + 0x19E4) ^ 0xE) != 0 || S32(g, 0x2F0) >= 0x12) {
            U8(g, 0x14AE) = 1;
            if (F32(g, 0x1468) != 0.0f) {
                F32(g, 0x1530) = F32(g, 0x1468);
            }
        }
    }
    hero_joint_lean_mp(g);
    if (U8(g, 0x1A14) == 0 || S32(g, 0x1310) != 2) {
        if ((dec_51E8E0(g + 0x19E4) ^ 0x10) == 0 || (dec_51E8E0(g + 0x19E4) ^ 0xD) == 0) {
            update_moby_transform_history(g + 0x1630, S32(g, 0x2F0) < 0xD ? 0 : 2);
        }
    }
    if (U8(g, 0x1A14) == 0 || S32(g, 0x1310) != 2) {
        if ((dec_51E8E0(g + 0x19E4) ^ 0x83) == 0) {
            update_moby_transform_history(g + 0x1630, S32(g, 0x2F0) < 0xE ? 0 : 2);
        }
    }
    if ((dec_51E8E0(g + 0x19E4) ^ 0x10) == 0 && S32(g, 0x2F0) >= 9 && F32(g, 0x628) < 28.0f) {
        V4_51E8E0 a;
        V4_51E8E0 b;
        s32 n;
        hero_point_local_mp(0.8f, 0.0f, 0.3f, g, &a, 1);
        n = func_003CF790(0.9f, &a, 0, S32(g, 0x2524), 0);
        if (n != 0) {
            s32 i;
            func_003886E8(&b, g + 0x140, 7.0f);
            for (i = 0; i < n; i++) {
                if (moby_is_class_type_9_mp(coll_query_moby_list_us[i]) != 0) {
                    damage_queue_add(coll_query_moby_list_us[i], S32(g, 0x2524), 0x10000, g + 0xA0, &b, 1.0f);
                }
            }
        }
    }
    func_L39_0062C118(g);
    func_L30_004EC258_00649F38(g);
}
/* localdecomp:end func_L39_00649F38 */
