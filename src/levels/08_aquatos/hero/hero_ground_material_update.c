#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_08.h"
#include "names/levels/shared.h"
#include "names/variants/levels/08_aquatos/hero/hero_ground_material_update.h"
#include "structs/hero.h"

/* localdecomp:start func_L08_004C9B28 */
extern struct Hero hero;
extern s32 hero_max_health[];
extern u8 gravity_boots_owned[];
extern void zero_qwords(void *, s32);
extern void hero_damage(s32);
extern s32 hero_change_state_aquatos(s32, s32);

/*
 * Rebuilds the hero's ground material flags from the material under him: slower walking, wading in
 * water, puddles, and damage with a knockback action on material 0x11.
 */
void hero_ground_material_update(void)
{
    struct Hero *ratchet = &hero;
    s16 material = ratchet->ground_type;
    u8 saved_byte = ratchet->ground_sound_class;
    zero_qwords(&ratchet->ground_type, 16);
    ratchet->ground_sound_class = saved_byte;
    ratchet->ground_type = material;
    ratchet->wading = 0;
    ratchet->gravity_boots_on = 0;
    if (ratchet->tilt_disabled != 0)
        return;
    /* BUG: both branches do the same. */
    if (ratchet->ground_frames != 0) {
        if (material == -1)
            return;
    } else {
        if (material == -1)
            return;
    }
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
                hero_change_state_aquatos(0xB1, 1);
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
        f32 depth;
        struct Hero *h = &hero;
        depth = h->water_height - h->ground_z;
        h->water_depth = depth;
        if (depth < 0.85f && depth > 0.25f)
            h->wading = 1;
        h = &hero;
        h->in_puddle = 1;
    }
    if (material == 8 || material == 0x12) {
        struct Hero *h = &hero;
        h->on_no_jump_ground = 1;
    }
    if (material == 0xC) {
        struct Hero *h = &hero;
        h->on_no_jump_ground = 1;
    }
}
/* localdecomp:end func_L08_004C9B28 */
