#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d6694.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "names/variants/levels/shared/enemies/enemy_find_target.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/enemy.h"

extern struct Hero hero;
extern s32 level_custom_gravity;
extern s16 D_L01_001E0180_00456270[32] __attribute__((section(".sdata")));   /* [0] = count, then moby indices */
extern u8 *moby_array;
extern s32 enemy_roster_count;
extern void *enemy_roster_mobys[];
extern int enemy_roster_teams[];
extern s16 qwack_duck_moby_list[32] __attribute__((section(".sdata")));

/* Pins: mode == 0 arm: `1` pinned in $3 and kept live by a volatile asm use, target store
 * in a do-while(0), `hb = &`hero`` + two `__asm__("" : "+r"(hb))`, asm between the kind stores (see FAKEMATCH
 * notes there). Why target-first gave 10-295: reload's round-robin spill reg (last_spill_reg) picks $v1 for the
 * lui remat when $3 is dead, flipping v0/v1 in every later reload; and local-alloc fake lifetimes alternate regs. */
#include "common.h"
#include "vu0.h"
#include "structs/save_types.h"

/* localdecomp:start func_L01_00456C98 */
typedef struct {
    /* 0x00 */ vu0_q pos;
    /* 0x10 */ u8 *target;
    /* 0x14 */ s16 valid;
    /* 0x16 */ u8 pad16[6];
    /* 0x1C */ s16 kind;
} SeekerTarget;
extern s32 game_mode_current;
extern void moby_add_local_offset(void *, void *, f32, f32, f32);
extern f32 enemy_target_score(struct Moby *a, struct Moby *b, f32 scale, s32 c, s32 d, s32 e, s32 g);
extern struct Moby *enemy_find_target_in_zone(f32 scale, struct Moby *source, s32 index, s32 *out, s32 team, s32 c, s32 d, s32 check, s32 g);
extern int enemy_target_in_range(struct Moby *p, u8 *q, f32 f12, f32 f13);

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 unk_08;
} EnemyFindTargetOut;

typedef struct {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ void *unk_0C;
} EnemyFindTargetVarsView;


/* Chooses a seeker's target, a zone's or else the best of the hero, roster enemies and class
   0xCB and 7107 mobys in range, and writes it with its aim point to the record at pvars +0xC.
   Returns 1 when a target was found; the default is the hero's position. */
