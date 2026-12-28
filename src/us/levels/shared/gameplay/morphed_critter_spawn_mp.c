#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/enemy.h"

/*
 * NTSC-U version of `morphed_critter_spawn_mp`. Constants changed from PAL to NTSC-U: 250 -> 300;
 * 100 -> 120; 500 -> 600; 25 -> 30; 0.00392 -> 0.00272222; 0.00502655 -> 0.00349066; 0.251327 ->
 * 0.20944; 0.0008 -> 0.000555556; 0.015 -> 0.0125.
 */
/* localdecomp:start func_L39_00556B80 */
#include "vu0.h"

extern u8 mp_moby_class_slot_by_id_us[];
extern s32 *mp_moby_class_headers_us[];
extern s32 mp_moby_class_update_functions_us[];
extern u8 *moby_spawn_us(s32, s32);
extern void moby_init_us(u8 *, s32);
extern f32 rand_range_mp_us(f32, f32);
extern f32 func_L39_005B25C8_00556B80(void);
extern s32 rand_int_mp_us(s32, s32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void morphed_critter_list_add(s32);
extern struct DamageRecord *moby_damage_record_us(void *);
extern void func_L39_005B2A90(void *, s32, s32);
extern void moby_remove_us(void *);
extern void moby_update_bounds_us(u8 *);

/* Spawns a walker moby (class 0x10AE, initialised as 0x10AD) at a0's position with a random scale
 * and wander settings, and a1 stored in its vars. Then updates a0's damage record or removes a0,
 * and returns the new moby. */
u8 *morphed_critter_spawn_mp_us(struct Moby *a0, s32 a1) {
    struct Moby *m;
    struct MorphedCritterVars *state;
    struct DamageRecord *q;
    u8 old;
    m = moby_spawn_us(0x10AE, 0x200);
    if (m != 0) {
        state = m->pvar;
        old = m->class_slot;
        moby_init_us(m, 0x10AD);
        m->class_slot = mp_moby_class_slot_by_id_us[0x10AD];
        m->pclass = mp_moby_class_headers_us[m->class_slot];
        m->update = mp_moby_class_update_functions_us[old];
        m->pvar = state;
        m->update_dist = 0x7F;
        m->draw_dist = 0x7F;
        m->in_view = 1;
        m->anim_speed = rand_range_mp_us(0.85f, 1.15f);
        m->scale = m->pclass->scale * 0.9f;
        m->position = a0->position;
        qzero(&m->rotation);
        m->rotation.z = func_L39_005B25C8_00556B80();
        m->state = 0;
        state->unk_166 = 0;
        state->unk_164 = rand_int_mp_us(120, 300);
        state->unk_180 = 600;
        state->unk_184 = 30;
        state->owner = a1;
        state->unk_16C = 0;
        state->unk_188 = 0;
        m->state = 4;
        state->unk_1C = &state->unk_30;
        state->unk_64 = 0.5f;
        state->unk_34 = 0.25f;
        state->unk_30 = 0.45f;
        state->unk_60 = DEG_TO_RAD(120.0f);
        state->unk_5C = 0.00272222236f;
        state->unk_38 = 0.75f;
        state->unk_3C = 1.0f;
        state->unk_40 = DEG_TO_RAD(90.0f);
        walker_set_params(m, 0.000555555569f, 0.0125000011f, DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
        morphed_critter_list_add((s32)m);
        m->collision = m->pclass->collision;
        state->unk_178 = 4.0f;
        state->unk_170 = -1;
        q = moby_damage_record_us(a0);
        q->weapon = 0x8F;
        if (m->mode_flags & 0x1000) {
            func_L39_005B2A90(a0, 0, 3);
        }
        if (q != 0 && q->life_state == 1) {
            q->life_state = 2;
        } else {
            moby_remove_us(a0);
        }
        moby_update_bounds_us(m);
    }
    return m;
}
/* localdecomp:end func_L39_00556B80 */
