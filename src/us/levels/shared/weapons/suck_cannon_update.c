#include "common.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

/* NTSC-U counterpart of func_L01_00362758. */
/* localdecomp:start func_L01_003619C8 */
typedef struct {
    u8 pad00[4];
    s32 w4;
    u8 pad08[8];
    vu0_v4 pos;
    f32 f20;
    u8 pad24[0x10];
    s32 w34;
    f32 f38;
    u8 pad3C[4];
    vu0_v4 v40;
    s32 w50;
    void *model_data;
    f32 f58;
} S_00362758;
typedef struct {
    u8 pad0[0x1210];
    s32 w1210;
    u8 pad1214[0xC];
    s32 w1220;
    u8 pad1224[0x3A8];
    s32 w15cc;
    u8 pad15d0[0x20];
    f32 f15f0;
    u8 pad15f4[0xBC];
    s32 w16b0;
    u8 pad16b4[0x20];
    s32 w16d4;
    s32 w16d8;
    u8 pad16dc[0xEE4];
    u8 *moby;
    s32 st;
    u8 pad25c8[0x20];
    unsigned long fl;
} H_00362758;
typedef struct { u8 p0; u8 b1; u8 pad2[0x6A]; f32 f6c; u8 pad70[0x80]; } Row_00362758;
extern H_00362758 D_001A4BE0_003619C8;
extern Row_00362758 D_L01_002C5640_003619C8[];
extern u8 D_001425C0_003619C8[];
extern u8 *D_001D52FC_003619C8;
extern s32 D_L01_001D6694_003619C8;
extern u8 D_001A30B0_003619C8[];
extern vu0_v4 D_L01_0028E420_003619C8[10];
extern s16 D_L01_001E1B92_003619C8[9] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001E1B92_003619C8, 18");
extern f32 D_L01_001E1BB4_003619C8[9] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001E1BB4_003619C8, 36");
extern f32 D_L01_001E1B64_003619C8;
extern s32 D_L01_001E1BA8_003619C8;
extern s32 D_L01_001E1BA4_003619C8;
extern f32 D_L01_001E2A40_003619C8[];
extern f32 D_L01_001E2A60_003619C8[];
extern s32 D_L01_001DD7D0;
extern f32 D_L01_001DD7E4_003619C8;
extern s32 D_L01_001DD7DC_003619C8;
extern s32 D_L01_001DD7D8;
extern f32 D_L01_001DD7E0;
extern f32 D_L01_001DD7E8;
extern s32 D_L01_001DFBC0_003619C8;
__asm__(".extern D_L01_001DD7D0, 4");
__asm__(".extern D_L01_001DD7D8, 4");
__asm__(".extern D_L01_001DD7E0, 4");
__asm__(".extern D_L01_001DD7E8, 4");
__asm__(".extern D_L01_001DFBC0_003619C8, 4");
__asm__(".extern D_001D52FC_003619C8, 16");
__asm__(".extern D_L01_001D6694_003619C8, 16");
__asm__(".extern D_L01_001E1BA8_003619C8, 16");
__asm__(".extern D_L01_001E1BA4_003619C8, 16");
__asm__(".extern D_L01_001E1B64_003619C8, 16");