s32 enemy_find_target(struct Moby *seeker, s32 zone, void *position, s32 ignore_hero_state, s32 exclude_hero, s32 skip_same_class, s32 team, s32 zone_check_line, f32 radius, f32 height, f32 scale, u8 check_line, u8 no_hero_bonus) {
    vu0_q origin[1];
    s32 kind;
    SeekerTarget *out;
    struct Moby *item;
    struct Moby *best;
    s32 best_kind;
    s32 i;
    f32 score, distance;
    struct DamageRecord *vars;
    struct Hero *hb;

    if (!(seeker->mode_flags & 0x20)) return 0;
    out = (((EnemyFindTargetVarsView *)seeker->pvar)->unk_0C);
    if (position) origin[0] = *(vu0_q *)position;
    else origin[0] = *(vu0_q *)&seeker->position;
    out->target = hero.body_moby;
    out->pos = *(vu0_q *)&hero.body_center;
    out->kind = 0;
    out->valid = 0;
    if (!ignore_hero_state) {
        if (game_mode_current) return 0;
        if (hero.state == 116) return 0;
    }
    if (zone != -1) {
        item = enemy_find_target_in_zone(scale, seeker, zone, &kind, team, exclude_hero, zone_check_line, check_line, no_hero_bonus);
        if (item) {
            if (exclude_hero) {
                if (item != hero.body_moby
                    && !(skip_same_class && item->oclass == seeker->oclass)) {
                    /* do-while(0): flow1 weights these refs by loop depth, so global-alloc's allocno priority of
                       `out` stays above the else-path loop counter ($s1/$s2); rac2 src/pal/game/0034F068-menu-g8.c */
                    do {
                        out->target = item;
                        out->valid = 1;
                        out->kind = kind;
                    } while (0);
                    if (item != hero.body_moby) {
                        out->pos = *(vu0_q *)&item->position;
                        vars = moby_damage_record(item);
                        if (vars) {
                            if (!level_custom_gravity) {
                            add:
                                ((EnemyFindTargetOut *)out)->unk_08 += vars->aim_height;
                            } else moby_add_local_offset(item, out, 0.0f, 0.0f, vars->aim_height);
                            best = item; /* dead store (flow1 deletes it): keeps the label after the call until flow1,
                               which then adds the call's USE that jump2 needs; rac3 `shock_blaster_update` (#254, L01_0036B670.c) */
                        }
                    }
                }
            } else {
                if (!(skip_same_class && item->oclass == seeker->oclass)) {
                    {
                        /* FAKEMATCH: `1` pinned in $v1 (retail's valid reg); kept live up to the volatile asm below,
                           so reload's round-robin gives the rematerialized lui of `hero` $v0, not $v1 */
                        register s32 one __asm__("$3") = 1;
                        /* do-while(0): its LOOP_END makes the valid store the sched barrier after the target store */
                        do {
                            out->target = item;
                        } while (0);
                        out->valid = one;
                        hb = &hero;
                        /* FAKEMATCH: two empty asms lengthen hb's chain so sched1 puts the lo_sum before the kind load
                           (kind then gets $v0 and loads after addiu $a0) */
                        __asm__("" : "+r"(hb));
                        __asm__("" : "+r"(hb));
                        out->kind = kind;
                        /* FAKEMATCH: volatile asm uses `one` (keeps $v1 live past the lo_sum) and splits the two kind
                           loads, so local-alloc's fake lifetimes give both $v0 and the hero load $v1 */
                        __asm__ volatile("" : : "r"(one));
                        out->kind = kind;
                    }
                    if (item != hb->body_moby) {
                        out->pos = *(vu0_q *)&item->position;
                        vars = moby_damage_record(item);
                        if (vars) {
                            if (!level_custom_gravity) goto add; /* shares the add above: jump2 order, see header */
                            moby_add_local_offset(item, out, 0.0f, 0.0f, vars->aim_height);
                        }
                    }
                }
            }
        }
        return out->valid;
    } else {
        if (hero.state == 49) height = 60.0f;
        distance = 9999999.0f;
        best = 0;
        best_kind = 0;
        if (!exclude_hero) {
            item = hero.body_moby;
            if (enemy_target_in_range(item, origin, radius, height)) {
                score = enemy_target_score(seeker, item, scale, 0, 0, check_line, no_hero_bonus);
                if (score < distance) { best = item; best_kind = 1; distance = score; }
            }
        }
        if (!exclude_hero) {
            for (i = 1; i <= D_L01_001E0180_00456270[0]; i++) {
                item = moby_array + (D_L01_001E0180_00456270[i] << 8);
                if (item && item->oclass == 203 && item->state != 254 && item->state != 253 && item->state == 3) {
                    if (enemy_target_in_range(item, origin, radius, height)) {
                        /* do-while(0): rac2 src/pal/game/0034F068-menu-g8.c precedent; fixes f21/f22 */
                        do {
                            score = enemy_target_score(seeker, item, scale, exclude_hero, 0, check_line, no_hero_bonus);
                            if (score < distance) { best = item; best_kind = 2; distance = score; }
                        } while (0);
                    }
                }
            }
        }
        for (i = 0; i < enemy_roster_count; i++) {
            item = enemy_roster_mobys[i];
            if (skip_same_class && item->oclass == seeker->oclass) continue;
            if (enemy_target_in_range(item, (u8 *)origin, radius, height) && item && item->state != 254 && item->state != 253 && item != seeker) {
                score = enemy_target_score(seeker, item, scale, exclude_hero, 0, check_line, no_hero_bonus);
                if (score < distance) {
                    if (team) {
                        if (enemy_roster_teams[i] != team) continue;
                        best = item; best_kind = enemy_roster_teams[i]; distance = score;
                    } else { best = item; best_kind = 3; distance = score; }
                }
            }
        }
        if (!exclude_hero) {
            for (i = 1; i <= qwack_duck_moby_list[0]; i++) {
                item = moby_array + (qwack_duck_moby_list[i] << 8);
                if (item && item->oclass == 7107 && item->state != 254 && item->state != 253) {
                    if (enemy_target_in_range(item, origin, radius, height)) {
                        score = enemy_target_score(seeker, item, scale, exclude_hero, 0, check_line, no_hero_bonus);
                        if (score < distance) { best = item; best_kind = 4; distance = score; }
                    }
                }
            }
        }
        if (best) {
            out->valid = 1; out->kind = best_kind; out->target = best;
            if (best == hero.body_moby) out->pos = *(vu0_q *)&hero.body_center;
            else {
                out->pos = *(vu0_q *)&best->position;
                vars = moby_damage_record(best);
                if (vars) {
                    if (level_custom_gravity) moby_add_local_offset(best, out, 0.0f, 0.0f, vars->aim_height);
                    else ((EnemyFindTargetOut *)out)->unk_08 += vars->aim_height;
                }
            }
        }
    }
    return out->valid;
}
/* localdecomp:end func_L01_00456C98 */
