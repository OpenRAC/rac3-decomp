#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_31.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L31_00344FC8 */
#include "vu0.h"
#include "structs/hero.h"
#include "structs/moby.h"

typedef struct {
    u8 weight;
    u8 pad1[0x30 - 1];
} E_00344FC8;

typedef struct {
    u8 pad0[2];
    E_00344FC8 e[8];
    u8 pad182[0x190 - 0x182];
    s32 cursor;
    s32 total;
    u8 pad198[0x1A4 - 0x198];
    u8 count;
    u8 pad1A5;
    u8 mode;
} S_00344FC8;

typedef struct {
    u8 pad0[0x68];
    S_00344FC8 *s;
} VidcomicSpawnerMoby;

extern struct Hero hero;
extern f32 vidcomic_spawn_min_hero_distance;
extern f32 D_L31_001DCFBC;
extern f32 D_L31_001DCFC0;
extern f32 vidcomic_spawn_side_bias;
extern f32 angle_sub(f32, f32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern void vidcomic_spawner_point(void *, s32, f32 *);

/* Returns the index of the spawner entry to use next, by mode: 0 cycles through the entries,
   repeating each by its weight; 1 is a weighted random pick; 2 picks at random among the entries
   on one side of the hero or the other. */
s32 vidcomic_spawner_choose(VidcomicSpawnerMoby *spawner) {
    S_00344FC8 *vars = spawner->s;
    s32 i;
    s32 count;

    if (vars->mode == 1) {
        s32 pick;
        i = 0;
        pick = rand_int(0, vars->total - 1);
        count = vars->count;
        for (; i < count && vars->e[i].weight < pick; pick -= vars->e[i].weight, i++) {
        }
        return i;
    } else if (vars->mode == 2) {
        f32 buf[4];
        f32 a;
        s32 count_a = 0;
        s32 count_b = 0;
        s32 k;
        s32 pick;
        s32 facing_a = 1;

        a = fabs_asm(angle_sub(D_L31_001DCFBC, hero.body_moby->rotation.z));
        if (!(a < fabs_asm(angle_sub(D_L31_001DCFC0, hero.body_moby->rotation.z)))) {
            facing_a = 0;
        }
        for (k = 0; k < 8; k++) {
            f32 x, hx;
            vidcomic_spawner_point(spawner, k, buf);
            x = buf[0];
            hx = hero.body_moby->position.x;
            if (fabs_asm(x - hx) < vidcomic_spawn_min_hero_distance) continue;
            if (vars->e[k].weight == 0xFF) continue;
            if ((x < hx && !facing_a) || (hx < x && facing_a)) {
                count_a++;
            } else {
                count_b++;
            }
        }
        if (vidcomic_spawn_side_bias < rand_range(0.0f, 1.0f) && count_b > 0) {
            pick = rand_int(0, count_b - 1);
            for (k = 0; k < 8; k++) {
                f32 x, hx;
                vidcomic_spawner_point(spawner, k, buf);
                x = buf[0];
                hx = hero.body_moby->position.x;
                if ((x < hx && facing_a) || (hx < x && !facing_a)) {
                    if (vars->e[k].weight != 0xFF) {
                        if (pick <= 0) return k;
                        pick--;
                    }
                }
            }
            return 0;
        } else if (count_a > 0) {
            pick = rand_int(0, count_a - 1);
            for (k = 0; k < 8; k++) {
                f32 x, hx;
                vidcomic_spawner_point(spawner, k, buf);
                x = buf[0];
                hx = hero.body_moby->position.x;
                if ((x < hx && !facing_a) || (hx < x && facing_a)) {
                    if (vars->e[k].weight != 0xFF) {
                        if (pick <= 0) return k;
                        pick--;
                    }
                }
            }
            return 0;
        }
        return 0;
    } else if (vars->mode == 0) {
        u8 count_all;
        s32 cursor;
        s32 total = 0;
        i = 0;
        if (vars->cursor >= vars->total) {
            vars->cursor -= vars->total;
        }
        if ((count_all = vars->count) != 0) {
            cursor = vars->cursor;
            if (vars->e[0].weight <= cursor) {
                do {
                    total += vars->e[i].weight;
                    i++;
                } while (i < count_all && vars->e[i].weight + total <= cursor);
            }
        }
        if (i == vars->count) i = 0;
        vars->cursor++;
        return i;
    }
    return 0;
}
/* localdecomp:end func_L31_00344FC8 */
