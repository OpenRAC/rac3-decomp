#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/hero_types.h"


/* declared by functions of L39_0062D7C8.c, which this file was cut from */
extern u8 hero_value_decode_table[];
extern s32 pad_pressed_within(s32, s32, void *, void *);
extern s32 hero_held_item_mp(void *);

/* localdecomp:start func_L39_0062DA30 */


extern u8 hero_value_spare_handle[];
extern u32 mp_menu_frame_count;
__asm__(".extern D_001DA8E8_sda, 8");
extern f32 D_001DA8E8_sda[][4] __attribute__((section(".sdata")));
extern f32 hero_gait_speeds_mp[][4] __attribute__((section(".sdata")));
extern s32 hero_gait_switch_phase_offsets_mp[][2] __attribute__((section(".sdata")));

extern void hero_anim_set_mp(void *, s32, s32, s32, f32);

/* Reads a protected 32-bit value: gathers its bytes from the pool column the handle selects and
   unmasks them with the handle's address. An unused handle reads as 0. */
static __inline__ s32 Dec_0062DA30(u8 *handle) {
    HeroGaitDecodeBuffer buf;
    u32 key;
    u32 word;
    s32 slot;
    s32 rotation;
    s32 column;
    s32 i;
    u8 *out;

    if (*handle == 0) {
        return 0;
    }
    slot = *handle;
    rotation = ((u32)handle - slot) & 7;
    column = slot + 1;
    out = buf.b;
    for (i = 0; i < 40; i += 5) {
        *out++ = hero_value_decode_table[column + ((rotation + i) & 7) * 255];
    }
    key = buf.w[0] ^ (u32)handle;
    word = buf.w[1] ^ key;
    buf.w[0] = key;
    buf.w[1] = word;
    return word;
}

/* Tests whether a protected 32-bit value equals v. */
static __inline__ s32 DecEq_0062DA30(u8 *handle, s32 value) {
    return Dec_0062DA30(handle) == value;
}

/* Tests whether a protected 32-bit value is above v. */
static __inline__ s32 DecGt_0062DA30(u8 *handle, s32 limit) {
    return Dec_0062DA30(handle) > limit;
}

/* Gives a protected value's handle a new slot before a write: an unused handle (0) takes the
   next number from byte 0 of the pool, otherwise it swaps with the pool's spare slot. */
static __inline__ void Prep_0062DA30(u8 *handle) {
    s32 old_slot;
    if (*handle == 0) {
        *handle = ++hero_value_decode_table[0];
    } else {
        old_slot = *handle;
        *handle = hero_value_spare_handle[0];
        hero_value_spare_handle[0] = old_slot;
    }
}

/* Writes a protected 32-bit value: moves the handle to a new slot, then scatters the masked
   bytes over the pool. */
static __inline__ void Set_0062DA30(u8 *handle, s32 value) {
    u8 *hash_handle = handle;
    HeroGaitDecodeBuffer buf;
    u32 key;
    s32 rotation;
    s32 column;
    s32 i;
    u8 *in;

    Prep_0062DA30(handle);
    key = ((u32 *)hero_value_decode_table)[((u32)hash_handle * mp_menu_frame_count) % 510];
    rotation = ((u32)handle - *handle) & 7;
    buf.w[0] = (u32)handle ^ key;
    buf.w[1] = value ^ key;
    column = *handle + 1;
    in = buf.b;
    for (i = 0; i < 40; i += 5) {
        hero_value_decode_table[column + ((rotation + i) & 7) * 255] = *in++;
    }
}

/* Updates the hero's walking animation: the backpedal sequence while strafing backwards,
   otherwise one of two gaits chosen by speed (keeping the stride's phase when switching), and
   sets the animation speed from his speed. */
