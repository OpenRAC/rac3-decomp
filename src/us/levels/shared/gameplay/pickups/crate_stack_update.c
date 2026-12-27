#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "common.h"
#include "vu0.h"
#include "structs/gameplay_types.h"
#include "structs/moby.h"
/* localdecomp:start func_L01_0033C4D0 */
typedef struct CrateStackMoby CrateStackMoby;
typedef struct CrateStackVars CrateStackVars;
struct CrateStackVars {
    u8 pad0[0x70];
    f32 carry_pose[4];
    u8 pad80[0x40];
    f32 vc0[4];
    CrateStackMoby *wd0;
    CrateStackMoby *wd4;
    u8 padd8[4];
    s32 wdc;
    f32 fe0;
    s32 we4;
    u8 pade8[0x18];
    f32 pin_pos[4];
    f32 pin_angles[4];
    s32 platform;
    f32 pin_height;
    u8 pad128[4];
    CrateStackMoby *w12c;
};
struct CrateStackMoby {
    u8 pad0[0x10];
    f32 pos[4];
    u8 state;
    u8 pad21[0x15];
    s16 occlusion;
    u8 pad38[0x30];
    CrateStackVars *aux;
    u8 pad6C[0x3E];
    s16 haa;
    u8 padAC[0x10];
    u8 bbc;
    u8 padBD[3];
    f32 mat[12];
    f32 vf0[4];
};

extern s32 D_L01_001DFBC0_0033C4D0;
extern f32 hero_position_us[];
extern u8 coll_hit_point_us_l01[];
extern s32 moby_is_class_500_to_540_us(void *);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern void crate_break_us(void *, s32, s32);
extern void crate_drop_us(void *);
extern f32 approach_float_us(f32 *, f32, f32);
extern void moby_pin_apply(void *, void *, void *, void *, void *, void *);
extern s32 moby_moving_collision_us(void *);
extern void moby_record_motion_us(void *, void *, void *, void *);
extern f32 vec_distance_xy_us(void *, void *);
extern s32 coll_line_us(void *, void *, s32, s32, s32);
extern f32 vec_length_us(void *);


/* Once a frame, updates a whole stack of crates from the bottom up: breaks a crate that lands on
   the hero, moves crates riding a platform, and lets the others fall until they rest on the floor
   or the crate below. A falling explosive crate (class 0x1F9) is set off when it lands hard. */
