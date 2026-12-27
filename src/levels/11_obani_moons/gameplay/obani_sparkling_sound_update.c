#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_11.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_11.h"
#include "names/levels/shared.h"
#include "pvars/obani_moons.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/obani_moons_records.h"
#include "structs/sound.h"

/* localdecomp:start func_L11_003A6B78 */
__asm__(".extern D_L11_001DEA54, 16");
extern f32 obani_gravity_center_y;
extern void moby_sounds_stop(void *, s32);

/* Hides the moby and stops its sounds unless the gravity center's Y is 200 (probably meaning the
   hero is on one particular moon); otherwise shows it with its class's collision. */
void obani_gravity_center_visibility_update(struct Moby *moby)
{
    struct MobyClass *moby_class;

    if (obani_gravity_center_y != 200.0f) {
        moby->collision = 0;
        moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop(moby, 1);
    } else {
        moby_class = moby->pclass;
        moby->mode_flags &= 0xFFBE;
        moby->mode_flags |= moby_class->mode_flags & 0x1000;
        moby->collision = moby_class->collision;
    }
}
/* localdecomp:end func_L11_003A6B78 */

/* localdecomp:start func_L11_003A6BF8 */
typedef struct {
    /* 0x000 */ u8 pad0[0x35C];
    /* 0x35C */ u8 *unk_35C;
    /* 0x360 */ s32 unk_360;
} ObaniHeroStandingView;
extern struct Hero hero;
extern void moby_set_state(struct Moby *, s32, s32);
extern void matrix_to_angles(void *, void *);
extern void moby_record_motion(void *, void *, void *, void *);
extern void skill_point_award(s32);

/* Update of a moving platform: records its motion for moving collision, and awards skill point
   0xE while the hero stands on a moby of class 0x1B93. */
void obani_moving_platform_update(struct Moby *moby)
{
    struct ObaniMovingPlatformVars *pvars = moby->pvar;
    vu0_v4 movement;
    ObaniHeroStandingView *ratchet;

    if (moby->state == 0) {
        pvars->unk_6C |= 1;
        moby_set_state(moby, 1, -1);
        pvars->position = moby->position;
        pvars->rot = moby->position;
        return;
    }
    vec_sub_ba(&movement, &moby->position, &pvars->position);
    matrix_to_angles(moby->matrix, &moby->rotation);
    moby_record_motion(pvars->unk_30, &movement, &pvars->rot, &moby->rotation);
    pvars->position = moby->position;
    pvars->rot = moby->rotation;
    ratchet = &hero;
    if (ratchet->unk_360 != 0 && ratchet->unk_35C != 0 && ((struct Moby *)ratchet->unk_35C)->oclass == 0x1B93) {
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
void obani_sparkling_sound_update(struct Moby *moby)
{
    struct ObaniSparklingSoundVars *pvars = moby->pvar;
    vu0_v4 position;
    s32 sound_slot;
    struct SoundSlot *e;
    s32 t;

    if (sound_slot_active_for_moby(moby, pvars->sound_slot) == 0) {
        sound_slot = pvars->sound_slot;
        if (sound_slot == -1) {
            goto spawn;
        }
        e = sound_slots_base + (sound_slot << 7);
        if (e->owner != moby || e->state == 0) {
spawn:
            pvars->sound_slot = moby_play_sound(0, 4, moby);
        }
    }
    t = moby->state_time + 1;
    moby->state_time = t;
    if ((u16)t >= 8) {
        rand_direction(&position, 3.0f, 3.0f);
        vec_add_ba(&position, &moby->position, &position);
        particle_spawn_sparkle(&position, 0x21, 6.0f, 0.0f, 0xFFFF0707, 0, 3, &zero_vector, 0.0f, 0);
        particle_spawn_sparkle(&position, 0x21, 3.0f, 0.0f, 0x9F7F7F7F, 0, -3, &zero_vector, 0.0f, 0);
        moby->state_time = 0;
    }
    if (moby_is_triggered(moby) != 0) {
        D_001A8C40[0] = 0xFFFF;
    }
}
/* localdecomp:end func_L11_003A6CE0 */
