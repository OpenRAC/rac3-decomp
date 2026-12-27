#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_30.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"
#include "structs/hero.h"
#include "structs/hero_types.h"

/* localdecomp:start func_L30_004BE980 */
#include "vu0.h"

extern struct Hero hero;
extern vu0_q coll_resolved_position[];
__asm__(".extern D_L30_001D673C, 4");
extern s32 level_custom_gravity;
extern void hero_apply_path_limit(void);
extern f32 vec3_dot(void *, void *);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void hero_offset_up(void *, void *, f32);
extern void hero_point_local(void *, s32, f32, f32, f32);
extern s32 coll_sphere_push(f32, void *, s32, void *);
extern s32 hero_probe_capsule(f32, f32, void *, s32, void *);
extern s32 func_L01_003FDCA0(void *, s32, f32);
extern f32 vec_length(void *);
extern void vec_set_length(void *, void *, f32);


/* from `hero_body_collide_thran` (src/levels/19_thran_asteroid_belt/hero/hero_body_collide_thran.c) */
s32 hero_body_collide_vidcomic(s32 mode)
{
    vu0_v4 old_pos;
    vu0_v4 offset;
    vu0_v4 move;
    struct Hero *h = &hero;
    struct Hero *h2;
    struct Hero *h3;
    u8 *pos;
    u8 *contact;
    s32 tilted;
    s32 i;
    s32 hit;
    f32 rig_length;
    f32 distance;
    struct Hero *hp;
    struct Hero *hc;
    struct Hero *hd;

    /* Pushes the hero out of the world: moves him up by an offset that depends on his state,
       runs up to 8 sphere collision passes and moves him back. Returns -1 when he was pushed
       more than three radii (clamping the move when arg is 0xF), otherwise 1. */
    if (h->no_cap_timer != 0) {
        return 1;
    }
    old_pos = h->pos;
    qzero(&offset);
    if (h->unk_2886 != 0) {
        hero_apply_path_limit();
        h->unk_2886 = 0;
    }
    tilted = 0;
    if (-0.92f < vec3_dot(&h->unk_10[16], &h->down)) {
        tilted = 1;
    }
    switch (h->state_type) {
    case 0x11:
        break;
    case 0xF:
        qzero(&offset);
        offset.z = 0.8f;
        vec_rotate_by_matrix(&offset, &offset, (u8 *)h->body_moby + 0xC0);
        break;
    case 0x23:
        offset.z = 0.5f;
        break;
    default:
        hd = &hero;
        if (hd->gravity_mode != 0 || hd->unk_218 != 0 || tilted != 0) {
            hc = &hero;
            if (hc->body_kind == 2) {
                hero_offset_up(&offset, &offset, 5.0f);
            } else if (hc->gravity_mode == 1 || hc->unk_218 != 0) {
                hero_point_local(&offset, 0, 0.0f, 0.0f, 0.6f);
            } else if (level_custom_gravity != 0) {
                hero_offset_up(&offset, &offset, 0.77f);
            } else {
                hero_point_local(&offset, 0, 0.0f, 0.0f, hc->capsule_bottom);
            }
        } else {
            offset.z = hd->capsule_bottom;
        }
        break;
    }
    vec_add_ba(&hero.pos, &hero.pos, &offset);
    for (i = 0; i < 8; i++) {
        h2 = &hero;
        if (h2->state_type == 0x11) {
            if (coll_sphere_push(0.6f, &h2->pos, 0x24, h2->body_moby) == 0) {
                break;
            }
        } else if (h2->state == 0xA6 || h2->state == 0xA3) {
            if (coll_sphere_push(0.4875f, &h2->pos, 0x24, h2->body_moby) == 0) {
                break;
            }
        } else if (h2->state_type == 0xF) {
            if (coll_sphere_push(0.54f, &h2->pos, 0x24, h2->body_moby) == 0) {
                break;
            }
        } else {
            if (h2->gravity_mode != 0 || tilted != 0) {
                pos = &h2->pos;
                hit = coll_sphere_push(h2->radius, pos, 0x24, h2->body_moby);
                if (h2->unk_1E6 == 0) {
                    hit |= func_L01_003FDCA0(pos, 0, h2->radius);
                }
            } else {
                rig_length = h2->capsule_top - h2->capsule_bottom;
                if (rig_length < 0.05f) {
                    rig_length = 0.05f;
                }
                pos = &h2->pos;
                hit = hero_probe_capsule(h2->radius, rig_length, pos, 0x24, h2->body_moby);
                if (h2->unk_1E6 == 0) {
                    hit |= func_L01_003FDCA0(pos, 0, h2->radius);
                }
            }
            if (hit == 0) {
                break;
            }
        }
        contact = (u8 *)coll_resolved_position;
        *(vu0_q *)&hero.pos = *(vu0_q *)contact;
        *(vu0_q *)&hero.wall_contact_normal = ((HeroBodyCollideVidcomicContact *)contact)->unk_10;
        *(vu0_q *)&hero.wall_contact_point = *(vu0_q *)(contact - 0x10);
        hp = &hero;
        hp->wall_hit = 1;
        *(s32 *)&hp->moby_touched = ((s32 *)contact)[-6];
    }
    vec_sub_ba(&hero.pos, &hero.pos, &offset);
    vec_sub_ba(&move, &hero.pos, &old_pos);
    distance = vec_length(&move);
    if (hero.radius * 3.0f < distance) {
        if (mode == 0xF) {
            if (move.x > 512.0f) {
                move.x = 512.0f;
            } else if (move.x < -512.0f) {
                move.x = -512.0f;
            }
            if (move.y > 512.0f) {
                move.y = 512.0f;
            } else if (move.y < -512.0f) {
                move.y = -512.0f;
            }
            if (move.z > 512.0f) {
                move.z = 512.0f;
            } else if (move.z < -512.0f) {
                move.z = -512.0f;
            }
            h3 = &hero;
            vec_set_length(&move, &move, h3->radius);
            vec_add_ab(&h3->pos, &old_pos, &move);
        }
        return -1;
    }
    return 1;
}
/* localdecomp:end func_L30_004BE980 */
