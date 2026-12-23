#include "common.h"
#include "names/us/levels/level_21.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L21_003A80D0 */
typedef struct S_003A80D0 {
    u8 pad00[0x30];
    f32 f30;
    s16 h34;
    u8 pad36[0xD0 - 0x36];
    u8 bD0[0x11];
    u8 bE1;
    u8 bE2;
    u8 padE3[0x280 - 0xE3];
    u8 b280[0x84];
    s16 h304;
    u8 pad306[8];
    s16 h30E;
} S_003A80D0;

typedef struct ObaniBossDamage {
    u8 pad00[0x20];
    s32 w20;
    u8 pad24[8];
    f32 f2C;
} ObaniBossDamage;

extern u8 story_flags_us[];
extern u8 camera_position_obani_draco_us[];
extern u8 obani_arena_center_us;
extern f32 D_L21_001DCF80;

extern void func_00399F90(void);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern ObaniBossDamage *damage_queue_get(void *, s32, s32);
extern s32 func_0037E1D8(s32);
extern s32 func_0037E208(s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 func_L01_0044FCD0(void *, void *, s32, s32, s32);
extern s32 func_003883C8(void *);
extern void enemy_roster_add(void *, s32);
extern void enemy_find_target(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern void joint_layer_target_scale_by_flag_us(void *, void *, s32, s32, f32);

/* Updates an enemy moby each frame: advances a flag bit chain, tracks its health against the hit's
 * damage, picks a hurt state at random, tunes its eye colour bytes by health, applies
 * func_L01_0044FCD0, and adds it to the enemy roster while alive. */
void obani_boss_upkeep_us(u8 *o) {
    S_003A80D0 *s;
    ObaniBossDamage *t;
    s32 i;
    f32 d;
    f32 k;

    s = *(S_003A80D0 **)(o + 0x68);
    if ((*(unsigned long *)(o + 0x90) & 0xFFFF00FF00000000UL) == 0) {
        for (i = 0; i < 7; i++) {
            if ((u32)i < 8 && ((story_flags_us[0xD5] >> i) & 1)) {
                u32 j;
                story_flags_us[0xD5] &= ~(1 << i);
                func_00399F90();
                j = i + 1;
                if (j < 8) {
                    story_flags_us[0xD5] |= 1 << j;
                }
                func_00399F90();
                break;
            }
        }
    }
    if (o[0x31] != 0) {
        if (vec_distance_squared(camera_position_obani_draco_us, o + 0x10) < 1024.0f) {
            moby_ground_probe(o);
            o[0x6F] = 0x1E;
        }
    }
    t = damage_queue_get(o, -1, 0);
    if (t != 0) {
        f32 f3 = s->f30;
        f32 diff = f3 - t->f2C;
        f32 scaled = (f32)(s->h34 * s->h304) * 0.01f;
        if (diff < scaled) {
            t->f2C = (f3 - scaled) + 1.0f;
        }
    }
    if (o[0x20] == 0xD && t != 0) {
        if (func_0037E1D8(4) == 0) {
            o[0xA8] = 0xFF;
            moby_set_state(o, func_0037E208(14, 15), -1);
        }
    }
    if (o[0x20] != 0x17) {
        if (s->h30E != 0) {
            s->bE1 = 0xFF;
            s->bE2 = 0xFF;
        } else {
            s->bE1 = 0x15;
            s->bE2 = 0x17;
        }
    }
    if (s->f30 <= 0.0f) {
        s->bE1 = 0x15;
        s->bE2 = 0x17;
    }
    if (o[0x20] != 0x17 || s->f30 <= 0.0f) {
        func_L01_0044FCD0(o, s->bD0, 0, 0, 0);
    }
    if (t != 0 && t->w20 != 0 && s->h30E == 0) {
        s->h30E = 0x5A;
    } else {
        func_003883C8(&s->h30E);
    }
    if ((*(unsigned long *)(o + 0x30) & 0x104100000000UL) == 0x4100000000UL && *(s32 *)(o + 0x98) == 0) {
    } else {
        if (0.0f < s->f30) {
            enemy_roster_add(o, 3);
        }
    }
    enemy_find_target(o, -1, &obani_arena_center_us, 0, 0, 0, 2, 0, 0, 0, D_L21_001DCF80, 10.0f, 1.0f);
    if (*(u16 *)(o + 0x96) <= 0xFFFE) {
        *(u16 *)(o + 0x96) += 1;
    }
    joint_layer_target_scale_by_flag_us(o, s->b280, 5, 1, 2.5f);
}
/* localdecomp:end func_L21_003A80D0 */
