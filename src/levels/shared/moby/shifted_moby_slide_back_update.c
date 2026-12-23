#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_08.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_08.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/moby/shifted_moby_slide_back_update.h"
#include "vu0.h"

/* localdecomp:start func_L08_003A8388 */
typedef struct {
    u8 p0[0x10];
    s32 w10;
} P_3A8388;

typedef struct {
    u8 p0[0x10];
    f32 x;
    f32 y;
    u8 p18[0x20 - 0x18];
    u8 state;
    u8 p21[3];
    P_3A8388 *p24;
    u8 p28[0x34 - 0x28];
    u16 h34;
    u8 p36[0x68 - 0x36];
    void *pvars;
    u8 p6C[0x98 - 0x6C];
    s32 w98;
    u8 p9C[0xAA - 0x9C];
    s16 class_id;
    u8 pAC[0xB0 - 0xAC];
    u8 bB0;
} SlideBackMoby;

typedef struct {
    u8 p0[0x80];
    f32 home_x;
    f32 home_y;
    u8 p88[0x90 - 0x88];
    s32 trigger_index;
    f32 start_x;
    f32 start_y;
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
void shifted_moby_slide_back_update(SlideBackMoby *moby) {
    SlideBackVars *pvars;
    vu0_v4 movement;
    f32 step;
    f32 new_coord;

    if (level_chunk_is_current_at((u8 *)moby + 0x10) == 0) {
        return;
    }
    pvars = (SlideBackVars *)moby->pvars;
    switch (moby->state) {
    case 0:
        if (pvars->trigger_index == -1 || (progress_flags[moby->bB0 + (level_current << 4)] & 0x80) != 0) {
            moby_set_state(moby, 3, -1);
        } else {
            *(vu0_v4 *)((u8 *)pvars + 0x80) = *(vu0_v4 *)((u8 *)moby + 0x10);
            if (pvars->start_x != -1.0f) {
                moby->x = pvars->start_x;
                moby->w98 = 0;
                moby->h34 |= 0x41;
            } else if (pvars->start_y != -1.0f) {
                moby->y = pvars->start_y;
                moby->w98 = 0;
                moby->h34 |= 0x41;
            }
            moby_set_state(moby, 1, -1);
        }
        break;
    case 1:
        if (moby_is_triggered(moby_array + (pvars->trigger_index << 8)) != 0) {
            moby->h34 &= 0xFFBE;
            moby->w98 = moby->p24->w10;
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        if (moby_state_entered(moby) != 0 && level_current == 8 && pvars->trigger_index != -1 &&
            *(s16 *)(moby_array_003A8388 + (pvars->trigger_index << 8) + 0xAA) != moby->class_id) {
            moby_play_sound(0, 0x14, moby);
        }
        if (pvars->start_x != -1.0f) {
            new_coord = moby->x + (pvars->start_x < pvars->home_x ? 0.1f : -0.1f);
            moby->x = new_coord;
            if (fabs_asm(new_coord - pvars->start_x) >= 1.95f) {
                moby_set_triggered(moby, 1);
            }
            if (fabs_asm(moby->x - pvars->home_x) < 0.05f) {
                class_sounds_stop(0, moby);
                moby_set_state(moby, 3, -1);
            }
        } else if (pvars->start_y != -1.0f) {
            new_coord = moby->y + (pvars->start_y < pvars->home_y ? 0.1f : -0.1f);
            moby->y = new_coord;
            if (fabs_asm(new_coord - pvars->start_y) >= 1.95f) {
                moby_set_triggered(moby, 1);
            }
            if (fabs_asm(moby->y - pvars->home_y) < 0.05f) {
                class_sounds_stop(0, moby);
                moby_set_state(moby, 3, -1);
            }
        }
        break;
    }
    /* Passes this frame's movement to the pvars record at +0x30, probably so that whatever
       stands on the moby is carried along. */
    vec_sub_ab(&movement, (u8 *)moby + 0x10, (u8 *)pvars + 0x70);
    moby_record_motion((u8 *)pvars + 0x30, &movement, (u8 *)moby + 0xF0, (u8 *)moby + 0xF0);
    *(vu0_v4 *)((u8 *)pvars + 0x70) = *(vu0_v4 *)((u8 *)moby + 0x10);
}
/* localdecomp:end func_L08_003A8388 */
