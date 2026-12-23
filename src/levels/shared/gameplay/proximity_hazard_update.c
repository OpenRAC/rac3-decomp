#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_19.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L19_003B8A40 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003B6D90;
typedef struct {
    u8 pad0[0x24];
    f32 f24;
} ProximityHazardClass;
typedef struct {
    u8 pad0[0x30];
    f32 health;
    s16 h34;
    u8 pad36[3];
    u8 b39;
    u8 pad3A[4];
    u8 b3E;
    u8 pad3F;
    f32 f40;
    u8 pad44[0x14];
    u8 b58;
    u8 pad59;
    u8 b5A;
    u8 pad5B[0x35];
    s32 sound_slot;
} ProximityHazardVars;
typedef struct {
    u8 pad0[0x10];
    V4_003B6D90 v10;
    u8 b20;
    u8 pad21[3];
    ProximityHazardClass *w24;
    u8 pad28[4];
    f32 f2C;
    u8 pad30[4];
    u16 h34;
    u8 pad36[0x32];
    ProximityHazardVars *p68;
    u8 pad6C[0x2C];
    s32 w98;
    u8 pad9C[0xE];
    s16 hAA;
    u8 padAC[0x4C];
    f32 yaw;
} ProximityHazardMoby;

extern f32 proximity_hazard_spin_speed;
__asm__(".extern D_L19_001DE668, 4");
extern u8 sound_slots_base[];
extern u8 hero_position[];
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
extern void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void moby_sounds_stop(void *, s32);
extern void moby_remove(void *);
extern f32 angle_add(f32, f32);

/* Update of a destructible hazard. While alive it loops a sound and damages the hero when close;
   when hit it explodes, throws debris and is removed. It also turns about its z axis, except
   class 0x1B28. */
void proximity_hazard_update(ProximityHazardMoby *moby) {
    ProximityHazardVars *pvars;
    V4_003B6D90 offset;
    f32 hero_distance;

    if (level_chunk_is_current_at((u8 *)moby + 0x10) == 0) {
        return;
    }
    pvars = moby->p68;
    if (moby->b20 == 0) {
        pvars->b58 = 0x14;
        pvars->b5A = 0xE;
        if (pvars->h34 == 0) {
            pvars->health = 100.0f;
            pvars->h34 = 100;
        }
        pvars->b3E = 1;
        pvars->sound_slot = -1;
        pvars->f40 = 1.0f;
        pvars->b39 = 0;
        moby->h34 |= 0x1000;
        moby_set_state(moby, 1, -1);
    } else if (moby->b20 == 1) {
        s32 sound_slot = pvars->sound_slot;
        u8 *sound;
        if (sound_slot == -1 || *(s32 *)((sound = (u8 *)((sound_slot << 7) + (s32)sound_slots_base)) + 0xDC) != (s32)moby) {
            pvars->sound_slot = moby_play_sound(0, 4, moby);
        }
        enemy_roster_add(moby, 3);
        hero_distance = vec_distance_xy((u8 *)moby + 0x10, hero_position);
        if (hero_distance < moby->f2C * 2.1f / moby->w24->f24) {
            vec_sub_ab(&offset, hero_position, &moby->v10);
            vec_set_length(&offset, &offset, 0.20000002f);
            damage_queue_add(*(s32 *)(hero_position + 0x2540), moby, 0x10001, hero_position, &offset, 1.0f);
        }
        if (damage_queue_get(moby, -1, 0) != 0) {
            moby_set_state(moby, 2, -1);
        }
    } else if (moby->b20 == 2) {
        if (moby_state_entered(moby) != 0) {
            s32 sound_slot = pvars->sound_slot;
            if (sound_slot != -1) {
                u8 *sound = (u8 *)((sound_slot << 7) + (s32)sound_slots_base);
                if (*(s32 *)(sound + 0xDC) == (s32)moby && *(u8 *)(sound + 0xD0) != 0) {
                    sound_stop(sound_slot);
                }
            }
            pvars->sound_slot = -1;
            qzero(&offset);
            blast_pieces_spawn(moby, &offset, 0, 2.0f, 4.0f, 10, 3, 16, 4.0f, 2.0f, 9.0f, 1.0f, -1, 1, 15.0f, 1, -1, 0, 0x1010001);
            moby_play_sound(1, 0, moby);
            func_L01_00451FE0(moby, 0x3F, zero_vector, 2.0f, 4.0f, 2.0f, 4.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
            moby->h34 = (moby->h34 | 0x41) & 0xEFFF;
            moby->w98 = 0;
            moby_sounds_stop(moby, 1);
            moby_remove(moby);
            return;
        }
    }
    if (moby->hAA != 0x1B28) {
        moby->yaw = angle_add(moby->yaw, proximity_hazard_spin_speed);
    }
}
/* localdecomp:end func_L19_003B8A40 */
