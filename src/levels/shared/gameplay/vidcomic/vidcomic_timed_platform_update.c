#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_30.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "structs/sound.h"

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
extern s32 hero_is_on_moby(struct Moby *);
extern void moby_play_sound(s32, s32, struct Moby *);
extern f32 progress_ease_in(s32, s32, f32);
extern f32 fast_sin(f32);
extern void platform_set_fraction(struct Moby *, f32);
extern s32 colour_lerp(s32, s32, f32);
extern void sound_stop(s32);

/* Update of a platform on a fixed clock: it travels out over the move time, holds, travels back
   and holds again, offset by its own phase (pvars+0x188). Plays movement sounds by class, and
   class 0x19B7 also blends between two pulsing tints. */
void vidcomic_timed_platform_update(struct Moby *moby) {
    struct VidcomicVars *pvars = moby->pvar;
    s32 cycle_time = (frame_counter + pvars->unk_188) % ((pvars->total_17C + pvars->total_18C) * 2);
    s32 color_a = ring_item_pulse_color(frame_counter, vidcomic_platform_pulse_period, vidcomic_platform_pulse_a_color_1, vidcomic_platform_pulse_a_color_2);
    s32 color_b = ring_item_pulse_color(frame_counter, vidcomic_platform_pulse_period, vidcomic_platform_pulse_b_color_1, vidcomic_platform_pulse_b_color_2);

    if (pvars->unk_1B8 == 0 && hero_is_on_moby(moby)) {
        if (moby->oclass == 0x1745) {
            moby_play_sound(0, 0, moby);
        }
        if (moby->oclass == 0x19B9) {
            moby_play_sound(4, 0, moby);
        }
    }

    if (cycle_time < pvars->total_17C) {
        pvars->progress = progress_ease_in(pvars->total_17C - cycle_time, pvars->total_17C, 0.0f);
        platform_set_fraction(moby, fast_sin(pvars->progress * 3.1415927f + -1.5707964f) * 0.5f + 0.5f);
        if (moby->oclass == 0x1AEF) {
            s32 slot = pvars->sound;
            struct SoundSlot *sound_slot;
            if (slot == -1 || (sound_slot = (struct SoundSlot *)(sound_slots_base + (slot << 7)), sound_slot->owner != moby) || sound_slot->state == 0) {
                pvars->sound = ((s32 (*)(s32, s32, u8 *))moby_play_sound)(0, 4, moby);
            }
        }
        if (moby->oclass == 0x19B7) {
            s32 slot = pvars->sound;
            struct SoundSlot *sound_slot;
            if (slot == -1 || (sound_slot = (struct SoundSlot *)(sound_slots_base + (slot << 7)), sound_slot->owner != moby) || sound_slot->state == 0) {
                pvars->sound = ((s32 (*)(s32, s32, u8 *))moby_play_sound)(1, 4, moby);
            }
            moby->glow_color = colour_lerp(color_a, color_b, pvars->progress);
        }
        if (moby->oclass == 0x19B9) {
            s32 slot = pvars->sound;
            struct SoundSlot *sound_slot;
            if (slot == -1 || (sound_slot = (struct SoundSlot *)(sound_slots_base + (slot << 7)), sound_slot->owner != moby) || sound_slot->state == 0) {
                pvars->sound = ((s32 (*)(s32, s32, u8 *))moby_play_sound)(0, 4, moby);
            }
        }
        if (moby->oclass == 0x1745) {
            if (moby->scale / moby->pclass->scale >= 0.99f) {
                if (pvars->unk_1B1 == 0 || pvars->unk_19C != 0) {
                    s32 slot = pvars->sound;
                    struct SoundSlot *sound_slot;
                    if (slot == -1 || (sound_slot = (struct SoundSlot *)(sound_slots_base + (slot << 7)), sound_slot->owner != moby) || sound_slot->state == 0) {
                        pvars->sound = ((s32 (*)(s32, s32, u8 *))moby_play_sound)(4, 4, moby);
                    }
                }
            }
        }
        return;
    }
    cycle_time -= pvars->total_17C;
    if (cycle_time < pvars->total_18C) {
        pvars->progress = progress_ease_in(pvars->total_18C - cycle_time, pvars->total_18C, 0.0f);
        platform_set_fraction(moby, 1.0f);
        if (moby->oclass == 0x19B7 || moby->oclass == 0x19B9 ||
            moby->oclass == 0x1745 || moby->oclass == 0x1AEF) {
            s32 slot = pvars->sound;
            struct SoundSlot *sound_slot;
            if (slot != -1 && (sound_slot = (struct SoundSlot *)(sound_slots_base + (slot << 7)), sound_slot->owner == moby) && sound_slot->state != 0) {
                sound_stop(slot);
            }
            pvars->sound = -1;
            moby->glow_color = color_b;
        }
        return;
    }
    cycle_time -= pvars->total_18C;
    if (cycle_time < pvars->total_17C) {
        pvars->progress = progress_ease_in(pvars->total_17C - cycle_time, pvars->total_17C, 0.0f);
        platform_set_fraction(moby, fast_sin(1.5707964f - pvars->progress * 3.1415927f) * 0.5f + 0.5f);
        if (moby->oclass == 0x1AEF) {
            s32 slot = pvars->sound;
            struct SoundSlot *sound_slot;
            if (slot == -1 || (sound_slot = (struct SoundSlot *)(sound_slots_base + (slot << 7)), sound_slot->owner != moby) || sound_slot->state == 0) {
                pvars->sound = ((s32 (*)(s32, s32, u8 *))moby_play_sound)(0, 4, moby);
            }
        }
        if (moby->oclass == 0x19B7) {
            s32 slot = pvars->sound;
            struct SoundSlot *sound_slot;
            if (slot == -1 || (sound_slot = (struct SoundSlot *)(sound_slots_base + (slot << 7)), sound_slot->owner != moby) || sound_slot->state == 0) {
                pvars->sound = ((s32 (*)(s32, s32, u8 *))moby_play_sound)(0, 4, moby);
            }
            moby->glow_color = colour_lerp(color_b, color_a, pvars->progress);
        }
        if (moby->oclass == 0x19B9) {
            s32 slot = pvars->sound;
            struct SoundSlot *sound_slot;
            if (slot == -1 || (sound_slot = (struct SoundSlot *)(sound_slots_base + (slot << 7)), sound_slot->owner != moby) || sound_slot->state == 0) {
                pvars->sound = ((s32 (*)(s32, s32, u8 *))moby_play_sound)(0, 4, moby);
            }
        }
        if (moby->oclass == 0x1745) {
            if (moby->scale / moby->pclass->scale >= 0.99f) {
                s32 slot = pvars->sound;
                struct SoundSlot *sound_slot;
                if (slot == -1 || (sound_slot = (struct SoundSlot *)(sound_slots_base + (slot << 7)), sound_slot->owner != moby) || sound_slot->state == 0) {
                    pvars->sound = ((s32 (*)(s32, s32, u8 *))moby_play_sound)(4, 4, moby);
                }
            }
        }
        return;
    }
    cycle_time -= pvars->total_17C;
    pvars->progress = progress_ease_in(pvars->total_18C - cycle_time, pvars->total_18C, 0.0f);
    platform_set_fraction(moby, 0.0f);
    if (moby->oclass == 0x19B7 || moby->oclass == 0x19B9 ||
        moby->oclass == 0x1745 || moby->oclass == 0x1AEF) {
        s32 slot = pvars->sound;
        struct SoundSlot *sound_slot;
        if (slot != -1 && (sound_slot = (struct SoundSlot *)(sound_slots_base + (slot << 7)), sound_slot->owner == moby) && sound_slot->state != 0) {
            sound_stop(slot);
        }
        pvars->sound = -1;
        moby->glow_color = color_a;
    }
}
/* localdecomp:end func_L30_00345380 */
