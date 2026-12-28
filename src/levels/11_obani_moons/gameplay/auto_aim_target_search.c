#include "common.h"
#include "structs/enemy.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_11.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_11.h"
#include "names/variants/levels/11_obani_moons/gameplay/auto_aim_target_search.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/obani_moons_records.h"

/* localdecomp:start func_L11_003798E8 */
#include "vu0.h"
/* Copies the 16-byte vector at src to dst. */
static __inline__ void vcopy_3798E8(vu0_v4 *dst, vu0_v4 *src) { *(vu0_q *)dst = *(vu0_q *)src; }
extern struct Hero hero;
extern u8 *targetable_mobys[];
extern s32 level_custom_gravity;
extern vu0_v4 coll_hit_point_obani;
extern u8 *coll_hit_moby[];
extern f32 mp_player_details_ticks;
extern f32 D_001DD8C0_sda;
extern s32 gravity_cylinder_mode_annihilation;
__asm__(".extern D_001DD8C4_sda, 4");
__asm__(".extern D_001DD8C0_sda, 4");
__asm__(".extern D_001D6740_sda, 4");
extern void vec_scale(void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern struct DamageRecord *moby_damage_record(void *);
extern f32 fast_atan2(f32, f32);
extern f32 vec_distance_xy(void *, void *);
extern f32 angle_between(f32, f32);
extern f32 vec_distance(void *, void *);
extern f32 vec3_dot(void *, void *);
extern f32 vec_length(void *);
extern f32 fast_asin(f32);
extern void dir_from_angles(void *, f32, f32, f32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ u8 *unk_10;
} AutoAimTargetSearchPvars;


/* Auto-aim search: looks for the best target from origin near the direction given by yaw and
   pitch, requiring a clear line of fire and preferring the previous target. Returns the target
   moby (or 0) and, when found, updates yaw and pitch to point at it. */
u8 *auto_aim_target_search(struct Moby *shooter, vu0_v4 *origin, f32 *yaw, f32 *pitch)
{
    AutoAimTargetSearchPvars *pvars = shooter->pvar;
    vu0_v4 pos;
    vu0_v4 t10;
    vu0_v4 t20;
    u8 *skipped[0x80];
    vu0_v4 t230;
    vu0_v4 t240;
    vu0_v4 t250;
    vu0_v4 t260;
    u8 *ret;
    struct Moby *e;
    struct Moby *o;
    struct DamageRecord *r;
    s32 idx;
    s32 skipped_count;
    s32 hit;
    s32 i;
    s32 j;
    vu0_v4 *pp = &pos;
    f32 acs, len, best_distance, ang_a, ang_b, ang_c, dist, f20, f21;

    best_distance = mp_player_details_ticks;
    pos = *origin;
    ret = 0;
    vec_scale(&t10, &hero.body_moby->matrix[2], 0.5f);
    vec_add_ba(&t20, &hero.body_moby->position, &t10);
    if (coll_line(&t20, pp, 6, hero.body_moby, 0) != 0) {
        vcopy_3798E8(&pos, &coll_hit_point_obani);
        return 0;
    }
    skipped_count = 0;
    idx = 0;
    e = targetable_mobys[0];
    if (e != 0) {
        do {
            s32 type = e->state;
            s32 id;
            if (type == 0xFE) goto next;
            if (type == 0xFD) goto next;
            id = e->oclass;
            if (id == 0x1BC3 || id == 0x189B || id == 0x1D3E || id == 0x1A90) goto next;
            t230 = *(vu0_v4 *)&e->position;
            r = moby_damage_record(e);
            if (r == 0) goto next;
            if (r->life_state == 3) goto next;
            vec_scale(&t240, &e->matrix[2], r->aim_height);
            vec_add_ab(&t230, &t230, &t240);
            if (e != 0 && e->pclass != 0 && e->pclass->kind == 5) {
                hit = 0;
                ang_b = fast_atan2(t230.x - pp->x, t230.y - pp->y);
                ang_a = fast_atan2(vec_distance_xy(pp, &t230), t230.z - pp->z);
                ang_c = angle_between(*yaw, ang_b);
                dist = vec_distance(pp, &t230);
                if (level_custom_gravity != 0 || hero.gravity_boots_on != 0 || gravity_cylinder_mode_annihilation != 0) {
                    if (dist < 2.5f) {
                        f32 d;
                        vec_sub_ab(&t250, &e->position, &hero.body_moby->position);
                        d = vec3_dot(&t250, &hero.body_moby->matrix[2]);
                        if (fabs_asm(d) < 2.0f) {
                            vec_scale(&t260, &hero.body_moby->matrix[2], d);
                            vec_sub_ab(&t250, &t250, &t260);
                            f20 = vec3_dot(&t250, hero.body_moby->matrix);
                            len = vec_length(&t250);
                            if (len != 0.0f) {
                                if (1.5707964f - fast_asin(f20 / len) < DEG_TO_RAD(60.0f)) hit = 1;
                            }
                        }
                    }
                } else {
                    if (dist < 2.5f) {
                        if (angle_between(hero.body_moby->rotation.z, fast_atan2(e->position.x - hero.pos.x, e->position.y - hero.pos.y)) < DEG_TO_RAD(60.0f)) {
                            if (fabs_asm(pp->z - t230.z) < 2.0f) hit = 1;
                        }
                    }
                }
                if (hit != 0) {
                    if (coll_line(pp, &t230, 6, hero.body_moby, 0) == 0) {
                        ret = e;
                        *pitch = -ang_a;
                        *yaw = ang_b;
                        goto done;
                    }
                }
                if (best_distance < dist && e != pvars->unk_10) goto next;
                if (mp_player_details_ticks < dist) goto next;
                dir_from_angles(&t240, dist, *yaw, *pitch + hero.ground_pitch * 0.5f);
                vec_add_ab(&t240, &t240, pp);
                f21 = fast_asin(vec_distance(&t240, &t230) / (dist + dist));
                f21 = f21 + f21;
                if (D_001DD8C0_sda * DEG_TO_RAD(1.0f) < f21) {
                    r = moby_damage_record(e);
                    if (r != 0) {
                        f20 = r->radius;
                        f20 = f20 * 0.125f;
                        acs = fast_asin(f20 / dist);
                        if (f20 < dist) {
                            f21 = f21 - acs;
                            if (f21 < 0.0f) f21 = 0.0f;
                        }
                    }
                }
                if (f21 < D_001DD8C0_sda * DEG_TO_RAD(1.0f)) {
                    hit = 1;
                    t250 = *pp;
                    i = 0;
                    /* Mobys of classes 0x1BC3, 0x189B and 0x1D3E in the way get their collision
                       cleared for the retest; it is restored below. */
                    while (coll_line(&t250, &t230, 6, shooter, 0) != 0 && ++i < 7) {
                        o = coll_hit_moby[0];
                        if (o != 0) {
                            id = o->oclass;
                            if (id == 0x1BC3 || id == 0x189B || id == 0x1D3E) {
                                skipped[skipped_count++] = o;
                                o->collision = 0;
                                if (skipped_count >= 0x80) break;
                                vcopy_3798E8(&t250, &coll_hit_point_obani);
                                continue;
                            }
                            if (o == e) break;
                        }
                        hit = 0;
                        break;
                    }
                    if (hit != 0) {
                        best_distance = dist;
                        *pitch = -ang_a;
                        if (ang_c < DEG_TO_RAD(10.0f)) *yaw = ang_b;
                        ret = e;
                        if (e == pvars->unk_10) return ret;
                    }
                }
            }
        next:
            idx++;
            e = targetable_mobys[idx];
        } while (e != 0);
    }
done:
    for (j = 0; j < skipped_count; j++) {
        struct Moby *p = skipped[j];
        p->collision = p->pclass->collision;
    }
    return ret;
}
/* localdecomp:end func_L11_003798E8 */
