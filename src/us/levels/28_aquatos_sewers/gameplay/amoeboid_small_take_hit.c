#include "common.h"
#include "names/us/levels/level_28.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L28_0039CCD8 (src/levels/28_aquatos_sewers/L28_0039B910.c): 33 -> 40 */
#include "vu0.h"
extern void moby_set_state(void *, s32, s32);

/* localdecomp:start func_L28_0039AF78 */
typedef int q_0039CCD8 __attribute__((mode(TI)));
extern s32 amoeboid_small_init(void *);
extern void func_003BD360(void *);
extern u8 *damage_queue_get(void *, s32, s32);
extern s32 func_003883C8(void *);
extern void moby_set_state(void *, s32, s32);
extern u8 moby_weapon_item(void *);
extern void func_00388830(void *, void *, f32);
extern f32 func_00388730(void *, void *);
extern void func_00388758(void *, void *, void *);
extern void moby_group_alert_class(void *);
extern s32 enemy_infection_update_us(void *, void *, s32);
extern void splitter_small_die(void *);
extern void enemy_roster_add(void *, s32);
extern void enemy_find_target(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Steps an enemy moby: removes it when it falls below its floor height, looks for a target with
 * `damage_queue_get` to turn toward, and picks states 8 or 9, returning 1 when it finishes. */
s32 amoeboid_small_take_hit(u8 *a0) {
    u8 *st = *(u8 **)(a0 + 0x68);
    u8 *p;
    s32 t;
    vu0_v4 v;
    if (a0[0x20] == 0) {
        if (amoeboid_small_init(a0) != 0) return 1;
    }
    if (*(f32 *)(a0 + 0x18) < *(f32 *)(st + 0x198) - 200.0f) {
        func_003BD360(a0);
        return 1;
    }
    p = damage_queue_get(a0, 0x10000, 0);
    if (func_003883C8(st + 0x36) == 0) p = 0;
    if (p != 0 || *(f32 *)(st + 0x30) <= 0.0f) {
        if (*(u8 **)(p + 0x20) == a0) {
            moby_set_state(a0, 9, -1);
        } else {
            st[0x47] = moby_weapon_item(*(u8 **)(p + 0x20));
            func_00388830(&v, p + 0x10, -1.0f);
            if (abs_asm(func_00388730(&v, a0 + 0xE0) < 0.9f)) *(q_0039CCD8 *)(a0 + 0xC0) = *(q_0039CCD8 *)&v;
            func_00388758(a0 + 0xD0, a0 + 0xE0, a0 + 0xC0);
            func_00388830(a0 + 0xD0, a0 + 0xD0, 1.0f);
            func_00388758(a0 + 0xC0, a0 + 0xD0, a0 + 0xE0);
            func_00388830(a0 + 0xC0, a0 + 0xC0, 1.0f);
            *(s16 *)(st + 0x36) = 0x28;
            moby_set_state(a0, 8, -1);
        }
        moby_group_alert_class(a0);
    }
    a0[0xA8] = 0xFF;
    enemy_infection_update_us(a0, st + 0x30, 0);
    if (st[0x5E] != 0) {
        splitter_small_die(a0);
        return 1;
    }
    if (st[0x3E] == 2) return 1;
    if (st[0x5F] != 0) {
        enemy_roster_add(a0, 5);
        t = a0[0x20];
        if ((u32)(t - 3) < 2 || t == 1) {
            enemy_find_target(a0, *(s32 *)(st + 0x180), 0, 0, 0, 0, 3, 0, 0, 0, *(f32 *)(st + 0x184), 10.0f, 1.0f);
        } else {
            enemy_find_target(a0, *(s32 *)(st + 0x188), 0, 0, 0, 0, 3, 0, 0, 0, *(f32 *)(st + 0x18C), 10.0f, 1.0f);
        }
    } else {
        enemy_roster_add(a0, 3);
        t = a0[0x20];
        if ((u32)(t - 3) < 2 || t == 1) {
            enemy_find_target(a0, *(s32 *)(st + 0x180), 0, 0, 0, 0, 1, 0, 0, 0, *(f32 *)(st + 0x184), 10.0f, 1.0f);
        } else {
            enemy_find_target(a0, *(s32 *)(st + 0x188), 0, 0, 0, 0, 1, 0, 0, 0, *(f32 *)(st + 0x18C), 10.0f, 1.0f);
        }
    }
    return 0;
}
/* localdecomp:end func_L28_0039AF78 */
