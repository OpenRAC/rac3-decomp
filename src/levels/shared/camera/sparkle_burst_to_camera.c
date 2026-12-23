#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_03.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l03_001df99c.h"
#include "names/levels/single/d_l03_001dfa80.h"
#include "names/levels/single/d_l03_001e2440.h"
#include "names/variants/levels/shared/camera/sparkle_burst_to_camera.h"
#include "vu0.h"

typedef int q128 __attribute__((mode(TI)));

typedef struct {
    char pad0[0x150];
    q128 unk150;
    char pad160[0x190 - 0x160];
    q128 unk190;
    char pad1A0[0x300 - 0x1A0];
    q128 unk300;
    char pad310[0x940 - 0x310];
    q128 unk940;
} Vars;

typedef struct {
    char pad0[0x10];
    q128 pos;
    char pad20[0x34 - 0x20];
    u16 flags;
    char pad36[0x68 - 0x36];
    Vars *vars;
    char pad6C[0xA8 - 0x6C];
    u8 unkA8;
    char padA9[0xAA - 0xA9];
    s16 oClass;
} Moby;

/* localdecomp:start func_L03_0034A2C0 */
extern void moby_set_state(Moby *, s32, s32);
extern s32 moby_is_triggered(void *);
extern s32 moby_state_entered(u8 *);
extern s32 moby_play_sound(s32, s32, void *);
extern void sparkle_burst_to_camera(void *, s32);
extern void moby_sounds_stop(void *, s32);
extern f32 cycle_phase_curve(s32, s32, s32, f32, f32, f32);
extern f32 lerp(f32, f32, f32);
extern s32 colour_lerp(s32, s32, f32);
extern void moby_set_colour(u8 *, s32, s32, s32);
extern s32 timer_tick(void *);
extern void moby_remove(void *);
extern u8 hero_position[];
__asm__(".extern D_L03_001DF4C0, 4");
extern s32 level_frame_count;
__asm__(".extern D_L03_001DD610, 4");
extern s32 D_L03_001DD610;

/* Updates a moby that waits to be triggered, bursts into sparkles and disappears, or, in state
   3, drifts by the velocity at pvars +0 while its size, color and opacity change over the timer
   at pvars +0x2C, then removes itself. */
void sparkle_vanish_moby_update(u8 *moby) {
    u8 *pvars;
    f32 progress;
    s32 colour;

    pvars = *(u8 **)(moby + 0x68);
    switch (moby[0x20]) {
    case 0:
        *(s32 *)(pvars + 0x24) = 0;
        *(f32 *)(moby + 0x14) = *(f32 *)(hero_position + 4);
        moby_set_state((Moby *)moby, 1, -1);
        break;
    case 1:
        if (moby_is_triggered(moby) != 0) {
            moby_set_state((Moby *)moby, 2, -1);
        }
        break;
    case 2:
        if (moby_state_entered(moby) != 0) {
            if (level_frame_count >= 0x1F) {
                moby_play_sound(0, 0, moby);
            }
            sparkle_burst_to_camera(moby + 0x10, 10);
            *(s32 *)(moby + 0x98) = 0;
            *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
            moby_sounds_stop(moby, 1);
        }
        break;
    case 3:
        *(s32 *)(moby + 0x48) = 0;
        progress = cycle_phase_curve(1, 0, 0, (f32)*(s32 *)(pvars + 0x2C), (f32)*(s32 *)(pvars + 0x28), 1.0f);
        moby[0x23] = (s32)((1.0f - progress) * 128.0f);
        if (D_L03_001DD610 != 0) {
            *(u16 *)(moby + 0x34) |= 8;
        } else {
            *(u16 *)(moby + 0x34) &= ~8;
        }
        *(f32 *)(moby + 0x2C) = lerp(*(f32 *)(pvars + 0x1C), *(f32 *)(pvars + 0x20), progress);
        colour = colour_lerp(*(s32 *)(pvars + 0x18), *(s32 *)(pvars + 0x14), progress);
        vec_add_ab(moby + 0x10, moby + 0x10, pvars);
        moby_set_colour(moby, colour & 0xFF, (colour >> 8) & 0xFF, (colour >> 16) & 0xFF);
        if (timer_tick(pvars + 0x2C) != 0) {
            moby_remove(moby);
        }
        break;
    }
}
/* localdecomp:end func_L03_0034A2C0 */

/* localdecomp:start func_L03_0034A4B8 */
extern vu0_v4 camera_position;
extern void vec_set_length(void *, void *, f32);
extern f32 rand_range(f32, f32);
extern s32 rand_below(s32);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern f32 rand_range_signed(f32, f32);
extern u8 *particle_spawn_sparkle(void *position, s32 life, f32 size, f32 start_size, s32 colour, s32 roll_kind, s32 spin, void *velocity, f32 unk, s32 delay);

