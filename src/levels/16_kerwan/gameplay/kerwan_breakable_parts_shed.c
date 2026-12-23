#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_16.h"
#include "names/levels/shared.h"

typedef struct KerwanBreakableMoby {
    u8 pad00[0x68];
    f32 *f68;
    u8 pad6C[0x10];
    u16 f7C;
    u8 pad7E[0x1A];
    s32 f98;
} KerwanBreakableMoby;
typedef struct KerwanBreakableHit {
    u8 pad00[0x2C];
    f32 f2C;
} KerwanBreakableHit;

/* localdecomp:start func_L16_003E26E8 */
#include "vu0.h"
/* Reacts to a hit on the object with breakable parts: throws sparks and dust at the hit
   according to how much health is gone, and knocks off parts, choosing among them by the
   direction of the hit. */
void kerwan_breakable_parts_shed(KerwanBreakableMoby *moby, KerwanBreakableHit *hit) {
    extern void vec_set_length(void *, void *, f32);
    extern f32 vec3_dot(void *, void *);
    extern f32 fast_asin(f32);
    extern void kerwan_breakable_dust(u8 *, vu0_q *);
    extern void kerwan_breakable_sparks(u8 *, vu0_q *);
    extern void kerwan_breakable_pieces_throw(u8 *, vu0_q *, s32);
    extern s32 rand_below(s32);
    extern void kerwan_breakable_part_remove(char *, int);
    extern void bangle_break_off(u8 *, s32);
    f32 sector_angles[9] = {0.0f, 0.785398185f, 1.57079637f, 2.356194496f, 3.14159274f, 3.92699075f, 4.71238899f, 5.497787f, 6.28318548f};
    u8 a[5] = {4,5,6,7,8};
    u8 b[5] = {4,6,5,7,8};
    u8 c[5] = {6,7,5,4,8};
    u8 d[5] = {7,6,8,5,4};
    u8 e[5] = {8,7,5,6,4};
    u8 f[5] = {8,5,7,6,4};
    u8 g[5] = {5,6,8,7,4};
    u8 h[5] = {5,4,6,8,7};
    u8 *part_orders[8] = {a,b,c,d,e,f,g,h};
    vu0_v4 to_hit;
    u8 *pvars = (u8 *)moby->f68;
    f32 angle;
    s32 damage_stage, i, j, k, part;
    u8 *part_order;
    s32 part_mask;
    vec_sub_ab(&to_hit, hit, (u8 *)moby + 0x10);
    to_hit.z = 0.0f;
    vec_set_length(&to_hit, &to_hit, 1.0f);
    angle = fabs_asm(fast_asin(vec3_dot(&to_hit, (u8 *)moby + 0xD0)) - 1.57079637f);
    if (vec3_dot(&to_hit, (u8 *)moby + 0xC0) > 0.0f) angle = 6.28318548f - angle;
    damage_stage = 9 - (s32)(*(f32 *)pvars / *(s16 *)(pvars + 4) * 9.0f);
    angle += 0.392699093f;
    if (damage_stage != 0) kerwan_breakable_dust((u8 *)moby, (vu0_q *)hit);
    if (damage_stage < 7) kerwan_breakable_sparks((u8 *)moby, (vu0_q *)hit);
    if (damage_stage < 5) {
        if (rand_below(3)) kerwan_breakable_pieces_throw((u8 *)moby, (vu0_q *)hit, 2);
        for (i=0; i<damage_stage; i++) {
            if ((moby->f7C >> i) & 1) kerwan_breakable_part_remove((char *)moby, i);
        }
        return;
    damaged:
        bangle_break_off((u8 *)moby, part);
        return;
    } else {
        part_order = b;
        for (j = 0; j < 8; j++) {
            if (sector_angles[j] < angle && angle <= sector_angles[j + 1]) {
                u8 *t = part_orders[j];
                part_order = t;
                break;
            }
        }
        part_mask = moby->f7C;
        for (k=0; k<5; k++) {
            part = part_order[k];
            if (!((part_mask >> part) & 1)) {
                continue;
            }
            if (damage_stage + *(s16 *)(pvars+0x36) >= 10) {
                goto damaged;
            }
        }
    }
}
/* localdecomp:end func_L16_003E26E8 */
