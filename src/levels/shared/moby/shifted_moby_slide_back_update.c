#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_08.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/moby/shifted_moby_slide_back_update.h"
#include "vu0.h"
#include "structs/moby.h"

/* localdecomp:start func_L08_003A8388 */
typedef struct {
    u8 unk_00[0x10];
    s32 collision;
} P_3A8388;


typedef struct {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ vu0_v4 unk_30;
    /* 0x40 */ u8 unk_40[0x30];
    /* 0x70 */ vu0_v4 position;
    /* 0x80 */ f32 home_x;
    /* 0x84 */ f32 home_y;
    /* 0x88 */ u8 unk_88[0x90 - 0x88];
    /* 0x90 */ s32 trigger_index;
    /* 0x94 */ f32 start_x;
    /* 0x98 */ f32 start_y;
} SlideBackVars;

extern s32 level_current;
__asm__(".extern D_001D545C, 4");
extern u8 progress_flags[];
extern u8 *moby_array;
__asm__(".extern D_L08_001DF21C, 16");
extern u8 *moby_array_003A8388;
__asm__(".extern D_L08_001DF21C_003A8388, 4");
extern s32 level_chunk_is_current_at(void *);
extern void moby_set_state(void *, s32, s32);
extern void moby_set_triggered(void *, s32);
extern s32 moby_is_triggered(void *);
extern s32 moby_state_entered(void *);
extern void moby_play_sound(s32, s32, void *);
extern void class_sounds_stop(s32, void *);
extern void moby_record_motion(void *, void *, void *, void *);


/* Update of a moby that starts hidden, shifted in x or y, and once its trigger moby fires slides
   back to its placed position at 0.1 a frame. It stays in place from the start if it has no
   trigger or its progress flag is set. */
void shifted_moby_slide_back_update(struct Moby *moby) {
    SlideBackVars *pvars;
    vu0_v4 movement;
    f32 step;
    f32 new_coord;

    if (level_chunk_is_current_at(&moby->position) == 0) {
        return;
    }
    pvars = moby->pvar;
    switch (moby->state) {
    case 0:
        if (pvars->trigger_index == -1 || (progress_flags[moby->mission + (level_current << 4)] & 0x80) != 0) {
            moby_set_state(moby, 3, -1);
        } else {
            *(vu0_v4 *)&pvars->home_x = moby->position;
            if (pvars->start_x != -1.0f) {
                moby->position.x = pvars->start_x;
                moby->collision = 0;
                moby->mode_flags |= 0x41;
            } else if (pvars->start_y != -1.0f) {
                moby->position.y = pvars->start_y;
                moby->collision = 0;
                moby->mode_flags |= 0x41;
            }
            moby_set_state(moby, 1, -1);
        }
        break;
    case 1:
        if (moby_is_triggered(moby_array + (pvars->trigger_index << 8)) != 0) {
            moby->mode_flags &= 0xFFBE;
            moby->collision = ((P_3A8388 *)moby->pclass)->collision;
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        if (moby_state_entered(moby) != 0 && level_current == 8 && pvars->trigger_index != -1 &&
            ((struct Moby *)(moby_array_003A8388 + (pvars->trigger_index << 8)))->oclass != moby->oclass) {
            moby_play_sound(0, 0x14, moby);
        }
        if (pvars->start_x != -1.0f) {
            new_coord = moby->position.x + (pvars->start_x < pvars->home_x ? 0.1f : -0.1f);
            moby->position.x = new_coord;
            if (fabs_asm(new_coord - pvars->start_x) >= 1.95f) {
                moby_set_triggered(moby, 1);
            }
            if (fabs_asm(moby->position.x - pvars->home_x) < 0.05f) {
                class_sounds_stop(0, moby);
                moby_set_state(moby, 3, -1);
            }
        } else if (pvars->start_y != -1.0f) {
            new_coord = moby->position.y + (pvars->start_y < pvars->home_y ? 0.1f : -0.1f);
            moby->position.y = new_coord;
            if (fabs_asm(new_coord - pvars->start_y) >= 1.95f) {
                moby_set_triggered(moby, 1);
            }
            if (fabs_asm(moby->position.y - pvars->home_y) < 0.05f) {
                class_sounds_stop(0, moby);
                moby_set_state(moby, 3, -1);
            }
        }
        break;
    }
    /* Passes this frame's movement to the pvars record at +0x30, probably so that whatever
       stands on the moby is carried along. */
    vec_sub_ab(&movement, &moby->position, &pvars->position);
    moby_record_motion(&pvars->unk_30, &movement, &moby->rotation, &moby->rotation);
    pvars->position = moby->position;
}
/* localdecomp:end func_L08_003A8388 */
