#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_05.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"

#include "vu0.h"
#include "structs/shared_enemies_records.h"
#include "structs/sound.h"
#include "structs/cuboid.h"
extern u8 hero_position_us[];
extern u8 *cuboids_us;

/* localdecomp:start func_L05_0035F890 */
typedef struct MovingPlatformVars {
    u8 pad0[0x30];
    vu0_v4 unk_30;
    u8 pad40[0x2c];
    u32 unk_6C;
    vu0_v4 from_position;
    vu0_v4 from_angles;
    s32 cuboid;
    f32 unk_94;
    f32 unk_98;
    s16 moby_class;
    u8 unk_9E;
    u8 unk_9F;
    s8 unk_A0;
    s8 unk_A1;
    s8 unk_A2;
    s8 unk_A3;
    u8 unk_A4;
    u8 unk_A5;
    u8 unk_A6;
    u8 unk_A7;
    s32 sound;
    f32 unk_AC;
    f32 unk_B0;
    f32 offset_x;
    f32 unk_B8;
    f32 unk_BC;
    f32 unk_C0;
    s32 unk_C4;
} MovingPlatformVars;

typedef struct MovingPlatformMoby {
    u8 pad0[0x10];
    vu0_v4 old;
    u8 state;
    u8 pad21[0x13];
    u16 unk_34;
    u8 pad36[0xc];
    u8 unk_42;
    u8 unk_43;
    u8 pad44[4];
    s32 unk_48;
    u8 pad4c[0x14];
    u8 unk_60;
    u8 pad61[7];
    MovingPlatformVars *unk_68;
    u8 pad6c[0xc];
    s32 color;
    u8 pad7c[0x74];
    vu0_v4 oldrot;
} MovingPlatformMoby;

extern struct Hero D_001A4BE0_360AE0;
__asm__(".extern D_001A4BE0_360AE0, 16");
extern u8 sound_slots_base_us[];
extern u8 *D_L05_001DFD00_0035F890;
__asm__(".extern D_L05_001DFD00_0035F890, 4");