void crate_stack_update_us(struct Moby *o) {
    f32 pa[4];
    f32 pb[4];
    f32 pc[4];
    f32 d[4];
    f32 loc[4];
    f32 old[4];
    f32 savf0[4];
    f32 delta[4];
    struct Moby *next;
    struct Moby *root;
    CrateStackVars *a;
    u8 *zv;
    s32 hit;
    f32 t;
    u8 k1;
    u8 k2;

    if (o->state == 0) {
        return;
    }
    a = o->pvar;
    if (a->we4 == D_L01_001DFBC0_0033C4D0) {
        return;
    }
    next = o;
    do {
        root = next;
        next = ((CrateStackVars *)root->pvar)->wd4;
    } while (next != 0);
    next = root;
    do {
        o = next;
        a = o->pvar;
        zv = coll_hit_point_us_l01;
        next = a->wd0;
        if (!(a->wdc & 4)) {
            a->wdc &= ~0x10;
        }
        a->wdc &= ~4;
        if (moby_is_class_500_to_540_us(o) == 0) {
            return;
        }
        if (a->wdc & 2) {
            return;
        }
        a->we4 = D_L01_001DFBC0_0033C4D0;
        if (o->state != 0) {
            vec_sub_ab(d, hero_position_us, &o->position.x);
            vec_rotate_by_matrix_us(d, d, &o->matrix[0].x);
            if (fabs_asm(d[0]) < 0.55f && fabs_asm(d[1]) < 0.55f && d[2] < 0.0f) {
                if (-(((struct Hero *)((u8 *)hero_position_us - 0x80))->capsule_top + ((struct Hero *)((u8 *)hero_position_us - 0x80))->radius) < d[2]) {
                    if (o->state == 1 || o->state == 5) {
                        crate_break_us(o, o->oclass == 0x1F9, 0);
                        crate_drop_us(o);
                    }
                }
            }
            a->vc0[2] -= 0.00272222236f;
            a->vc0[2] = a->vc0[2] < -0.3f ? -0.3f : a->vc0[2];
            a->vc0[2] = a->vc0[2] > 0.3f ? 0.3f : a->vc0[2];
            if (a->platform != 0) {
                if (a->wd4 == 0) {
                    a->vc0[3] -= 0.00277777785f;
                    t = approach_float_us(&a->pin_height, 0.0f, fabs_asm(a->vc0[3]));
                    if (t == 0.0f) {
                        a->vc0[3] = 0.0f;
                    }
                } else {
                    a->vc0[3] -= 0.00277777785f;
                    t = approach_float_us(&a->pin_height, a->wd4->aux->pin_height + 1.0f, fabs_asm(a->vc0[3]));
                    if (t == 0.0f) {
                        a->vc0[3] = 0;
                    }
                }
                *(vu0_q *)loc = *(vu0_q *)a->pin_pos;
                loc[2] += a->pin_height;
                if (o != 0) {
                    o->occlusion = 0x7F80;
                }
                *(vu0_q *)old = *(vu0_q *)&o->position.x;
                *(vu0_q *)savf0 = *(vu0_q *)&o->rotation.x;
                moby_pin_apply(o, (void *)a->platform, loc, a->pin_angles, &o->position.x, &o->rotation.x);
                if (((CrateStackUpdatePlatform *)moby_moving_collision_us((void *)a->platform))->unk_3C & 4) {
                    *(vu0_q *)a->pin_pos = *(vu0_q *)loc;
                    a->pin_pos[2] -= a->pin_height;
                }
                vec_sub_ab(delta, &o->position.x, old);
                delta[3] = a->vc0[3];
                *(vu0_q *)a->vc0 = *(vu0_q *)delta;
                moby_record_motion_us(a->carry_pose, a->vc0, savf0, &o->rotation.x);
                if (a->w12c != 0) {
                    *(vu0_q *)a->w12c->pos = *(vu0_q *)&o->position.x;
                }
            } else {
                if (a->wd4 != 0) {
                    t = vec_distance_xy_us(&o->position.x, a->wd4->pos);
                    if (t > 0.707f) {
                        hit = 0;
                        a->wd4 = 0;
                    } else {
                        hit = 0;
                        *(vu0_q *)pc = *(vu0_q *)a->wd4->pos;
                        pc[2] += 1.0f;
                        if (o->position.z + a->vc0[2] < pc[2]) {
                            hit = 1;
                        }
                    }
                }
                if (a->wd4 == 0) {
                    *(vu0_q *)pa = *(vu0_q *)&o->position.x;
                    *(vu0_q *)pb = *(vu0_q *)&o->position.x;
                    pa[2] += a->fe0 * 0.75f;
                    pb[2] += a->vc0[2];
                    hit = coll_line_us(pa, pb, 2, 0, 0);
                    *(vu0_q *)pc = *(vu0_q *)zv;
                }
                if (hit != 0) {
                    if (a->wdc & 0x20) {
                        if (vec_length_us(a->vc0) > 0.00833333377f) {
                            if (o->oclass == 0x1F9 && o->state == 1) {
                                k1 = 5;
                                o->state = k1;
                                k1 = 0;
                                o->class_byte = k1;
                            } else if (a->wd4 != 0) {
                                if (a->wd4->haa == 0x1F9) {
                                    if (a->wd4->state == 1) {
                                        k2 = 5;
                                        a->wd4->state = k2;
                                        k2 = 0;
                                        a->wd4->bbc = k2;
                                    }
                                }
                            }
                        }
                    }
                    o->position.z = pc[2];
                    a->vc0[2] = 0;
                } else {
                    a->wdc |= 4;
                    vec_add_ab(&o->position.x, &o->position.x, a->vc0);
                }
            }
        }
    } while (next != 0);
}
/* localdecomp:end func_L01_0033C4D0 */
