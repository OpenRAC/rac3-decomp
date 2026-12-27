#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_33.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/hero.h"
#include "structs/moby.h"

/* declared by functions of L33_003BD2E8.c, which this file was cut from */
extern void vidcomic_exit_init(struct Moby *);

/* localdecomp:start func_L33_003BD398 */
__asm__(".extern D_L33_001DF140, 4");
__asm__(".extern D_L33_001DF130, 4");
__asm__(".extern D_L33_001DF154, 4");
__asm__(".extern D_L33_001DF128, 4");
__asm__(".extern D_L33_001DF12C, 4");
__asm__(".extern D_L33_001DF144, 4");
__asm__(".extern D_L33_001DF148, 4");
extern f32 vidcomic_exit_sparkle_y_offset;
extern f32 vidcomic_exit_sparkle_rise_speed;
extern s32 vidcomic_exit_sparkle_delay;
extern s32 vidcomic_exit_sparkle_colour_from;
extern s32 vidcomic_exit_sparkle_colour_to;
extern u8 D_L33_001DF144;
extern f32 vidcomic_exit_sparkle_size;
extern u8 vidcomic_exit_hero_volume_table[];
extern struct Hero hero;
extern void moby_random_volume_point(void *, void *, void *, void *, f32);
extern f32 rand_range(f32, f32);
extern s32 colour_lerp(s32, s32, f32);
extern f32 cycle_phase_curve(s32, s32, s32, f32, f32, f32);
extern s32 timer_tick_short(void *);
extern f32 lerp(f32, f32, f32);

typedef struct {
    u8 *obj;
    s32 spawn_data;
    s16 unk_08;
    u16 unk_0A;
    s16 unk_0C;
    u8 unk_0E[2];
    f32 unk_10, unk_14, unk_18, size;
} VidcomicExitSparkleData;

typedef struct {
    u8 unk_00[4];
    u32 color;
    u8 unk_08;
    u8 unk_09;
    s16 counter;
    f32 size;
    f32 unk_10, unk_14, unk_18;
} VidcomicExitSparkle;

/* Particle callback for the sparkles on the hero: a new particle is placed on the hero's model
   with a random rise speed, lifetime and size; each tick it then advances, rises once its delay
   is over, fades out and grows. */
void vidcomic_exit_sparkle_update(u8 *particle, u8 *state) {
    VidcomicExitSparkle *spark = (VidcomicExitSparkle *)particle;
    VidcomicExitSparkleData *data = (VidcomicExitSparkleData *)state;
    f32 zero, half, size, phase;
    struct Moby *owner;
    s32 spawn_data;
    if (data == 0) {
        return;
    }
    owner = data->obj;
    spawn_data = data->spawn_data;
    if (owner == 0 || spawn_data == 0 || owner->pvar == 0) {
        return;
    }
    if (data->unk_0A & 1) {
        zero = 0.0f;
        moby_random_volume_point(hero.body_moby, vidcomic_exit_hero_volume_table, &spark->unk_10, &data->unk_10, zero);
        half = 0.5f;
        spark->unk_14 += vidcomic_exit_sparkle_y_offset;
        data->unk_14 = zero;
        data->unk_18 = rand_range(half, 1.5f) * vidcomic_exit_sparkle_rise_speed;
        if (data->unk_10 > 0.66f) {
            data->unk_0C = (s32)(vidcomic_exit_sparkle_delay * 0.83f);
        } else if (data->unk_10 > 0.33f) {
            data->unk_0C = (s32)(vidcomic_exit_sparkle_delay * half);
        } else {
            data->unk_0C = (s32)(vidcomic_exit_sparkle_delay * 0.17f);
        }
        spark->color = colour_lerp(vidcomic_exit_sparkle_colour_from, vidcomic_exit_sparkle_colour_to, data->unk_10);
        spark->unk_08 = D_L33_001DF144;
        size = vidcomic_exit_sparkle_size * rand_range(0.5f, 1.5f);
        spark->size = size;
        data->size = size;
    }
    phase = cycle_phase_curve(1, 0, 0, (f32)spark->counter, (f32)(data->unk_08 + 1), 1.0f);
    if (timer_tick_short(&data->unk_0C)) {
        data->unk_14 += data->unk_18;
        spark->unk_18 += data->unk_14;
    } else {
        spark->counter++;
    }
    spark->color = (spark->color & 0xFFFFFF) | ((s32)((1.0f - phase) * 128.0f) << 24);
    spark->size = lerp(data->size, data->size + data->size, phase);
}
/* localdecomp:end func_L33_003BD398 */

/* localdecomp:start func_L33_003BD5F8 */
typedef struct {
    /* 0x00 */ u8 r, g, b, a;
} VidcomicExitColour;
__asm__(".extern D_L33_001DF160, 4");
__asm__(".extern D_L33_001DF138, 4");
__asm__(".extern D_L33_001DF13C, 4");
__asm__(".extern D_L33_001DF14C, 4");
__asm__(".extern D_L33_001DF150, 4");
__asm__(".extern D_L33_001DF134, 4");
__asm__(".extern D_L33_001DF16C, 4");
__asm__(".extern D_L33_001DF164, 4");
extern s32 vidcomic_exit_sparkle_ready;
extern s32 D_L33_001DF138;
extern s32 D_L33_001DF13C;
extern f32 D_L33_001DF14C;
extern s32 D_L33_001DF150;
extern s32 D_L33_001DF134;
extern f32 vidcomic_exit_start_scale;
extern VidcomicExitColour vidcomic_exit_colour;
extern u8 vidcomic_exit_sparkle_emitter;
extern s32 D_L33_001E2298;
extern void vidcomic_exit_sparkle_update(u8 *, u8 *);
extern void particle_emitter_init(u8 *, s32, s32, f32, s32, void *);
extern void moby_set_colour(struct Moby *, s32, s32, s32);
extern f32 raycast_down_height_front(void *, s32, void *, f32);

/* State 0 of the moby: creates its particle emitter the first time, sets its scale and color,
   records the ground height under it and clears its pvars. */
void vidcomic_exit_init(struct Moby *moby) {
    struct VidcomicExitWaitVars *pvars = moby->pvar;
    if (vidcomic_exit_sparkle_ready == 0) {
        vidcomic_exit_sparkle_ready = 1;
        particle_emitter_init(&vidcomic_exit_sparkle_emitter, D_L33_001DF138, D_L33_001DF13C, D_L33_001DF14C, D_L33_001DF150, vidcomic_exit_sparkle_update);
        D_L33_001E2298 = D_L33_001DF134;
    }
    *(s32 *)&moby->anim_speed = 0;
    moby->scale = vidcomic_exit_start_scale * moby->pclass->scale;
    moby_set_colour(moby, vidcomic_exit_colour.r, vidcomic_exit_colour.g, vidcomic_exit_colour.b);
    pvars->ground_z = raycast_down_height_front(&moby->position, 0, 0, 0.5f);
    pvars->light_handle = -1;
    pvars->unk_0C = 0;
    pvars->unk_10 = 0;
    pvars->unk_14 = 0;
}
/* localdecomp:end func_L33_003BD5F8 */
