#include "common.h"
#include "names/us/levels/level_24.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L24_00349C10 */
typedef struct {
    s32 f00;
    f32 f04;
    f32 f08;
    f32 f0C;
    u8 *f10;
    s32 f14;
    s32 f18;
    s32 f1C;
} B28;

typedef struct {
    u8 pad_0[0x1A4];
    s32 f1A4;
} InfoPointColor;

extern f32 D_001DD390_sda;
__asm__(".extern D_001DD390_sda, 4");
extern f32 D_001DD38C_sda;
__asm__(".extern D_001DD38C_sda, 4");
extern u32 D_001DD310_sda_00349C10[2];
__asm__(".extern D_001DD310_sda_00349C10, 8");
extern s32 D_L24_002B1000_00349C10[];
extern u32 D_L24_002B0FA0_00349C10[];
extern s32 D_L24_001DF0C0_00349C10;
__asm__(".extern D_L24_001DF0C0_00349C10, 16");
extern s32 hero_ground_moby_us[];
extern u8 hero_us[];
extern InfoPointColor *hero_pad_us;
__asm__(".extern D_001D52FC, 16");
extern void museum_info_description_draw();
extern void museum_info_title_draw();

extern f32 func_003BE7F0(void *, s32, s32, f32);
extern u8 *func_003BCFB0(s32, s32);
extern void moby_follow_parent(void *, void *);
extern f32 func_0037E250(f32, f32);
extern s32 func_0037E208(s32, s32);
extern void func_00388BD0(void *, void *);
extern void rand_seed_set(s32);
extern s32 func_0037E1D8(s32);
extern void moby_set_state(void *, s32, s32);
extern void message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern void draw_callback_add(void *, void *);
extern void moby_bob(void *, void *, void *, f32, f32, f32);
extern f32 func_00389380(f32, f32);
extern s32 PulseColor(f32, s32, s32);
extern void func_003C26C8(void *);

/* Steps a collectible-like moby: state 0 picks a random colour and spawns a companion moby (class
 * 0x19E0), state 1 reacts to the hero's pad when the companion is targeted, state 2 holds the hero
 * briefly; also spins and tints it. */
void museum_info_point_update(u8 *obj) {
    B28 *sub = *(B28 **)(obj + 0x68);
    u8 *hero;
    u8 *e;
    f32 ang;
    s32 r;
    s32 n;
    s32 c2;
    s32 w;
    s32 c1;
    s32 tA;
    s32 tB;
    s32 tC;
    s32 tD;

    switch (obj[0x20]) {
    case 0:
        *(f32 *)(obj + 0x18) = func_003BE7F0(obj + 0x10, 0, 0, 0.5f);
        if (sub->f1C != 0) {
            sub->f10 = func_003BCFB0(0x19E0, 0x80);
            if (sub->f10 != 0) {
                *(u16 *)(sub->f10 + 0x34) |= 0x10;
                moby_follow_parent(sub->f10, obj);
                sub->f10[0x21] = obj[0x21];
            }
        }
        *(f32 *)(obj + 0x18) = *(f32 *)(obj + 0x18) + (func_0037E250(0.0f, 0.5f) * 2.0f + 3.0f);
        *(f32 *)(obj + 0xF8) = *(f32 *)(obj + 0xF8) + (f32)func_0037E208(0, 0x5A) * 0.017453292f;
        func_00388BD0(obj + 0xC0, obj + 0xF0);
        sub->f0C = *(f32 *)(obj + 0x18);
        if ((u32)sub->f00 >= 0x17) {
            rand_seed_set(*(volatile s32 *)0x10000800);
            sub->f00 = func_0037E1D8(0x17);
            sub->f1C = 0;
        }
        *(s16 *)(obj + 0x7C) = 1 << D_L24_002B1000_00349C10[sub->f00];
        sub->f14 = D_001DD310_sda_00349C10[D_L24_002B1000_00349C10[sub->f00]];
        e = (u8 *)&D_001DD310_sda_00349C10[D_L24_002B1000_00349C10[sub->f00]];
        w = *(s32 *)e;
        c1 = e[1];
        c2 = e[2];
        tA = (u32)w >> 25;
        tA = tA << 24;
        tD = w & 0xFF;
        tD = tD >> 1;
        tB = c2 >> 1;
        tB = tB << 16;
        tC = c1 >> 1;
        tC = tC << 8;
        sub->f18 = tA | tB | tC | tD;
        moby_set_state(obj, 1, -1);
        break;
    case 1:
        if (sub->f1C != 0 && sub->f10 != 0) {
            if (hero_ground_moby_us[0] != 0 && hero_ground_moby_us[0] == (s32)sub->f10) {
                if (D_L24_002B0FA0_00349C10[sub->f00] != 0) {
                    message_slot_show(0, 0xD, 0x16FF, 1, 0, 0, 0);
                    if ((hero_pad_us->f1A4 & 0x10) != 0) {
                        moby_set_state(obj, 2, -1);
                    }
                }
                draw_callback_add(museum_info_title_draw, obj);
            }
        }
        break;
    case 2:
        hero = hero_us;
        hero[0x25ED] = 1;
        *(s16 *)(hero + 0x1E0) = 5;
        draw_callback_add(museum_info_description_draw, obj);
        if ((hero_pad_us->f1A4 & 0x10) != 0 || *(u16 *)(obj + 0x96) >= 0x258) {
            moby_set_state(obj, 1, -1);
        }
        break;
    }
    moby_bob(obj, &sub->f04, &sub->f08, D_001DD38C_sda, D_001DD390_sda * 0.017453292f * 0.016666668f, sub->f0C);
    *(f32 *)(obj + 0xF8) = func_00389380(*(f32 *)(obj + 0xF8), 0.017453292f);
    *(u16 *)(obj + 0x96) = 0;
    if (obj[0x31] != 0) {
        n = 120;
        r = D_L24_001DF0C0_00349C10 % n;
        ang = (f32)r * 6.2831855f / (f32)n - 3.1415927f;
        *(s32 *)(obj + 0x78) = PulseColor(ang, sub->f14, sub->f18);
        if (sub->f10 != 0) {
            *(s32 *)(sub->f10 + 0x78) = *(s32 *)(obj + 0x78);
            func_003C26C8(sub->f10);
        }
    }
    *(u16 *)(obj + 0x96) = *(u16 *)(obj + 0x96) + 1;
}
/* localdecomp:end func_L24_00349C10 */
