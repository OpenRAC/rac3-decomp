#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "names/variants/levels/07_annihilation_nation/gameplay/blade_bot_hit_blade.h"
#include "pvars/annihilation_nation.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/globals_weapons.h"

/* localdecomp:start func_L07_003CE080 */
#include "vu0.h"
extern struct CollLineResult coll_line_result;
extern struct Hero hero;
extern int hero_moby[];
extern void moby_point_position(void *, s32, void *);
extern void dir_turn_towards(void *, void *, void *, f32, s32);
extern s32 coll_line_damage(void *, void *, void *, s32, s32, s32, s32, f32, f32);

/* Damages along the blade, including points swept since the last trail sample, and counts a hit
   when the hero is struck. */
void blade_bot_hit_blade(struct Moby *moby) {
    vu0_v4 base, tip, blade, last_blade, point;
    struct BladeBotVars *vars = moby->pvar;
    s32 flags = vars->damage.infected ? 0x10001 : 1;
    s32 newest;
    f32 t;

    moby_point_position(moby, 0, &base);
    moby_point_position(moby, 1, &tip);
    if (vars->unk_407 && vars->unk_409) {
        newest = (vars->unk_408 + vars->unk_409 - 1) % 10;
        vec_sub_ba(&last_blade, (u8 *)&vars->unk_2C0[160] + newest * 16, (u8 *)vars->unk_2C0 + newest * 16);
        vec_sub_ab(&blade, &tip, &base);
        t = 1.0f;
        while ((t -= 0.34f) > 0.0f) {
            dir_turn_towards(&point, &last_blade, &blade, t, 0);
            vec_add_ab(&point, &base, &point);
            if (coll_line_damage(moby, &base, &point, flags, 0, 1, 0, (f32)vars->damage.damage3, 2.5f) &&
                coll_line_result.moby == hero.body_moby) {
                vars->unk_406++;
                return;
            }
        }
    }
    if (coll_line_damage(moby, &base, &tip, flags, 0, 1, 0, (f32)vars->damage.damage3, 2.5f) &&
        coll_line_result.moby == (void *)hero_moby[0]) {
        vars->unk_406++;
    }
}
/* localdecomp:end func_L07_003CE080 */
