#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_36.h"
#include "names/us/levels/shared.h"
#include "pvars/vidcomic_1_special_edition.h"
#include "structs/moby.h"

#include "vu0.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L36_0037AB30 */
typedef struct {
    /* 0x00 */ vu0_v4 normal;
    /* 0x10 */ vu0_v4 pad;
    /* 0x20 */ vu0_v4 offset;
} VidcomicCollisionContact;
extern VidcomicCollisionContact D_L36_001E9560_0037AB30[];
extern VidcomicPointLight D_L36_001F0580_0037AB30[];
extern f32 vec_length_us(void *);
extern f32 angle_add_us(f32, f32);
extern f32 fast_sin_us(f32);
extern void vec_set_length_us(void *, void *, f32);
extern void vec_scale_us(void *, void *, f32);
extern void light_remove(s32);
extern void holo_shield_slot_remove(void *);
extern void moby_remove_us(void *);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern void moby_set_state(void *, s32, s32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void ball_damage_us(void *, s32, void *, void *, f32);
extern s32 light_add_floats(void *, f32, f32, f32, f32, f32);
extern s32 sphere_frustum_classify_us(void *, f32);
extern void draw_callback_add(void *, struct Moby *);
extern void vidcomic_holo_shield_flight_draw(u8 *);
extern void vidcomic_holo_shield_particles_us(struct Moby *, vu0_v4 *, vu0_v4 *);
extern f32 rand_range_us(f32, f32);
extern s32 holo_shield_slots_full(void);
extern void holo_shield_slot_add(void *);
extern void vidcomic_holo_shield_wall_animate(struct Moby *, s32);
extern s32 timer_tick_us(void *);
/* Updates the vid-comic's Holo Shield. State 0 flies until it hits something, 1 scatters the 28
   wall points and takes a shield slot, 2 stands, 3 reacts to a hit until a short timer runs out,
   and 4 removes it after 20 more frames. */
void vidcomic_holo_shield_update_us(struct Moby *a0) {
    vu0_v4 previous, temp, velocity;
    VidcomicHoloShieldDamage hit;
    struct VidcomicHoloShieldVars *s = a0->pvar;
    s32 i;
    f32 length;
    struct Moby *m = a0;

    switch (a0->state) {
    case 0:
        previous = m->position;
        length = vec_length_us(s);
        vec_add_ab(&m->position, s, &m->position);
        s->angle2 = angle_add_us(s->angle2, DEG_TO_RAD(2000.0f) * NTSC_FRAME_TIME);
        vec_set_length_us(&s->unk_10, &s->unk_10, fast_sin_us(s->angle2) * 0.05f);
        vec_set_length_us(&s->unk_20, &s->unk_20, fast_sin_us(s->angle2) * 0.05f);
        vec_add_ab(s, &s->unk_10, s);
        vec_add_ab(s, &s->unk_20, s);
        vec_set_length_us(s, s, length);
        vec_set_length_us(s, s, length * 0.800000012f);
        if (m->position.x < 2.0f || m->position.x > 1021.0f ||
            m->position.y < 2.0f || m->position.y > 1021.0f ||
            m->position.z < 2.0f || m->position.z > 1021.0f) {
            if (s->light_slot != -1) light_remove(s->light_slot);
            s->light_slot = -1;
            holo_shield_slot_remove(a0);
            moby_remove_us(a0);
            break;
        }
        (s->counter)++;
        if (coll_line_us(&previous, &m->position, 0, a0, 0)) {
            m->position = D_L36_001E9560_0037AB30[0].normal;
            temp = D_L36_001E9560_0037AB30[0].offset;
            vec_set_length_us(&temp, &temp, 0.5f);
            vec_add_ab(&m->position, &m->position, &temp);
            s->counter = 0;
            moby_set_state(a0, 1, -1);
            velocity = s->velocity;
            vec_scale_us(&velocity, &velocity, 3.0f);
            velocity.w = 5627.925f;
            damage_info_fill(&hit, a0, 0x10000, 5.0f, &velocity);
            hit.count = 1;
            hit.oclass = a0->oclass;
            hit.kind = 0;
            if (*(s32 *)((u8 *)D_L36_001E9560_0037AB30 - 8) != 0) {
                if (*(s32 *)((u8 *)D_L36_001E9560_0037AB30 - 8) != s->unk_38) {
                    ball_damage_us(D_L36_001E9560_0037AB30, 0, a0, &hit, 1.0f);
                }
            } else {
                ball_damage_us(D_L36_001E9560_0037AB30, 0, a0, &hit, 1.0f);
            }
        }
        if (s->light_slot == -1) {
            s->light_slot = light_add_floats(&m->position, 5.0f, 0.0f, 0.5f, 0.25f, 0.125f);
        } else {
            VidcomicPointLight *light = &D_L36_001F0580_0037AB30[s->light_slot];
            light->pos = m->position;
            light->pos.w = 5.0f;
            light->r = 0.5f;
            light->g = 0.25f;
            light->b = 0.125f;
            light->zero = 0.0f;
        }
        temp = m->position;
        temp.w = 0.5f;
        if (sphere_frustum_classify_us(&temp, 96.0f) > 0) {
            draw_callback_add(vidcomic_holo_shield_flight_draw, a0);
            velocity = m->position;
            vidcomic_holo_shield_particles_us(a0, &velocity, &previous);
        }
        if (s->counter > 120) {
            s->counter = 0;
            moby_set_state(a0, 1, -1);
        }
        break;
    case 1:
        for (i = 0; i < 28; i++) {
            temp.x = m->position.x + rand_range_us(-0.5f, 0.5f);
            temp.y = m->position.y + rand_range_us(-0.5f, 0.5f);
            temp.z = m->position.z + rand_range_us(-0.5f, 0.5f);
            ((vu0_v4 *)(s->unk_60))[i] = temp;
            ((f32 *)(s->unk_220))[i] = rand_range_us(DEG_TO_RAD(300.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(550.0f) * NTSC_FRAME_TIME);
        }
        if (!holo_shield_slots_full()) holo_shield_slot_add(a0);
        moby_set_state(a0, 2, -1);
        break;
    case 2:
        if (++s->counter > 3000) {
            s->counter = 0;
            moby_set_state(a0, 4, -1);
        }
        temp = m->position;
        temp.w = 0.5f;
        if (sphere_frustum_classify_us(&temp, 96.0f) > 0) vidcomic_holo_shield_wall_animate(a0, 0);
        break;
    case 3:
        if (++s->counter > 3000) {
            s->counter = 0;
            moby_set_state(a0, 4, -1);
        }
        if (timer_tick_us(&s->timer)) {
            moby_set_state(a0, 2, -1);
            s->timer = 30;
        }
        temp = m->position;
        temp.w = 0.5f;
        if (sphere_frustum_classify_us(&temp, 96.0f) > 0) vidcomic_holo_shield_wall_animate(a0, 1);
        break;
    case 4:
        if (++s->counter > 20) {
            if (s->light_slot != -1) light_remove(s->light_slot);
            s->light_slot = -1;
            holo_shield_slot_remove(a0);
            moby_remove_us(a0);
        }
        break;
    }
}

/* localdecomp:end func_L36_0037AB30 */
