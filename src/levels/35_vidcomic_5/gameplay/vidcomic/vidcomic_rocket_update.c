#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_35.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_35.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L35_003A53F8 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_003A53F8;
typedef struct {
    u8 pad00[0x18];
    u8 *f18;
} VidcomicRocketHit;
typedef struct {
    u8 pad00[0xF0];
    f32 fF0;
    f32 fF4;
} VidcomicRocketRotation;
extern void sound_stop(s32);
extern s32 moby_play_sound(s32, s32, void *);
extern void moby_remove(void *);
extern f32 angle_add(f32, f32);
extern f32 vec_length(void *);
extern s32 coll_sphere_push(void *, s32, u8 *, f32);
extern void vidcomic_falling_piece_spawn(void *, V_003A53F8 *, s32, f32, f32);
extern void moby_set_state(void *, s32, s32);
extern void damage_record_init(void *, void *, void *, s32, s32, f32);
extern void damage_queue(void *, void *);
extern void vidcomic_ball_damage(void *, void *, s32, s32, void *, s32, f32, f32);
extern void explosion_l04_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, s32, s32, s32, s32);
extern s32 timer_tick(void *);
extern void vidcomic_rocket_trail_effects(s32);
extern u8 sound_slots_base[];
extern u8 hero[];
extern u8 vidcomic_zero_vector[] __attribute__((section(".sdata")));
extern VidcomicRocketHit vidcomic_coll_line_result;
extern u8 vidcomic_coll_hit_point[];
__asm__(".extern D_L35_001DEA78, 4");
extern f32 vidcomic_rocket_damage;
__asm__(".extern D_L35_001DEA7C, 4");
extern f32 D_L35_001DEA7C;
__asm__(".extern D_L35_001DEA80_003A53F8, 4");
extern f32 D_L35_001DEA80_003A53F8;
__asm__(".extern D_L35_001DEA88, 4");
extern f32 vidcomic_rocket_debris_rise_speed;
__asm__(".extern D_L35_001DEA8C_003A53F8, 4");
extern f32 D_L35_001DEA8C_003A53F8;
__asm__(".extern D_L35_001DEA90, 4");
extern f32 vidcomic_rocket_roll_speed;
__asm__(".extern D_L35_001DEA94, 4");
extern f32 vidcomic_rocket_max_speed;

/* Rocket update. In flight it accelerates, rolls, keeps its engine sound and trail going, and
   blows up on hitting something, damaging what it touched; it is removed far from the hero or
   when its lifetime runs out. State 1 stops the sound and removes it. */
void vidcomic_rocket_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 state = moby[0x20];
    s32 hit;
    u8 *sound_slot;
    V_003A53F8 piece_velocity;
    u8 hit_record[0x30];

    if (state != 0) {
        if (state == 1) {
            if (*(s32 *)(pvars + 0x28) != -1) {
                sound_slot = sound_slots_base + *(s32 *)(pvars + 0x28) * 0x80;
                if (*(void **)(sound_slot + 0xDC) == moby && sound_slot[0xD0] != 0) {
                    sound_stop(*(s32 *)(pvars + 0x28));
                }
            }
            *(s32 *)(pvars + 0x28) = -1;
            moby_play_sound(1, 0, moby);
            moby_remove(moby);
        }
    } else {
        ((VidcomicRocketRotation *)moby)->fF4 = -*(f32 *)(pvars + 0x20);
        ((VidcomicRocketRotation *)moby)->fF0 = angle_add(((VidcomicRocketRotation *)moby)->fF0, vidcomic_rocket_roll_speed);
        if (vec_length(pvars + 0x10) < vidcomic_rocket_max_speed) {
            vec_add_ab(pvars + 0x10, pvars + 0x10, pvars);
        }
        vec_add_ab(moby + 0x10, moby + 0x10, pvars + 0x10);
        hit = coll_sphere_push(moby + 0x10, 0, 0, D_L35_001DEA80_003A53F8) != 0;
        if (*(s32 *)(pvars + 0x28) == -1
            || (sound_slot = sound_slots_base + (*(s32 *)(pvars + 0x28) << 7), *(void **)(sound_slot + 0xDC) != moby) || sound_slot[0xD0] == 0) {
            *(s32 *)(pvars + 0x28) = moby_play_sound(0, 4, moby);
        }
        vidcomic_rocket_trail_effects((s32)moby);
        /* Hit level geometry while climbing: drop a falling piece (`vidcomic_falling_piece_spawn`) instead of
           exploding. */
        if (hit && vidcomic_coll_line_result.f18 == 0 && 0.0f < *(f32 *)(pvars + 0x18)) {
            qzero(&piece_velocity);
            piece_velocity.z += vidcomic_rocket_debris_rise_speed;
            vidcomic_falling_piece_spawn(moby + 0x10, &piece_velocity, 1, 1.0f, D_L35_001DEA8C_003A53F8);
            moby_set_state(moby, 1, -1);
            return;
        }
        if (hit) {
            u8 *hit_moby = vidcomic_coll_line_result.f18;
            if (hit_moby != 0) {
                /* Rockets fly through other rockets (class 0x19FB) and class 0x19EC. */
                if (*(s16 *)(hit_moby + 0xAA) == 0x19FB || *(s16 *)(hit_moby + 0xAA) == 0x19EC) {
                    goto far;
                }
                if (*(u16 *)(hit_moby + 0xAA) == 0x1D67 || *(u16 *)(hit_moby + 0xAA) == 0x1D68) {
                    damage_record_init(hit_record, moby, vidcomic_zero_vector, 0, 0, vidcomic_rocket_damage);
                    damage_queue(vidcomic_coll_line_result.f18, hit_record);
                }
            }
            vidcomic_ball_damage(moby, pvars + 0x10, 1, -1, vidcomic_coll_hit_point, 1, D_L35_001DEA7C, D_L35_001DEA80_003A53F8);
            vidcomic_ball_damage(moby, pvars + 0x10, 0, -1, vidcomic_coll_hit_point, 0, vidcomic_rocket_damage, D_L35_001DEA80_003A53F8);
            explosion_l04_spawn(moby + 0x10, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 1, D_L35_001DEA80_003A53F8, 20.0f, 1, 0, 0, 0);
            moby_remove(moby);
        } else {
            u8 *ratchet;

        far:
            ratchet = hero;

            if (fabs_asm(*(f32 *)(moby + 0x18) - *(f32 *)(ratchet + 0x88)) > 64.0f
                || fabs_asm(*(f32 *)(moby + 0x10) - *(f32 *)(ratchet + 0x80)) > 64.0f) {
                moby_remove(moby);
            }
        }
        if (timer_tick(pvars + 0x24) != 0) {
            moby_remove(moby);
        }
    }
}
/* localdecomp:end func_L35_003A53F8 */
