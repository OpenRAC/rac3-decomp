#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_04.h"
#include "names/levels/level_08.h"
#include "names/levels/level_09.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"
#include "structs/hero.h"

/* localdecomp:start func_L04_004F7878 */
extern struct Hero hero;
extern s32 hero_max_health[];
extern u8 gravity_boots_owned[];
extern void zero_qwords(void *, s32);
extern void hero_damage(s32);
extern void hero_guise_end(void);
extern s32 hero_change_state_marcadia(s32, s32);

/* from `hero_floor_material_thran` (rac3), `hero_ground_material_update` and `hero_floor_material_tyhrranosis` */
void hero_floor_material_marcadia(void)
{
    struct Hero *hero_data = &hero;
    s16 material = hero_data->ground_type;
    u8 kept_byte = hero_data->ground_sound_class;
    s32 on_ground;
    zero_qwords(&hero_data->ground_type, 16);
    hero_data->ground_sound_class = kept_byte;
    hero_data->ground_type = material;
    hero_data->wading = 0;
    hero_data->gravity_boots_on = 0;
    if (hero_data->tilt_disabled != 0)
        return;
    on_ground = 0;
    if (hero_data->ground_frames != 0 || (hero_data->state == 0x80 && hero_data->ground_clearance < 0.4f))
        on_ground = 1;
    if (material == -1)
        return;
    if (material == 2 || material == 0x11 || material == 0x12) {
        struct Hero *m = &hero;
        if (m->unk_1DE == 0 && (m->frames_off_any == 0 || m->ground_clearance < 2.5f)) {
            m->walk_slow_flag = 1;
            if (m->body_kind == 0 && gravity_boots_owned[0] != 0)
                m->gravity_boots_on = 1;
        }
    }
    if (material == 0x11) {
        struct Hero *h = &hero;
        if (h->invulnerable_frames == 0 && h->frames_off_any == 0) {
            if (h->state_type != 7) {
                hero_damage(hero_max_health[0] / 8);
                h->invulnerable_frames = 0x4B;
                hero_change_state_marcadia(0xB1, 1);
            }
        }
    }
    if (material == 0xE) {
        struct Hero *h = &hero;
        h->in_puddle = 1;
        h->water_depth = 0.2f;
        h->water_height = h->ground_z + 0.2f;
    }
    if (material == 0) {
        f32 d;
        struct Hero *h = &hero;
        d = h->water_height - h->ground_z;
        h->water_depth = d;
        if (d < 0.85f && d > 0.25f)
            h->wading = 1;
        h = &hero;
        h->in_puddle = 1;
    }
    if (material == 3) {
        struct Hero *h = &hero;
        h->on_material_3 = 1;
    }
    if (material == 0xB) {
        struct Hero *h = &hero;
        h->on_material_11 = 1;
    }
    if (material == 8 || material == 0x12) {
        struct Hero *h = &hero;
        h->on_no_jump_ground = 1;
    }
    if (material == 0xC) {
        struct Hero *h = &hero;
        h->on_no_jump_ground = 1;
    }
    {
        struct Hero *h = &hero;
        if (h->on_material_3 != 0 && h->state != 0x6A) {
            s32 c = h->state;
            if (c != 0x7D) {
                f32 a = h->pos.z;
                f32 b = h->quicksand_height;
                if (__builtin_fabsf(b - (a + 0.25f)) < 1.0f && 0.0f < b - a) {
                    if (!(c == 0x6B && h->past_jump_apex == 0) && (h->vel.z < 0.0f || c == 0x80)) {
                        hero_guise_end();
                        if (h->health == 0) {
                            hero_change_state_marcadia(0x7D, 1);
                            return;
                        }
                        hero_change_state_marcadia(0x6A, 1);
                        return;
                    }
                }
            }
        }
    }
    {
        struct Hero *h = &hero;
        if (h->on_material_11 != 0 && h->state != 0x7D && h->state != 0x79) {
            f32 a = h->pos.z;
            f32 b = h->quicksand_height;
            if (__builtin_fabsf(b - (a + 0.25f)) < 1.0f && 0.0f < b - a && (h->vel.z < 0.0f || h->state == 0x80)) {
                hero_guise_end();
                hero_change_state_marcadia(0x7D, 1);
            }
        }
    }
}
/* localdecomp:end func_L04_004F7878 */