void func_L01_003619C8(u8 *o) {
    extern void func_00388830(void *, void *, f32);
    extern void moby_set_state(void *, s32, s32);
    extern void func_003BDA38(void *, s32, void *);
    extern void func_0039FB08(s32);
    extern void hero_fire_stop(void);
    extern void reticle_marker_add(s32, void *, u32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
    extern void suck_vortex_release(void *);
    extern s32 func_0039FE80_003619C8(s32, s32, void *);
    extern s32 func_00388398(void *);
    extern s32 hero_change_state_us(s32, s32);
    extern void hero_fire_anim_us(s32);
    extern u32 crosshair_colour_us(f32, f32);
    extern s32 target_mark_draw(vu0_v4 *, u8 *, s32);
    extern s32 game_mode_in_cutscene(void);
    extern s32 sound_slot_active_for_moby(void *, s32);
    extern void *entity_slot_data(s32, s32);
    extern s32 AcquireEntitySlot(u8 *, void (*)(void *), s32 *);
    extern s32 colour_pulse_step(f32 *, s32, s32, f32);
    extern u8 *gun_target(void *, void *, f32, f32, f32, f32, f32, s32);
    extern void moby_anim_blend_flags(void *, s32, s32, s32, s32);
    extern void screen_gauge_show(s32, s32, s32, s32, f32);
    extern void *agent_comet_spawn(void *, s32, void *, void *, s32, s32);
    extern void *suck_shot_spawn(void *, void *, void *, void *, s32, s32, f32);
    extern void suck_vortex_update_us(void *, void *);
    /* The same three queries receive o from the paired PAL caller. */
    extern s32 suck_cannon_reeling();
    extern s32 suck_held_empty();
    extern void suck_cannon_collect_bolt_coins(void *);
    extern void suck_cannon_reel_in_us(void *);
    extern void suck_take_in_sparkles_us(void *);
    extern void suck_crate_grab(void *);
    extern s32 suck_held_take(s32 *);
    extern s32 suck_held_count();
    extern f32 func_003BEB48(f32, f32, f32);
    extern void func_003BE4F0(void *, s32, s32, s32);
    extern f32 func_00389380(f32, f32);
    extern f32 func_003887C8(void *, void *);
    extern f32 func_0037E2A8(void);
    vu0_v4 v00;
    vu0_v4 v10;
    vu0_v4 v20;
    s32 slot_reused;
    s32 queued_data;
    S_00362758 *s;
    Row_00362758 *row;
    u8 *r;
    u8 *q;
    f32 d, a;
    s32 b1, i, n, h;
    u32 color;

    s = *(S_00362758 **)(o + 0x68);
    if (o[0x20] == 0) {
        s->f20 = 0.6f;
        o[0x20] = 1;
        func_003BDA38(o, 0, &s->pos);
        D_L01_0028E420_003619C8[0] = s->pos;
        v00 = *(vu0_v4 *)(D_001A4BE0_003619C8.moby + 0xC0);
        D_L01_001E1BA8_003619C8 = 20;
        for (i = 0; i < 9; i++) {
            vec_add_ab(&D_L01_0028E420_003619C8[i + 1], &D_L01_0028E420_003619C8[i], &v00);
            D_L01_001E1B92_003619C8[i] = 0;
            D_L01_001E1B64_003619C8 = 1.0f;
            D_L01_001E1BB4_003619C8[i] = func_0037E2A8();
        }
        s->w50 = AcquireEntitySlot(o, 0, &slot_reused);
        s->model_data = entity_slot_data(*(s16 *)(o + 0xAA), s->w50);
    }
    b1 = D_L01_002C5640_003619C8[D_001425C0_003619C8[0x87]].b1;
    if (b1 == 0) {
        D_L01_001DD7D0 = 10;
    } else if (b1 == 1) {
        D_L01_001DD7D0 = 12;
    } else if (b1 == 2) {
        D_L01_001DD7D0 = 15;
    } else if (b1 == 3) {
        D_L01_001DD7D0 = 20;
    } else if (b1 > 3) {
        D_L01_001DD7D0 = 20;
    }
    if (b1 == 2) {
        *(s16 *)(o + 0x7C) = 3;
    } else if (b1 == 1) {
        *(s16 *)(o + 0x7C) = 1;
    } else if (b1 >= 3) {
        *(s16 *)(o + 0x7C) = 0x13;
    }
    if (o[0x42] == o[0x43]) {
        if (o[0x60] & 2) {
            moby_anim_blend_flags(o, 1, 0, 2, 0);
        }
    }
    if ((*(s32 *)(D_001D52FC_003619C8 + 0x1A0) & D_001A4BE0_003619C8.w1210) == 0) {
        if (D_001A4BE0_003619C8.st != 0x7D) {
            if (suck_held_empty(o) != 0 || suck_cannon_reeling(o) != 0) {
                moby_set_state(o, 1, -1);
            } else {
                n = s->w4;
                if (n != -1) {
                    q = D_001A30B0_003619C8 + (n << 7);
                    if (*(u8 **)(q + 0xDC) == o && q[0xD0] != 0) {
                        func_0039FB08(n);
                    }
                }
                s->w4 = -1;
                hero_fire_stop();
                moby_set_state(o, 2, -1);
            }
        }
    }
    if (D_L01_001D6694_003619C8 == 6 || game_mode_in_cutscene() != 0 || D_001A4BE0_003619C8.st == 0x65 ||
        D_001A4BE0_003619C8.st == 0x74) {
        n = s->w4;
        if (n != -1) {
            q = D_001A30B0_003619C8 + (n << 7);
            if (*(u8 **)(q + 0xDC) == o && q[0xD0] != 0) {
                func_0039FB08(n);
            }
        }
        s->w4 = -1;
    }
    if (o[0x20] == 1) {
        if ((*(s32 *)(D_001D52FC_003619C8 + 0x1A0) & D_001A4BE0_003619C8.w1210) == 0) {
            goto l474;
        }
        if (D_L01_001D6694_003619C8 != 0) {
            goto l474;
        }
        if (D_001A4BE0_003619C8.st == 0x74) {
            goto l474;
        }
        if ((D_001A4BE0_003619C8.fl & 0xFF00000000FFUL) != 0) {
            goto l474;
        }
        if (D_001A4BE0_003619C8.w1220 < 16) {
            goto l474;
        }
        if (D_001A4BE0_003619C8.st == 0x7D) {
            goto l474;
        }
        func_003BDA38(o, 0, &s->pos);
        if (D_L01_001E1BA8_003619C8 == 0x13) {
            hero_fire_anim_us(-1);
        }
        suck_vortex_update_us(o, &s->pos);
        if (sound_slot_active_for_moby(o, s->w4) == 0 && D_L01_001D6694_003619C8 == 0) {
            if (D_001A4BE0_003619C8.st != 0x74) {
                s->w4 = func_0039FE80_003619C8(0, 4, o);
            }
        }
        if (o[0x43] != 2) {
            func_003BE4F0(o, 2, 0, 0);
        }
        if (func_00388398(&D_L01_001E1BA8_003619C8) != 0) {
            if ((D_L01_001DFBC0_003619C8 & 3) == 0) {
                suck_crate_grab(o);
            }
            suck_cannon_collect_bolt_coins(o);
        }
        goto l4cc;
    l474:
        n = s->w4;
        if (n != -1) {
            q = D_001A30B0_003619C8 + (n << 7);
            if (*(u8 **)(q + 0xDC) == o && q[0xD0] != 0) {
                func_0039FB08(n);
            }
        }
        s->w4 = -1;
        hero_fire_stop();
        D_L01_001E1BA8_003619C8 = 20;
        suck_vortex_release(o);
    }
l4cc:
    func_00388398(&s->w34);
    if (o[0x20] == 2) {
        if (D_001A4BE0_003619C8.st == 1) {
            hero_change_state_us(0x1D, 1);
        }
        suck_vortex_release(o);
        func_003BDA38(o, 0, &s->pos);
        func_00388830(&v00, D_001A4BE0_003619C8.moby + 0xC0, 1.0f);
        r = gun_target(&s->pos, &v00, 0.122173049f, 0.139626339f, 35.0f, 0.785398185f, 0.610865235f, 0);
        if (r != 0) {
            D_L01_001E1BA4_003619C8 = (s32)r;
            target_mark_draw(&v10, r, 0);
            vec_sub_ba(&v00, &v10, &s->pos);
            func_00388830(&v00, &v00, 20.0f);
            vec_add_ab(&s->v40, &v00, &s->pos);
            if (D_001A4BE0_003619C8.st != 0x1D && D_001A4BE0_003619C8.w16b0 == 0) {
                d = func_003887C8(D_L01_001E2A40_003619C8, &v10) / 150.0f;
                a = func_00389380(s->f58, 0.0349065848f);
                s->f58 = a;
                reticle_marker_add(0, o, 0x600FFF0F, &v10, 0x26, -1, 4, fabs_asm(0.9f - d * 0.65f), -a, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
            }
        } else {
            D_L01_001E1BA4_003619C8 = 0;
        }
        if (D_001A4BE0_003619C8.st == 0x1D || D_001A4BE0_003619C8.w16b0 != 0) {
            func_00388830(&v00, D_L01_001E2A60_003619C8, 20.0f);
            color = crosshair_colour_us(0.97f, 150.0f);
            if (0.98f < D_001A4BE0_003619C8.f15f0) {
                D_L01_001E1BA4_003619C8 = D_001A4BE0_003619C8.w15cc;
            } else {
                D_L01_001E1BA4_003619C8 = 0;
            }
            reticle_marker_add(0, o, color, 0, 0x44, -1, 4, 1.0f, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
        } else {
            if (r == 0) {
                D_001A4BE0_003619C8.w16d4 = 0;
                D_001A4BE0_003619C8.w16d8 = 0;
                func_00388830(&v00, D_001A4BE0_003619C8.moby + 0xC0, 20.0f);
            } else {
                D_001A4BE0_003619C8.w16d4 = 0;
                D_001A4BE0_003619C8.w16d8 = 0;
            }
        }
        vec_add_ab(&s->v40, &v00, &s->pos);
        if ((*(s32 *)(D_001D52FC_003619C8 + 0x1A0) & D_001A4BE0_003619C8.w1210) != 0 && s->w34 <= 0 &&
            (D_001A4BE0_003619C8.fl & 0xFF00000000FFUL) == 0) {
            func_00388830(&v10, &v00, 0.5f);
            vec_add_ba(&v20, &s->pos, &v10);
            func_00388830(&v00, &v00, 0.666666687f);
            h = suck_held_take(&queued_data);
            if (h == -1) {
                moby_set_state(o, 1, -1);
            } else {
                suck_take_in_sparkles_us(o);
                func_0039FE80_003619C8(2, 0, o);
                row = (Row_00362758 *)(D_001425C0_003619C8[0x87] * sizeof(Row_00362758) + (s32)D_L01_002C5640_003619C8);
                if (row->b1 >= 4) {
                    agent_comet_spawn(o, s->w50, &v20, &v00, 0, D_L01_001E1BA4_003619C8);
                    D_L01_001E1BA4_003619C8 = 0;
                } else {
                    suck_shot_spawn(o, &v00, &v20, (u8 *)&D_001A4BE0_003619C8 + 0x90, h, D_L01_001E1BA4_003619C8, row->f6c);
                    D_L01_001E1BA4_003619C8 = 0;
                }
            }
            s->w34 = 30;
        }
    }
    n = suck_held_count(o);
    D_L01_001DD7E8 = 1.0f - (f32)n / (f32)D_L01_001DD7D0;
    a = func_003BEB48(D_L01_001DD7E0, D_L01_001DD7E4_003619C8, D_L01_001DD7E8);
    n = colour_pulse_step(&s->f38, D_L01_001DD7D8, D_L01_001DD7DC_003619C8, a * 0.017453292f * 0.016666668f);
    screen_gauge_show(1, n, 0, 0, D_L01_001DD7E8);
    suck_cannon_reel_in_us(o);
}
/* localdecomp:end func_L01_003619C8 */
