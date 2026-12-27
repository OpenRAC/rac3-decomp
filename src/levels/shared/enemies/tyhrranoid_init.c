#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_13.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_13.h"
#include "names/levels/shared.h"
#include "pvars/shared_enemies.h"
#include "structs/moby.h"
#include "structs/enemies_types.h"


/* localdecomp:start func_L13_003ADAD0 */


extern s32 frame_counter;
extern s32 tyhrranoid_infected_kill_count;
extern s32 level_current;
extern f32 tyhrranoid_default_health;
extern u8 tyhrranoid_default_damage;
extern f32 D_L13_001DE69C;
extern f32 D_L13_001DE6A0;
__asm__(".extern D_L13_001DE650, 4");
__asm__(".extern D_L13_001DE654, 1");
__asm__(".extern D_L13_001DE69C, 4");
__asm__(".extern D_L13_001DE6A0, 4");
extern TakeoverClassVtable *class_vtable_get_kind0(s32, s32);
extern void moby_set_state(struct Moby *, s32, s32);
extern void moby_anim_blend(struct Moby *, s32, s32, s32);
extern void moby_sounds_stop(struct Moby *, s32);
extern u8 *moby_spawn(s32, s32);
extern void moby_follow_parent(u8 *, struct Moby *);
extern void tyhrranoid_reset(struct Moby *a, struct TyhrranoidVars *b);

/* Sets up the Tyhrranoid on its first update: health, damage, knockback and walker settings, the
   starting state and, when flying, the class 0x1C8E pack it wears. Returns 0 if class 0x19E1's
   routine takes the moby over instead. */
s32 tyhrranoid_init(struct Moby *moby) {
    struct TyhrranoidVars *pvars;
    TyhrranoidHitReaction *hit_block;
    TyhrranoidDamageRecord *damage_record;
    TyhrranoidWalker *walker;
    u8 *ptr;
    TakeoverClassVtable *handlers;
    s32 i;

    pvars = moby->pvar;
    if (frame_counter == 0) {
        tyhrranoid_infected_kill_count = 0;
    }
    moby->scale = moby->pclass->scale;
    hit_block = (TyhrranoidHitReaction *)&pvars->reaction.pulse.timer;
    hit_block->unk_30 = 1.5f;
    hit_block->unk_48 = 0xFF;
    hit_block->unk_10 = 0x22;
    hit_block->unk_77 = 1;
    hit_block->unk_34 = 0.5f;
    hit_block->unk_3C = 0.15f;
    hit_block->unk_B0 = 1.0f;
    pvars->reaction.checks_ground = 1;
    if (level_current != 0xD) {
        pvars->reaction.minimum_height = moby->position.z - 32.0f;
    }
    if (level_current == 0xC) {
        hit_block->unk_4A = 0x280B;
    }
    damage_record = (TyhrranoidDamageRecord *)&pvars->damage;
    damage_record->unk_28 = 0x14;
    damage_record->unk_2A = 0xE;
    damage_record->unk_10 = 1.5f;
    damage_record->unk_0E = 1;
    damage_record->unk_0F = 0;
    damage_record->unk_08 = 1;
    damage_record->unk_09 = 1;
    if (damage_record->unk_04 == 0) {
        damage_record->unk_04 = (s16)tyhrranoid_default_health;
        pvars->damage.health = (f32)pvars->damage.max_health;
    }
    ptr = &pvars->damage.damage;
    for (i = 0; i < 2; i++) {
        if (ptr[i] == 0) {
            ptr[i] = tyhrranoid_default_damage;
        }
    }
    walker = (TyhrranoidWalker *)&pvars->walker_record.radius;
    walker->unk_00 = 1.5f;
    walker->unk_04 = 0.5f;
    walker->unk_EC = 0;
    walker->unk_08 = 0.5f;
    walker->unk_0C = 0.5f;
    walker->unk_10 = 1.5707964f;
    walker->unk_2C = 0.0039200001f;
    walker->unk_34 = D_L13_001DE69C;
    walker->unk_30 = D_L13_001DE6A0 * 0.017453292f;
    if (pvars->unk_3AC != 0) {
        moby->mode_flags = moby->mode_flags | 0x8000;
    }
    pvars->damage.swallowed = 0;
    pvars->damage.infected = 0;
    if (pvars->unk_260 > 0) {
        handlers = class_vtable_get_kind0(0x19E1, 0x6C);
        pvars->unk_260 = -1;
        if (moby->cur_seq != 0) {
            moby_anim_blend(moby, 0, 0, 0);
        }
        pvars->unk_26E = 0x24;
        pvars->unk_26F = 4;
        handlers->unk_00(moby);
        return 0;
    }
    if (pvars->unk_3D4 != 0) {
        moby_set_state(moby, 0x25, 0x25);
        moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
        moby->collision = 0;
        moby_sounds_stop(moby, 1);
    } else {
        tyhrranoid_reset(moby, pvars);
        if (pvars->unk_3C0 != 0) {
            moby_set_state(moby, 0x23, 3);
            if (moby->cur_seq != 0xB) {
                moby_anim_blend(moby, 0xB, 0, 0x32);
            }
        }
    }
    if (moby->behavior == 0) {
        ptr = moby_spawn(0x1C8E, 0x80);
        pvars->unk_3E0 = ptr;
        if (ptr != 0) {
            moby_follow_parent(ptr, moby);
            pvars->unk_3E0->scale = pvars->unk_3E0->pclass->scale * 1.25f;
        }
    }
    pvars->unk_3E8 = 0;
    return 1;
}
/* localdecomp:end func_L13_003ADAD0 */