extern void moving_platform_move_puffs_us(u8 *);
extern void moving_platform_start_puffs_us(u8 *);
extern void moving_platform_glow_draw(u8 *);
extern void moby_change_class(void *, s32);
extern void moby_lerp_to_cuboid(void *, void *, void *, s32, f32);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_cut_us(void *, s32, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern s32 moby_is_triggered(void *);
extern s32 moby_state_entered(void *);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void sound_stop_us(s32);
extern f32 vec_distance_xy_us(void *, void *);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern s32 timer_tick_us(void *);
extern s32 colour_lerp_us(s32, s32, f32);
extern void moby_bob(void *, void *, void *, f32, f32, f32);
extern void moby_wobble(void *, void *, void *, f32, f32, f32);
extern void moby_record_motion_us(void *, void *, void *, void *);
extern void draw_callback2_add(void *, void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ vu0_q unk_30;
    /* 0x40 */ u8 pad_40[0x40];
} MovingPlatformUpdateDataEntry;


/* Update for a moving platform that travels between its start and a destination cuboid. It leaves
   when the hero rides it for 8 frames, triggers it or is nearer the other end, pauses if the hero
   is just underneath, and stays put for good after one trip if it is one-way. */
void moving_platform_update_us(struct Moby *self) {
    MovingPlatformVars *b = self->pvar;
    vu0_v4 old = self->position;
    vu0_v4 oldrot = self->rotation;
    vu0_v4 d;
    s32 ok;
    s32 near;
    s32 s0;

    if ((struct MovingPlatformMoby *)D_001A4BE0_360AE0.ground_moby == self && D_001A4BE0_360AE0.ground_frames >= 2 && D_001A4BE0_360AE0.air_frames <= 0) {
        b->unk_A5 = b->unk_A5 + 1;
    } else if ((struct MovingPlatformMoby *)D_001A4BE0_360AE0.ground_moby != self && b->unk_A5 != 0) {
        b->unk_A5 = b->unk_A5 - 1;
    }
    if (b->unk_A5 >= 11) {
        b->unk_A5 = 10;
    }
    switch (self->state) {
    case 0:
        if (b->cuboid == -1 && b->unk_A0 == -1) {
            self->mode_flags |= 2;
            moby_set_state(self, 6, -1);
            return;
        }
        b->unk_98 = 0.0f;
        b->unk_6C |= 1;
        b->from_position = self->position;
        b->from_angles = self->rotation;
        moby_change_class(self, b->moby_class);
        b->unk_A4 = 0;
        if (b->unk_9E != 0) {
            if (b->cuboid != -1) {
                *(vu0_q *)&self->position = ((MovingPlatformUpdateDataEntry *)D_L05_001DFD00_0035F890)[b->cuboid].unk_30;
                *(vu0_q *)&self->rotation = *(vu0_q *)&((Cuboid *)cuboids_us)[b->cuboid].angles;
            }
            if (b->unk_A2 != -1) {
                moby_anim_cut_us(self, b->unk_A2, 0);
            }
            moby_set_state(self, 3, -1);
            b->unk_B0 = 0.0f;
            b->offset_x = 0.0f;
            b->unk_B8 = 0.0f;
            b->unk_BC = 0.0f;
        } else {
            if (b->unk_A0 != -1) {
                moby_anim_cut_us(self, b->unk_A0, 0);
            }
            moby_set_state(self, 1, -1);
        }
        b->unk_C0 = self->position.z;
        break;
    case 1:
        ok = 1;
        if (self->anim_flags & 2) {
            if (b->unk_A0 != -1 && self->cur_seq != b->unk_A0) {
                moby_anim_blend_us(self, b->unk_A0, 0, 5);
            } else {
                *(s32 *)&self->anim_speed = 0;
            }
        }
        if (b->unk_A0 != -1 && self->prev_seq != b->unk_A0) {
            ok = 0;
        }
        s0 = platform_hero_side(self) == 0;
        if (ok && b->unk_A4 == 0 && (moby_is_triggered(self) != 0 || s0 || b->unk_A5 >= 10)) {
            b->unk_A4 = 1;
            if (b->unk_A1 != -1 && self->cur_seq != b->unk_A1) {
                moby_anim_blend_us(self, b->unk_A1, 0, 5);
            }
            moby_set_state(self, 2, -1);
        } else if (moby_is_triggered(self) == 0 && b->unk_A5 == 0) {
            b->unk_A4 = 0;
        }
        moving_platform_start_puffs_us((u8 *)self);
        break;
    case 2:
        if (moby_state_entered(self) != 0) {
            if (b->unk_A7 != 0) {
                b->sound = moby_play_sound_us(b->unk_A6, 4, self);
            } else {
                moby_play_sound_us(b->unk_A6, 0, self);
            }
        }
        near = 0;
        if (((Cuboid *)(cuboids_us + (b->cuboid << 7)))->position.z <= self->position.z) {
            if (vec_distance_xy_us(&self->position, hero_position_us) < 3.5f) {
                if (((struct GoalRecord *)hero_position_us)->goal.z < self->position.z) {
                    if (self->position.z < ((struct GoalRecord *)hero_position_us)->goal.z + 3.0f) {
                        near = 1;
                    }
                }
            }
        }
        if (near == 0) {
            b->unk_98 = b->unk_98 + 1.0f / (b->unk_94);
            if (b->unk_98 > 1.0f) {
                b->unk_98 = 1.0f;
            }
            moby_lerp_to_cuboid(self, &b->from_position, &b->from_angles, b->cuboid, (1.0f - fast_cos_us(b->unk_98 * 3.14159274f)) * 0.5f);
            if (self->anim_flags & 2) {
                if (b->unk_A2 != -1 && self->cur_seq != b->unk_A2) {
                    moby_anim_blend_us(self, b->unk_A2, 0, 5);
                } else {
                    *(s32 *)&self->anim_speed = 0;
                }
            }
        }
        b->unk_C0 = self->position.z;
        if (b->unk_98 >= 1.0f) {
            if (b->unk_A7 != 0) {
                if (b->sound != -1) {
                    if (((struct SoundSlot *)(sound_slots_base_us + (b->sound << 7)))->owner == self && ((struct SoundSlot *)(sound_slots_base_us + (b->sound << 7)))->state != 0) {
                        sound_stop_us(b->sound);
                    }
                }
                b->sound = -1;
            }
            b->unk_98 = 1.0f;
            if (b->unk_9F != 0) {
                moby_set_state(self, 5, -1);
            } else {
                moby_set_state(self, 3, -1);
            }
        }
        break;
    case 3:
        ok = 1;
        if (self->anim_flags & 2) {
            if (b->unk_A2 != -1 && self->cur_seq != b->unk_A2) {
                moby_anim_blend_us(self, b->unk_A2, 0, 5);
            } else {
                *(s32 *)&self->anim_speed = 0;
            }
        }
        if (b->unk_A2 != -1 && self->prev_seq != b->unk_A2) {
            ok = 0;
        }
        s0 = platform_hero_side(self) == 1;
        if (ok && b->unk_A4 == 0 && (moby_is_triggered(self) != 0 || s0 || b->unk_A5 >= 10)) {
            b->unk_A4 = 1;
            if (b->unk_A3 != -1 && self->cur_seq != b->unk_A3) {
                moby_anim_blend_us(self, b->unk_A3, 0, 5);
            }
            moby_set_state(self, 4, -1);
        } else if (moby_is_triggered(self) == 0 && b->unk_A5 == 0) {
            b->unk_A4 = 0;
        }
        break;
    case 4:
        if (moby_state_entered(self) != 0) {
            if (b->unk_A7 != 0) {
                b->sound = moby_play_sound_us(b->unk_A6, 4, self);
            } else {
                moby_play_sound_us(b->unk_A6, 0, self);
            }
        }
        near = 0;
        if (b->unk_C0 >= b->from_position.z) {
            if (vec_distance_xy_us(&self->position, hero_position_us) < 3.5f) {
                if (((struct GoalRecord *)hero_position_us)->goal.z < b->unk_C0) {
                    if (b->unk_C0 < ((struct GoalRecord *)hero_position_us)->goal.z + 3.0f) {
                        near = 1;
                    }
                }
            }
        }
        if (near == 0) {
            b->unk_98 = b->unk_98 - 1.0f / (b->unk_94);
            if (b->unk_98 < 0.0f) {
                b->unk_98 = 0.0f;
            }
            moby_lerp_to_cuboid(self, &b->from_position, &b->from_angles, b->cuboid, (1.0f - fast_cos_us(b->unk_98 * 3.14159274f)) * 0.5f);
            b->unk_C0 = self->position.z;
            if (self->anim_flags & 2) {
                if (b->unk_A0 != -1 && self->cur_seq != b->unk_A0) {
                    moby_anim_blend_us(self, b->unk_A0, 0, 5);
                } else {
                    *(s32 *)&self->anim_speed = 0;
                }
            }
        }
        if (b->unk_98 <= 0.0f) {
            if (b->unk_A7 != 0) {
                if (b->sound != -1) {
                    if (((struct SoundSlot *)(sound_slots_base_us + (b->sound << 7)))->owner == self && ((struct SoundSlot *)(sound_slots_base_us + (b->sound << 7)))->state != 0) {
                        sound_stop_us(b->sound);
                    }
                }
                b->sound = -1;
            }
            if (b->unk_9F != 0) {
                moby_set_state(self, 5, -1);
            } else {
                moby_set_state(self, 1, -1);
            }
        }
        break;
    case 5:
        self->mode_flags |= 2;
        break;
    }
    moby_bob(self, &b->unk_B0, &b->offset_x, 0.1f, 0.05f, b->unk_C0);
    moby_wobble(self, &b->unk_B8, &b->unk_BC, 0.05f, 0.02f, 0.02f);
    if (self->state < 5) {
        vec_sub_ba(&d, &self->position, &old);
        moby_record_motion_us(&b->unk_30, &d, &oldrot, &self->rotation);
    }
    if (timer_tick_us(&b->unk_C4) != 0) {
        b->unk_C4 = 60;
    }
    self->glow_color = colour_lerp_us(0x80B0B000, 0x80303000, fast_sin_us((f32)b->unk_C4 * 6.2831855f / 60.0f) * 0.5f + 0.5f);
    moving_platform_move_puffs_us((u8 *)self);
    draw_callback2_add(moving_platform_glow_draw, self);
}
/* localdecomp:end func_L05_0035F890 */
