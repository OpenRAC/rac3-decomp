#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_35.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_35.h"
#include "names/levels/shared.h"
#include "pvars/vidcomic_5.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/vidcomic_5_records.h"
#include "structs/particle.h"

/* declared by functions of L35_003A29A8.c, which this file was cut from */
extern struct Hero hero;
extern void vec_scale(s32, s32, f32);

/* localdecomp:start func_L35_003A2D30 */
#include "vu0.h"

extern u8 vidcomic_zero_vector[8];
extern s32 vidcomic_block_emitter;
__asm__(".extern D_L35_001E1D60, 16");
extern f32 vidcomic_block_emitter_rate;
__asm__(".extern D_L35_001E1D64, 16");
extern u8 particle_type_textures[];
extern s32 vidcomic_block_break_frames;
extern const f32 vidcomic_block_break_emitter_rate;
extern s32 vidcomic_block_chain_delay_frames;
extern s32 vidcomic_block_gone_frames;
extern s32 vidcomic_block_regrow_frames;
extern f32 vidcomic_block_solid_fraction;
extern s32 vidcomic_block_stand_frames;
__asm__(".extern D_L35_001DE9A8, 4");
__asm__(".extern D_L35_001DE990, 4");
__asm__(".extern D_L35_001DE9B8, 4");
__asm__(".extern D_L35_001DE9C4, 4");
__asm__(".extern D_L35_001DE9C0, 4");
__asm__(".extern D_L35_001DE9AC, 4");
__asm__(".extern D_L35_001DE9A0, 4");
extern void vidcomic_block_init(u8 *);
extern void vidcomic_block_intact_update(u8 *);
extern void vidcomic_block_chain_break(u8 *);
extern void vidcomic_block_dispose(u8 *);
extern void moby_set_state(u8 *moby, s32 a, s32 b);
extern s32 moby_state_entered(u8 *);
extern void moby_record_motion(void *, void *, void *, void *);
extern s32 class_sound_play(s32, s32, u8 *, s32);
extern void moby_set_triggered(void *, s32);
extern void moby_sounds_stop(void *, s32);
extern void crate_debris_spawn(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern f32 cycle_phase_curve(s32, s32, s32, f32, f32, f32);
extern s32 vidcomic_point_in_view(void *, f32);
extern void particle_emitter_update(void *, void *);
extern void rand_direction(void *, f32, f32);
extern s32 rand_int(s32, s32);
extern s32 rand_below(s32);
extern struct Particle *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);
extern s32 timer_tick(void *);
extern s32 colour_lerp(s32, s32, f32);
extern void moby_set_colour_packed(void *, s32);

/* Update of a breakable vid-comic block: intact (state 1), breaking with debris and sparks (2),
   gone (3) and growing back (4). The variant without pvars+0x98 is removed for good and sets off
   neighboring blocks. */
