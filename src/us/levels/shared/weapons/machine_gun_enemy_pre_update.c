#include "common.h"
#include "names/us/levels/level_28.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L05_003C6080 (src/levels/shared/L05_003C4F88.c); cf. `amoeboid_small_take_hit`.
 * `enemy_find_target` takes its floats at parameters 3, 4 and 13 (float-position sweep). */

/* localdecomp:start func_L05_003C3F88 */
typedef struct { u8 b[0x80]; } Snd80_003C3F88;
extern Snd80_003C3F88 sound_slots_base_us[];
extern s32 level_current_us;

extern s32 machine_gun_enemy_init_us(void);
extern s32 func_0039FE80(s32, s32, void *);
extern void machine_gun_enemy_die(void *);
extern s32 func_L01_0044FCD0(void *, void *, s32, s32, s32);
extern void machine_gun_enemy_alert_group(void *);
extern void moby_bangles_break_by_health_us(void *, void *, void *);
extern s32 enemy_infection_update_us(void *, void *, s32);
extern void enemy_roster_add(void *, s32);
extern void enemy_find_target(void *, s32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, f32);

/* Per-frame enemy update: re-acquires its sound slot, handles death, damage via probably
 * enemy_take_hit and a flinch timer, then registers with enemy_roster_add and sets its animation
 * with enemy_find_target; returns 1 when it dies. */
s32 machine_gun_enemy_pre_update_us(u8 *o) {
    u8 *t;
    s32 id;
    Snd80_003C3F88 *e;

    t = *(u8 **)(o + 0x68);
    if (o[0x20] == 0) {
        if (machine_gun_enemy_init_us() != 0) {
            return 1;
        }
    }
    id = *(s32 *)(t + 0x420);
    if (id == -1 || (e = &sound_slots_base_us[id], *(u8 **)&e->b[0xDC] != o) || e->b[0xD0] == 0) {
        *(s32 *)(t + 0x420) = func_0039FE80(3, 4, o);
    }
    if (t[0x3E] == 2) {
        machine_gun_enemy_die(o);
        return 1;
    }
    if (o[0xBC] != 0) {
        o[0xBC] = o[0xBC] - 1;
    }
    if (o[0x20] == 4 && level_current_us == 0xB) {
        if (func_L01_0044FCD0(o, t + 0x160, 0, 0, 1) != 0) {
            if (o[0xBC] == 0) {
                func_0039FE80(4, 0, o);
                o[0xBC] = 0x1E;
            }
            *(s16 *)(t + 0x42A) = 1;
            machine_gun_enemy_alert_group(o);
        }
    } else {
        if (func_L01_0044FCD0(o, t + 0x160, 0, 0, 0) != 0) {
            if (o[0xBC] == 0) {
                func_0039FE80(4, 0, o);
                o[0xBC] = 0x1E;
            }
            *(s16 *)(t + 0x42A) = 1;
            machine_gun_enemy_alert_group(o);
        }
    }
    moby_bangles_break_by_health_us(o, t + 0x240, t + 0x30);
    enemy_infection_update_us(o, t + 0x30, 0);
    if (t[0x5E] != 0) {
        machine_gun_enemy_die(o);
        return 1;
    }
    if (t[0x5F] != 0) {
        enemy_roster_add(o, 5);
        if (o[0x95] == 0) {
            enemy_find_target(o, *(s32 *)(t + 0x2E0), *(f32 *)(t + 0x2E4), 10.0f, 0, 0, 0, 0, 3, 0, 0, 0, 1.0f);
        } else {
            enemy_find_target(o, *(s32 *)(t + 0x2E8), *(f32 *)(t + 0x2EC), 10.0f, 0, 0, 0, 0, 3, 0, 0, 0, 1.0f);
        }
    } else {
        enemy_roster_add(o, 3);
        if (*(s16 *)(t + 0x42A) != 0) {
            enemy_find_target(o, -1, 256.0f, 256.0f, 0, 0, 0, 0, 1, 0, 0, 0, 1.0f);
        } else if (o[0x95] == 0) {
            enemy_find_target(o, *(s32 *)(t + 0x2E0), *(f32 *)(t + 0x2E4), 10.0f, 0, 0, 0, 0, 1, 0, 0, 0, 1.0f);
        } else {
            enemy_find_target(o, *(s32 *)(t + 0x2E8), *(f32 *)(t + 0x2EC), 10.0f, 0, 0, 0, 0, 1, 0, 0, 0, 1.0f);
        }
    }
    return 0;
}
/* localdecomp:end func_L05_003C3F88 */
