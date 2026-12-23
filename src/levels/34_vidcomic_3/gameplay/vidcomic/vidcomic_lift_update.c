#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_34.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L34_003553E8 */
#include "vu0.h"

typedef struct {
    f32 bottom_z;
    f32 top_z;
    f32 speed;
    s32 sound_slot;
} VidcomicLiftVars;

typedef struct {
    u8 pad0[0x18];
    f32 f18;
    u8 pad1C[0x20 - 0x1C];
    u8 f20;
    u8 pad21[0x68 - 0x21];
    VidcomicLiftVars *f68;
} VidcomicLiftMoby;

typedef struct {
    u8 pad0[0x80];
    f32 f80;
    f32 f84;
    f32 f88;
} VidcomicLiftHeroView;

extern u8 sound_slots_base[];
extern VidcomicLiftHeroView hero;
extern void *hero_ground_moby[];
extern f32 vidcomic_lift_return_speed;
extern f32 vidcomic_lift_rise_speed;
extern f32 vidcomic_lift_ride_min_x;
extern f32 vidcomic_lift_ride_max_x;
__asm__(".extern D_L34_001DD9F8, 4");
__asm__(".extern D_L34_001DD9FC, 4");
__asm__(".extern D_L34_001DDA00, 4");
__asm__(".extern D_L34_001DDA04, 4");
extern void moby_set_state(void *, s32, s32);
extern void sound_stop(s32);
extern s32 moby_play_sound(s32, s32, void *);
extern f32 game_spring(f32 *, f32, f32 *, f32, f32, f32);

/* Update of a lift: standing on it sends it up toward height 144.5 (state 2), it moves only
   while the hero's x is between two limits, and returns to its start height (state 3) when the
   hero drops below it. */
void vidcomic_lift_update(VidcomicLiftMoby *moby) {
    VidcomicLiftVars *pvars = moby->f68;
    u8 *sound;

    switch (moby->f20) {
    case 0:
        pvars->bottom_z = moby->f18;
        pvars->top_z = 144.5f;
        pvars->sound_slot = -1;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (pvars->sound_slot != -1) {
            sound = sound_slots_base + (pvars->sound_slot << 7);
            if (*(void **)(sound + 0xDC) == moby && sound[0xD0] != 0) {
                sound_stop(pvars->sound_slot);
            }
        }
        pvars->sound_slot = -1;
        if (hero_ground_moby[0] == moby && moby->f18 < pvars->top_z - 1.0f) {
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        if (vidcomic_lift_ride_min_x < hero.f80 && hero.f80 < vidcomic_lift_ride_max_x) {
            if (pvars->sound_slot == -1) {
                pvars->sound_slot = moby_play_sound(0, 4, moby);
            } else {
                sound = sound_slots_base + (pvars->sound_slot << 7);
                if (*(void **)(sound + 0xDC) != moby || sound[0xD0] == 0) {
                    pvars->sound_slot = moby_play_sound(0, 4, moby);
                }
            }
            if (game_spring(&moby->f18, pvars->top_z, &pvars->speed, 0.00040000002f, 0.00040000002f, vidcomic_lift_rise_speed * 0.020000001f) < 0.01f) {
                moby_set_state(moby, 1, -1);
            }
        } else {
            if (pvars->sound_slot != -1) {
                sound = sound_slots_base + (pvars->sound_slot << 7);
                if (*(void **)(sound + 0xDC) == moby && sound[0xD0] != 0) {
                    sound_stop(pvars->sound_slot);
                }
            }
            pvars->sound_slot = -1;
        }
        if (hero.f88 < moby->f18) {
            moby_set_state(moby, 3, -1);
        }
        break;
    case 3:
        if (pvars->sound_slot == -1) {
            pvars->sound_slot = moby_play_sound(0, 4, moby);
        } else {
            sound = sound_slots_base + (pvars->sound_slot << 7);
            if (*(void **)(sound + 0xDC) != moby || sound[0xD0] == 0) {
                pvars->sound_slot = moby_play_sound(0, 4, moby);
            }
        }
        if (hero_ground_moby[0] == moby) {
            moby_set_state(moby, 2, -1);
        }
        if (fabs_asm(game_spring(&moby->f18, pvars->bottom_z, &pvars->speed, 0.008f, 0.004f, vidcomic_lift_return_speed * 0.020000001f)) < 0.01f) {
            moby_set_state(moby, 1, -1);
        }
        break;
    }
}
/* localdecomp:end func_L34_003553E8 */
