#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/vehicles_types.h"
#include "structs/mp_hero.h"

/* localdecomp:start func_L39_0052CDE8 */


typedef struct Obj_0052CDE8 {
    u8 pad0[0x6D0];
    HoverShakeSeats *unk_6D0;
} Obj_0052CDE8;

typedef struct Self_0052CDE8 {
    u8 pad0[0x68];
    Obj_0052CDE8 *unk_68;
} Self_0052CDE8;

extern HoverShakeCamera mp_game_cameras_us[];
extern s32 rumble_start_id(s32, void *);

/* Resets the tuning values (0.3, 0.1, 0.01 with state 0x18) of the table entry for each of the two
 * linked objects that is active, after calling `rumble_start_id` with 0x12 on it. */
void linked_objects_tuning_reset_us(Self_0052CDE8 *self) {
    Obj_0052CDE8 *o = self->unk_68;
    struct MpHero *m = o->unk_6D0->player;
    s32 idx;

    if (m != 0) {
        if (m->is_local != 0) {
            rumble_start_id(0x12, m->pad);
            ((HoverShakeCamera *)(m->local_player * 0x460 + (s32)mp_game_cameras_us))->unk_20 = 0.3f;
            ((HoverShakeCamera *)(m->local_player * 0x460 + (s32)mp_game_cameras_us))->unk_28 = 0x18;
            ((HoverShakeCamera *)(m->local_player * 0x460 + (s32)mp_game_cameras_us))->unk_2C = 0;
            ((HoverShakeCamera *)(m->local_player * 0x460 + (s32)mp_game_cameras_us))->unk_30 = 0.1f;
            ((HoverShakeCamera *)(m->local_player * 0x460 + (s32)mp_game_cameras_us))->unk_38 = 0x18;
            ((HoverShakeCamera *)(m->local_player * 0x460 + (s32)mp_game_cameras_us))->unk_2C = 0;
            ((HoverShakeCamera *)(m->local_player * 0x460 + (s32)mp_game_cameras_us))->unk_40 = 0.01f;
            ((HoverShakeCamera *)(m->local_player * 0x460 + (s32)mp_game_cameras_us))->unk_48 = 0x18;
            ((HoverShakeCamera *)(m->local_player * 0x460 + (s32)mp_game_cameras_us))->unk_2C = 0;
        }
    }
    m = o->unk_6D0->player2;
    idx = -1;
    if (m != 0) {
        if (m->is_local != 0) {
            rumble_start_id(0x12, m->pad);
            idx = m->local_player;
        }
    }
    if (idx >= 0) {
        ((HoverShakeCamera *)(idx * 0x460 + (s32)mp_game_cameras_us))->unk_28 = 0x18;
        ((HoverShakeCamera *)(idx * 0x460 + (s32)mp_game_cameras_us))->unk_38 = 0x18;
        ((HoverShakeCamera *)(idx * 0x460 + (s32)mp_game_cameras_us))->unk_20 = 0.3f;
        ((HoverShakeCamera *)(idx * 0x460 + (s32)mp_game_cameras_us))->unk_30 = 0.1f;
        ((HoverShakeCamera *)(idx * 0x460 + (s32)mp_game_cameras_us))->unk_40 = 0.01f;
        ((HoverShakeCamera *)(idx * 0x460 + (s32)mp_game_cameras_us))->unk_48 = 0x18;
        ((HoverShakeCamera *)(idx * 0x460 + (s32)mp_game_cameras_us))->unk_2C = 0;
    }
}
/* localdecomp:end func_L39_0052CDE8 */