void vidcomic_breakable_block_update(struct Moby *moby) {
    struct VidcomicBlockVars *pvars = moby->pvar;
    vu0_v4 old_pos = moby->position;
    vu0_v4 old_angles = moby->rotation;
    vu0_v4 movement;
    vu0_v4 spark_pos;
    vu0_v4 spark_velocity;
    struct Particle *particle;
    s32 i;
    f32 fraction;
    struct Hero *ratchet;
    struct VidcomicBreakableBlockTextures *textures;

    switch (moby->state) {
    case 0:
        vidcomic_block_init((u8 *)moby);
        moby_set_state((u8 *)moby, 1, -1);
        break;
    case 1:
        if (moby_state_entered((u8 *)moby) != 0) {
            moby->opacity = 0x80;
        }
        if (pvars->unk_98 != 0) {
            ratchet = &hero;
            if (ratchet->pos.z < moby->position.z && (u8 *)ratchet->ground_moby != (u8 *)moby) {
                moby->collision = 0;
            } else {
                moby->collision = moby->pclass->collision;
            }
        } else {
            moby->collision = moby->pclass->collision;
        }
        vidcomic_block_intact_update((u8 *)moby);
        vec_sub_ba(&movement, &moby->position, &old_pos);
        moby_record_motion(pvars->unk_30, &movement, &old_angles, &moby->rotation);
        break;
    case 2:
        if (moby_state_entered((u8 *)moby) != 0) {
            class_sound_play(1, 0, (u8 *)moby, 0x1D64);
            if (pvars->moby != 0) {
                moby_set_triggered(pvars->moby, 1);
            }
            pvars->timer3 = vidcomic_block_break_frames;
            vidcomic_block_emitter_rate = vidcomic_block_break_emitter_rate;
            moby->collision = 0;
            moby->mode_flags = (*(u16 *)&moby->mode_flags | 0x41) & 0xEFFF;
            moby_sounds_stop(moby, 1);
            crate_debris_spawn(moby, 7, vidcomic_zero_vector, 3.0f, 5.0f, 3.0f, 5.0f, 0xFF, 25.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        }
        pvars->fraction = cycle_phase_curve(1, 0, 0, (f32)pvars->timer3, (f32)vidcomic_block_break_frames, 1.0f);
        if (vidcomic_point_in_view(&moby->position, 1.2f) != 0) {
            particle_emitter_update(&vidcomic_block_emitter, moby);
        }
        textures = (struct VidcomicBreakableBlockTextures *)particle_type_textures;
        for (i = 0; i < 10; i++) {
            rand_direction(&spark_velocity, 0.0300000012f, 0.0600000024f);
            rand_direction(&spark_pos, 0.0f, 1.5f);
            vec_add_ab(&spark_pos, &spark_pos, &moby->position);
            particle = particle_spawn_spinning_sprite(&spark_pos, &spark_velocity, 0x19, rand_int(-3, 3), 0x7FFFF38F, 0x10FFF38F, 63000.004f, 42000.0f, 20.0f, 0);
            if (particle != 0) {
                particle->texture = rand_below(3) != 0 ? (((u8 *)textures->unk_1FC))[rand_int(1, 3)] : *(u8 *)textures->unk_D4;
                particle->blend = rand_below(2) != 0 ? 0x44 : 0x48;
            }
        }
        if (pvars->unk_98 == 0 && pvars->timer3 < vidcomic_block_break_frames - vidcomic_block_chain_delay_frames) {
            vidcomic_block_chain_break((u8 *)moby);
        }
        if (timer_tick(&pvars->timer3) != 0) {
            vidcomic_block_dispose((u8 *)moby);
        }
        break;
    case 3:
        if (moby_state_entered((u8 *)moby) != 0) {
            moby->collision = 0;
            moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
            moby_sounds_stop(moby, 1);
            pvars->timer3 = vidcomic_block_gone_frames;
        }
        if (timer_tick(&pvars->timer3) != 0) {
            moby_set_state((u8 *)moby, 4, -1);
        }
        break;
    case 4:
        if (moby_state_entered((u8 *)moby) != 0) {
            struct MobyClass *class_data = moby->pclass;
            s32 frames = vidcomic_block_regrow_frames - 1;
            moby->mode_flags &= 0xFFBE;
            moby->mode_flags |= class_data->mode_flags & 0x1000;
            moby->collision = class_data->collision;
            pvars->timer3 = frames;
        }
        fraction = cycle_phase_curve(1, 0, 0, (f32)pvars->timer3, (f32)vidcomic_block_regrow_frames, 1.0f);
        pvars->fraction = fraction;
        moby->opacity = (s32)(fraction * 128.0f);
        moby_set_colour_packed(moby, colour_lerp(0x8000C4C4, 0x80808080, pvars->fraction));
        if (pvars->fraction > vidcomic_block_solid_fraction) {
            moby->collision = moby->pclass->collision;
        } else {
            moby->collision = 0;
        }
        if (timer_tick(&pvars->timer3) != 0) {
            pvars->timer2 = vidcomic_block_stand_frames;
            moby_set_state((u8 *)moby, 1, -1);
        }
        break;
    }
}
/* localdecomp:end func_L35_003A2D30 */

/* localdecomp:start func_L35_003A3240 */
#include "vu0.h"

typedef struct {
    u8 *moby;
    s32 tex;
    s16 life;
    u16 flags;
    s16 pad_c;
    u8 alpha;
    u8 pad_f;
    f32 vx;
    f32 vz;
} VidcomicBlockParticleInfo;

typedef struct {
    s32 pad_0;
    u32 rgba;
    u8 alpha;
    u8 pad_9;
    s16 age;
    f32 size;
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} VidcomicBlockParticle;

extern f32 vidcomic_block_half_size;
__asm__(".extern D_L35_001DE9A4, 4");
extern f32 vidcomic_block_particle_side_scale;
__asm__(".extern D_L35_001DE980, 4");
extern f32 vidcomic_block_particle_outward_speed;
__asm__(".extern D_L35_001DE970, 4");
extern s32 vidcomic_block_particle_color;
__asm__(".extern D_L35_001DE968, 4");
extern s32 vidcomic_block_particle_break_color;
__asm__(".extern D_L35_001DE964, 4");
extern f32 vidcomic_block_particle_size_min;
__asm__(".extern D_L35_001DE988, 4");
extern f32 vidcomic_block_particle_size_max;
__asm__(".extern D_L35_001DE984, 4");
extern f32 vidcomic_block_particle_break_size_scale;
__asm__(".extern D_L35_001DE96C, 4");
extern f32 vidcomic_block_particle_end_alpha;
__asm__(".extern D_L35_001DE960, 4");
extern f32 vidcomic_block_particle_z_accel;
__asm__(".extern D_L35_001DE974, 4");
extern void vec_jitter_disc_xz(vu0_v4 *, f32);
extern void vec_split_along(void *, void *, void *, void *);
extern f32 rand_range(f32, f32);
extern void vec_set_length(void *, void *, f32);
extern f32 lerp(f32, f32, f32);

/* Particle update for the block's effect: a new particle is placed around the block (drifting
   outward while it breaks); each tick it fades, drifts and shrinks. */
void vidcomic_block_particle_update(u8 *particle, u8 *data) {
    VidcomicBlockParticle *spark = (VidcomicBlockParticle *)particle;
    VidcomicBlockParticleInfo *info = (VidcomicBlockParticleInfo *)data;
    struct Moby *moby;
    struct VidcomicBlockVars *pvars;
    s32 tex;
    f32 fade;
    f32 size;
    s16 age;
    vu0_v4 offset;
    vu0_v4 r0;
    vu0_v4 r1;
    vu0_v4 outward;

    if (info == 0)
        return;
    moby = info->moby;
    pvars = moby->pvar;
    tex = info->tex;
    if (moby == 0 || tex == 0)
        return;
    if (info->flags & 1) {
        qzero(&offset);
        vec_jitter_disc_xz(&offset, vidcomic_block_half_size);
        if (pvars->unk_98 != 0) {
            vec_split_along(&offset, &pvars->axis, &r0, &r1);
            vec_scale((s32)&r1, (s32)&r1, vidcomic_block_particle_side_scale);
            vec_add_ab(&offset, &r0, &r1);
            offset.y = rand_range(-vidcomic_block_half_size, vidcomic_block_half_size);
        }
        vec_add_ab(&spark->x, &moby->position, &offset);
        if (moby->state == 2) {
            vec_sub_ba(&outward, &spark->x, &moby->position);
            vec_set_length(&outward, &outward, (1.0f - pvars->fraction) * vidcomic_block_particle_outward_speed);
            info->vx = outward.x;
            info->vz = outward.z;
        }
        spark->rgba = moby->state == 2 ? vidcomic_block_particle_break_color : vidcomic_block_particle_color;
        spark->alpha = info->alpha;
        size = rand_range(vidcomic_block_particle_size_min, vidcomic_block_particle_size_max);
        spark->size = size;
        if (moby->state == 2) {
            spark->size = size * vidcomic_block_particle_break_size_scale;
        }
    }
    fade = cycle_phase_curve(1, 0, 0, (f32)spark->age, (f32)info->life, 1.0f);
    spark->rgba = (spark->rgba & 0xFFFFFF) | ((s32)lerp(vidcomic_block_particle_end_alpha, 128.0f, fade) << 24);
    info->vz += vidcomic_block_particle_z_accel;
    spark->x += info->vx;
    age = spark->age;
    spark->z += info->vz;
    spark->size *= (f32)age / (f32)(age + 1);
}
/* localdecomp:end func_L35_003A3240 */
