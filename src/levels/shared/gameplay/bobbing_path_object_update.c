#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_14.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_14.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/globals_system.h"

/* localdecomp:start func_L14_003C35B0 */
#include "vu0.h"

typedef struct {
    f32 pulse_phase; /* 0x00 */
    f32 base_height; /* 0x04 */
    f32 unk_08;          /* 0x08 */
    f32 offset_x;          /* 0x0C */
    s32 path;        /* 0x10 */
    s32 point;       /* 0x14 */
    f32 speed;       /* 0x18 */
} BobbingPathVars;


extern s32 level_current;
extern s32 game_mode_current_splitters;
extern u8 progress_flags[];
extern s32 D_00142C48[];
extern s32 D_00142C4C[];
extern s32 D_00142C5C[];
__asm__(".extern D_L14_001DEBD0, 4");
extern f32 bobbing_path_object_amplitude;
extern f32 bobbing_path_object_bob_degrees;
extern struct PathTable *path_table[];
extern void moby_set_state(void *, s32, s32);
extern void moby_remove(void *);
extern void moby_sounds_stop(void *, s32);
extern void moby_bob(void *, void *, void *, f32, f32, f32);
extern f32 angle_add(f32, f32);
extern f32 fast_sin(f32);
extern s32 colour_lerp(s32, s32, f32);
extern void vec_set_length(void *, void *, f32);
extern f32 vec_distance_xy(void *, void *);
extern void moby_env_transition_apply(void *);

/* Update of a bobbing, color-pulsing object. On level 0x10, once progress bit 0x4000 is set, it
   follows its path point by point, slowing near the end. In other cases it is removed or hidden
   depending on the level and progress flags. */
void bobbing_path_object_update(struct Moby *moby) {
    BobbingPathVars *pvars = *(BobbingPathVars **)&moby->pvar;
    struct PathTable *path;
    vu0_v4 next_point;
    vu0_v4 step;
    f32 pulse;

    if (moby->state == 0 && level_current == 0x10) {
        if (progress_flags[moby->mission + 0x100] & 0x80) {
            moby_remove(moby);
            return;
        }
        pvars->base_height = moby->position.z;
        moby_set_state(moby, 1, -1);
    }
    if (game_mode_current_splitters == 2 && level_current == 0x16) {
        moby->collision = 0;
        moby->mode_flags = (moby->mode_flags | 0x41) & ~0x1000;
        moby_sounds_stop(moby, 1);
    }
    if (level_current == 0x16 && D_00142C5C[0] < 0) {
        moby_remove(moby);
        return;
    }
    if (level_current == 0xE && (D_00142C48[0] & 0x800)) {
        moby_remove(moby);
        return;
    }
    if (level_current == 0x10) {
        if (!(D_00142C4C[0] & 0x4000) || game_mode_current_splitters == 2) {
            moby->collision = 0;
            moby->mode_flags = (moby->mode_flags | 0x41) & ~0x1000;
            moby_sounds_stop(moby, 1);
        } else {
            moby->mode_flags &= ~0x41;
            moby->mode_flags |= *(u16 *)&((struct Moby *)*(u8 **)&moby->pclass)->anim_time & 0x1000;
            moby->collision = *(s32 *)&((struct Moby *)*(u8 **)&moby->pclass)->position.x;
        }
    }
    if (moby->state != 2) {
        moby_bob(moby, &pvars->unk_08, &pvars->offset_x, bobbing_path_object_amplitude, bobbing_path_object_bob_degrees * 0.017453292f * 0.0200000014f, pvars->base_height);
    }
    pvars->pulse_phase = angle_add(pvars->pulse_phase, 0.0349065885f);
    pulse = fast_sin(pvars->pulse_phase);
    moby->glow_color = colour_lerp(0x8000A0A0, 0x80005050, (pulse + 1.0f) * 0.5f);
    if (level_current == 0x10 && moby->state == 1 && (D_00142C4C[0] & 0x4000) && game_mode_current_splitters != 2) {
        pvars->speed = 0.24000001f;
        moby_set_state(moby, 2, -1);
    }
    if (level_current == 0x10 && moby->state == 2) {
        path = path_table[pvars->path];
        if (pvars->point >= path->count) {
            moby_set_state(moby, 3, -1);
            return;
        }
        next_point = *(path->pts + pvars->point);
        vec_sub_ba(&step, &next_point, &moby->position);
        vec_set_length(&step, &step, pvars->speed);
        vec_add_ab(&moby->position, &moby->position, &step);
        if (vec_distance_xy(&moby->position, &next_point) < 0.5f) {
            pvars->point++;
        }
        if (pvars->point >= path->count - 6 && pvars->speed >= 0.0600000024f) {
            pvars->speed -= 0.00320000015f;
        }
        moby_env_transition_apply(moby);
    }
}
/* localdecomp:end func_L14_003C35B0 */
