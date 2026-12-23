#include "common.h"
#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L19_003B1E08 (src/levels/19_thran_asteroid_belt/L19_003B1A80.c) */
#include "vu0.h"
extern s32 func_0037E1D8(s32);
extern void func_003BDA38(u8 *a0, s32 a1, u8 *a2);

/* localdecomp:start func_L19_003B0198 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3B1E08;
extern u8 D_L19_001E2100_003B0198[];
extern s32 D_L19_001DF758_003B0198;
extern s32 D_L19_0021C260_003B0198[];
extern s32 soldier_init_us(u8 *);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern s32 func_L01_0044FCD0(void *, void *, s32, s32, s32);
extern s32 func_0039FE80(s32, s32, u8 *);
extern void soldier_voice_line_us(u8 *obj, s32 mode);
extern void moby_set_triggered(void *, s32);
extern void moby_group_set_triggered(s32, s32);
extern s32 soldier_break_parts_by_health(u8 *self, f32 a, f32 b, f32 c);
extern s32 func_0037E1D8(s32);
extern s32 soldier_wreck(u8 *obj);
extern void func_003BD360(void *);
extern void moby_killed_us(u8 *, s32, s32);
extern s32 enemy_infection_update_us(void *, void *, s32);
extern void enemy_roster_add(void *, s32);
extern void func_003BDA38(u8 *a0, s32 a1, u8 *a2);
extern void enemy_find_target(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Per-frame update for an enemy moby: sets damage scale, reacts to health changes with sounds and
 * hit effects, removes itself and its child on death (moby_killed), and otherwise adds to the enemy
 * roster and finds a target. Returns 1 if it was removed or handled early. */
s32 soldier_damage_update_us(u8 *obj) {
    u8 *v = *(u8 **)(obj + 0x68);
    V4_3B1E08 p;
    f32 hp;
    s32 n;
    s32 a;
    s32 k;

    if (obj[0x20] == 0 && soldier_init_us(obj) != 0)
        return 1;
    if (obj[0x95] == 5)
        *(f32 *)(v + 0x40) = 0.5f;
    else if (obj[0x42] == 6)
        *(f32 *)(v + 0x40) = 0.75f;
    else
        *(f32 *)(v + 0x40) = 2.0f;
    hp = *(f32 *)(v + 0x30);
    if (obj[0x31] != 0 && vec_distance_squared(D_L19_001E2100_003B0198, obj + 0x10) < 576.0f) {
        moby_ground_probe(obj);
        obj[0x6F] = 0x16;
    }
    n = func_L01_0044FCD0(obj, v + 0x160, 0, 0, 0);
    if (hp != *(f32 *)(v + 0x30)) {
        if (0.0f < *(f32 *)(v + 0x30)) {
            if (*(s16 *)(v + 0x3B2) == 0) {
                func_0039FE80(5, 0, obj);
                *(s16 *)(v + 0x3B2) = *(u16 *)(v + 0x3B0);
            }
            if ((u32)n >= 2)
                soldier_voice_line_us(obj, 0);
        }
        moby_set_triggered(obj, 1);
        k = obj[0x21];
        if (k < D_L19_001DF758_003B0198 && D_L19_0021C260_003B0198[k] != 0)
            moby_group_set_triggered(k, 1);
        soldier_break_parts_by_health(obj, hp, *(f32 *)(v + 0x30), *(s16 *)(v + 0x34));
        if (*(f32 *)(v + 0x30) <= 0.0f && obj[0x95] != 5 && func_0037E1D8(100) <= *(s16 *)(v + 0x3A4))
            soldier_wreck(obj);
    }
    if (v[0x60] != 0 || v[0x5E] != 0 || v[0x3E] == 2) {
        func_003BD360(*(void **)(v + 0x39C));
        moby_killed_us(obj, 0, 3);
        func_003BD360(obj);
        return 1;
    }
    enemy_infection_update_us(obj, v + 0x30, 0);
    if (v[0x5F] != 0) {
        a = 5;
        n = 3;
    } else {
        a = 3;
        n = 1;
    }
    if (((*(unsigned long *)(obj + 0x30) & 0x104100000000L) != 0x4100000000L || *(s32 *)(obj + 0x98) != 0)
        && 0.0f < *(f32 *)(v + 0x30))
        enemy_roster_add(obj, a);
    func_003BDA38(obj, 4, (u8 *)&p);
    if (obj[0x95] == 0)
        enemy_find_target(obj, *(s32 *)(v + 0x350), &p, 0, 0, 0, n, 0, 0, 0, *(f32 *)(v + 0x354), 10.0f, 1.0f);
    else
        enemy_find_target(obj, *(s32 *)(v + 0x358), &p, 0, 0, 0, n, 0, 0, 0, *(f32 *)(v + 0x35C), 10.0f, 1.0f);
    return 0;
}
/* localdecomp:end func_L19_003B0198 */
