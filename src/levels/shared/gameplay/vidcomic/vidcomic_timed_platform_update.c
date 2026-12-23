#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_30.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L30_00345380 */
__asm__(".extern D_L30_001DF2C0, 16");
extern s32 frame_counter;
__asm__(".extern D_L30_001DCF18, 4");
extern s32 vidcomic_platform_pulse_a_color_1;
__asm__(".extern D_L30_001DCF1C, 4");
extern s32 vidcomic_platform_pulse_a_color_2;
__asm__(".extern D_L30_001DCF20, 4");
extern s32 vidcomic_platform_pulse_b_color_1;
__asm__(".extern D_L30_001DCF24, 4");
extern s32 vidcomic_platform_pulse_b_color_2;
__asm__(".extern D_L30_001DCF28, 4");
extern s32 vidcomic_platform_pulse_period;
extern u8 sound_slots_base[];
extern s32 ring_item_pulse_color(s32, s32, s32, s32);
extern s32 hero_is_on_moby(u8 *);
extern void moby_play_sound(s32, s32, u8 *);
extern f32 progress_ease_in(s32, s32, f32);
extern f32 fast_sin(f32);
extern void platform_set_fraction(u8 *, f32);
extern s32 colour_lerp(s32, s32, f32);
extern void sound_stop(s32);

/* Update of a platform on a fixed clock: it travels out over the move time, holds, travels back
   and holds again, offset by its own phase (pvars+0x188). Plays movement sounds by class, and
   class 0x19B7 also blends between two pulsing tints. */
