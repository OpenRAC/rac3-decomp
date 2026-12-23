#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_00575528 (src/levels/shared/L39_00574F20.c) */
/* localdecomp:start func_L39_00574800 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x18];
    u8 f18;
    u8 pad19[7];
} InsideBoxSoundDef;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_00575528;
extern u8 view_camera_mp_us[];
extern InsideBoxSoundDef *mp_level_sound_defs_us;
extern u8 mp_sound_state_us[];
extern void func_003888C8(void *, void *, void *);
extern s32 func_00388398(void *);
extern s32 sound_play_at_object_mp(s32, s32, void *, s32);
extern s32 rand_below_mp_us(s32);
extern void sound_stop_mp(s32);

/* Manages a looping sound for a moby: when the player position is within the moby's local unit box
 * it starts or refreshes the sound slot with randomized timing, otherwise it stops the sound and
 * clears the slot. */
void sound_emitter_inside_box_update_mp_us(u8 *self) {
    s32 *sub = *(s32 **)(self + 8);
    V4_00575528 d;
    V4_00575528 l;
    s32 flags = 0x19;
    u8 *slot;

    vec_sub_ab(&d, view_camera_mp_us, self + 0x40);
    d.w = 0.0f;
    func_003888C8(&l, &d, self + 0x50);
    if (fabs_asm(l.x) <= 1.0f && fabs_asm(l.y) <= 1.0f && fabs_asm(l.z) <= 1.0f) {
        if (mp_level_sound_defs_us[sub[0]].f18) flags |= 4;
        slot = mp_sound_state_us + (sub[4] << 7);
        if (*(u8 **)(slot + 0x100) != self || !slot[0xD0]) {
            if (func_00388398(sub + 3)) {
                sub[4] = sound_play_at_object_mp(sub[0], flags, self, 0x400);
                if (sub[2] > 0) {
                    sub[3] = (s32)((sub[1] + rand_below_mp_us(sub[2] - sub[1])) * 60.0f);
                }
            } else {
                sub[4] = -1;
            }
        } else {
            *(s32 *)(slot + 0x118) = flags;
        }
    } else {
        s32 index = sub[4];
        if (index != -1) {
            u8 *slot2 = mp_sound_state_us + (index << 7);
            if (*(u8 **)(slot2 + 0x100) == self && slot2[0xD0]) sound_stop_mp(index);
        }
        sub[4] = -1;
    }
}
/* localdecomp:end func_L39_00574800 */
