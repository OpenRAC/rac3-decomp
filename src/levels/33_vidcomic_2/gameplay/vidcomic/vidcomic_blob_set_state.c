#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_33.h"
#include "names/levels/shared.h"
#include "pvars/vidcomic_2.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L33_00352ED0 */
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern s32 rand_int(s32, s32);
extern s32 vidcomic_blob_anim_blend_frames;
__asm__(".extern D_L33_001DDB48, 4");
extern s32 vidcomic_blob_hit_anim_blend_frames;
__asm__(".extern D_L33_001DDB44, 4");
extern s32 vidcomic_blob_land_anim_blend_frames;
__asm__(".extern D_L33_001DDA70, 4");
extern f32 vidcomic_blob_emerge_anim_speed;
__asm__(".extern D_L33_001DD8E8, 4");
extern f32 vidcomic_blob_leap_anim_frame;
__asm__(".extern D_L33_001DDA84, 4");
extern f32 vidcomic_blob_entry_land_anim_frame;
__asm__(".extern D_L33_001DDA6C, 4");
extern f32 vidcomic_blob_attack_anim_frame[2];
__asm__(".extern D_L33_001DD878, 8");
extern f32 vidcomic_blob_attack_anim_speed[2];
__asm__(".extern D_L33_001DD868, 8");
extern f32 vidcomic_blob_death_anim_frame[2];
__asm__(".extern D_L33_001DD958, 8");
extern f32 vidcomic_blob_fall_anim_speed[2];
__asm__(".extern D_L33_001DD988, 8");
extern f32 vidcomic_blob_hurt_anim_frame[2];
__asm__(".extern D_L33_001DDA30, 8");
extern f32 vidcomic_blob_hurt_anim_speed[2];
__asm__(".extern D_L33_001DD9B0, 8");
extern f32 vidcomic_blob_land_anim_speed[2];
__asm__(".extern D_L33_001DDA40, 8");
extern f32 vidcomic_blob_land_anim_frame[2];
__asm__(".extern D_L33_001DDA60, 8");

/* Sets a splitting blob's state and starts the animation, at the speed for its size, that goes
   with it. */
void vidcomic_blob_set_state(struct Moby *moby, s32 state) {
    s32 size_index = 0x1761 - moby->oclass;

    moby_set_state(moby, state, -1);
    switch (moby->state) {
    case 1:
        moby_anim_blend(moby, 4, (s32)vidcomic_blob_attack_anim_frame[size_index], (vidcomic_blob_anim_blend_frames * 5 + 2) / 6);
        moby->anim_speed = vidcomic_blob_attack_anim_speed[size_index];
        break;
    case 2:
        if (moby->cur_seq != 0xB) {
            moby_anim_blend(moby, 0xB, (s32)vidcomic_blob_death_anim_frame[size_index], vidcomic_blob_hit_anim_blend_frames);
        }
        moby->anim_speed = 1.0f;
        moby->anim_time += moby->anim_step;
        break;
    case 3:
        if (moby->cur_seq != 7) {
            moby_anim_blend(moby, 7, 0, (vidcomic_blob_anim_blend_frames * 5 + 2) / 6);
        }
        moby->anim_speed = vidcomic_blob_fall_anim_speed[size_index];
        break;
    case 4:
        moby_anim_blend(moby, 0xA, (s32)vidcomic_blob_hurt_anim_frame[size_index], vidcomic_blob_hit_anim_blend_frames);
        moby->anim_speed = vidcomic_blob_hurt_anim_speed[size_index];
        moby->anim_time += moby->anim_step;
        break;
    case 5:
        if (rand_int(0, 1) == 0) {
            if (moby->cur_seq != 1) {
                moby_anim_blend(moby, 1, 0, (vidcomic_blob_anim_blend_frames * 5 + 2) / 6);
            }
        } else {
            if (moby->cur_seq != 2) {
                moby_anim_blend(moby, 2, 0, (vidcomic_blob_anim_blend_frames * 5 + 2) / 6);
            }
        }
        moby->anim_speed = 1.0f;
        break;
    case 7:
        if (moby->cur_seq != 5) {
            moby_anim_blend(moby, 5, 0, (vidcomic_blob_anim_blend_frames * 5 + 2) / 6);
        }
        moby->anim_speed = vidcomic_blob_emerge_anim_speed;
        break;
    case 8:
        if (moby->cur_seq != 6) {
            moby_anim_blend(moby, 6, (s32)vidcomic_blob_leap_anim_frame, (vidcomic_blob_anim_blend_frames * 5 + 2) / 6);
        }
        moby->anim_speed = 1.0f;
        break;
    case 9:
        if (moby->cur_seq != 6) {
            moby_anim_blend(moby, 6, 0, (vidcomic_blob_anim_blend_frames * 5 + 2) / 6);
        }
        break;
    case 10:
        if (moby->cur_seq != 0xC) {
            moby_anim_blend(moby, 0xC, (s32)vidcomic_blob_entry_land_anim_frame, (vidcomic_blob_land_anim_blend_frames * 5 + 2) / 6);
        }
        moby->anim_speed = vidcomic_blob_land_anim_speed[size_index];
        break;
    case 11:
        if (moby->cur_seq != 8) {
            moby_anim_blend(moby, 8, (s32)vidcomic_blob_land_anim_frame[size_index], (vidcomic_blob_land_anim_blend_frames * 5 + 2) / 6);
        }
        moby->anim_speed = vidcomic_blob_land_anim_speed[size_index];
        break;
    case 13:
        if (moby->cur_seq != 9) {
            moby_anim_blend(moby, 9, 0, (vidcomic_blob_anim_blend_frames * 5 + 2) / 6);
        }
        moby->anim_speed = 1.0f;
        break;
    case 6:
    case 12:
    case 14:
        if (moby->cur_seq != 3) {
            moby_anim_blend(moby, 3, 0, (vidcomic_blob_anim_blend_frames * 5 + 2) / 6);
        }
        break;
    case 15:
        if (moby->cur_seq != 3) {
            moby_anim_blend(moby, 3, 0, (vidcomic_blob_anim_blend_frames * 5 + 2) / 6);
        }
        moby->anim_speed = 1.0f;
        break;
    case 0:
    case 0x42:
        break;
    }
}
/* localdecomp:end func_L33_00352ED0 */