void vidcomic_timed_platform_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 cycle_time = (frame_counter + *(s32 *)(pvars + 0x188)) % ((*(s32 *)(pvars + 0x17C) + *(s32 *)(pvars + 0x18C)) * 2);
    s32 color_a = ring_item_pulse_color(frame_counter, vidcomic_platform_pulse_period, vidcomic_platform_pulse_a_color_1, vidcomic_platform_pulse_a_color_2);
    s32 color_b = ring_item_pulse_color(frame_counter, vidcomic_platform_pulse_period, vidcomic_platform_pulse_b_color_1, vidcomic_platform_pulse_b_color_2);

    if (pvars[0x1B8] == 0 && hero_is_on_moby(moby)) {
        if (*(s16 *)(moby + 0xAA) == 0x1745) {
            moby_play_sound(0, 0, moby);
        }
        if (*(s16 *)(moby + 0xAA) == 0x19B9) {
            moby_play_sound(4, 0, moby);
        }
    }

    if (cycle_time < *(s32 *)(pvars + 0x17C)) {
        *(f32 *)(pvars + 0x160) = progress_ease_in(*(s32 *)(pvars + 0x17C) - cycle_time, *(s32 *)(pvars + 0x17C), 0.0f);
        platform_set_fraction(moby, fast_sin(*(f32 *)(pvars + 0x160) * 3.1415927f + -1.5707964f) * 0.5f + 0.5f);
        if (*(s16 *)(moby + 0xAA) == 0x1AEF) {
            s32 slot = *(s32 *)(pvars + 0x1A0);
            u8 *sound_slot;
            if (slot == -1 || (sound_slot = sound_slots_base + (slot << 7), *(u8 **)(sound_slot + 0xDC) != moby) || sound_slot[0xD0] == 0) {
                *(s32 *)(pvars + 0x1A0) = ((s32 (*)(s32, s32, u8 *))moby_play_sound)(0, 4, moby);
            }
        }
        if (*(s16 *)(moby + 0xAA) == 0x19B7) {
            s32 slot = *(s32 *)(pvars + 0x1A0);
            u8 *sound_slot;
            if (slot == -1 || (sound_slot = sound_slots_base + (slot << 7), *(u8 **)(sound_slot + 0xDC) != moby) || sound_slot[0xD0] == 0) {
                *(s32 *)(pvars + 0x1A0) = ((s32 (*)(s32, s32, u8 *))moby_play_sound)(1, 4, moby);
            }
            *(s32 *)(moby + 0x78) = colour_lerp(color_a, color_b, *(f32 *)(pvars + 0x160));
        }
        if (*(s16 *)(moby + 0xAA) == 0x19B9) {
            s32 slot = *(s32 *)(pvars + 0x1A0);
            u8 *sound_slot;
            if (slot == -1 || (sound_slot = sound_slots_base + (slot << 7), *(u8 **)(sound_slot + 0xDC) != moby) || sound_slot[0xD0] == 0) {
                *(s32 *)(pvars + 0x1A0) = ((s32 (*)(s32, s32, u8 *))moby_play_sound)(0, 4, moby);
            }
        }
        if (*(s16 *)(moby + 0xAA) == 0x1745) {
            if (*(f32 *)(moby + 0x2C) / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) >= 0.99f) {
                if (pvars[0x1B1] == 0 || *(s32 *)(pvars + 0x19C) != 0) {
                    s32 slot = *(s32 *)(pvars + 0x1A0);
                    u8 *sound_slot;
                    if (slot == -1 || (sound_slot = sound_slots_base + (slot << 7), *(u8 **)(sound_slot + 0xDC) != moby) || sound_slot[0xD0] == 0) {
                        *(s32 *)(pvars + 0x1A0) = ((s32 (*)(s32, s32, u8 *))moby_play_sound)(4, 4, moby);
                    }
                }
            }
        }
        return;
    }
    cycle_time -= *(s32 *)(pvars + 0x17C);
    if (cycle_time < *(s32 *)(pvars + 0x18C)) {
        *(f32 *)(pvars + 0x160) = progress_ease_in(*(s32 *)(pvars + 0x18C) - cycle_time, *(s32 *)(pvars + 0x18C), 0.0f);
        platform_set_fraction(moby, 1.0f);
        if (*(s16 *)(moby + 0xAA) == 0x19B7 || *(s16 *)(moby + 0xAA) == 0x19B9 ||
            *(s16 *)(moby + 0xAA) == 0x1745 || *(s16 *)(moby + 0xAA) == 0x1AEF) {
            s32 slot = *(s32 *)(pvars + 0x1A0);
            u8 *sound_slot;
            if (slot != -1 && (sound_slot = sound_slots_base + (slot << 7), *(u8 **)(sound_slot + 0xDC) == moby) && sound_slot[0xD0] != 0) {
                sound_stop(slot);
            }
            *(s32 *)(pvars + 0x1A0) = -1;
            *(s32 *)(moby + 0x78) = color_b;
        }
        return;
    }
    cycle_time -= *(s32 *)(pvars + 0x18C);
    if (cycle_time < *(s32 *)(pvars + 0x17C)) {
        *(f32 *)(pvars + 0x160) = progress_ease_in(*(s32 *)(pvars + 0x17C) - cycle_time, *(s32 *)(pvars + 0x17C), 0.0f);
        platform_set_fraction(moby, fast_sin(1.5707964f - *(f32 *)(pvars + 0x160) * 3.1415927f) * 0.5f + 0.5f);
        if (*(s16 *)(moby + 0xAA) == 0x1AEF) {
            s32 slot = *(s32 *)(pvars + 0x1A0);
            u8 *sound_slot;
            if (slot == -1 || (sound_slot = sound_slots_base + (slot << 7), *(u8 **)(sound_slot + 0xDC) != moby) || sound_slot[0xD0] == 0) {
                *(s32 *)(pvars + 0x1A0) = ((s32 (*)(s32, s32, u8 *))moby_play_sound)(0, 4, moby);
            }
        }
        if (*(s16 *)(moby + 0xAA) == 0x19B7) {
            s32 slot = *(s32 *)(pvars + 0x1A0);
            u8 *sound_slot;
            if (slot == -1 || (sound_slot = sound_slots_base + (slot << 7), *(u8 **)(sound_slot + 0xDC) != moby) || sound_slot[0xD0] == 0) {
                *(s32 *)(pvars + 0x1A0) = ((s32 (*)(s32, s32, u8 *))moby_play_sound)(0, 4, moby);
            }
            *(s32 *)(moby + 0x78) = colour_lerp(color_b, color_a, *(f32 *)(pvars + 0x160));
        }
        if (*(s16 *)(moby + 0xAA) == 0x19B9) {
            s32 slot = *(s32 *)(pvars + 0x1A0);
            u8 *sound_slot;
            if (slot == -1 || (sound_slot = sound_slots_base + (slot << 7), *(u8 **)(sound_slot + 0xDC) != moby) || sound_slot[0xD0] == 0) {
                *(s32 *)(pvars + 0x1A0) = ((s32 (*)(s32, s32, u8 *))moby_play_sound)(0, 4, moby);
            }
        }
        if (*(s16 *)(moby + 0xAA) == 0x1745) {
            if (*(f32 *)(moby + 0x2C) / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) >= 0.99f) {
                s32 slot = *(s32 *)(pvars + 0x1A0);
                u8 *sound_slot;
                if (slot == -1 || (sound_slot = sound_slots_base + (slot << 7), *(u8 **)(sound_slot + 0xDC) != moby) || sound_slot[0xD0] == 0) {
                    *(s32 *)(pvars + 0x1A0) = ((s32 (*)(s32, s32, u8 *))moby_play_sound)(4, 4, moby);
                }
            }
        }
        return;
    }
    cycle_time -= *(s32 *)(pvars + 0x17C);
    *(f32 *)(pvars + 0x160) = progress_ease_in(*(s32 *)(pvars + 0x18C) - cycle_time, *(s32 *)(pvars + 0x18C), 0.0f);
    platform_set_fraction(moby, 0.0f);
    if (*(s16 *)(moby + 0xAA) == 0x19B7 || *(s16 *)(moby + 0xAA) == 0x19B9 ||
        *(s16 *)(moby + 0xAA) == 0x1745 || *(s16 *)(moby + 0xAA) == 0x1AEF) {
        s32 slot = *(s32 *)(pvars + 0x1A0);
        u8 *sound_slot;
        if (slot != -1 && (sound_slot = sound_slots_base + (slot << 7), *(u8 **)(sound_slot + 0xDC) == moby) && sound_slot[0xD0] != 0) {
            sound_stop(slot);
        }
        *(s32 *)(pvars + 0x1A0) = -1;
        *(s32 *)(moby + 0x78) = color_a;
    }
}
/* localdecomp:end func_L30_00345380 */
