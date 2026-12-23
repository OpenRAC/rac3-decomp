#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_00546278 (src/levels/shared/L39_00546278.c): 25 -> 30 */
/* localdecomp:start func_L39_005459E8 */
typedef struct HoverShakeCamera {
    u8 pad0[0x20];
    f32 f20;
    u8 pad24[4];
    s32 w28;
    s32 w2C;
    f32 f30;
    u8 pad34[4];
    s32 w38;
    u8 pad3C[4];
    f32 f40;
    u8 pad44[4];
    s32 w48;
    u8 pad4C[0x460 - 0x4C];
} HoverShakeCamera;

typedef struct HoverShakePlayer {
    u8 pad0[0x1A14];
    u8 b1A14;
    u8 pad1A15[0x24C9 - 0x1A15];
    u8 b24C9;
    u8 pad24CA[0x2534 - 0x24CA];
    void *p2534;
} HoverShakePlayer;

typedef struct HoverShakeSeats {
    u8 pad0[0x2D8];
    HoverShakePlayer *p2D8;
    HoverShakePlayer *p2DC;
} HoverShakeSeats;

typedef struct HoverShakePvars {
    u8 pad0[0x384];
    HoverShakeSeats *p384;
} HoverShakePvars;

typedef struct HoverShakeMoby {
    u8 pad0[0x68];
    HoverShakePvars *p68;
} HoverShakeMoby;

extern HoverShakeCamera mp_game_cameras_us[];
extern s32 rumble_start_id(s32, void *);
extern s32 moby_play_sound_mp(s32, s32, void *);

/* Sets up tuning values (0.5, 0.2, 0.02 with 30-frame times) in table entries for two linked
 * objects when their flag is set, and plays a sound for each. */
void hover_vehicle_shake_occupants(HoverShakeMoby *self) {
    HoverShakePvars *o = self->p68;
    HoverShakePlayer *m = o->p384->p2D8;
    s32 idx;

    if (m != 0) {
        if (m->b1A14 != 0) {
            rumble_start_id(0x12, m->p2534);
            ((HoverShakeCamera *)(m->b24C9 * 0x460 + (s32)mp_game_cameras_us))->f20 = 0.5f;
            ((HoverShakeCamera *)(m->b24C9 * 0x460 + (s32)mp_game_cameras_us))->w28 = 0x1E;
            ((HoverShakeCamera *)(m->b24C9 * 0x460 + (s32)mp_game_cameras_us))->w2C = 0;
            ((HoverShakeCamera *)(m->b24C9 * 0x460 + (s32)mp_game_cameras_us))->f30 = 0.2f;
            ((HoverShakeCamera *)(m->b24C9 * 0x460 + (s32)mp_game_cameras_us))->w38 = 0x1E;
            ((HoverShakeCamera *)(m->b24C9 * 0x460 + (s32)mp_game_cameras_us))->w2C = 0;
            ((HoverShakeCamera *)(m->b24C9 * 0x460 + (s32)mp_game_cameras_us))->f40 = 0.02f;
            ((HoverShakeCamera *)(m->b24C9 * 0x460 + (s32)mp_game_cameras_us))->w48 = 0x1E;
            ((HoverShakeCamera *)(m->b24C9 * 0x460 + (s32)mp_game_cameras_us))->w2C = 0;
        }
    }
    m = o->p384->p2DC;
    idx = -1;
    if (m != 0) {
        if (m->b1A14 != 0) {
            rumble_start_id(0x12, m->p2534);
            idx = m->b24C9;
        }
    }
    if (idx >= 0) {
        ((HoverShakeCamera *)(idx * 0x460 + (s32)mp_game_cameras_us))->w28 = 0x1E;
        ((HoverShakeCamera *)(idx * 0x460 + (s32)mp_game_cameras_us))->w38 = 0x1E;
        ((HoverShakeCamera *)(idx * 0x460 + (s32)mp_game_cameras_us))->f20 = 0.5f;
        ((HoverShakeCamera *)(idx * 0x460 + (s32)mp_game_cameras_us))->f30 = 0.2f;
        ((HoverShakeCamera *)(idx * 0x460 + (s32)mp_game_cameras_us))->f40 = 0.02f;
        ((HoverShakeCamera *)(idx * 0x460 + (s32)mp_game_cameras_us))->w48 = 0x1E;
        ((HoverShakeCamera *)(idx * 0x460 + (s32)mp_game_cameras_us))->w2C = 0;
    }
    moby_play_sound_mp(6, 0, self);
}
/* localdecomp:end func_L39_005459E8 */
