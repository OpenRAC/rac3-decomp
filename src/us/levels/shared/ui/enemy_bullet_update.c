#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_ui.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "common.h"
#include "structs/globals_gameplay.h"
#include "structs/weapon.h"
#include "structs/ui_types.h"
#include "structs/collision_types.h"
extern s32 explosion_spawn_us(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* localdecomp:start func_L01_0035D9C0 */
#include "vu0.h"


extern struct Hero hero_us;
extern struct CollResult coll_result_us;
extern u8 agents_weapon_row_us[];
extern struct WeaponRow weapon_table_l01_us[];


/* Updates an agent's small bullet: moves it, damages what it hits (never the hero or its owner),
   and removes it after a hit, on leaving the level, after 150 frames or more than 80 u from the
   hero. While in view it queues the bullet and its trail for drawing. */
void enemy_bullet_update_us(struct Moby *obj) {
    extern s32 hero_ground_carry_check(void);
    extern void vec_copy_unless_flag(void *, void *);
    extern s32 coll_line_us(void *, void *, s32, void *, s32);
    extern void vec_scale_us(vu0_q *, vu0_q *, f32);
    extern void damage_info_fill(EnemyBulletDamageInfo *, struct Moby *, s32, f32, void *);
    extern s32 ball_damage_us(void *, s32, f32, void *, void *);
    extern f32 vec_distance_squared(void *, void *);
    extern void agent_bullet_hit_embers_us(vu0_v4 *);
    extern s32 explosion_spawn_us(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
        s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
    extern void moby_remove_us(void *);
    extern s32 sphere_frustum_classify_us(void *, f32);
    extern void draw_callback_add(void *, void *);
    extern void agent_bullet_draw(u8 *);
    extern void agent_bullet_trail_us(struct Moby *, vu0_q *, vu0_q *);

    vu0_v4 previous;
    vu0_v4 push;
    EnemyBulletDamageInfo info;
    struct EnemyBulletVars *v = obj->pvar;
    struct Hero *h1;
    struct Hero *h2;

    switch (obj->state) {
    case 0:
    {
        vu0_v4 *prev;
        previous = *(vu0_v4 *)&obj->position;
        prev = &previous;
        vec_add_ba(&obj->position, v, &obj->position);
        if (hero_ground_carry_check()) {
            vec_copy_unless_flag(&obj->position, &obj->position);
        }
        if (obj->position.x < 2.0f || obj->position.x > 1021.0f ||
            obj->position.y < 2.0f || obj->position.y > 1021.0f ||
            obj->position.z < 2.0f || obj->position.z > 1021.0f) {
            goto destroy;
        }
        ++v->ticks;
        h1 = &hero_us;
        h1->body_moby->collision = 0;
        if (coll_line_us(prev, &obj->position, 0x20, obj, 0)) {
            u8 *hit = (u8 *)coll_result_us.moby;
            if (hit == 0 || hit != v->owner) {
                *(vu0_q *)&obj->position = *(vu0_q *)&(&coll_result_us)->pos.x;
                obj->state = 1;
                push = *(vu0_v4 *)&v->velocity;
                vec_scale_us((vu0_q *)&push, (vu0_q *)&push, 3.0f);
                push.w = 5627.9248046875f;
                damage_info_fill(&info, obj, v->flags, v->damage, &push);
                info.source_class = obj->oclass;
                info.unk_19 = 1;
                info.unk_18 = 0;
                if (coll_result_us.moby != 0) {
                    if (coll_result_us.moby != v->owner) {
                        ball_damage_us(&coll_result_us.pos, 0, 1.0f, obj, &info);
                    }
                } else {
                    ball_damage_us(&coll_result_us.pos, 0, 0.6f, obj, &info);
                }
            }
        }
        h2 = &hero_us;
        {
            struct BodyRecord *m = (struct BodyRecord *)h2->body_moby;
            m->collision = ((BodyRecordUnk24 *)m->pclass)->unk_10;
        }
        if (v->ticks < 181) {
            if (!(vec_distance_squared(&obj->position, &h2->pos) > 6400.0f)) {
                break;
            }
        }
        goto destroy;
    }
    case 1:
        if (((struct WeaponRow *)((s32)weapon_table_l01_us + agents_weapon_row_us[0] * 0xF0))->level >= 2) {
            agent_bullet_hit_embers_us(&obj->position);
        } else {
            explosion_spawn_us(&obj->position, 0, 5, 2, 2, 2, 2, 0, 0.2f, 0.0f, 0.0f, 0.0f,
                0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                0x7F60A0FF, 0x280000FF, 0xFF6430, 0);
        }
        goto destroy;
    }
    goto draw;
destroy:
    moby_remove_us(obj);
    return;
draw:
    push = *(vu0_v4 *)&obj->position;
    push.w = 0.5f;
    if (sphere_frustum_classify_us(&push, 96.0f) > 0) {
        draw_callback_add(agent_bullet_draw, obj);
        *(vu0_v4 *)&info = *(vu0_v4 *)&obj->position;
        agent_bullet_trail_us(obj, (vu0_q *)&info, (vu0_q *)&previous);
    }
    return;
}
/* localdecomp:end func_L01_0035D9C0 */
