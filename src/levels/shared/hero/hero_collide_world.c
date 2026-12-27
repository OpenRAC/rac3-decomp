#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_02.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/hero.h"

/* localdecomp:start func_L02_004C5B98 */
#include "vu0.h"
extern struct Hero hero;
extern vu0_q coll_resolved_position[];
__asm__(".extern D_L02_001D673C, 4");
extern s32 level_custom_gravity;
extern void hero_apply_path_limit(void);
extern f32 vec3_dot(void *, void *);
extern void hero_offset_up(void *, void *, f32);
extern void hero_point_local(void *, s32, f32, f32, f32);
extern s32 coll_sphere_push(f32, void *, s32, void *);
extern s32 hero_probe_capsule(f32, f32, void *, s32, void *);
extern s32 func_L01_003FDCA0(void *, s32, f32);
extern f32 vec_length(void *);
extern void vec_set_length(void *, void *, f32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_q unk_10;
} HeroCollideWorldData;


/* Resolves the hero's position against the world by pushing his collision capsule out, up to
   eight times. Returns -1 if that moved him more than three radii (clamping the move when state
   is 0xF), else 1. */
s32 hero_collide_world(s32 state)
{
    vu0_v4 start_pos;
    vu0_v4 center_offset;
    vu0_v4 correction;
    struct Hero *h = &hero;
    struct Hero *h2;
    struct Hero *h3;
    u8 *pos;
    u8 *c;
    s32 tilted;
    s32 i;
    s32 touched;
    f32 capsule_height;
    f32 correction_length;
    struct Hero *hp;
    struct Hero *hc;

    if (h->no_cap_timer != 0) {
        return 1;
    }
    start_pos = h->pos;
    qzero(&center_offset);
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
    default:
        if (h->gravity_mode != 0 || h->unk_218 != 0 || tilted != 0) {
            hc = &hero;
            if (hc->body_kind == 2) {
                hero_offset_up(&center_offset, &center_offset, 5.0f);
            } else if (hc->gravity_mode == 1 || hc->unk_218 != 0) {
                hero_point_local(&center_offset, 0, 0.0f, 0.0f, 0.6f);
            } else if (level_custom_gravity != 0) {
                hero_offset_up(&center_offset, &center_offset, 0.77f);
            } else {
                hero_point_local(&center_offset, 0, 0.0f, 0.0f, hc->capsule_bottom);
            }
        } else {
            center_offset.z = h->capsule_bottom;
        }
        break;
    }
    vec_add_ab(&hero.pos, &hero.pos, &center_offset);
    for (i = 0; i < 8; i++) {
        h2 = &hero;
        if (h2->state_type == 0x11) {
            if (coll_sphere_push(0.6f, &h2->pos, 0x24, h2->body_moby) == 0) {
                break;
            }
        } else {
            if (h2->gravity_mode != 0 || tilted != 0) {
                pos = &h2->pos;
                touched = coll_sphere_push(h2->radius, pos, 0x24, h2->body_moby);
                if (h2->unk_1E6 == 0) {
                    touched |= func_L01_003FDCA0(pos, 0, h2->radius);
                }
            } else {
                capsule_height = h2->capsule_top - h2->capsule_bottom;
                if (capsule_height < 0.05f) {
                    capsule_height = 0.05f;
                }
                pos = &h2->pos;
                touched = hero_probe_capsule(h2->radius, capsule_height, pos, 0x24, h2->body_moby);
                if (h2->unk_1E6 == 0) {
                    touched |= func_L01_003FDCA0(pos, 0, h2->radius);
                }
            }
            if (touched == 0) {
                break;
            }
        }
        c = (u8 *)coll_resolved_position;
        *(vu0_q *)&hero.pos = *(vu0_q *)c;
        *(vu0_q *)&hero.wall_contact_normal = ((HeroCollideWorldData *)c)->unk_10;
        *(vu0_q *)&hero.wall_contact_point = *(vu0_q *)(c - 0x10);
        hp = &hero;
        hp->wall_hit = 1;
        *(s32 *)&hp->moby_touched = ((s32 *)c)[-6];
    }
    vec_sub_ab(&hero.pos, &hero.pos, &center_offset);
    vec_sub_ab(&correction, &hero.pos, &start_pos);
    correction_length = vec_length(&correction);
    if (hero.radius * 3.0f < correction_length) {
    if (state == 0xF) {
    if (correction.x > 512.0f) {
        correction.x = 512.0f;
    } else if (correction.x < -512.0f) {
        correction.x = -512.0f;
    }
    if (correction.y > 512.0f) {
        correction.y = 512.0f;
    } else if (correction.y < -512.0f) {
        correction.y = -512.0f;
    }
    if (correction.z > 512.0f) {
        correction.z = 512.0f;
    } else if (correction.z < -512.0f) {
        correction.z = -512.0f;
    }
    h3 = &hero;
    vec_set_length(&correction, &correction, h3->radius);
    vec_add_ab(&h3->pos, &start_pos, &correction);
    }
    return -1;
    }
    return 1;
}
/* localdecomp:end func_L02_004C5B98 */
