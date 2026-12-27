#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"
#include "structs/moby_types.h"
#include "structs/mp_hero.h"

/* localdecomp:start func_L39_00554508 */
#include "vu0.h"


extern struct CollResult coll_result_mp_us;
extern struct Moby *coll_query_moby_list_us[];
extern f32 level_death_height_l39_us;

extern s32 ball_damage_us(void *, s32, f32, void *, s32);
extern MoveCollideGuber *moby_get_guber(void *);
extern f32 coll_sphere_cast(void *, void *, f32, s32, void *);
extern s32 collision_hit_material_us(void);
extern f32 vec3_dot_us(void *, void *);
extern void vec_scale_us(void *, void *, f32);
extern void vec_set_length_us(void *, void *, f32);
extern s32 coll_sphere_push(void *, f32, s32, void *);
extern s32 func_L01_003FBAF8(void *, f32, s32);

static __inline__ MoveCollideGuber *alive_00554E60(struct Moby *m) {
    MoveCollideGuber *e = moby_get_guber(m);
    if (e == 0) {
        return 0;
    }
    if (e->flags & 0x0F000000) {
        return 0;
    }
    return e;
}

/* Moves a moby towards a target point as a sphere of the given radius, sliding along what it
   hits, raised by height (plus step) and capped at a ceiling unless that is -1. Returns 0 for
   nothing hit, 1 for a wall or steep surface, 2 for ground, 3 for a deadly surface or a moving
   vehicle (class 0x107C or 0x107E), 4 for below the level's death height. */
s32 moby_move_collide_mp_us(struct Moby *obj, vu0_v4 *target, struct MpHero *hero, f32 radius, f32 step, f32 height, f32 ceil) {
    vu0_v4 dst;
    vu0_v4 *d;
    vu0_v4 dir;
    vu0_v4 slide;
    vu0_v4 normal;
    vu0_v4 push;
    vu0_v4 saved;
    struct Moby *list[4];
    vu0_v4 next;
    s32 retried;
    s32 nlist;
    s32 cnt;
    u32 state;
    s32 n;
    s32 i;
    s32 j;
    s32 k;
    s32 hit;
    f32 t;
    f32 top;
    f32 dp;
    MoveCollideGuber *e;
    struct Moby *g;

    state = 0;
    d = &dst;
    *(vu0_q *)d = *(vu0_q *)target;
    saved = obj->position;
    n = ball_damage_us(&obj->position, 0, 1.5f, obj, 0);
    retried = 0;
    nlist = 0;
    for (cnt = 0, i = 0; i < n; i++) {
        if (alive_00554E60(coll_query_moby_list_us[i]) != 0) {
            nlist++;
            coll_query_moby_list_us[i]->collision = 0;
            list[cnt++] = coll_query_moby_list_us[i];
        }
    }
    obj->position.z += height + step;
    d->z += height + step;
    vec_sub_ab(&dir, d, &obj->position);
    t = coll_sphere_cast(&obj->position, d, radius, 0x84, obj);
retry:
        k = collision_hit_material_us();
        if (k == 13 || k == 11 || k == 3) {
            state = 3;
        }
        if (k == 12) {
            obj->position = saved;
            return 1;
        }
        if (0.0f < t && t < 1.0f) {
            g = coll_result_mp_us.moby;
            if (g != 0 && (g->oclass == 0x107C || g->oclass == 0x107E)) {
                e = moby_get_guber(g);
                if (fabs_asm(e->unk_310) > 0.03333333507180214f) {
                    if (hero != 0) {
                        *(u32 *)&hero->killer_uid = e->unk_2D8 != 0 ? *e->unk_2D8 : 0xFFFFFFFF;
                        hero->unk_24D0 = -1;
                    }
                    state = 3;
                }
            }
            *(vu0_q *)&normal = *(vu0_q *)&coll_result_mp_us.normal;
            k = collision_hit_material_us();
            if (k == 13 || k == 11 || k == 3) {
                state = 3;
            }
            if (state != 3) {
                if (coll_result_mp_us.normal.z > 0.7f && k != 12) {
                    state = 2;
                } else if (state != 2) {
                    state = 1;
                }
            }
            dp = vec3_dot_us(&dir, &normal);
            vec_scale_us(&push, &normal, dp * -1.01f);
            vec_scale_us(&slide, &dir, t);
            vec_add_ba(&dir, &dir, &push);
            vec_scale_us(&push, &normal, 0.007f);
            vec_add_ba(&slide, &slide, &push);
            vec_add_ab(&obj->position, &obj->position, &slide);
            if (retried == 0) {
                vec_scale_us(&dir, &dir, 1.0f - t);
                vec_add_ba(&next, &obj->position, &dir);
                t = coll_sphere_cast(&obj->position, &next, radius, 0x84, obj);
                if (t < 1.0f) {
                    if (0.0f <= t) {
                        retried = 1;
                        goto retry;
                    }
                } else {
                    vec_add_ab(&obj->position, &obj->position, &dir);
                }
            }
        } else if (t == 0.0f) {
            if (coll_sphere_push(d, radius, 4, obj) == 0 && func_L01_003FBAF8(d, radius, 0) == 0) {
                obj->position = *d;
            } else {
                g = coll_result_mp_us.moby;
                if (g != 0 && (g->oclass == 0x107C || g->oclass == 0x107E)) {
                    if (fabs_asm(moby_get_guber(g)->unk_310) > 0.03333333507180214f) {
                        state = 3;
                    }
                }
            }
        } else {
            vec_add_ab(&obj->position, &obj->position, &dir);
            {
                g = coll_result_mp_us.moby;
                if (g != 0 && (g->oclass == 0x107C || g->oclass == 0x107E)) {
                    if (fabs_asm(moby_get_guber(g)->unk_310) > 0.03333333507180214f) {
                        state = 3;
                    }
                }
            }
        }
    if (state < 2) {
        obj->position.z -= step;
    }
    if (ceil != -1.0f) {
        top = ceil + height;
        if (top < obj->position.z) {
            obj->position.z = top;
        }
    }
    for (j = 0; j < 3; j++) {
        hit = 0;
        if (state != 2) {
            if (coll_sphere_push(&obj->position, radius, 0, obj) != 0) {
                hit = 1;
                k = collision_hit_material_us();
                g = coll_result_mp_us.moby;
                if (g != 0 && (g->oclass == 0x107C || g->oclass == 0x107E)) {
                    if (fabs_asm(moby_get_guber(g)->unk_310) > 0.03333333507180214f) {
                        state = 3;
                    }
                }
                vec_set_length_us(&normal, &coll_result_mp_us.normal, 1.0f);
                if (k == 13 || k == 11 || k == 3) {
                    state = 3;
                } else if (state != 3 && normal.z > 0.7f && k != 12) {
                    state = 2;
                } else if (state == 0) {
                    state = 1;
                }
                *(vu0_q *)&obj->position = *(vu0_q *)&coll_result_mp_us.corrected;
            }
        }
        if (func_L01_003FBAF8(&obj->position, radius, 0) != 0) {
            *(vu0_q *)&obj->position = *(vu0_q *)&coll_result_mp_us.corrected;
            hit = 1;
        }
        if (hit == 0) {
            break;
        }
    }
    obj->position.z -= height;
    if (obj->position.z <= level_death_height_l39_us) {
        state = 4;
    }
    for (i = 0; i < nlist; i++) {
        list[i]->collision = ((MoveCollideMobyClass *)list[i]->pclass)->collision;
    }
    return state;
}
/* localdecomp:end func_L39_00554508 */
