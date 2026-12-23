#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_09.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L09_003CE7A0 */
typedef int TI_003CE7A0 __attribute__((mode(TI)));

typedef struct {
    s32 timer;         /* 0x00 */
    f32 rate;          /* 0x04 */
    s32 cuboid;        /* 0x08 */
    f32 range;         /* 0x0C */
    f32 home_z;        /* 0x10 */
    s32 sound_slot;    /* 0x14 */
    s32 progress_flag; /* 0x18 */
} RisingPlatformVars;

typedef struct {
    u8 pad0[0xAA];
    s16 oclass;
} RisingPlatformNearbyMoby;

extern s32 moby_state_entered(void *);
extern void moby_set_state(void *, s32, s32);
extern s32 ball_damage(void *, s32, void *, s32, f32);
extern s32 point_in_cuboid(void *, s32, s32);
extern f32 vec_distance_xy(void *, void *);
extern s32 moby_play_sound(s32, s32, void *);
extern s32 timer_tick(void *);
extern void sound_stop(s32);
extern f32 cosine_ease(f32, f32, f32);
extern u8 hero_position[];
extern void *hero_moby[];
extern u8 sound_slots_base[];
extern s32 level_current;
extern u8 progress_flags[];
extern RisingPlatformNearbyMoby *coll_query_mobys_tyhrranosis[];
extern RisingPlatformNearbyMoby *D_L09_001EEEA8[];
extern s32 D_L09_001D6774;

/* Update for an object that rises 5 units over 60 frames when the hero enters its cuboid or
   comes within range, and sinks again when neither the hero nor a moby of class 0x1AE6 or 0x19C1
   on the level's list is near. A set progress flag keeps it down for good. */
void rising_platform_update(u8 *self) {
    RisingPlatformVars *pvars = *(RisingPlatformVars **)(self + 0x68);

    switch (self[0x20]) {
    case 0:
        pvars->home_z = *(f32 *)(self + 0x18);
        if (pvars->progress_flag == -1) {
            moby_set_state(self, 1, -1);
        } else {
            moby_set_state(self, 3, -1);
        }
        break;
    case 1: {
        s32 hit_count;
        s32 i;
        s32 j;
        s32 creature_near;

        if (moby_state_entered(self) != 0) {
            *(f32 *)(self + 0x18) = pvars->home_z;
        }
        if (pvars->cuboid != -1 ? point_in_cuboid(hero_position, pvars->cuboid, 0) != 0
                         : vec_distance_xy(self + 0x10, hero_position) < pvars->range) {
            moby_set_state(self, 2, -1);
        }
        hit_count = ball_damage(self + 0x10, 1, hero_moby[0], 0, pvars->range);
        if (hit_count != 0) {
            creature_near = 0;
            for (i = 0; i < hit_count; i++) {
                if (coll_query_mobys_tyhrranosis[i]->oclass == 0x1AE6 || coll_query_mobys_tyhrranosis[i]->oclass == 0x19C1) {
                    for (j = 0; j < D_L09_001D6774; j++) {
                        if (coll_query_mobys_tyhrranosis[i] == D_L09_001EEEA8[j]) {
                            moby_set_state(self, 2, -1);
                            creature_near = 1;
                            break;
                        }
                    }
                }
                if (creature_near) {
                    break;
                }
            }
        }
        break;
    }
    case 2: {
        u8 *slot;

        if (moby_state_entered(self) != 0) {
            pvars->timer = 60;
            pvars->rate = 0.016666668f;
            if (pvars->sound_slot == -1 || (slot = sound_slots_base + (pvars->sound_slot << 7), *(void **)(slot + 0xDC) != self)
                || slot[0xD0] == 0) {
                pvars->sound_slot = moby_play_sound(0, 4, self);
            }
        }
        if (timer_tick(pvars) != 0) {
            if (pvars->sound_slot != -1 && (slot = sound_slots_base + (pvars->sound_slot << 7), *(void **)(slot + 0xDC) == self)
                && slot[0xD0] != 0) {
                sound_stop(pvars->sound_slot);
            }
            pvars->sound_slot = -1;
            moby_set_state(self, 3, -1);
        } else {
            *(f32 *)(self + 0x18) = cosine_ease(pvars->home_z + 5.0f, pvars->home_z, (f32)pvars->timer * pvars->rate);
        }
        break;
    }
    case 3: {
        s32 hit_count;
        s32 i;
        s32 j;
        s32 hero_near;
        s32 creature_near;
        union { TI_003CE7A0 q; f32 f[4]; } pos;

        if (moby_state_entered(self) != 0) {
            *(f32 *)(self + 0x18) = pvars->home_z + 5.0f;
            pvars->timer = 300;
        }
        hero_near = 0;
        creature_near = 0;
        if (pvars->progress_flag != -1) {
            if (progress_flags[pvars->progress_flag + level_current * 16] & 0x80) {
                *(f32 *)(self + 0x18) = pvars->home_z;
                moby_set_state(self, 5, -1);
            }
        } else if (pvars->cuboid != -1 ? point_in_cuboid(hero_position, pvars->cuboid, 0) != 0
                                : vec_distance_xy(self + 0x10, hero_position) < pvars->range) {
            hero_near = 1;
        }
        if (pvars->progress_flag == -1) {
            pos.q = *(TI_003CE7A0 *)(self + 0x18);
            pos.f[2] = pvars->home_z;
            hit_count = ball_damage(&pos, 1, hero_moby[0], 0, pvars->range);
            if (hit_count != 0) {
                for (i = 0; i < hit_count; i++) {
                    if (coll_query_mobys_tyhrranosis[i]->oclass == 0x1AE6 || coll_query_mobys_tyhrranosis[i]->oclass == 0x19C1) {
                        for (j = 0; j < D_L09_001D6774; j++) {
                            if (coll_query_mobys_tyhrranosis[i] == D_L09_001EEEA8[j]) {
                                creature_near = 1;
                                break;
                            }
                        }
                    }
                    if (creature_near) {
                        break;
                    }
                }
            }
        }
        if (pvars->progress_flag == -1 && !hero_near && !creature_near) {
            moby_set_state(self, 4, -1);
        }
        break;
    }
    case 4: {
        u8 *slot;

        if (moby_state_entered(self) != 0) {
            pvars->timer = 60;
            pvars->rate = 0.016666668f;
            if (pvars->sound_slot == -1 || (slot = sound_slots_base + (pvars->sound_slot << 7), *(void **)(slot + 0xDC) != self)
                || slot[0xD0] == 0) {
                pvars->sound_slot = moby_play_sound(1, 4, self);
            }
        }
        if (timer_tick(pvars) != 0) {
            if (pvars->sound_slot != -1 && (slot = sound_slots_base + (pvars->sound_slot << 7), *(void **)(slot + 0xDC) == self)
                && slot[0xD0] != 0) {
                sound_stop(pvars->sound_slot);
            }
            pvars->sound_slot = -1;
            moby_set_state(self, 1, -1);
        } else {
            *(f32 *)(self + 0x18) = cosine_ease(pvars->home_z, pvars->home_z + 5.0f, (f32)pvars->timer * pvars->rate);
        }
        break;
    }
    }
}
/* localdecomp:end func_L09_003CE7A0 */
