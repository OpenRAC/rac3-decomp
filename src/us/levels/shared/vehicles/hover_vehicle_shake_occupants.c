#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/vehicles_types.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `hover_vehicle_shake_occupants`. Constants changed from PAL to NTSC-U: 25 ->
 * 30.
 */
/* localdecomp:start func_L39_005459E8 */


extern HoverShakeCamera mp_game_cameras_us[];
extern s32 rumble_start_id(s32, void *);
extern s32 moby_play_sound_mp(s32, s32, void *);

/* Sets up tuning values (0.5, 0.2, 0.02 with 30-frame times) in table entries for two linked
 * objects when their flag is set, and plays a sound for each. */
void hover_vehicle_shake_occupants_us(struct Moby *self) {
    HoverShakePvars *o = *(HoverShakePvars **)&self->pvar;
    HoverShakePlayer *m = o->unk_384->player;
    s32 idx;

    if (m != 0) {
        if (m->unk_1A14 != 0) {
            rumble_start_id(0x12, m->unk_2534);
            ((HoverShakeCamera *)(m->unk_24C9 * 0x460 + (s32)mp_game_cameras_us))->unk_20 = 0.5f;
            ((HoverShakeCamera *)(m->unk_24C9 * 0x460 + (s32)mp_game_cameras_us))->unk_28 = 0x1E;
            ((HoverShakeCamera *)(m->unk_24C9 * 0x460 + (s32)mp_game_cameras_us))->unk_2C = 0;
            ((HoverShakeCamera *)(m->unk_24C9 * 0x460 + (s32)mp_game_cameras_us))->unk_30 = 0.2f;
            ((HoverShakeCamera *)(m->unk_24C9 * 0x460 + (s32)mp_game_cameras_us))->unk_38 = 0x1E;
            ((HoverShakeCamera *)(m->unk_24C9 * 0x460 + (s32)mp_game_cameras_us))->unk_2C = 0;
            ((HoverShakeCamera *)(m->unk_24C9 * 0x460 + (s32)mp_game_cameras_us))->unk_40 = 0.02f;
            ((HoverShakeCamera *)(m->unk_24C9 * 0x460 + (s32)mp_game_cameras_us))->unk_48 = 0x1E;
            ((HoverShakeCamera *)(m->unk_24C9 * 0x460 + (s32)mp_game_cameras_us))->unk_2C = 0;
        }
    }
    m = o->unk_384->player2;
    idx = -1;
    if (m != 0) {
        if (m->unk_1A14 != 0) {
            rumble_start_id(0x12, m->unk_2534);
            idx = m->unk_24C9;
        }
    }
    if (idx >= 0) {
        ((HoverShakeCamera *)(idx * 0x460 + (s32)mp_game_cameras_us))->unk_28 = 0x1E;
        ((HoverShakeCamera *)(idx * 0x460 + (s32)mp_game_cameras_us))->unk_38 = 0x1E;
        ((HoverShakeCamera *)(idx * 0x460 + (s32)mp_game_cameras_us))->unk_20 = 0.5f;
        ((HoverShakeCamera *)(idx * 0x460 + (s32)mp_game_cameras_us))->unk_30 = 0.2f;
        ((HoverShakeCamera *)(idx * 0x460 + (s32)mp_game_cameras_us))->unk_40 = 0.02f;
        ((HoverShakeCamera *)(idx * 0x460 + (s32)mp_game_cameras_us))->unk_48 = 0x1E;
        ((HoverShakeCamera *)(idx * 0x460 + (s32)mp_game_cameras_us))->unk_2C = 0;
    }
    moby_play_sound_mp(6, 0, self);
}
/* localdecomp:end func_L39_005459E8 */
