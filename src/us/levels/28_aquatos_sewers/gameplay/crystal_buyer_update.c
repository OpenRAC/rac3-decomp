#include "common.h"
#include "names/us/levels/level_28.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L28_003421E0 (src/levels/28_aquatos_sewers/L28_003421E0.c) */
extern s32 sewer_crystals_remaining_us;

/* localdecomp:start func_L28_00341340 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_003421E0;
__asm__(".extern D_L28_001DCF58, 4");
__asm__(".extern D_L28_001D6694_00341340, 16");
__asm__(".extern D_L28_001DE840_00341340, 16");
__asm__(".extern D_L28_001DEA34_00341340, 16");
__asm__(".extern D_L28_001DED80_00341340, 16");
__asm__(".extern D_001D52FC, 16");
__asm__(".extern D_001D5470, 16");
extern s32 D_L28_001D6694_00341340;
extern s32 D_L28_001DE840_00341340;
typedef struct { s16 f34; s16 f36; s32 f38; } S_003421E0;
extern S_003421E0 D_L28_001DEA34_00341340;
extern u8 *D_L28_001DED80_00341340;
extern u8 *hero_pad_us;
typedef struct { u8 f0; u8 f1; } CheatFlagsView;
extern CheatFlagsView cheat_big_clank_us;
extern u8 crystal_buyer_met[];
extern u8 D_00142716[];
extern s16 sewer_crystals_carried[];
extern u8 player_bolts_us[];
extern u8 story_flags_us[];
extern u32 popup_seen_bits_us[];
extern u8 hero_position_us[];
extern u8 hero_pickup_point_us[];
extern u8 D_L28_001E8040_00341340[];
extern u8 D_L28_001E1540_00341340[];
extern s32 func_00388398(void *);
extern f32 func_00388770(void *);
extern f32 func_003887A0(void *);
extern f32 func_00388800(void *, void *);
extern f32 vec_distance_squared(void *, void *);
extern f32 func_00388A28(f32, f32);
extern f32 func_00389380(f32, f32);
extern f32 func_003893C8(f32, f32);
extern f32 func_00389468(f32, f32);
extern s32 func_0038E2E8(void *, s32);
extern s32 func_0038E440(void *);
extern s32 challenge_mode_active(void);
extern s32 func_0037E0F0(void *, s32, s32);
extern s32 func_0037E208(s32, s32);
extern f32 func_0037E250(f32, f32);
extern void func_0037E4B8(void *, f32, f32, f32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void func_L10_00426D18(void *);
extern void moby_ground_probe(void *);
extern void joint_layer_drive(void *, void *, s32, f32, f32);
extern s32 moby_state_entered(void *);
extern void skill_point_award(s32);
extern void message_show_formatted(s32, ...);
extern s32 moby_hero_interact_ready(u8 *, s32, f32);
extern void pause_menu_open_weapons(void *);
extern void func_003DFF90(s32);
extern void checkpoint_save(u8 *, u8 *);
extern s32 class_sound_play(s32, s32, void *, s32);
extern s32 game_mode_in_cutscene(void);
extern void hero_teleport(void *, void *, s32, s32);
void crystal_buyer_update_us(u8 *self) {
    u8 *pv;
    u8 *g;
    s32 mult;
    s32 k;
    u8 *hero;
    s32 c;
    s32 aim;
    s16 n;
    f32 ka;
    f32 kb;
    f32 yaw;
    f32 pitch;
    V_003421E0 tgt;
    V_003421E0 pos;
    V_003421E0 d;

    pv = *(u8 **)(self + 0x68);
    if (D_L28_001D6694_00341340 == 6) {
        self[0x31] = 0;
        *(u16 *)(self + 0x34) |= 1;
        *(f32 *)(self + 0xF4) = -3.1415927f;
    } else {
        self[0x31] = 1;
        *(u16 *)(self + 0x34) &= ~1;
        *(f32 *)(self + 0xF4) = 0.0f;
    }
    if (D_L28_001DE840_00341340 == 5) {
        crystals_remaining_count();
    }
    switch (self[0x20]) {
    case 0:
        crystals_remaining_count();
        func_L10_00426D18(self);
        if (crystal_buyer_met[0] != 0) {
            if (sewer_crystals_carried[0] <= 0) {
                moby_set_state(self, 6, -1);
            } else {
                moby_set_state(self, 7, -1);
            }
        } else {
            moby_set_state(self, 1, -1);
        }
        break;
    case 1:
        if (func_0037E0F0(hero_position_us, *(s32 *)(pv + 0x128), 0) == 0) break;
        if (moby_hero_interact_ready(self, 10, 1000.0f) == 0) break;
        pause_menu_open_weapons(self);
        if (func_0038E2E8(D_L28_001E8040_00341340, 0xCA) == 0) break;
        crystal_buyer_met[0] = 1;
        func_0038E440(D_L28_001E8040_00341340);
        moby_set_state(self, 2, -1);
        break;
    case 2:
        if (D_L28_001D6694_00341340 == 2) {
            self[0x31] = 0;
            *(u16 *)(self + 0x34) |= 1;
        }
        D_L28_001DEA34_00341340.f38 = 1;
        if (game_mode_in_cutscene() != 0) break;
        hero_teleport(D_L28_001DED80_00341340 + *(s32 *)(pv + 0x130) * 0x80 + 0x30,
                          D_L28_001DED80_00341340 + *(s32 *)(pv + 0x130) * 0x80 + 0x70, 0, 1);
        D_L28_001DEA34_00341340.f38 = 0;
        self[0x31] = 1;
        *(u16 *)(self + 0x34) &= ~1;
        if (sewer_crystals_carried[0] <= 0) {
            moby_set_state(self, 6, -1);
        } else {
            moby_set_state(self, 7, -1);
        }
        break;
    case 6:
        if (sewer_crystals_carried[0] > 0) {
            moby_set_state(self, 7, -1);
            break;
        }
        if (func_0037E0F0(hero_position_us, *(s32 *)(pv + 0x12C), 0) == 0) break;
        if (moby_hero_interact_ready(self, 10, 1000.0f) == 0) break;
        if (sewer_crystals_remaining_us == 0) {
            message_show_formatted(0xC56, 0, -1);
            D_00142716[0] = 1;
        } else {
            message_show_formatted(0xC56, sewer_crystals_remaining_us, -1);
        }
        pause_menu_open_weapons(self);
        break;
    case 7:
        g = player_bolts_us;
        if (*(s16 *)(g + 0x42) <= 0) {
            moby_set_state(self, 6, -1);
            break;
        }
        mult = 1;
        if (g[0x32] != 0) {
            mult = 10;
        }
        if (func_0037E0F0(hero_position_us, *(s32 *)(pv + 0x12C), 0) == 0) break;
        if (moby_hero_interact_ready(self, 10, 1000.0f) == 0) break;
        if (challenge_mode_active() != 0) {
            n = *(s16 *)(g + 0x42);
            if (n < 2) { k = 2000; k *= mult; message_show_formatted(0x1949, n, n * k, -1); } else { k = 2000; k *= mult; message_show_formatted(0xBF3, n, n * k, -1); }
        } else {
            n = *(s16 *)(g + 0x42);
            if (n >= 2) { k = 2000; k *= mult; message_show_formatted(0xBF3, n, n * k, -1); } else { k = 2000; k *= mult; message_show_formatted(0x1949, n, n * k, -1); }
        }
        pause_menu_open_weapons(self);
        if ((*(s32 *)(hero_pad_us + 0x1A4) & 0x10) == 0) break;
        if (crystals_remaining_count() <= 0) {
            skill_point_award(0x18);
        }
        k = 2000; k *= mult;
        *(s32 *)player_bolts_us += *(s16 *)(player_bolts_us + 0x42) * k;
        class_sound_play(0, 0, self, func_0037E208(0xD, 0x11));
        c = *(u8 *)(player_bolts_us + 0x42);
        *(s16 *)(player_bolts_us + 0x42) = 0;
        story_flags_us[0x7E] += c;
        func_003DFF90(0xB4);
        moby_set_state(self, 8, -1);
        if ((popup_seen_bits_us[0xCC / 4] & 0x1000) == 0 && func_0038E2E8(D_L28_001E8040_00341340, 0xCC) != 0) {
            func_0038E440(D_L28_001E8040_00341340);
            moby_set_state(self, 2, -1);
        }
        if (sewer_crystals_remaining_us != 0) break;
        if (popup_seen_bits_us[0xC8 / 4] & 0x800) break;
        if (func_0038E2E8(D_L28_001E8040_00341340, 0xCB) == 0) break;
        func_0038E440(D_L28_001E8040_00341340);
        moby_set_state(self, 2, -1);
        break;
    case 8:
        if (moby_state_entered(self) != 0) {
            checkpoint_save(hero_position_us, hero_position_us + 0x10);
        }
        if (++*(u16 *)(self + 0x96) > 0x7FF8) {
            *(u16 *)(self + 0x96) = 0x7FF8;
        }
        if (*(u16 *)(self + 0x96) >= 0x29 && *(u16 *)(self + 0x96) <= 0x59 && *(u16 *)(self + 0x96) % 4 == 0) {
            class_sound_play(0, 0, self, func_0037E208(0xD, 0x11));
        }
        if (moby_hero_interact_ready(self, 10, 2.5f) != 0) {
            message_show_formatted(0xC56, sewer_crystals_remaining_us, -1);
        } else {
            moby_set_state(self, 6, -1);
        }
        break;
    }

    if (self[0x20] != 0) {
        if (self[0x43] == 0 && func_00388398(pv + 0x11C) != 0) {
            *(s32 *)(pv + 0x11C) = func_0037E250(1200.0f, 2400.0f);
            if (self[0x43] != 1) {
                func_003BE4F0(self, 1, 0, 10);
            }
        } else if ((self[0x60] & 2) && self[0x43] != 0) {
            func_003BE4F0(self, 0, 0, 10);
        }
    }

    ka = 0.02f;
    kb = 0.3f;
    aim = 0;
    if (self[0x43] == 0) {
        aim = 1;
        if (func_00388800(self + 0x10, hero_position_us) < 8.0f
            && (hero = hero_position_us - 0x80, func_00389468(*(f32 *)(self + 0xF8),
                             func_00388A28(*(f32 *)(hero + 0xE0) - *(f32 *)(self + 0x10),
                                           *(f32 *)(hero + 0xE4) - *(f32 *)(self + 0x14)))) < 1.5707964f) {
            if (0.01f < func_00388770(hero_position_us + 0x90)) {
                *(s32 *)(pv + 0x114) = 120;
            } else {
                func_00388398(pv + 0x114);
            }
        } else if (*(s32 *)(pv + 0x114) != 0) {
            *(s32 *)(pv + 0x114) = 0;
            *(V_003421E0 *)(pv + 0x100) = *(V_003421E0 *)hero_pickup_point_us;
        }
        if (func_00388398(pv + 0x118) != 0) {
            f32 r = 6.0f;
            f32 dr = 0.017453292f;
            f32 h;
            f32 e;
            *(s32 *)(pv + 0x118) = func_0037E250(180.0f, 300.0f);
            h = func_00389380(*(f32 *)(self + 0xF8), func_0037E250(-90.0f, 90.0f) * dr);
            e = func_0037E250(0.0f, 30.0f) * dr;
            func_0037E4B8(pv + 0x100, r, h, e);
            vec_add_ab(pv + 0x100, pv + 0x100, self + 0x10);
        }
        if (*(s32 *)(pv + 0x114) != 0) {
            ka = 0.04f;
            kb = 0.3f;
                    tgt = *(V_003421E0 *)hero_pickup_point_us;
        } else {
            tgt = *(V_003421E0 *)(pv + 0x100);
        }
    }
    if (aim) {
        pos = *(V_003421E0 *)(self + 0x10);
        pos.z += 2.0f;
        vec_sub_ab(&d, &tgt, &pos);
        yaw = func_003893C8(func_00388A28(d.x, d.y), *(f32 *)(self + 0xF8));
        pitch = -func_00388A28(func_003887A0(&d), d.z);
        if (yaw > 1.5707964f) {
            yaw = 1.5707964f;
        } else if (yaw < -1.5707964f) {
            yaw = -1.5707964f;
        }
        if (pitch > 0.5235988f) {
            pitch = 0.5235988f;
        } else if (pitch < -0.5235988f) {
            pitch = -0.5235988f;
        }
        *(f32 *)(pv + 0x64) = pitch;
        *(f32 *)(pv + 0x68) = yaw * 0.6f;
        *(f32 *)(pv + 0xE8) = yaw * 0.4f;
    }
    if (cheat_big_clank_us.f1 != 0) {
        *(f32 *)(pv + 0x70) = 2.75f;
    }
    joint_layer_drive(self, pv, 0, ka, kb);
    joint_layer_drive(self, pv + 0x80, 1, ka, kb);
    if (self[0x31] != 0 && vec_distance_squared(D_L28_001E1540_00341340, self + 0x10) < 1024.0f) {
        moby_ground_probe(self);
        self[0x6F] = 30;
    }
}
/* localdecomp:end func_L28_00341340 */
