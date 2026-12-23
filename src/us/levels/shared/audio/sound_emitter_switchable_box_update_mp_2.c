#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L39_005756C0 (src/levels/shared/L39_00574F20.c). */
#include "common.h"
#include "vu0.h"
extern u8 mp_sound_state_us[];
extern s32 sound_play_at_object_mp(s32, s32, void *, s32);
extern s32 sound_set_volume_mp(u32, s32);
#include "vu0.h"
extern u8 mp_sound_state_us[];
extern s32 sound_play_at_object_mp(s32, s32, void *, s32);
extern s32 rand_below_mp_us(s32);
extern void sound_stop_mp(s32);

/* localdecomp:start func_L39_00574998 */
typedef struct SwitchBoxSoundDef {
    f32 f0;
    f32 f4;
    u8 pad8[4];
    s32 fC;
    u8 pad10[8];
    u8 f18;
    u8 pad19[7];
} SwitchBoxSoundDef;

typedef struct AmbientBoxSwitchVars {
    s32 ids[4];
    s32 s10;
    s32 s14;
    s32 s18;
    s32 sA;
    s32 sB;
    s32 k;
    s32 pad28;
    s32 w2C;
} AmbientBoxSwitchVars;

extern s32 mp_level_sound_defs_us;
extern vu0_v4 view_camera_mp_us[];
extern u8 mp_sound_state_us[];
extern u8 mp_sound_slot_positions_us[];
extern void func_003888C8(void *, void *, void *);
extern f32 func_00388770(void *);
extern s32 func_00388398(void *);
extern s32 sound_play_at_object_mp(s32, s32, void *, s32);
extern void sound_stop_mp(s32);
extern s32 sound_set_volume_mp(u32, s32);
extern s32 rand_below_mp_us(s32);

void sound_emitter_switchable_box_update_mp_us(u8 *self)
{
    AmbientBoxSwitchVars *sub = *(AmbientBoxSwitchVars **)(self + 8);
    vu0_v4 d;
    vu0_v4 v;
    vu0_v4 w;
    SwitchBoxSoundDef *ent;
    s32 inside;
    s32 flags;
    f32 scale;
    f32 len;
    s32 a;
    s32 b;

    if (sub->w2C != -1) {
        {
            s32 idx = sub->sA;
            u8 *slot;

            if (idx != -1) {
                slot = mp_sound_state_us + (idx << 7);
                if (*(u8 **)(slot + 0x100) == self && slot[0xD0]) sound_stop_mp(idx);
            }
        }
        sub->sA = -1;
        {
            s32 idx = sub->sB;
            u8 *slot;

            if (idx != -1) {
                slot = mp_sound_state_us + (idx << 7);
                if (*(u8 **)(slot + 0x100) == self && slot[0xD0]) sound_stop_mp(idx);
            }
        }
        sub->k = sub->w2C;
        sub->sB = -1;
        sub->w2C = -1;
    }
    vec_sub_ba(&d, view_camera_mp_us, self + 0x40);
    d.w = 0;
    inside = 1;
    func_003888C8(&v, &d, self + 0x50);
    if (v.x > 1.0f) {
        v.x = 1.0f;
        inside = 0;
    }
    if (v.x < -1.0f) {
        v.x = -1.0f;
        inside = 0;
    }
    if (v.y > 1.0f) {
        v.y = 1.0f;
        inside = 0;
    } else if (v.y < -1.0f) {
        v.y = -1.0f;
        inside = 0;
    }
    if (v.z > 1.0f) {
        v.z = 1.0f;
        inside = 0;
    } else if (v.z < -1.0f) {
        v.z = -1.0f;
        inside = 0;
    }
    ent = (SwitchBoxSoundDef *)(sub->ids[sub->k] * 32 + mp_level_sound_defs_us);
    flags = 0;
    if (ent->f18) flags |= 4;
    if (inside == 1) {
        {
            s32 idx = sub->sA;
            u8 *slot;

            if (idx != -1) {
                slot = mp_sound_state_us + (idx << 7);
                if (*(u8 **)(slot + 0x100) == self && slot[0xD0]) sound_stop_mp(idx);
            }
        }
        sub->sA = -1;
        {
            s32 idx = sub->sB;
            u8 *slot;

            if (idx == -1 || (slot = mp_sound_state_us + (idx << 7), *(u8 **)(slot + 0x100) != self) || slot[0xD0] == 0) {
                if (func_00388398(&sub->s18)) {
                    sub->sB = sound_play_at_object_mp(sub->ids[sub->k], flags | 0x110, self, 0x400);
                    if (sub->s14 > 0) {
                        sub->s18 = (s32)((sub->s10 + rand_below_mp_us(sub->s14 - sub->s10)) * 60.0f);
                    }
                }
            }
        }
        return;
    }
    scale = 1.0f;
    func_003888C8(&v, &v, self + 0x10);
    vec_add_ba(&v, &v, self + 0x40);
    vec_sub_ab(&w, view_camera_mp_us, &v);
    len = func_00388770(&w);
    if (ent->f4 < len) {
        {
            s32 idx = sub->sA;
            u8 *slot;

            if (idx != -1) {
                slot = mp_sound_state_us + (idx << 7);
                if (*(u8 **)(slot + 0x100) == self && slot[0xD0]) sound_stop_mp(idx);
            }
        }
        sub->sA = -1;
        {
            s32 idx = sub->sB;
            u8 *slot;

            if (idx != -1) {
                slot = mp_sound_state_us + (idx << 7);
                if (*(u8 **)(slot + 0x100) == self && slot[0xD0]) sound_stop_mp(idx);
            }
        }
        sub->sB = -1;
    } else {
        scale = len * (scale / (ent->f4 - ent->f0));
    }
    if (scale < 0.2f) {
        f32 t = (0.2f - scale) * 5.0f;
        f32 u = 1.0f - t;
        f32 k = ent->fC / sqrt_asm(t * t + u * u);

        b = t * k;
        a = u * k;
        {
            s32 idx = sub->sB;
            u8 *slot;

            if (idx == -1 || (slot = mp_sound_state_us + (idx << 7), *(u8 **)(slot + 0x100) != self) || slot[0xD0] == 0) {
                sub->sB = sound_play_at_object_mp(sub->ids[sub->k], flags | 0x110, self, 0x400);
            }
        }
        sound_set_volume_mp(sub->sB, b);
    } else {
        {
            s32 idx = sub->sB;
            u8 *slot;

            if (idx != -1) {
                slot = mp_sound_state_us + (idx << 7);
                if (*(u8 **)(slot + 0x100) == self && slot[0xD0]) {
                    sound_stop_mp(idx);
                    sub->sB = -1;
                }
            }
        }
        a = ent->fC * (1.0f - scale);
    }
    {
        s32 idx = sub->sA;
        u8 *slot;

        if (idx == -1 || (slot = mp_sound_state_us + (idx << 7), *(u8 **)(slot + 0x100) != self) || slot[0xD0] == 0) {
            if (a > 0) sub->sA = sound_play_at_object_mp(sub->ids[sub->k], flags | 0x10, self, 0x400);
        }
    }
    if (sub->sA != -1) {
        *(vu0_q *)(mp_sound_slot_positions_us + (sub->sA << 7)) = *(vu0_q *)&v;
    }
    sound_set_volume_mp(sub->sA, a);
}
/* localdecomp:end func_L39_00574998 */
