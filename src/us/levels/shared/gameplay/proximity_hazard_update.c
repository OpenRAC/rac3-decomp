#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "structs/shared_effects_records.h"
#include "structs/sound.h"
#include "structs/gameplay_types.h"
#include "structs/globals_gameplay.h"

/*
 * NTSC-U version of `proximity_hazard_update`: push scale 1/6 (60 Hz) and the $gp spin rate at its
 * NTSC-U slot.
 */
/* localdecomp:start func_L19_003B6D90 */
typedef struct {
    u8 pad0[0x30];
    f32 unk_30;
    s16 unk_34;
    u8 pad36[3];
    u8 unk_39;
    u8 pad3A[4];
    u8 unk_3E;
    u8 pad3F;
    f32 unk_40;
    u8 pad44[0x14];
    u8 unk_58;
    u8 pad59;
    u8 unk_5A;
    u8 pad5B[0x35];
    s32 sound;
} ProximityHazardVars;

extern f32 proximity_hazard_spin_speed_us;
__asm__(".extern D_L19_001DE6A8, 4");
extern u8 sound_slots_base_us[];
extern struct HeroPosition hero_position_us[];
extern u8 zero_vector_thran_us[8];
extern s32 level_chunk_is_current_at(void *);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void enemy_roster_add(void *, s32);
extern f32 vec_distance_xy_us(void *, void *);
extern void vec_set_length_us(void *, void *, f32);
extern void damage_queue_add(s32, void *, s32, void *, void *, f32);
extern void *damage_queue_get(void *, s32, s32);
extern s32 moby_state_entered(void *);
extern void sound_stop_us(s32);
extern void blast_pieces_spawn_us(void *, void *, s32, f32, f32, s32, s32, s32, f32, f32, f32, f32, s32, s32, f32, s32, s32, s32, s32);
extern void crate_debris_spawn_us(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void moby_sounds_stop(void *, s32);
extern void moby_remove_us(void *);
extern f32 angle_add_us(f32, f32);

/* Update of a destructible hazard. While alive it loops a sound and damages the hero when close;
   when hit it explodes, throws debris and is removed. It also turns about its z axis, except
   class 0x1B28. */
void proximity_hazard_update_us(struct Moby *a) {
    ProximityHazardVars *s;
    vu0_v4 d;
    f32 dist;

    if (level_chunk_is_current_at(&a->position) == 0) {
        return;
    }
    s = a->pvar;
    if (a->state == 0) {
        s->unk_58 = 0x14;
        s->unk_5A = 0xE;
        if (s->unk_34 == 0) {
            s->unk_30 = 100.0f;
            s->unk_34 = 100;
        }
        s->unk_3E = 1;
        s->sound = -1;
        s->unk_40 = 1.0f;
        s->unk_39 = 0;
        a->mode_flags |= 0x1000;
        moby_set_state(a, 1, -1);
    } else if (a->state == 1) {
        s32 id = s->sound;
        u8 *e;
        if (id == -1 || (s32)((struct SoundSlot *)(e = (u8 *)((id << 7) + sound_slots_base_us)))->owner != (s32)a) {
            s->sound = moby_play_sound_us(0, 4, a);
        }
        enemy_roster_add(a, 3);
        dist = vec_distance_xy_us(&a->position, hero_position_us);
        if (dist < a->scale * 2.1f / ((ProximityHazardClass *)a->pclass)->unk_24) {
            vec_sub_ab(&d, hero_position_us, &a->position);
            vec_set_length_us(&d, &d, 0.16666667f);
            damage_queue_add(hero_position_us->moby, a, 0x10001, hero_position_us, &d, 1.0f);
        }
        if (damage_queue_get(a, -1, 0) != 0) {
            moby_set_state(a, 2, -1);
        }
    } else if (a->state == 2) {
        if (moby_state_entered(a) != 0) {
            s32 id = s->sound;
            if (id != -1) {
                struct SoundSlot *e = ((id << 7) + sound_slots_base_us);
                if (e->owner == a && e->state != 0) {
                    sound_stop_us(id);
                }
            }
            s->sound = -1;
            qzero(&d);
            blast_pieces_spawn_us(a, &d, 0, 2.0f, 4.0f, 10, 3, 16, 4.0f, 2.0f, 9.0f, 1.0f, -1, 1, 15.0f, 1, -1, 0, 0x1010001);
            moby_play_sound_us(1, 0, a);
            crate_debris_spawn_us(a, 0x3F, zero_vector_thran_us, 2.0f, 4.0f, 2.0f, 4.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
            a->mode_flags = (a->mode_flags | 0x41) & 0xEFFF;
            a->collision = 0;
            moby_sounds_stop(a, 1);
            moby_remove_us(a);
            return;
        }
    }
    if (a->oclass != 0x1B28) {
        a->rotation.z = angle_add_us(a->rotation.z, proximity_hazard_spin_speed_us);
    }
}
/* localdecomp:end func_L19_003B6D90 */