void hero_walk_anim_update_mp(HeroWalkAnimView *ratchet) {
    s32 too_slow;
    s32 old_gait;
    s32 phase_offset;
    s32 keyframe;
    u8 *gait_handle;

    if (ratchet->lockon_strafing != 0 ||
        (ratchet->look_cam_mode == 1 && pad_pressed_within(0x28, 2, 0, ratchet->unk_2534) != 0 &&
         hero_held_item_mp(ratchet) != 10)) {
        if (!DecEq_0062DA30(&ratchet->state, 16) && ratchet->lockon_strafe_back != 0) {
            if (ratchet->body_moby->cur_seq != 0x14) {
                hero_anim_set_mp(ratchet, 0x14, 0, 0, 9.0f);
            }
            ratchet->anim_speed = ratchet->ground_speed * 5.0f / 6.0f * 25.0f;
            if (ratchet->anim_speed < 0.7f) {
                ratchet->anim_speed = 0.7f;
            }
            if (ratchet->anim_speed > 2.2f) {
                ratchet->anim_speed = 2.2f;
            }
            return;
        }
    }
    if (ratchet->body_moby->cur_seq == 0x14) {
        hero_anim_set_mp(ratchet, Dec_0062DA30(gait_handle = &ratchet->unk_19E5) + 3, 0, 0, 6.0f);
    } else if (ratchet->substate_frames >= 4 && ratchet->run_start_blending == 0) {
        too_slow = ratchet->ground_speed < D_001DA8E8_sda[Dec_0062DA30(&ratchet->unk_19E5)][0] * 0.020000001f;
        gait_handle = &ratchet->unk_19E5;
        if (too_slow || hero_gait_speeds_mp[Dec_0062DA30(&ratchet->unk_19E5)][0] * 0.020000001f < ratchet->ground_speed) {
            if (ratchet->substate_frames >= 4 && ratchet->run_start_blending == 0) {
                old_gait = Dec_0062DA30(&ratchet->unk_19E5);
                if (too_slow) {
                    while (ratchet->ground_speed < D_001DA8E8_sda[Dec_0062DA30(&ratchet->unk_19E5)][0] * 0.020000001f) {
                        Set_0062DA30(gait_handle, Dec_0062DA30(&ratchet->unk_19E5) - 1);
                    }
                } else {
                    while (hero_gait_speeds_mp[Dec_0062DA30(&ratchet->unk_19E5)][0] * 0.020000001f < ratchet->ground_speed) {
                        Set_0062DA30(gait_handle, Dec_0062DA30(&ratchet->unk_19E5) + 1);
                    }
                }
                if (Dec_0062DA30(&ratchet->unk_19E5) < 0) {
                    Set_0062DA30(&ratchet->unk_19E5, 0);
                }
                if (DecGt_0062DA30(&ratchet->unk_19E5, 1)) {
                    Set_0062DA30(&ratchet->unk_19E5, 1);
                }
                if (old_gait != Dec_0062DA30(&ratchet->unk_19E5)) {
                    phase_offset = *(hero_gait_switch_phase_offsets_mp[old_gait] + Dec_0062DA30(&ratchet->unk_19E5));
                    keyframe = ratchet->body_moby->cur_key * ((HeroMobyClassView *)ratchet->body_moby->pclass)->e[Dec_0062DA30(&ratchet->unk_19E5) + 3]->unk_10 /
                        ((HeroMobyClassView *)ratchet->body_moby->pclass)->e[old_gait + 3]->unk_10;
                    hero_anim_set_mp(ratchet, Dec_0062DA30(&ratchet->unk_19E5) + 3,
                                      (keyframe + phase_offset) % ((HeroMobyClassView *)ratchet->body_moby->pclass)->e[Dec_0062DA30(&ratchet->unk_19E5) + 3]->unk_10, 0, 7.0f);
                }
            }
        }
    }
    switch (Dec_0062DA30(&ratchet->unk_19E5)) {
    case 0:
        ratchet->anim_speed = ratchet->ground_speed * 130.83333f;
        if (ratchet->anim_speed < 0.6f) {
            ratchet->anim_speed = 0.6f;
        }
        if (ratchet->anim_speed > 4.0f) {
            ratchet->anim_speed = 4.0f;
        }
        break;
    case 1:
        ratchet->anim_speed = ratchet->ground_speed * 10.833333f;
        if (ratchet->anim_speed < 0.6f) {
            ratchet->anim_speed = 0.6f;
        }
        if (ratchet->anim_speed > 2.2f) {
            ratchet->anim_speed = 2.2f;
        }
        break;
    }
}
/* localdecomp:end func_L39_0062DA30 */
