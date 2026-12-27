#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_04.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
/* localdecomp:start func_L04_004F3770 */
extern struct Hero hero_us;
extern s32 hero_max_health_us[];
extern u8 gravity_boots_owned_us[];
extern void zero_qwords_us(void *, s32);
extern void hero_damage_us(s32);
extern void hero_guise_end(void);
extern s32 hero_change_state_marcadia_us(s32, s32);

/* from `hero_floor_material_thran` (rac3), `hero_ground_material_update` and `hero_floor_material_tyhrranosis` */
void hero_floor_material_marcadia_us(void)
{
    struct Hero *p = &hero_us;
    s16 mode = p->ground_type;
    u8 keep = p->ground_sound_class;
    s32 active;
    zero_qwords_us(&p->ground_type, 16);
    p->ground_sound_class = keep;
    p->ground_type = mode;
    p->wading = 0;
    p->gravity_boots_on = 0;
    if (p->tilt_disabled != 0)
        return;
    active = 0;
    if (p->ground_frames != 0 || (p->state == 0x80 && p->ground_clearance < 0.4f))
        active = 1;
    if (mode == -1)
        return;
    if (mode == 2 || mode == 0x11 || mode == 0x12) {
        struct Hero *m = &hero_us;
        if (m->unk_1DE == 0 && (m->frames_off_any == 0 || m->ground_clearance < 2.5f)) {
            m->walk_slow_flag = 1;
            if (m->body_kind == 0 && gravity_boots_owned_us[0] != 0)
                m->gravity_boots_on = 1;
        }
    }
    if (mode == 0x11) {
        struct Hero *h = &hero_us;
        if (h->invulnerable_frames == 0 && h->frames_off_any == 0) {
            if (h->state_type != 7) {
                hero_damage_us(hero_max_health_us[0] / 8);
                h->invulnerable_frames = 0x5A;
                hero_change_state_marcadia_us(0xB1, 1);
            }
        }
    }
    if (mode == 0xE) {
        struct Hero *h = &hero_us;
        h->in_puddle = 1;
        h->water_depth = 0.2f;
        h->water_height = h->ground_z + 0.2f;
    }
    if (mode == 0) {
        f32 d;
        struct Hero *h = &hero_us;
        d = h->water_height - h->ground_z;
        h->water_depth = d;
        if (d < 0.85f && d > 0.25f)
            h->wading = 1;
        h = &hero_us;
        h->in_puddle = 1;
    }
    if (mode == 3) {
        struct Hero *h = &hero_us;
        h->on_material_3 = 1;
    }
    if (mode == 0xB) {
        struct Hero *h = &hero_us;
        h->on_material_11 = 1;
    }
    if (mode == 8 || mode == 0x12) {
        struct Hero *h = &hero_us;
        h->on_no_jump_ground = 1;
    }
    if (mode == 0xC) {
        struct Hero *h = &hero_us;
        h->on_no_jump_ground = 1;
    }
    {
        struct Hero *h = &hero_us;
        if (h->on_material_3 != 0 && h->state != 0x6A) {
            s32 c = h->state;
            if (c != 0x7D) {
                f32 a = h->pos.z;
                f32 b = h->quicksand_height;
                if (__builtin_fabsf(b - (a + 0.25f)) < 1.0f && 0.0f < b - a) {
                    if (!(c == 0x6B && h->past_jump_apex == 0) && (h->vel.z < 0.0f || c == 0x80)) {
                        hero_guise_end();
                        if (h->health == 0) {
                            hero_change_state_marcadia_us(0x7D, 1);
                            return;
                        }
                        hero_change_state_marcadia_us(0x6A, 1);
                        return;
                    }
                }
            }
        }
    }
    {
        struct Hero *h = &hero_us;
        if (h->on_material_11 != 0 && h->state != 0x7D && h->state != 0x79) {
            f32 a = h->pos.z;
            f32 b = h->quicksand_height;
            if (__builtin_fabsf(b - (a + 0.25f)) < 1.0f && 0.0f < b - a && (h->vel.z < 0.0f || h->state == 0x80)) {
                hero_guise_end();
                hero_change_state_marcadia_us(0x7D, 1);
            }
        }
    }
}
/* localdecomp:end func_L04_004F3770 */
