#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_32.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "structs/sound.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L32_0034D748 */
#include "vu0.h"


extern u8 sound_slots_base[];
extern u8 *hero_moby[];
extern u8 *coll_query_moby_list[];
extern f32 angle_add(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern s32 timer_tick(void *);
extern s32 moby_play_sound(s32, s32, void *);
extern u8 *damage_queue_get(void *, s32, s32);
extern s32 coll_sphere_push(void *, s32, u8 *, f32);
extern s32 ball_damage(void *, s32, void *, s32, f32);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern void vidcomic_thrown_bomb_explode(struct Moby *);
extern void moby_remove(void *);


/* Update of a thrown or rolling explosive in a vidcomic level (probably). State 0 spins it,
   slides it along its heading and drops it onto the ground until its timer runs out, it falls
   below the kill height or it hits something; state 2 lets it fall freely. On any of those it
   explodes and is removed. */
void vidcomic_thrown_bomb_update(struct Moby *moby) {
    struct VidcomicThrownBombVars *pvars = moby->pvar;
    vu0_v4 step;
    struct Moby *hit;
    VidcomicThrownBombUpdateAirHit *air_hit;
    struct Moby *attacker;
    struct Moby *other;
    struct SoundSlot *sound;
    s32 sound_slot;
    s32 count;
    s32 i;
    f32 ground_z;
    f32 radius;

    switch (moby->state) {
    case 0:
        moby->rotation.y = angle_add(moby->rotation.y, -0.13962635f);
        sound_slot = pvars->sound_slot;
        if (sound_slot == -1 || (sound = sound_slots_base + (sound_slot << 7), sound->owner != moby) || sound->state == 0) {
            pvars->sound_slot = moby_play_sound(0, 4, moby);
        }
        step.x = fast_cos(moby->rotation.z) * -0.14000001f;
        step.y = fast_sin(moby->rotation.z) * -0.14000001f;
        step.z = 0.0f;
        vec_add_ab(&moby->position, &moby->position, &step);
        pvars->counter++;
        if (timer_tick(pvars) != 0) {
            goto die;
        }
        if (moby->position.z < pvars->unk_0C) {
            goto die;
        }
        hit = (struct Moby *)damage_queue_get(moby, 0x10000, 0);
        if (hit != 0 && (attacker = (struct Moby *)*(u8 **)&hit->state) != 0 &&
            ((u8 *)attacker == hero_moby[0] || attacker->oclass == 0x13A1 || attacker->oclass == 0x18F5)) {
            if (attacker == 0) {
                goto die;
            }
            if (attacker->oclass == 0x18F5 && pvars->unk_14 == 0) {
                pvars->unk_14 = 1;
                moby_play_sound(3, 0, moby);
            }
            other = *(u8 **)&hit->state;
            if (other == 0 || other->oclass != 0x13A1) {
                goto die;
            }
            pvars->timer = 6;
        }
        moby->hit = 0xFF;
        if (pvars->counter >= 9 && coll_sphere_push(&moby->position, 2, 0, 0.7f) != 0) {
            pvars->timer = 0;
            goto die;
        }
        count = ball_damage(&moby->position, 0, moby, 0, 0.7f);
        if (count != 0) {
            for (i = 0; i < count; i++) {
                if (coll_query_moby_list[i] == hero_moby[0]) {
                    goto die;
                }
            }
        }
        ground_z = raycast_down_height_front(&moby->position, 0, 0, 0.5f);
        pvars->unk_04 -= 0.012f;
        ground_z += 0.75f;
        moby->position.z += pvars->unk_04;
        if (moby->position.z <= ground_z) {
            moby->position.z = ground_z;
            pvars->unk_04 = 0.0f;
        }
        break;
    case 1:
        break;
    case 2:
        radius = 0.3f;
        if (pvars->counter == 0) {
            moby_play_sound(2, 0, moby);
        }
        pvars->counter++;
        moby->rotation.y = angle_add(moby->rotation.y, -0.19896755f);
        pvars->unk_04 -= 0.006f;
        moby->position.z += pvars->unk_04;
        air_hit = damage_queue_get(moby, 0x10000, 0);
        if (air_hit != 0) {
            other = air_hit->unk_20;
            if (other != 0 && other->oclass == 0x18F5 && pvars->unk_14 == 0) {
                pvars->unk_14 = 1;
                moby_play_sound(3, 0, moby);
            }
            goto die;
        }
        if (pvars->counter >= 9 && coll_sphere_push(&moby->position, 2, 0, 0.25f) != 0) {
        die:
            vidcomic_thrown_bomb_explode(moby);
            moby_remove(moby);
            return;
        }
        count = ball_damage(&moby->position, 0, moby, 0, radius - 0.05f);
        if (count != 0) {
            for (i = 0; i < count; i++) {
                if (coll_query_moby_list[i] == hero_moby[0]) {
                    goto die;
                }
            }
        }
        break;
    }
}
/* localdecomp:end func_L32_0034D748 */

/* localdecomp:start func_L32_0034DB98 */
extern u8 zero_vector[8];
__asm__(".extern D_L32_001D66B0, 16");
extern void sound_stop(s32);
extern void crate_debris_spawn(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern s32 explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* Explodes the moby: stops its looping sound, plays the explosion sound, throws debris, spawns
   an explosion sized by the moby's scale and its state, and removes it. */
void vidcomic_thrown_bomb_explode(struct Moby *moby) {
    struct VidcomicThrownBombVars *pvars = moby->pvar;
    s32 sound_slot = pvars->sound_slot;
    s32 count;
    s32 state;
    s32 not_falling;
    f32 size_ratio;
    f32 explosion_size;

    if (sound_slot != -1) {
        struct SoundSlot *e = sound_slots_base + (sound_slot << 7);
        if (e->owner == moby && e->state != 0) {
            sound_stop(sound_slot);
        }
    }
    do {
        pvars->sound_slot = -1;
        moby_play_sound(1, 0, moby);
        crate_debris_spawn(moby, 0x1F, zero_vector, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        count = 20;
        size_ratio = moby->scale / moby->pclass->scale;
        state = moby->state;
        not_falling = state != 2;
        explosion_size = size_ratio + size_ratio;
        if (state == 2) {
            explosion_size = size_ratio * 1.1f;
        } else if (pvars->timer == 0) {
            explosion_size = size_ratio;
        }
        explosion_spawn(&moby->position, not_falling, 25, count, count, count, 45, 0, size_ratio * 0.57f, 0.0f, (f32)count, explosion_size,
                          1, 1, 0, 0, 0, 1, 0x30001, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                          0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        moby_remove(moby);
    } while (0);
}
/* localdecomp:end func_L32_0034DB98 */
