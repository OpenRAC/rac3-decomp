#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_24.h"
#include "names/us/levels/shared.h"
#include "pvars/insomniac_museum.h"
#include "structs/moby.h"
#include "structs/aquatos_records.h"
#include "structs/insomniac_museum_records.h"
#include "structs/weapons_types.h"

/* localdecomp:start func_L24_0034BF10 */
#include "vu0.h"
extern void projectile_curve_update(s32, void *, s32);
extern void projectile_curve_release(s32);
extern void moby_remove_us(void *);
extern s32 coll_line_us(void *, void *, s32, void *, void *);
extern void vec_scale_us(void *, void *, f32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void ball_damage_us(f32 *, s32, f32, void *, void *);
extern s32 func_L01_0032FE90_0034BF10(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void draw_callback_add(void *, void *);
extern void trailed_projectile_glow_draw(u8 *);
extern void trailed_projectile_trail_emit_us(struct Moby *, f32 *, f32 *);
typedef struct {
    u8 unk_00[0x18];
    s32 unk_18;
    u8 unk_1C[4];
    vu0_v4 unk_20;
} CollResultMuseum;
extern CollResultMuseum D_L24_001E8F40_0034BF10;


/* Update of a projectile that drags a curve effect and a growing trail moby: state 1 moves it
   and, on a hit or after 150 frames, sets off damage or removes it; state 2 explodes. It also
   leaves it if it flies out of the level bounds. */
void trailed_projectile_update_us(struct Moby *obj) {
    struct TrailedProjectileVars *s = obj->pvar;
    f32 v[4];
    f32 w[4];
    u8 c[0x30];
    s32 t;
    f32 *pv;
    vu0_v4 *g;

    switch (obj->state) {
    case 1:
        pv = v;
        *(vu0_q *)pv = *(vu0_q *)&obj->position;
        vec_add_ba(&obj->position, s, &obj->position);
        projectile_curve_update(s->unk_20, s, 0);
        ((TrailedProjectileVarsMoby *)s->moby)->unk_10 = *(vu0_q *)&obj->position;
        ((struct TrailedProjectileRecord *)s->moby)->unk_2C = ((struct TrailedProjectileRecord *)s->moby)->unk_2C * 1.03f;
        if (0.06f < ((struct TrailedProjectileRecord *)s->moby)->unk_2C) {
            ((struct TrailedProjectileRecord *)s->moby)->unk_2C = 0.06f;
        }
        if (obj->position.x < 2.0f || 1021.0f < obj->position.x
            || obj->position.y < 2.0f || 1021.0f < obj->position.y
            || obj->position.z < 2.0f || 1021.0f < obj->position.z) {
            projectile_curve_release(s->unk_20);
            if (s->moby != 0) {
                moby_remove_us(s->moby);
            }
            moby_remove_us(obj);
            return;
        }
        s->unk_14 = s->unk_14 + 1;
        if (coll_line_us(pv, &obj->position, 0, s->unk_1C, 0) != 0) {
            g = &D_L24_001E8F40_0034BF10.unk_20;
            obj->position = *g;
            obj->state = 2;
            *(vu0_q *)w = *(vu0_q *)&s->velocity;
            vec_scale_us(w, w, 3.0f);
            w[3] = 5627.9248f;
            damage_info_fill(c, obj, 0x10001, s->damage, w);
            c[0x18] = 0;
            c[0x19] = 1;
            ((struct FireballDamage *)c)->oclass = obj->oclass;
            t = D_L24_001E8F40_0034BF10.unk_18;
            if (t != 0) {
                if (t != (s32)s->unk_1C) {
                    ball_damage_us((f32 *)g, 0, 0.3f, obj, c);
                }
            } else {
                ball_damage_us((f32 *)g, 0, 0.6f, obj, c);
            }
        }
        if (s->unk_14 >= 0xB5) {
            moby_remove_us(obj);
            return;
        }
        break;
    case 2:
        func_L01_0032FE90_0034BF10(&obj->position, 0, 15, 5, 15, 20, 0, 1, 0.25f, 0.0f, 0.0f, 2.0f,
                          0, 1, 0, 0, 1, 0, 0x1010001, 0, 0x1010FF, 0x4040FF, 0x407FFF, 0x20FF, 0x20FF, 0xFF3000, 0x7F2020FF, 0x280000FF, 0xFF2034, 0);
        projectile_curve_release(s->unk_20);
        if ((u8 *)(void *)s->moby != 0) {
            moby_remove_us(s->moby);
            s->moby = 0;
        }
        moby_remove_us(obj);
        return;
    }
    draw_callback_add(trailed_projectile_glow_draw, obj);
    *(vu0_q *)w = *(vu0_q *)&obj->position;
    trailed_projectile_trail_emit_us(obj, w, v);
}
/* localdecomp:end func_L24_0034BF10 */
