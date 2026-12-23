#include "common.h"
#include "names/us/levels/level_10.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L10_003B85A0 (src/levels/10_zeldrin_starport/L10_003B5B48.c): 0.02 -> 0.0166667; 8 -> 10; 0.01 -> 0.00833333; 12 -> 14 */
/* localdecomp:start func_L10_003B64E8 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3B85A0;
__asm__(".extern D_L10_001DE7A4, 4");
__asm__(".extern D_L10_001DE7A8, 4");
extern f32 armed_walker_stun_bob_amplitude_us;
extern f32 armed_walker_stun_bob_step_degrees_us;
extern u8 sound_slots_base_us[];
extern u8 D_L10_001D66B0_003B64E8[8];
extern s32 armed_walker_init(u8 *);
extern s32 func_0039FE80(s32, s32, void *);
extern void func_0039FB08(s32);
extern void moby_bob(void *, void *, void *, f32, f32, f32);
extern void func_003BE4F0(u8 *, s32, s32, s32);
extern void func_003BDA38(void *, s32, void *);
extern f32 func_0037E2A8(void);
extern void particle_spawn_ember_us(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern void func_00388BD0(void *, void *);
extern void armed_walker_remove_weapon(void *, s32);
extern int moby_process_hit(u8 *, void *, s32);
extern void enemy_group_alert_same_class(void *);
extern s32 enemy_infection_update_us(void *, void *, s32);
extern void enemy_roster_add(void *, s32);
extern void enemy_find_target(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Per-frame update for an enemy moby that tracks a target: starts or stops a looping sound, plays
 * an animation and emits two ember particles at joints 1 and 2 while active. Returns 1 when its
 * init helper reports done. */
s32 armed_walker_common_update(u8 *m) {
    u8 *p = *(u8 **)(m + 0x68);
    V4_3B85A0 a;
    V4_3B85A0 b;
    u8 *e;
    s32 h;
    s32 t;

    if (m[0x20] == 0 && armed_walker_init(m) != 0) {
        return 1;
    }
    if (*(s32 *)(p + 0x338) != 0 && m[0x95] != 4) {
        {
            s32 k = *(s32 *)(p + 0x34C);
            if (k == -1 || *(u8 **)((e = sound_slots_base_us + (k << 7)) + 0xDC) != *(u8 **)(p + 0x2DC) || e[0xD0] == 0) {
                *(s32 *)(p + 0x34C) = func_0039FE80(7, 4, *(u8 **)(p + 0x2DC));
            }
        }
        moby_bob(m, p + 0x340, p + 0x344, armed_walker_stun_bob_amplitude_us, armed_walker_stun_bob_step_degrees_us * 0.017453292f * 0.0166666675f, -1.0f);
        t = m[0x43];
        if (t != 0xE) {
            if (t != 0xD) {
                func_003BE4F0(m, 0xD, 0, 10);
            }
        }
        p[0x171] = 0xFF;
        p[0x172] = 0xFF;
        *(f32 *)(p + 0x1BC) = 2.0f;
        *(f32 *)(p + 0x1B8) = 2.0f;
        func_003BDA38(*(u8 **)(p + 0x2DC), 1, &a);
        func_003BDA38(*(u8 **)(p + 0x2DC), 2, &b);
        particle_spawn_ember_us(&a, D_L10_001D66B0_003B64E8, 0xE, 0x40, 0x406080, (s32)func_0037E2A8(), 73500.0f, 200.0f, 0.95f, 0.00833333377f, 0.0f);
        particle_spawn_ember_us(&b, D_L10_001D66B0_003B64E8, 0xE, 0x40, 0x406080, (s32)func_0037E2A8(), 73500.0f, 200.0f, 0.95f, 0.00833333377f, 0.0f);
    } else {
        h = *(s32 *)(p + 0x34C);
        if (h != -1) {
            e = sound_slots_base_us + (h << 7);
            if (*(u8 **)(e + 0xDC) == m && e[0xD0] != 0) {
                func_0039FB08(h);
            }
        }
        p[0x171] = 0x11;
        *(s32 *)(p + 0x34C) = -1;
        p[0x172] = 0x11;
        *(f32 *)(p + 0x1BC) = 0.75f;
        *(f32 *)(p + 0x1B8) = 0.2f;
    }
    func_003BDA38(m, 0, *(u8 **)(p + 0x2DC) + 0x10);
    *(f32 *)(*(u8 **)(p + 0x2DC) + 0xF0) = *(f32 *)(m + 0xF0);
    *(f32 *)(*(u8 **)(p + 0x2DC) + 0xF4) = *(f32 *)(m + 0xF4);
    func_00388BD0(*(u8 **)(p + 0x2DC) + 0xC0, *(u8 **)(p + 0x2DC) + 0xF0);
    if (p[0x3E] == 2) {
        armed_walker_remove_weapon(m, 0);
        return 1;
    }
    if (moby_process_hit(m, p + 0x160, 0) != 0) {
        enemy_group_alert_same_class(m);
    }
    enemy_infection_update_us(m, p + 0x30, 0);
    if (p[0x5F] != 0) {
        if ((*(unsigned long *)(m + 0x30) & ((unsigned long)0x8208 << 29)) != ((unsigned long)0x8200 << 23) || *(s32 *)(m + 0x98) != 0) {
            if (0.0f < *(f32 *)(p + 0x30)) {
                enemy_roster_add(m, 5);
            }
        }
        if (m[0x95] == 0) {
            enemy_find_target(m, *(s32 *)(p + 0x2C0), 0, 0, 0, 0, 3, 0, 0, 0, *(f32 *)(p + 0x2C4), 10.0f, 1.0f);
        } else {
            enemy_find_target(m, *(s32 *)(p + 0x2C8), 0, 0, 0, 0, 3, 0, 0, 0, *(f32 *)(p + 0x2CC), 10.0f, 1.0f);
        }
    } else {
        if ((*(unsigned long *)(m + 0x30) & ((unsigned long)0x8208 << 29)) != ((unsigned long)0x8200 << 23) || *(s32 *)(m + 0x98) != 0) {
            if (0.0f < *(f32 *)(p + 0x30)) {
                enemy_roster_add(m, 3);
            }
        }
        if (m[0x95] == 0) {
            enemy_find_target(m, *(s32 *)(p + 0x2C0), 0, 0, 0, 0, 1, 0, 0, 0, *(f32 *)(p + 0x2C4), 10.0f, 1.0f);
        } else {
            enemy_find_target(m, *(s32 *)(p + 0x2C8), 0, 0, 0, 0, 1, 0, 0, 0, *(f32 *)(p + 0x2CC), 10.0f, 1.0f);
        }
    }
    return 0;
}
/* localdecomp:end func_L10_003B64E8 */
