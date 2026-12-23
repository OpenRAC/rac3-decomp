#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "names/variants/levels/07_annihilation_nation/gameplay/blade_bot_hit_blade.h"

/* localdecomp:start func_L07_003CE080 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Vec_003CE080;
typedef struct { u8 pad[0x18]; void *hit; } BladeBotLineResult;
extern BladeBotLineResult coll_line_result;
typedef struct { u8 pad[0x25C0]; void *body_moby; } BladeBotHeroRecord;
extern BladeBotHeroRecord hero;
extern int hero_moby[];
extern void moby_point_position(void *, s32, void *);
extern void dir_turn_towards(void *, void *, void *, f32, s32);
extern s32 coll_line_damage(void *, void *, void *, s32, s32, s32, s32, f32, f32);

/* Damages along the blade, including points swept since the last trail sample, and counts a hit
   when the hero is struck. */
void blade_bot_hit_blade(u8 *moby) {
    Vec_003CE080 base, tip, blade, last_blade, point;
    u8 *vars = *(u8 **)(moby + 0x68);
    s32 flags = vars[0x5F] ? 0x10001 : 1;
    s32 newest;
    f32 t;

    moby_point_position(moby, 0, &base);
    moby_point_position(moby, 1, &tip);
    if (vars[0x407] && vars[0x409]) {
        newest = (vars[0x408] + vars[0x409] - 1) % 10;
        vec_sub_ba(&last_blade, vars + 0x360 + newest * 16, vars + 0x2C0 + newest * 16);
        vec_sub_ab(&blade, &tip, &base);
        t = 1.0f;
        while ((t -= 0.34f) > 0.0f) {
            dir_turn_towards(&point, &last_blade, &blade, t, 0);
            vec_add_ab(&point, &base, &point);
            if (coll_line_damage(moby, &base, &point, flags, 0, 1, 0, (f32)vars[0x46], 2.5f) &&
                coll_line_result.hit == hero.body_moby) {
                vars[0x406]++;
                return;
            }
        }
    }
    if (coll_line_damage(moby, &base, &tip, flags, 0, 1, 0, (f32)vars[0x46], 2.5f) &&
        coll_line_result.hit == (void *)hero_moby[0]) {
        vars[0x406]++;
    }
}
/* localdecomp:end func_L07_003CE080 */
