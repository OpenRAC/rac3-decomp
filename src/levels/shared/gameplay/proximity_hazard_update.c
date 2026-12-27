#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_19.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"
#include "structs/enemy.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "structs/shared_effects_records.h"
#include "structs/sound.h"
#include "structs/gameplay_types.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L19_003B8A40 */
typedef struct {
    /* 0x000 */ u8  pad0[0x30];
    /* 0x030 */ struct DamageRecord damage;
    /* 0x070 */ u8 unk_70[0x20];
    /* 0x090 */ s32  sound_slot;
} ProximityHazardVars;

extern f32 proximity_hazard_spin_speed;
__asm__(".extern D_L19_001DE668, 4");
extern u8 sound_slots_base[];
extern struct HeroPosition hero_position[];
extern u8 zero_vector[8];
extern s32 level_chunk_is_current_at(void *);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_play_sound(s32, s32, void *);
extern void enemy_roster_add(void *, s32);
extern f32 vec_distance_xy(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void damage_queue_add(s32, void *, s32, void *, void *, f32);
extern void *damage_queue_get(void *, s32, s32);
extern s32 moby_state_entered(void *);
extern void sound_stop(s32);
extern void blast_pieces_spawn(void *, void *, s32, f32, f32, s32, s32, s32, f32, f32, f32, f32, s32, s32, f32, s32, s32, s32, s32);
extern void crate_debris_spawn(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void moby_sounds_stop(void *, s32);
extern void moby_remove(void *);
extern f32 angle_add(f32, f32);

/* Update of a destructible hazard. While alive it loops a sound and damages the hero when close;
   when hit it explodes, throws debris and is removed. It also turns about its z axis, except
   class 0x1B28. */
void proximity_hazard_update(struct Moby *moby) {
    ProximityHazardVars *pvars;
    vu0_v4 offset;
    f32 hero_distance;

    if (level_chunk_is_current_at(&moby->position) == 0) {
        return;
    }
    pvars = moby->pvar;
    if (moby->state == 0) {
        pvars->damage.look_distance = 0x14;
        pvars->damage.look_height = 0xE;
        if (pvars->damage.max_health == 0) {
            pvars->damage.health = 100.0f;
            pvars->damage.max_health = 100;
        }
        pvars->damage.life_state = 1;
        pvars->sound_slot = -1;
        pvars->damage.aim_height = 1.0f;
        pvars->damage.hit_sound = 0;
        moby->mode_flags |= 0x1000;
        moby_set_state(moby, 1, -1);
    } else if (moby->state == 1) {
        s32 sound_slot = pvars->sound_slot;
        u8 *sound;
        if (sound_slot == -1 || (s32)((struct SoundSlot *)(sound = (u8 *)((sound_slot << 7) + sound_slots_base)))->owner != (s32)moby) {
            pvars->sound_slot = moby_play_sound(0, 4, moby);
        }
        enemy_roster_add(moby, 3);
        hero_distance = vec_distance_xy(&moby->position, hero_position);
        if (hero_distance < moby->scale * 2.1f / ((ProximityHazardClass *)moby->pclass)->unk_24) {
            vec_sub_ab(&offset, hero_position, &moby->position);
            vec_set_length(&offset, &offset, 0.20000002f);
            damage_queue_add(hero_position->moby, moby, 0x10001, hero_position, &offset, 1.0f);
        }
        if (damage_queue_get(moby, -1, 0) != 0) {
            moby_set_state(moby, 2, -1);
        }
    } else if (moby->state == 2) {
        if (moby_state_entered(moby) != 0) {
            s32 sound_slot = pvars->sound_slot;
            if (sound_slot != -1) {
                struct SoundSlot *sound = ((sound_slot << 7) + sound_slots_base);
                if (sound->owner == moby && sound->state != 0) {
                    sound_stop(sound_slot);
                }
            }
            pvars->sound_slot = -1;
            qzero(&offset);
            blast_pieces_spawn(moby, &offset, 0, 2.0f, 4.0f, 10, 3, 16, 4.0f, 2.0f, 9.0f, 1.0f, -1, 1, 15.0f, 1, -1, 0, 0x1010001);
            moby_play_sound(1, 0, moby);
            crate_debris_spawn(moby, 0x3F, zero_vector, 2.0f, 4.0f, 2.0f, 4.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
            moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
            moby->collision = 0;
            moby_sounds_stop(moby, 1);
            moby_remove(moby);
            return;
        }
    }
    if (moby->oclass != 0x1B28) {
        moby->rotation.z = angle_add(moby->rotation.z, proximity_hazard_spin_speed);
    }
}
/* localdecomp:end func_L19_003B8A40 */
