#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_08.h"
#include "names/us/levels/shared.h"
#include "structs/aquatos_records.h"

/* localdecomp:start func_L08_004C5898 */
extern u8 D_1A4BE0[];
extern s32 hero_max_health_us[];
extern u8 gravity_boots_owned_us[];
extern void zero_qwords_us(void *, s32);
extern void hero_damage_us(s32);
extern void hero_change_state_aquatos_us(s32, s32);

/*
 * Resets the hero's 16-byte record (keeping its mode and byte 0x147F), then sets hero flags by
 * mode: some modes enable bits, mode 0x11 costs health via hero_damage, and mode 0 flags a timing
 * window.
 */
void hero_ground_material_update_us(void)
{
    struct HeroGroundMaterialRecord2 *p = D_1A4BE0;
    s16 mode = p->ground_type;
    u8 keep = p->keep;
    zero_qwords_us(&p->ground_type, 16);
    p->keep = keep;
    p->ground_type = mode;
    p->wading = 0;
    p->gravity_boots_on = 0;
    if (p->hide_hero != 0)
        return;
    /* BUG: both branches do the same. */
    if (p->ground_frames != 0) {
        if (mode == -1)
            return;
    } else {
        if (mode == -1)
            return;
    }
    if (mode == 2 || mode == 0x11 || mode == 0x12) {
        struct HeroGroundMaterialRecord3 *m = D_1A4BE0;
        if (m->unk_1DE == 0 && (m->frames_off_any == 0 || m->ground_clearance < 2.5f)) {
            m->walk_slow_flag = 1;
            if (m->body_kind == 0 && gravity_boots_owned_us[0] != 0)
                m->gravity_boots_on = 1;
        }
    }
    if (mode == 0x11) {
        struct HeroGroundMaterialRecord *h = D_1A4BE0;
        if (h->invulnerable_frames == 0 && h->frames_off_any == 0) {
            if (h->state_type != 7) {
                hero_damage_us(hero_max_health_us[0] / 8);
                h->invulnerable_frames = 0x5A;
                hero_change_state_aquatos_us(0xB1, 1);
            }
        }
    }
    if (mode == 0xE) {
        struct HeroGroundMaterialRecord *h = D_1A4BE0;
        h->in_puddle = 1;
        h->water_depth = 0.2f;
        h->water_height = h->ground_z + 0.2f;
    }
    if (mode == 0) {
        f32 d;
        struct HeroGroundMaterialRecord *h = D_1A4BE0;
        d = h->water_height - h->ground_z;
        h->water_depth = d;
        if (d < 0.85f && d > 0.25f)
            h->wading = 1;
        h = D_1A4BE0;
        h->in_puddle = 1;
    }
    if (mode == 8 || mode == 0x12) {
        struct HeroGroundMaterialRecord *h = D_1A4BE0;
        h->on_no_jump_ground = 1;
    }
    if (mode == 0xC) {
        struct HeroGroundMaterialRecord *h = D_1A4BE0;
        h->on_no_jump_ground = 1;
    }
}
/* localdecomp:end func_L08_004C5898 */
