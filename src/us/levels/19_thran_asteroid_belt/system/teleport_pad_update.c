#include "common.h"
#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L19_003D7210 (src/levels/19_thran_asteroid_belt/L19_003D7210.c) */
#include "vu0.h"

/* localdecomp:start func_L19_003D4E40 */
typedef int U128_003D7210 __attribute__((mode(TI)));
typedef union { U128_003D7210 q; f32 f[4]; } TeleportVec4;
typedef struct { u8 *a; u8 *b; u8 *c; u8 pad[0x44]; } TeleportHeroPartRow;
typedef struct {
    u8 pad0[0x35C];
    u8 *w35C;
    u8 pad360[0x1200 - 0x360];
    TeleportHeroPartRow row[7];
    u8 pad1430[0x25C0 - 0x1430];
    u8 *moby;
} TeleportHeroView;
typedef struct { u8 pad0[0x5A4]; u32 w5A4; } TeleportHelpSlots;
typedef struct { u8 pad0[0x1F]; u8 b1F; } TeleportItemOwned;
typedef struct { u8 pad0[0x1A4]; s32 w1A4; } TeleportPadInput;

extern TeleportHeroView hero_us;
extern TeleportHelpSlots help_slots_us;
extern TeleportItemOwned item_owned_us;
extern s32 play_time_ticks_us;
extern TeleportPadInput *hero_pad_us;
extern u16 D_001A8CC4[];
typedef struct { u8 pad0[0x18]; u8 *w18; } TeleportCollHit;
extern TeleportCollHit D_L19_001E8E40_003D4E40;
extern u8 *D_L19_001DD91C_003D4E40;
extern s32 teleport_phase_us;
extern s32 teleport_phase_timer_us;
extern s32 D_L19_001E1B08_003D4E40;
extern s32 D_L19_001E1250_003D4E40;
extern s32 teleport_dissolve_colors_us;
extern u8 D_L19_0021EED8_003D4E40[];
extern u8 sound_slots_base_us[];
extern u8 hero_position_us[];