/* Throws count pairs of sparkle particles from a position, fanned out around the direction of
   the camera and tossed upward. */
void sparkle_burst_to_camera(void *origin, s32 count) {
    f32 *position = origin;
    vu0_v4 velocity, spawn_at, to_camera, axis, offset;
    f32 size, angle, spread, dt;
    s32 spin, i;
    u8 *p;
    vec_sub_ab(&to_camera, &camera_position, position);
    vec_set_length(&offset, &to_camera, 0.3f);
    to_camera.z = 0.0f;
    axis.x = 0.0f;
    axis.y = 0.0f;
    axis.z = 1.0f;
    axis.w = 1.0f;
    i = 0;
    if (count > 0) {
        dt = 0.020000001f;
        spread = to_camera.z;
        while (i < count) {
            size = rand_range(0.5f, 2.0f);
            spin = rand_below(2);
            if (spin == 0) spin--;
            angle = rand_range(-1.0471976f, 1.0471976f);
            vec_rotate_axis(&velocity, &to_camera, &axis, angle);
            vec_set_length(&velocity, &velocity, rand_range(0.05f, 3.0f) * dt);
            velocity.z = rand_range(1.0f, 5.0f) * dt;
            vec_add_ab(&spawn_at, position, &offset);
            position[0] += rand_range_signed(spread, 0.15f);
            position[1] += rand_range_signed(spread, 0.15f);
            position[2] += rand_range_signed(spread, 0.15f);
            p = particle_spawn_sparkle(&spawn_at, 50, size * 0.1f, size, 0xDD10FF10, 0, spin, &velocity, 0.0028800003f, 0);
            if (p) p[9] = 0x74;
            p = particle_spawn_sparkle(&spawn_at, 50, size * 0.07f, size * 0.7f, 0xDD10FF10, 1, -spin, &velocity, 0.0028800003f, 0);
            if (p) p[9] = 0x74;
            i++;
        }
    }
}
/* localdecomp:end func_L03_0034A4B8 */

/* localdecomp:start func_L03_0034A760 */
extern u8 *damage_queue_get(u8 *, s32, s32);
/* Takes the moby's pending hit: if it came from a moby of class 208 or 2085, sets the byte at
   +0xBC. The hit slot is then cleared. */
void timed_lowering_switch_take_hit(u8 *moby) {
    u8 *hit = damage_queue_get(moby, 0x10000, 0);
    if (hit != 0) {
        u8 *attacker = *(u8 **)(hit + 32);
        if (attacker != 0) {
            s16 class_id = *(s16 *)(attacker + 170);
            if (class_id == 208 || class_id == 2085) {
                moby[188] = 1;
            }
        }
    }
    moby[168] = 255;
}
/* localdecomp:end func_L03_0034A760 */

LINKER_REMNANT("asm/levels", func_L03_0034A7C8);

