#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_02.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L02_004C5B98 */
#include "vu0.h"
extern u8 hero[];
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

/* Resolves the hero's position against the world by pushing his collision capsule out, up to
   eight times. Returns -1 if that moved him more than three radii (clamping the move when state
   is 0xF), else 1. */
s32 hero_collide_world(s32 state)
{
    vu0_v4 start_pos;
    vu0_v4 center_offset;
    vu0_v4 correction;
    u8 *h = hero;
    u8 *h2;
    u8 *h3;
    u8 *pos;
    u8 *c;
    s32 tilted;
    s32 i;
    s32 touched;
    f32 capsule_height;
    f32 correction_length;
    u8 *hp;
    u8 *hc;

    if (*(s16 *)(h + 0x1F0) != 0) {
        return 1;
    }
    start_pos = *(vu0_v4 *)(h + 0x80);
    qzero(&center_offset);
    if (*(s16 *)(h + 0x2886) != 0) {
        hero_apply_path_limit();
        *(s16 *)(h + 0x2886) = 0;
    }
    tilted = 0;
    if (-0.92f < vec3_dot(h + 0x20, h + 0x2E0)) {
        tilted = 1;
    }
    switch (*(s32 *)(h + 0x25CC)) {
    case 0x11:
        break;
    default:
        if (h[0x25F4] != 0 || *(s16 *)(h + 0x218) != 0 || tilted != 0) {
            hc = hero;
            if (hc[0x25E4] == 2) {
                hero_offset_up(&center_offset, &center_offset, 5.0f);
            } else if (hc[0x25F4] == 1 || *(s16 *)(hc + 0x218) != 0) {
                hero_point_local(&center_offset, 0, 0.0f, 0.0f, 0.6f);
            } else if (level_custom_gravity != 0) {
                hero_offset_up(&center_offset, &center_offset, 0.77f);
            } else {
                hero_point_local(&center_offset, 0, 0.0f, 0.0f, *(f32 *)(hc + 0x274));
            }
        } else {
            center_offset.z = *(f32 *)(h + 0x274);
        }
        break;
    }
    vec_add_ab(hero + 0x80, hero + 0x80, &center_offset);
    for (i = 0; i < 8; i++) {
        h2 = hero;
        if (*(s32 *)(h2 + 0x25CC) == 0x11) {
            if (coll_sphere_push(0.6f, h2 + 0x80, 0x24, *(void **)(h2 + 0x25C0)) == 0) {
                break;
            }
        } else {
            if (h2[0x25F4] != 0 || tilted != 0) {
                pos = h2 + 0x80;
                touched = coll_sphere_push(*(f32 *)(h2 + 0x284), pos, 0x24, *(void **)(h2 + 0x25C0));
                if (*(s16 *)(h2 + 0x1E6) == 0) {
                    touched |= func_L01_003FDCA0(pos, 0, *(f32 *)(h2 + 0x284));
                }
            } else {
                capsule_height = *(f32 *)(h2 + 0x270) - *(f32 *)(h2 + 0x274);
                if (capsule_height < 0.05f) {
                    capsule_height = 0.05f;
                }
                pos = h2 + 0x80;
                touched = hero_probe_capsule(*(f32 *)(h2 + 0x284), capsule_height, pos, 0x24, *(void **)(h2 + 0x25C0));
                if (*(s16 *)(h2 + 0x1E6) == 0) {
                    touched |= func_L01_003FDCA0(pos, 0, *(f32 *)(h2 + 0x284));
                }
            }
            if (touched == 0) {
                break;
            }
        }
        c = (u8 *)coll_resolved_position;
        *(vu0_q *)(hero + 0x80) = *(vu0_q *)c;
        *(vu0_q *)(hero + 0x250) = *(vu0_q *)(c + 0x10);
        *(vu0_q *)(hero + 0x260) = *(vu0_q *)(c - 0x10);
        hp = hero;
        hp[0x2A7] = 1;
        *(s32 *)(hp + 0x28C) = *(s32 *)(c - 0x18);
    }
    vec_sub_ab(hero + 0x80, hero + 0x80, &center_offset);
    vec_sub_ab(&correction, hero + 0x80, &start_pos);
    correction_length = vec_length(&correction);
    if (*(f32 *)(hero + 0x284) * 3.0f < correction_length) {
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
    h3 = hero;
    vec_set_length(&correction, &correction, *(f32 *)(h3 + 0x284));
    vec_add_ab(h3 + 0x80, &start_pos, &correction);
    }
    return -1;
    }
    return 1;
}
/* localdecomp:end func_L02_004C5B98 */