extern s32 func_00388398(void *);
extern s32 coll_sphere_push(void *, s32, void *, f32);
extern void help_show(s32, s32);
extern void message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern s32 func_0039FE80(s32, s32, void *);
extern void game_mode_cooldown_start_us(s32);
extern void teleport_hero_fade_add(s32);
extern void teleport_dissolve_update_us(void *, void *);
extern void hero_teleport(void *, void *, s32, s32);
extern void func_L19_003DCF48(s32);
extern void hero_item_request(s32);
extern s32 func_0037E0F0(void *, s32, s32);
extern f32 func_00389380(f32, f32);
extern f32 func_00388978(f32);
extern s32 func_003894A0(s32, s32, f32);
extern s32 func_003894E8(void *, f32);
extern f32 rand_range_signed(f32, f32);
extern f32 func_0037E250(f32, f32);
extern void func_00388830(void *, void *, f32);
extern s32 func_0037E208(s32, s32);
extern u8 *particle_spawn_sprite(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
extern void draw_callback_add(void (*)(void *), void *);
extern void teleport_pad_draw_beams(void *);
extern void func_L01_004D7BB8(void *);
extern s32 sound_slot_active_for_moby(void *, s32);
extern void func_0039FB08(s32);

void teleport_pad_update(u8 *self) {
    u8 *p;
    u8 *q;
    u8 *obj;
    s32 i;
    s32 n;
    s32 m;
    s32 rnd;
    s32 last;
    s32 t;
    s32 now;
    u8 *hp;
    u8 *eed;
    u8 *old;
    s32 hi;
    s32 he;
    TeleportVec4 tmp;
    TeleportVec4 v;
    TeleportVec4 pos;
    TeleportVec4 dir;
    TeleportVec4 pos2;

    p = *(u8 **)(self + 0x68);
    if (self[0x20] == 0) {
        *(s32 *)(p + 0x1C) = 0;
        *(s32 *)(p + 0x24) = 0x1E;
        self[0x20] = 1;
        D_L19_001E1B08_003D4E40 = 0;
    }
    if (self[0x20] == 1) {
        if (func_00388398(p + 0x24)) {
            self[0x20] = 2;
        }
        *(s32 *)(hero_us.moby + 0x98) = 0;
        if (coll_sphere_push(self + 0x10, 0, self, 0.5f)) {
            obj = hero_us.moby;
            *(s32 *)(obj + 0x98) = *(s32 *)(*(u8 **)(obj + 0x24) + 0x10);
            if (D_L19_001E8E40_003D4E40.w18 != 0) {
                self[0x20] = 2;
                *(u8 **)(p + 0x18) = D_L19_001E8E40_003D4E40.w18;
                *(U128_003D7210 *)p = *(U128_003D7210 *)(*(u8 **)(p + 0x18) + 0x10);
            }
        }
        obj = hero_us.moby;
        *(s32 *)(obj + 0x98) = *(s32 *)(*(u8 **)(obj + 0x24) + 0x10);
    }
    if (self[0x20] == 2) {
        if (*(u8 **)(p + 0x18) != 0) {
            vec_sub_ab(&tmp, *(u8 **)(p + 0x18) + 0x10, p);
            *(U128_003D7210 *)p = *(U128_003D7210 *)(*(u8 **)(p + 0x18) + 0x10);
            vec_add_ab(self + 0x10, self + 0x10, &tmp);
        }
        if (hero_us.w35C != 0 && hero_us.w35C == self) {
            *(s32 *)(p + 0x38) = *(s32 *)(p + 0x38) + 1;
        } else {
            *(s32 *)(p + 0x38) = 0;
        }
        if (*(s32 *)(p + 0x38) != 0) {
            if (item_owned_us.b1F == 0) {
                s32 cur = play_time_ticks_us;
                if ((u32)(cur - help_slots_us.w5A4) >= 0x439 || help_slots_us.w5A4 == 0) {
                    help_show(0xCCE, 0x78);
                } else if (help_slots_us.w5A4 < (u32)cur) {
                    help_slots_us.w5A4 = cur;
                }
            }
            if (item_owned_us.b1F != 0 && *(s32 *)(p + 0x1C) == 0) {
                if (D_001A8CC4[0] == 0) {
                    help_show(0x162C, 0x139);
                }
                message_slot_show(0, 0xD, 0x15F4, 1, 0, 0, 0);
                if (hero_pad_us->w1A4 & 0x10) {
                    func_0039FE80(2, 0, self);
                    old = D_L19_001DD91C_003D4E40;
                    *(s32 *)(p + 0x1C) = 1;
                    D_L19_001E1B08_003D4E40 = 0;
                    if (old != 0) {
                        *(s32 *)(*(u8 **)(old + 0x68) + 0x1C) = 0;
                    }
                    D_L19_001DD91C_003D4E40 = self;
                    *(U128_003D7210 *)&D_L19_001E1250_003D4E40 = *(U128_003D7210 *)(self + 0xF0);
                }
            }
        }
        if (func_00388398(&teleport_phase_timer_us) == 0) {
            if (teleport_phase_us == 1) {
                message_slot_show(0, 5, 0, 1, 0, 0, 0);
                game_mode_cooldown_start_us(0xA);
                teleport_hero_fade_add(-3);
                teleport_dissolve_update_us(self, &teleport_dissolve_colors_us);
                goto after;
            }
        } else {
            if (teleport_phase_us == 1) {
                message_slot_show(0, 5, 0, 1, 0, 0, 0);
                game_mode_cooldown_start_us(0xA);
                hero_us.moby[0x23] = 0;
                hi = (s32)&hero_us;
                he = hi + 0x230;
                do {
                    if (*(u8 **)(hi + 0x1200)) (*(u8 **)(hi + 0x1200))[0x23] = 0;
                    if (*(u8 **)(hi + 0x1204)) (*(u8 **)(hi + 0x1204))[0x23] = 0;
                    if (*(u8 **)(hi + 0x1208)) (*(u8 **)(hi + 0x1208))[0x23] = 0;
                    hi += 0x50;
                } while (hi < he);
                if (D_L19_001DD91C_003D4E40) {
                    hero_teleport(D_L19_001DD91C_003D4E40 + 0x10, &D_L19_001E1250_003D4E40, 0, 1);
                }
                func_L19_003DCF48(0);
                teleport_phase_us = 2;
                teleport_phase_timer_us = 0x2D;
                func_0039FE80(2, 0, self);
                goto after;
            }
        }
        if (func_00388398(&teleport_phase_timer_us) == 0) {
            if (teleport_phase_us == 2) {
                message_slot_show(0, 5, 0, 1, 0, 0, 0);
                game_mode_cooldown_start_us(0xA);
                teleport_hero_fade_add(2);
                teleport_dissolve_update_us(self, &teleport_dissolve_colors_us);
                goto after;
            }
        } else {
            if (teleport_phase_us == 2) {
                message_slot_show(0, 5, 0, 1, 0, 0, 0);
                game_mode_cooldown_start_us(0xA);
                hero_us.moby[0x23] = 0x80;
                hp = (u8 *)&hero_us;
                do {
                    if (*(u8 **)(hp + 0x1200)) (*(u8 **)(hp + 0x1200))[0x23] = 0x80;
                    if (*(u8 **)(hp + 0x1204)) (*(u8 **)(hp + 0x1204))[0x23] = 0x80;
                    if (*(u8 **)(hp + 0x1208)) (*(u8 **)(hp + 0x1208))[0x23] = 0x80;
                    hp += 0x50;
                } while ((s32)hp < (s32)((u8 *)&hero_us + 0x230));
                teleport_phase_us = 0;
            }
        }
after:
        m = *(s32 *)(p + 0x38);
        if (m != 0 && m < 5) {
            if (item_owned_us.b1F != 0) {
                hero_item_request(0x1F);
            }
        }
        {
            s32 a1 = *(s32 *)(p + 0x30);
            if (a1 >= 0) {
                if (D_L19_001DD91C_003D4E40 == self) {
                    if (func_0037E0F0(hero_position_us, a1, 0) == 0) {
                        *(s32 *)(p + 0x1C) = 0;
                        D_L19_001DD91C_003D4E40 = 0;
                    }
                }
            }
        }
        t = *(s32 *)(p + 0x1C) ? 0xA0 : 0x64;
        *(f32 *)(p + 0x20) = func_00389380(*(f32 *)(p + 0x20), (f32)t * 0.0174532924f * 0.016666668f);
        *(s32 *)(self + 0x78) = func_003894A0(0x5F4F4F4F, -1, func_00388978(*(f32 *)(p + 0x20)) * 0.5f + 0.5f);
        v.q = *(U128_003D7210 *)(self + 0x10);
        v.f[3] = 1.0f;
        if (func_003894E8(&v, 96.0f) > 0) {
            eed = D_L19_0021EED8_003D4E40;
            for (n = 0; n < 2; n++) {
                pos.q = *(U128_003D7210 *)(self + 0x10);
                rnd = (s32)rand_range_signed(2.0f, 5.0f);
                pos.f[0] += func_0037E250(-0.6f, 0.6f);
                pos.f[1] += func_0037E250(-0.6f, 0.6f);
                pos2.q = pos.q;
                pos2.f[2] += 1.0f;
                vec_sub_ab(&dir, &pos2, &pos);
                func_00388830(&dir, &dir, func_0037E250(2.0f, 3.0f) * 0.016666668f);
                particle_spawn_sprite(&pos, &dir, func_0037E208(10, 20), 0x204060, rnd, 0x7F, 0x7F, 54599.996f, 6300.0f, -0.0008333333535119891f, 1);
                rnd = -(rnd << 1);
                q = particle_spawn_sprite(&pos, &dir, func_0037E208(10, 20), 0x505070, rnd, 0x30, 0x30, 218399.984375f, 6300.0f, -0.0008333333535119891f, 0);
                if (q) {
                    q[2] = **(u8 **)(eed + 0xD4);
                }
            }
            draw_callback_add(teleport_pad_draw_beams, self);
            if (*(s32 *)(p + 0x1C)) {
                D_L19_001E1B08_003D4E40 = D_L19_001E1B08_003D4E40 + 1;
                if (D_L19_001E1B08_003D4E40 >= 0x15) D_L19_001E1B08_003D4E40 = 0x14;
                func_L01_004D7BB8(self);
            }
        }
        if (*(s32 *)(p + 0x1C)) {
            if (sound_slot_active_for_moby(self, *(s32 *)(p + 0x34)) == 0) {
                *(s32 *)(p + 0x34) = func_0039FE80(3, 4, self);
            }
            return;
        }
    }
    now = *(s32 *)(p + 0x34);
    if (now != -1) {
        u8 *rec = sound_slots_base_us + (now << 7);
        if (*(u8 **)(rec + 0xDC) == self && rec[0xD0] != 0) {
            func_0039FB08(now);
        }
    }
    *(s32 *)(p + 0x34) = -1;
}
/* localdecomp:end func_L19_003D4E40 */