/* localdecomp:start func_L03_0034A7D8 */
extern void front_moby_wobble_init(void *, void *, s32, s32, void *, s32, s32, s32, void *, void *, s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern f32 moby_anim_frame_number(void *);
extern void sound_stop(s32);
extern void moby_sway_update(void *, void *, s32);
__asm__(".extern D_L03_001DD620, 4");
extern f32 timed_lowering_switch_raise_height;
__asm__(".extern D_L03_001DD624, 4");
extern f32 timed_lowering_switch_ease_rate;
extern u8 sound_slots_base[];

/* Updates a part that waits raised for a hit from one of two weapons, lowers to its base height,
   stays down for a time set by pvars +0x150 and +0x154, then rises again. The height at pvars
   +0x78 eases toward its goal each frame. */
void timed_lowering_switch_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 sound_slot;
    u8 *sound;

    timed_lowering_switch_take_hit(moby);
    switch (moby[0x20]) {
    case 0:
        *(f32 *)(pvars + 0x158) = *(f32 *)(moby + 0x18);
        front_moby_wobble_init(moby, pvars + 0x70, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        *(q128 *)(pvars + 0x70) = *(q128 *)(moby + 0x10);
        *(f32 *)(pvars + 0x78) += timed_lowering_switch_raise_height;
        if (moby[0x43] != 0) {
            moby_anim_blend(moby, 0, 0, 10);
        }
        moby_set_state((Moby *)moby, 4, -1);
        break;
    case 1:
        *(f32 *)(pvars + 0x78) += (*(f32 *)(pvars + 0x158) + timed_lowering_switch_raise_height - *(f32 *)(pvars + 0x78)) * (timed_lowering_switch_ease_rate * 1.2f);
        if (moby[0xBC] != 0) {
            if (moby[0x43] != 1) {
                moby_anim_blend(moby, 1, 0, 10);
            }
            moby_set_state((Moby *)moby, 2, -1);
        }
        break;
    case 2:
        *(f32 *)(pvars + 0x78) += (*(f32 *)(pvars + 0x158) - *(f32 *)(pvars + 0x78)) * (timed_lowering_switch_ease_rate * 1.2f);
        if (moby_state_entered(moby)) {
            *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
            *(s32 *)(pvars + 0x14C) = moby_play_sound(0, 4, moby);
        }
        if (moby[0x60] & 2) {
            if (moby[0x43] != 2) {
                moby_anim_blend(moby, 2, 0, 10);
            }
            moby_set_state((Moby *)moby, 3, -1);
        }
        break;
    case 3:
        *(f32 *)(pvars + 0x78) += (*(f32 *)(pvars + 0x158) - *(f32 *)(pvars + 0x78)) * (timed_lowering_switch_ease_rate * 1.2f);
        if (moby_state_entered(moby)) {
            *(s32 *)(pvars + 0x148) = 200;
        }
        if ((f32)((*(u16 *)(moby + 0x96))++) > ((*(f32 *)(pvars + 0x150) + *(f32 *)(pvars + 0x154)) * 60.0f * 5.0f + 2.0f) / 6.0f) {
            if (moby[0x43] != 3) {
                moby_anim_blend(moby, 3, 0, 10);
            }
            moby_set_state((Moby *)moby, 4, -1);
        }
        break;
    case 4:
        *(f32 *)(pvars + 0x78) += (*(f32 *)(pvars + 0x158) + timed_lowering_switch_raise_height - *(f32 *)(pvars + 0x78)) * (timed_lowering_switch_ease_rate * 1.2f);
        if (moby[0x42] == 3) {
            if (moby_anim_frame_number(moby) > 5.0f) {
                *(s32 *)(moby + 0x98) = 0;
            }
        }
        if (moby[0x60] & 2) {
            if (moby[0x43] != 0) {
                moby_anim_blend(moby, 0, 0, 10);
            }
            moby[0xBC] = 0;
            *(s32 *)(moby + 0x98) = 0;
            moby_set_state((Moby *)moby, 1, -1);
            sound_slot = *(s32 *)(pvars + 0x14C);
            if (sound_slot != -1) {
                sound = sound_slots_base + (sound_slot << 7);
                if (*(u8 **)(sound + 0xDC) == moby && sound[0xD0] != 0) {
                    sound_stop(sound_slot);
                }
            }
            *(s32 *)(pvars + 0x14C) = -1;
        }
        break;
    }
    moby_sway_update(moby, pvars + 0x70, 0);
}
/* localdecomp:end func_L03_0034A7D8 */

/* localdecomp:start func_L03_0034AB60 */
extern void moby_set_state(Moby *, s32, s32);
extern void func_L03_0034AF98(u8 *);
extern void func_L03_0034B008(u8 *);
extern void func_L03_0034AC40(u8 *);
extern u8 story_flags[];

/* State dispatcher: sets itself up, then waits for the byte at `story_flags` +0xDB to pick state 2
   or 3, and runs that state's handler. */
void func_L03_0034AB60(u8 *moby) {
    switch (moby[0x20]) {
    case 0:
        func_L03_0034AF98(moby);
        break;
    case 1:
        if (story_flags[0xDB] == 1) {
            moby_set_state((Moby *)moby, 2, -1);
        }
        if (story_flags[0xDB] == 2) {
            moby_set_state((Moby *)moby, 3, -1);
        }
        break;
    case 2:
        func_L03_0034B008(moby);
        break;
    case 3:
        func_L03_0034AC40(moby);
        break;
    }
}
/* localdecomp:end func_L03_0034AB60 */

/* localdecomp:start func_L03_0034AC40 */
extern s32 moby_state_entered(u8 *);
extern void hero_change_state(s32, s32);
extern void camera_scripted_set(s32, void *, void *, s32, s32, s32);
extern void camera_scripted_set_angles(s32, void *);
extern void camera_scripted_set_position(s32, void *);
extern s32 autosave_request(s32, s32);
extern void message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern void request_level_change(s32, s32);
extern s32 listed_mobys_count_unfinished(u8 *, s32);
extern void listed_moby_reset_to_start(void *, Moby *);
extern u8 game_camera_position[];
extern u8 *cuboids;
extern s32 D_L03_001E1410[] __attribute__((section(".sdata")));
typedef struct {
    u8 pad0[0x558];
    u8 f558;
    u8 pad559[0x5C0 - 0x559];
} P_0034AC40;
extern P_0034AC40 D_001CD0C0[];
extern u8 *hero_pad;
extern u8 *moby_list_head;
typedef struct {
    u8 pad[0x100];
} S_0034AC40;
extern S_0034AC40 *moby_array_0034AC40;
__asm__(".extern D_L03_001DD63C, 4");
extern s32 D_L03_001DD63C;

/* State 3 of the moby: on entry switches to a scripted camera and lists up to five of the eight
   records at D_001CD0C0 whose byte +0x558 is set. Afterwards Start requests a change to level 3,
   and the four mobys listed at pvars +0x10 are reset when fewer than two of them are left. */
void func_L03_0034AC40(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 count = 0;
    s32 i;
    s32 j;
    u8 *other;

    if (moby_state_entered(moby) != 0) {
        hero_change_state(0x74, 1);
        camera_scripted_set(0, game_camera_position, game_camera_position + 0x10, 1, 100, 0);
        camera_scripted_set_angles(0, cuboids + (*(s32 *)(pvars + 0xC) << 7) + 0x70);
        camera_scripted_set_position(0, cuboids + (*(s32 *)(pvars + 0xC) << 7) + 0x30);
        story_flags[0xDB] = 0;
        autosave_request(0, 3);
        D_L03_001DD63C = 0;
        for (j = 3; j >= 0; j--) {
            D_L03_001E1410[j] = -1;
        }
        for (j = 0; j < 8 && count < 5; j++) {
            if (D_001CD0C0[j].f558 != 0) {
                D_L03_001E1410[count] = j;
                count++;
            }
        }
        message_slot_show(0, 5, 0xE79, 1, 0, 0, 0);
    }
    if (*(s32 *)(hero_pad + 0x1A4) & 0x800) {
        request_level_change(3, 1);
    }
    /* With fewer than two left (states 2 and 3 not counted), every moby of class 0x1B9B has its
       byte +0xBC set. */
    if (listed_mobys_count_unfinished(moby, 1) < 2) {
        D_L03_001DD63C = 1;
        for (other = moby_list_head; other != 0; other = *(u8 **)(other + 0x28)) {
            if (*(s16 *)(other + 0xAA) == 0x1B9B) {
                other[0xBC] = 1;
            }
        }
    }
    if (listed_mobys_count_unfinished(moby, 0) < 2) {
        for (i = 0; i < 4; i++) {
            listed_moby_reset_to_start(moby, (Moby *)&moby_array_0034AC40[((s32 *)(pvars + 0x10))[i]]);
        }
        D_L03_001DD63C = 0;
    }
}
/* localdecomp:end func_L03_0034AC40 */

/* localdecomp:start func_L03_0034AE68 */
typedef struct {
    u8 pad[32];
    u8 type;
    u8 pad2[223];
} E_0034A2A8;
extern E_0034A2A8 *moby_array;
/* Counts which of the four mobys listed at pvars +0x10 are not in state 3; with the flag set,
   those in state 2 are left out as well. */
s32 listed_mobys_count_unfinished(u8 *moby, s32 skip_state_2) {
    s32 *indices = (s32 *)(*(u8 **)(moby + 104) + 16);
    s32 count = 0;
    s32 i;
    for (i = 0; i < 4; i++) {
        if (indices[i] != -1) {
            u8 state = moby_array[indices[i]].type;
            if (state != 3 && (skip_state_2 == 0 || state != 2)) {
                count++;
            }
        }
    }
    return count;
}
/* localdecomp:end func_L03_0034AE68 */

/* localdecomp:start func_L03_0034AED8 */
extern void moby_set_state(Moby *, s32, s32);

/* Puts a moby back at the start position saved in its pvars (the offset depends on its class),
   makes it visible again and returns it to state 0. Does nothing if either argument is 0. */
void listed_moby_reset_to_start(void *owner, Moby *moby) {
    if (owner == 0 || moby == 0) {
        return;
    }
    if (moby->oClass == 7003) {
        moby->pos = moby->vars->unk940;
    }
    if (moby->oClass == 7062) {
        moby->pos = moby->vars->unk150;
    }
    if (moby->oClass == 7063) {
        moby->pos = moby->vars->unk300;
    }
    if (moby->oClass == 7066) {
        moby->pos = moby->vars->unk190;
    }
    moby->unkA8 = 255;
    moby->flags &= ~2;
    moby_set_state(moby, 0, -1);
}
/* localdecomp:end func_L03_0034AED8 */