/* localdecomp:start func_L33_003532D8 */
typedef struct {
    /* 0x00 */ u8 r, g, b, a;
} VidcomicBlobDamageWord;
extern void vidcomic_motion_reset(void *, void *);
extern void particle_emitter_init(u8 *, s32, s32, f32, s32, void *);
extern f32 rand_range(f32, f32);
extern void vidcomic_blob_goo_particle_update();
extern void vidcomic_blob_droplet_particle_update();
extern void vidcomic_blob_trail_update();
extern void vidcomic_blob_rising_particle_update();
extern VidcomicBlobDamageWord vidcomic_blob_damage[2];
__asm__(".extern D_L33_001DD898, 8");
extern f32 vidcomic_blob_health[2];
__asm__(".extern D_L33_001DD9D0, 8");
extern f32 vidcomic_blob_accel_min[2];
__asm__(".extern D_L33_001DDAA0, 8");
extern f32 vidcomic_blob_accel_max[2];
__asm__(".extern D_L33_001DDA90, 8");
extern f32 vidcomic_blob_walk_anim_speed_divisor[2];
__asm__(".extern D_L33_001DDAC0, 8");
extern f32 vidcomic_blob_max_speed_max[2];
__asm__(".extern D_L33_001DDAB0, 8");
extern f32 vidcomic_blob_turn_accel_min[2];
__asm__(".extern D_L33_001DDB60, 8");
extern f32 vidcomic_blob_turn_accel_max[2];
__asm__(".extern D_L33_001DDB50, 8");
extern f32 vidcomic_blob_turn_speed_min[2];
__asm__(".extern D_L33_001DDB88, 8");
extern f32 vidcomic_blob_turn_speed_max[2];
__asm__(".extern D_L33_001DDB78, 8");
extern s32 vidcomic_blob_emitters_ready;
__asm__(".extern D_L33_001DDB94, 4");
extern s32 vidcomic_blob_goo_max_life;
__asm__(".extern D_L33_001DDC30, 4");
extern s32 vidcomic_blob_goo_min_life;
__asm__(".extern D_L33_001DDC34, 4");
extern s32 vidcomic_blob_goo_texture;
__asm__(".extern D_L33_001DDC40, 4");
extern s32 vidcomic_blob_droplet_max_life;
__asm__(".extern D_L33_001DDBB4, 4");
extern s32 vidcomic_blob_droplet_min_life;
__asm__(".extern D_L33_001DDBB8, 4");
extern s32 vidcomic_blob_droplet_texture;
__asm__(".extern D_L33_001DDBC4, 4");
extern s32 vidcomic_blob_trail_max_life;
__asm__(".extern D_L33_001DDC7C, 4");
extern s32 vidcomic_blob_trail_min_life;
__asm__(".extern D_L33_001DDC80, 4");
extern s32 vidcomic_blob_trail_texture;
__asm__(".extern D_L33_001DDCA4, 4");
extern s32 vidcomic_blob_trail_blend_mode;
__asm__(".extern D_L33_001DDC74, 4");
extern s32 vidcomic_blob_rising_max_life;
__asm__(".extern D_L33_001DDBEC, 4");
extern s32 vidcomic_blob_rising_min_life;
__asm__(".extern D_L33_001DDBF0, 4");
extern s32 vidcomic_blob_rising_texture;
__asm__(".extern D_L33_001DDC0C, 4");
extern f32 vidcomic_blob_goo_emit_rate;
__asm__(".extern D_L33_001DDC3C, 4");
extern f32 vidcomic_blob_droplet_emit_rate;
__asm__(".extern D_L33_001DDBC0, 4");
extern f32 vidcomic_blob_trail_emit_rate;
__asm__(".extern D_L33_001DDC8C, 4");
extern f32 vidcomic_blob_rising_emit_rate;
__asm__(".extern D_L33_001DDC04, 4");
extern u8 vidcomic_blob_goo_emitter[] __attribute__((section(".sdata")));
extern u8 vidcomic_blob_droplet_emitter[] __attribute__((section(".sdata")));
extern u8 vidcomic_blob_trail_emitter[] __attribute__((section(".sdata")));
extern u8 vidcomic_blob_rising_emitter[] __attribute__((section(".sdata")));

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 unk_10;
} VidcomicBlobGooEmitterData;

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 unk_10;
} VidcomicBlobTrailEmitterData;

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 unk_10;
} VidcomicBlobDropletEmitterData;




