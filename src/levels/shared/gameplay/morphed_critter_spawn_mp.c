#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/enemy.h"

/* localdecomp:start func_L39_00557600 */
#include "vu0.h"

extern u8 mp_moby_class_slot_by_id[];
extern s32 *mp_moby_class_headers[];
extern s32 mp_moby_class_update_functions[];
extern u8 *moby_spawn(s32, s32);
extern void moby_init(u8 *, s32);
extern f32 rand_range_mp(f32, f32);
extern f32 rand_angle_mp(void);
extern s32 rand_int_mp(s32, s32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void morphed_critter_list_add(s32);
extern struct DamageRecord *moby_damage_record(void *);
extern void func_L39_005B49A8(void *, s32, s32);
extern void moby_remove(void *);
extern void moby_update_bounds(u8 *);

/* Turns a moby into an animal: spawns a class 0x10AE moby with the 0x10AD model at its position,
   random size and heading, records the player responsible, adds it to the critter list and hides
   or removes the original. Returns the new moby or 0. */
u8 *morphed_critter_spawn_mp(struct Moby *source, s32 owner) {
    struct Moby *moby;
    struct MorphedCritterVars *pvars;
    struct DamageRecord *damage_rec;
    u8 spawn_class_index;
    moby = moby_spawn(0x10AE, 0x200);
    if (moby != 0) {
        pvars = moby->pvar;
        spawn_class_index = moby->class_slot;
        moby_init(moby, 0x10AD);
        moby->class_slot = mp_moby_class_slot_by_id[0x10AD];
        moby->pclass = mp_moby_class_headers[moby->class_slot];
        moby->update = mp_moby_class_update_functions[spawn_class_index];
        moby->pvar = pvars;
        moby->update_dist = 0x7F;
        moby->draw_dist = 0x7F;
        moby->in_view = 1;
        moby->anim_speed = rand_range_mp(0.85f, 1.15f);
        moby->scale = moby->pclass->scale * 0.9f;
        moby->position = source->position;
        qzero(&moby->rotation);
        moby->rotation.z = rand_angle_mp();
        moby->state = 0;
        pvars->unk_166 = 0;
        pvars->unk_164 = rand_int_mp(100, 250);
        pvars->unk_180 = 500;
        pvars->unk_184 = 25;
        pvars->owner = owner;
        pvars->unk_16C = 0;
        pvars->unk_188 = 0;
        moby->state = 4;
        pvars->unk_1C = &pvars->unk_30;
        pvars->unk_64 = 0.5f;
        pvars->unk_34 = 0.25f;
        pvars->unk_30 = 0.45f;
        pvars->unk_60 = 2.0943951f;
        pvars->unk_5C = 0.00392f;
        pvars->unk_38 = 0.75f;
        pvars->unk_3C = 1.0f;
        pvars->unk_40 = 1.5707964f;
        walker_set_params(moby, 0.00080000004f, 0.0150000006f, 0.0050265486f, 0.25132743f);
        morphed_critter_list_add((s32)moby);
        moby->collision = moby->pclass->collision;
        pvars->unk_178 = 4.0f;
        pvars->unk_170 = -1;
        damage_rec = moby_damage_record(source);
        damage_rec->weapon = 0x8F;
        if (moby->mode_flags & 0x1000) {
            func_L39_005B49A8(source, 0, 3);
        }
        if (damage_rec != 0 && damage_rec->life_state == 1) {
            damage_rec->life_state = 2;
        } else {
            moby_remove(source);
        }
        moby_update_bounds(moby);
    }
    return moby;
}
/* localdecomp:end func_L39_00557600 */
