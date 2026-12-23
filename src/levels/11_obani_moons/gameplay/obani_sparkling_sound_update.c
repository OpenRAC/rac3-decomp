#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_11.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_11.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L11_003A6B78 */
__asm__(".extern D_L11_001DEA54, 16");
extern f32 obani_gravity_center_y;
extern void moby_sounds_stop(void *, s32);

/* Hides the moby and stops its sounds unless the gravity center's Y is 200 (probably meaning the
   hero is on one particular moon); otherwise shows it with its class's collision. */
void obani_gravity_center_visibility_update(u8 *moby)
{
    u8 *moby_class;

    if (obani_gravity_center_y != 200.0f) {
        *(s32 *)(moby + 0x98) = 0;
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
        moby_sounds_stop(moby, 1);
    } else {
        moby_class = *(u8 **)(moby + 0x24);
        *(u16 *)(moby + 0x34) &= 0xFFBE;
        *(u16 *)(moby + 0x34) |= *(u16 *)(moby_class + 0x44) & 0x1000;
        *(s32 *)(moby + 0x98) = *(s32 *)(moby_class + 0x10);
    }
}
/* localdecomp:end func_L11_003A6B78 */

/* localdecomp:start func_L11_003A6BF8 */
typedef int q_3A6BF8 __attribute__((mode(TI)));
typedef struct { u8 pad0[0x35C]; u8 *f35C; s32 f360; } ObaniHeroStandingView;
extern ObaniHeroStandingView hero;
extern void moby_set_state(u8 *, s32, s32);
extern void matrix_to_angles(void *, void *);
extern void moby_record_motion(void *, void *, void *, void *);
extern void skill_point_award(s32);

/* Update of a moving platform: records its motion for moving collision, and awards skill point
   0xE while the hero stands on a moby of class 0x1B93. */
void obani_moving_platform_update(u8 *moby)
{
    u8 *pvars = *(u8 **)(moby + 0x68);
    vu0_v4 movement;
    ObaniHeroStandingView *ratchet;

    if (moby[0x20] == 0) {
        *(s32 *)(pvars + 0x6C) |= 1;
        moby_set_state(moby, 1, -1);
        *(q_3A6BF8 *)(pvars + 0x70) = *(q_3A6BF8 *)(moby + 0x10);
        *(q_3A6BF8 *)(pvars + 0x80) = *(q_3A6BF8 *)(moby + 0x10);
        return;
    }
    vec_sub_ba(&movement, moby + 0x10, pvars + 0x70);
    matrix_to_angles(moby + 0xC0, moby + 0xF0);
    moby_record_motion(pvars + 0x30, &movement, pvars + 0x80, moby + 0xF0);
    *(q_3A6BF8 *)(pvars + 0x70) = *(q_3A6BF8 *)(moby + 0x10);
    *(q_3A6BF8 *)(pvars + 0x80) = *(q_3A6BF8 *)(moby + 0xF0);
    ratchet = &hero;
    if (ratchet->f360 != 0 && ratchet->f35C != 0 && *(s16 *)(ratchet->f35C + 0xAA) == 0x1B93) {
        skill_point_award(0xE);
    }
}
/* localdecomp:end func_L11_003A6BF8 */

/* localdecomp:start func_L11_003A6CE0 */
__asm__(".extern D_L11_001D66B0, 16");
extern u8 zero_vector;
extern u8 sound_slots_base[];
extern u16 D_001A8C40[];
extern s32 sound_slot_active_for_moby(void *, s32);
extern s32 moby_play_sound(s32, s32, void *);
extern void rand_direction(void *, f32, f32);
extern u8 *particle_spawn_sparkle(void *, s32, f32, f32, s32, s32, s32, void *, f32, s32);
extern s32 moby_is_triggered(void *);

/* Keeps the moby's looping sound playing and emits two sparkles near it every 8 frames. When
   triggered it sets D_001A8C40 to 0xFFFF. */
void obani_sparkling_sound_update(u8 *moby)
{
    s32 *pvars = *(s32 **)(moby + 0x68);
    vu0_v4 position;
    s32 sound_slot;
    u8 *e;
    s32 t;

    if (sound_slot_active_for_moby(moby, pvars[1]) == 0) {
        sound_slot = pvars[1];
        if (sound_slot == -1) {
            goto spawn;
        }
        e = sound_slots_base + (sound_slot << 7);
        if (*(u8 **)(e + 0xDC) != moby || e[0xD0] == 0) {
spawn:
            pvars[1] = moby_play_sound(0, 4, moby);
        }
    }
    t = *(u16 *)(moby + 0x96) + 1;
    *(u16 *)(moby + 0x96) = t;
    if ((u16)t >= 8) {
        rand_direction(&position, 3.0f, 3.0f);
        vec_add_ba(&position, moby + 0x10, &position);
        particle_spawn_sparkle(&position, 0x21, 6.0f, 0.0f, 0xFFFF0707, 0, 3, &zero_vector, 0.0f, 0);
        particle_spawn_sparkle(&position, 0x21, 3.0f, 0.0f, 0x9F7F7F7F, 0, -3, &zero_vector, 0.0f, 0);
        *(u16 *)(moby + 0x96) = 0;
    }
    if (moby_is_triggered(moby) != 0) {
        D_001A8C40[0] = 0xFFFF;
    }
}
/* localdecomp:end func_L11_003A6CE0 */
