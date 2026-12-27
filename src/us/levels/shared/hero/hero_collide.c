#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "common.h"
#include "vu0.h"
#include "vu0.h"
extern s32 level_custom_gravity_us;
#include "vu0.h"
#include "vu0.h"

/* localdecomp:start func_L01_004EC868 */
extern struct Hero hero_us;
extern vu0_q coll_resolved_position_us[];
__asm__(".extern D_L01_001D673C, 4");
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

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_q unk_10;
} HeroCollideData;


/* Runs the hero's body collision: pushes a sphere out of the world up to 8 times, moving him and
   recording the contact. Returns 1 normally, or -1 when he ended more than three radii from where
   he started; on attempt 15 that move is also cut down to one radius. */
s32 hero_collide_us(s32 arg)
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
    void **ground;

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
            } else if (level_custom_gravity_us != 0) {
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
        ground = (void **)&h2->body_moby;
        if (h2->state_type == 0x11) {
            if (coll_sphere_push(0.6f, &h2->pos, 0x24, *ground) == 0) {
                break;
            }
        } else if (h2->state_type == 0xF) {
            if (coll_sphere_push(0.449999988f, &h2->pos, 0x24, *ground) == 0) {
                break;
            }
        } else {
            if (h2->gravity_mode != 0 || up != 0) {
                pos = &h2->pos;
                r = coll_sphere_push(h2->radius, pos, 0x24, *ground);
                if (h2->unk_1E6 == 0) {
                    r |= func_L01_003FBAF8(pos, 0, h2->radius);
                }
            } else {
                m = h2->capsule_top - h2->capsule_bottom;
                if (m < 0.05f) {
                    m = 0.05f;
                }
                pos = &h2->pos;
                r = hero_probe_capsule(h2->radius, m, pos, 0x24, *ground);
                if (h2->unk_1E6 == 0) {
                    r |= func_L01_003FBAF8(pos, 0, h2->radius);
                }
            }
            if (r == 0) {
                break;
            }
        }
        c = (u8 *)coll_resolved_position_us;
        *(vu0_q *)&hero_us.pos = *(vu0_q *)c;
        *(vu0_q *)&hero_us.wall_contact_normal = ((HeroCollideData *)c)->unk_10;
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
/* localdecomp:end func_L01_004EC868 */
