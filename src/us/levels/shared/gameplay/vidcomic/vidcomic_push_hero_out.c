#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"

/* localdecomp:start func_L31_003468E0 */
#include "vu0.h"


extern struct Hero hero_us;
extern f32 D_L31_001E9220_003468E0 __attribute__((section(".data")));
extern s32 D_L31_001DF3C0_003468E0;
extern f32 D_L31_001DD01C_003468E0;
__asm__(".extern D_L31_001DD01C_003468E0, 4");
extern f32 D_L31_001DD020_003468E0;
__asm__(".extern D_L31_001DD020_003468E0, 4");
extern f32 D_L31_001DD024_003468E0;
__asm__(".extern D_L31_001DD024_003468E0, 4");
extern s32 D_L31_001DD028_003468E0;
__asm__(".extern D_L31_001DD028_003468E0, 4");
extern f32 D_L31_001DD030_003468E0;
__asm__(".extern D_L31_001DD030_003468E0, 4");
extern f32 func_L30_0034BF98_003468E0(u8 *);
extern f32 lerp_us(f32, f32, f32);
extern s32 coll_line_us(void *, void *, s32, void *, s32);

/* Keeps the hero from overlapping an upright body at pos (height a, half-width tapering from b):
   pushes him along x, stopping at walls, at most once per frame. */
void vidcomic_push_hero_out_us(vu0_v4 *pos, f32 a, f32 b) {
    vu0_v4 v;
    vu0_v4 w;
    f32 top;
    f32 m;
    f32 f;
    f32 d;

    f = func_L30_0034BF98_003468E0((u8 *)hero_us.body_moby);
    top = hero_us.pos.z;
    if (top + f < pos->z) {
        return;
    }
    if (pos->z + a < top) {
        return;
    }
    m = (top < pos->z) ? pos->z : top;
    f = lerp_us(b, 0.0f, (m - pos->z) / a);
    if (f + D_L31_001DD01C_003468E0 < fabs_asm(pos->x - hero_us.pos.x)) {
        return;
    }
    if ((0.0f < hero_us.intended_vel.x && hero_us.pos.x < pos->x) ||
        (hero_us.intended_vel.x < 0.0f && pos->x < hero_us.pos.x)) {
        hero_us.carry_accum.x -= hero_us.intended_vel.x;
    }
    v = *pos;
    v.z += D_L31_001DD020_003468E0;
    w = v;
    if (hero_us.pos.x < pos->x) {
        d = (0.0f < (pos->x - f - D_L31_001DD01C_003468E0 - hero_us.pos.x)) ? 0.0f : (pos->x - f - D_L31_001DD01C_003468E0 - hero_us.pos.x);
        w.x -= f + (D_L31_001DD01C_003468E0 + D_L31_001DD01C_003468E0);
        if (coll_line_us(&v, &w, 2, hero_us.body_moby, 0)) {
            d = ((D_L31_001E9220_003468E0 - hero_us.pos.x + D_L31_001DD01C_003468E0) < d) ? d : (D_L31_001E9220_003468E0 - hero_us.pos.x + D_L31_001DD01C_003468E0);
        }
        v.z += D_L31_001DD024_003468E0 - D_L31_001DD020_003468E0;
        w.z = v.z;
        if (coll_line_us(&v, &w, 2, hero_us.body_moby, 0)) {
            d = ((D_L31_001E9220_003468E0 - hero_us.pos.x + D_L31_001DD01C_003468E0) < d) ? d : (D_L31_001E9220_003468E0 - hero_us.pos.x + D_L31_001DD01C_003468E0);
        }
        d = (d < 0.0f) ? d : 0.0f;
    } else {
        d = ((pos->x + f + D_L31_001DD01C_003468E0 - hero_us.pos.x) < 0.0f) ? 0.0f : (pos->x + f + D_L31_001DD01C_003468E0 - hero_us.pos.x);
        w.x += f + (D_L31_001DD01C_003468E0 + D_L31_001DD01C_003468E0);
        if (coll_line_us(&v, &w, 2, hero_us.body_moby, 0)) {
            d = (d < (D_L31_001E9220_003468E0 - hero_us.pos.x - D_L31_001DD01C_003468E0)) ? d : (D_L31_001E9220_003468E0 - hero_us.pos.x - D_L31_001DD01C_003468E0);
        }
        v.z += D_L31_001DD024_003468E0 - D_L31_001DD020_003468E0;
        w.z = v.z;
        if (coll_line_us(&v, &w, 2, hero_us.body_moby, 0)) {
            d = (d < (D_L31_001E9220_003468E0 - hero_us.pos.x - D_L31_001DD01C_003468E0)) ? d : (D_L31_001E9220_003468E0 - hero_us.pos.x - D_L31_001DD01C_003468E0);
        }
        d = (0.0f < d) ? d : 0.0f;
    }
    if (D_L31_001DF3C0_003468E0 != D_L31_001DD028_003468E0) {
        D_L31_001DD028_003468E0 = D_L31_001DF3C0_003468E0;
        hero_us.pos.x += d / (D_L31_001DD030_003468E0 * 60.0f);
    }
}
/* localdecomp:end func_L31_003468E0 */