/* Sets up a splitting blob's pvars with health, damage and random speeds and accelerations for
   its size, and registers its four particle emitters the first time. */
void vidcomic_blob_init(struct Moby *moby) {
    struct VidcomicBlobVars *pvars = moby->pvar;
    s32 initialized;
    s32 size_index = 0x1761 - moby->oclass;

    pvars->pulse.fade_in_frames = 4;
    pvars->pulse.fade_out_frames = 0xF;
    pvars->pulse.to[0] = 0xFF;
    pvars->unk_00 = vidcomic_blob_health[size_index];
    pvars->unk_04 = (s32)vidcomic_blob_health[size_index];
    pvars->unk_14 = vidcomic_blob_damage[size_index].r;
    vidcomic_motion_reset(moby, pvars->motion);
    pvars->unk_B4 = rand_range(vidcomic_blob_accel_min[size_index], vidcomic_blob_accel_max[size_index]);
    pvars->unk_B8 = rand_range(vidcomic_blob_walk_anim_speed_divisor[size_index], vidcomic_blob_max_speed_max[size_index]);
    pvars->unk_BC = rand_range(vidcomic_blob_turn_accel_min[size_index], vidcomic_blob_turn_accel_max[size_index]);
    pvars->unk_C0 = rand_range(vidcomic_blob_turn_speed_min[size_index], vidcomic_blob_turn_speed_max[size_index]);
    *(vu0_q *)&pvars->edge = *(vu0_q *)&moby->position;
    pvars->unk_90 = 1.5707964f;
    pvars->timer_B0 = 0;
    initialized = vidcomic_blob_emitters_ready;
    pvars->timer_A8 = 0;
    pvars->unk_94 = 0;
    if (initialized == 0) {
        vidcomic_blob_emitters_ready = 1;
        particle_emitter_init(vidcomic_blob_goo_emitter, vidcomic_blob_goo_max_life, vidcomic_blob_goo_min_life, vidcomic_blob_goo_emit_rate, vidcomic_blob_goo_texture, vidcomic_blob_goo_particle_update);
        ((VidcomicBlobGooEmitterData *)vidcomic_blob_goo_emitter)->unk_10 = 0x44;
        particle_emitter_init(vidcomic_blob_droplet_emitter, vidcomic_blob_droplet_max_life, vidcomic_blob_droplet_min_life, vidcomic_blob_droplet_emit_rate, vidcomic_blob_droplet_texture, vidcomic_blob_droplet_particle_update);
        ((VidcomicBlobDropletEmitterData *)vidcomic_blob_droplet_emitter)->unk_10 = 0x44;
        particle_emitter_init(vidcomic_blob_trail_emitter, vidcomic_blob_trail_max_life, vidcomic_blob_trail_min_life, vidcomic_blob_trail_emit_rate, vidcomic_blob_trail_texture, vidcomic_blob_trail_update);
        ((VidcomicBlobTrailEmitterData *)vidcomic_blob_trail_emitter)->unk_10 = vidcomic_blob_trail_blend_mode;
        particle_emitter_init(vidcomic_blob_rising_emitter, vidcomic_blob_rising_max_life, vidcomic_blob_rising_min_life, vidcomic_blob_rising_emit_rate, vidcomic_blob_rising_texture, vidcomic_blob_rising_particle_update);
        *(s32 *)&((VidcomicBlobDropletEmitterData *)vidcomic_blob_droplet_emitter)->unk_10 = 0x44;
    }
}
/* localdecomp:end func_L33_003532D8 */
