#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"

/*
 * NTSC-U version of `hero_body_collide_thran`. Constants changed from PAL to NTSC-U: 0.54 -> 0.45.
 */
#include "vu0.h"
#include "structs/hero_types.h"

/* localdecomp:start func_L19_004E0548 */
extern struct Hero hero_us;
extern vu0_q D_L19_001E8E70_004E0548[];
__asm__(".extern D_L19_001D677C_004E0548, 4");
extern s32 D_L19_001D677C_004E0548;
extern void hero_apply_path_limit(void);
extern f32 vec3_dot_us(void *, void *);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern void hero_offset_up(void *, void *, f32);
extern void hero_point_local_us(void *, s32, f32, f32, f32);
extern s32 coll_sphere_push(f32, void *, s32, void *);
extern s32 hero_probe_capsule(f32, f32, void *, s32, void *);
extern s32 func_L01_003FBAF8(void *, s32, f32);
extern f32 vec_length_us(void *);
extern void vec_set_length_us(void *, void *, f32);


/* Probably moves the hero by a state-dependent offset and then pushes it out of collisions with
 * coll_sphere_push over 8 probe points; returns 1 early when the hero's field at 0x1F0 is nonzero. */
s32 hero_body_collide_thran_us(s32 arg)
{
    vu0_v4 saved;
    vu0_v4 d;
    vu0_v4 diff;
    struct Hero *h = &hero_us;
    struct Hero *h2;
    struct Hero *h3;
    u8 *pos;
    u8 *c;
    s32 up;
    s32 st;
    s32 i;
    s32 r;
    f32 m;
    f32 len;
    struct Hero *hp;
    struct Hero *hc;

    if (h->no_cap_timer != 0) {
        return 1;
    }
    saved = h->pos;
    qzero(&d);
    if (h->unk_2886 != 0) {
        hero_apply_path_limit();
        h->unk_2886 = 0;
    }
    up = 0;
    if (-0.92f < vec3_dot_us(&h->unk_10[16], &h->down)) {
        up = 1;
    }
    switch (h->state_type) {
    case 0x11:
        break;
    case 0xF:
        qzero(&d);
        d.z = 0.8f;
        vec_rotate_by_matrix_us(&d, &d, (u8 *)h->body_moby + 0xC0);
        break;
    default:
        if (h->gravity_mode != 0 || h->unk_218 != 0 || up != 0) {
            hc = &hero_us;
            if (hc->body_kind == 2) {
                hero_offset_up(&d, &d, 5.0f);
            } else if (hc->gravity_mode == 1 || hc->unk_218 != 0) {
                hero_point_local_us(&d, 0, 0.0f, 0.0f, 0.6f);
            } else if (D_L19_001D677C_004E0548 != 0) {
                hero_offset_up(&d, &d, 0.77f);
            } else {
                hero_point_local_us(&d, 0, 0.0f, 0.0f, hc->capsule_bottom);
            }
        } else {
            d.z = h->capsule_bottom;
        }
        break;
    }
    vec_add_ab(&hero_us.pos, &hero_us.pos, &d);
    for (i = 0; i < 8; i++) {
        h2 = &hero_us;
        if (h2->state_type == 0xF) {
            if (coll_sphere_push(0.449999988f, &h2->pos, 0xD24, h2->body_moby) == 0) {
                break;
            }
        } else {
            if (h2->gravity_mode != 0 || up != 0) {
                pos = &h2->pos;
                r = coll_sphere_push(h2->radius, pos, 0xD24, h2->body_moby);
                if (h2->unk_1E6 == 0) {
                    r |= func_L01_003FBAF8(pos, 0, h2->radius);
                }
            } else {
                m = h2->capsule_top - h2->capsule_bottom;
                if (m < 0.05f) {
                    m = 0.05f;
                }
                pos = &h2->pos;
                r = hero_probe_capsule(h2->radius, m, pos, 0xD24, h2->body_moby);
                if (h2->unk_1E6 == 0) {
                    r |= func_L01_003FBAF8(pos, 0, h2->radius);
                }
            }
            if (r == 0) {
                break;
            }
        }
        c = (u8 *)D_L19_001E8E70_004E0548;
        *(vu0_q *)&hero_us.pos = *(vu0_q *)c;
        *(vu0_q *)&hero_us.wall_contact_normal = ((HeroBodyCollideThranContact *)c)->unk_10;
        *(vu0_q *)&hero_us.wall_contact_point = *(vu0_q *)(c - 0x10);
        hp = &hero_us;
        hp->wall_hit = 1;
        *(s32 *)&hp->moby_touched = ((s32 *)c)[-6];
    }
    vec_sub_ab(&hero_us.pos, &hero_us.pos, &d);
    vec_sub_ab(&diff, &hero_us.pos, &saved);
    len = vec_length_us(&diff);
    if (hero_us.radius * 3.0f < len) {
    if (arg == 0xF) {
    if (diff.x > 512.0f) {
        diff.x = 512.0f;
    } else if (diff.x < -512.0f) {
        diff.x = -512.0f;
    }
    if (diff.y > 512.0f) {
        diff.y = 512.0f;
    } else if (diff.y < -512.0f) {
        diff.y = -512.0f;
    }
    if (diff.z > 512.0f) {
        diff.z = 512.0f;
    } else if (diff.z < -512.0f) {
        diff.z = -512.0f;
    }
    h3 = &hero_us;
    vec_set_length_us(&diff, &diff, h3->radius);
    vec_add_ab(&h3->pos, &saved, &diff);
    }
    return -1;
    }
    return 1;
}
/* localdecomp:end func_L19_004E0548 */
