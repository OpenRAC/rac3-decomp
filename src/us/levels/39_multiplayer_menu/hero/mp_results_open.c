#include "common.h"
#include "names/us/levels/level_39.h"

/* NTSC-U counterpart of func_L39_006A72B0 (src/levels/39_multiplayer_menu/L39_006A61A0.c) */
/* localdecomp:start func_L39_006A4AA0 */
typedef struct { u8 pad0[0x170]; s32 f170; } ResultsOfflineData;
extern ResultsOfflineData D_001A5E50_006A4AA0;
extern u8 career_flag_slot_mp_us;
extern u8 career_second_stat_slot_mp_us;
extern u8 mp_scrambled_stat_store_us;
extern u32 mp_menu_frame_count_us;
extern void mp_menu_slot_push(s32);
extern void mp_menu_enter(void *);
extern void mp_menu_frame_reset(s32);
extern void mp_results_layout_us(void *);
extern void func_L39_006A5AA0_006A4AA0(void *);
extern void mp_skill_finish_match_us(void);
extern void func_0019CB68(s32);
extern void func_001962F8(void);

void mp_results_open_us(u8 *arg0) {
    u8 buf[8];
    ResultsOfflineData *g;
    u32 a;
    u32 w0;
    u32 w1;
    u32 t;
    u32 x;
    s32 i;
    s32 j;
    u8 *d;
    u8 *e;
    u8 r;
    u8 v;
    u32 k;
    u32 k2;
    u32 s;

    mp_menu_slot_push(0x330000);
    mp_menu_enter(arg0);
    mp_menu_frame_reset(0);
    mp_results_layout_us(arg0);
    g = &D_001A5E50_006A4AA0;
    if (g->f170 == 0) {
        func_0019CB68(1);
    }
    func_L39_006A5AA0_006A4AA0(arg0);
    if (g->f170 == 0) {
        mp_skill_finish_match_us();
    }
    a = (u32)&career_flag_slot_mp_us;
    if (career_flag_slot_mp_us == 0) {
        r = 0;
    } else {
        v = career_flag_slot_mp_us;
        k = v + 1;
        d = buf;
        for (i = 0; i < 24; i += 3) {
            *d++ = (&mp_scrambled_stat_store_us)[k + (((((a - v) & 7) + i) & 7) << 2)];
        }
        w0 = ((u32 *)buf)[0] ^ a;
        w1 = ((u32 *)buf)[1] ^ w0;
        ((u32 *)buf)[0] = w0;
        t = w1 >> 16;
        x = ((w1 ^ t) << 16) + 1;
        ((u32 *)buf)[1] = t / x;
        r = buf[4];
    }
    if (r != 0) {
        u32 m;
        u32 b;
        u32 p;
        p = (u32)&career_second_stat_slot_mp_us;
        if (career_second_stat_slot_mp_us == 0) {
            career_second_stat_slot_mp_us = mp_scrambled_stat_store_us = mp_scrambled_stat_store_us + 1;
        } else {
            u8 old = career_second_stat_slot_mp_us;
            career_second_stat_slot_mp_us = (&mp_scrambled_stat_store_us)[1];
            (&mp_scrambled_stat_store_us)[1] = old;
        }
        m = p * mp_menu_frame_count_us;
        b = *(u8 *)p;
        k2 = b + 1;
        s = ((u32 *)&mp_scrambled_stat_store_us)[m & 7];
        ((u32 *)buf)[0] = p ^ s;
        ((u32 *)buf)[1] = ~s;
        e = buf;
        for (j = 0; j < 40; j += 5) {
            (&mp_scrambled_stat_store_us)[k2 + (((((p - *(u8 *)p) & 7) + j) & 7) << 2)] = *e++;
        }
        func_001962F8();
    }
    *(s32 *)(arg0 + 0x48C) = 0;
    *(s32 *)(arg0 + 0x478) = -1;
    *(s32 *)(arg0 + 0x47C) = -1;
    *(s32 *)(arg0 + 0x470) = -1;
}
/* localdecomp:end func_L39_006A4AA0 */
