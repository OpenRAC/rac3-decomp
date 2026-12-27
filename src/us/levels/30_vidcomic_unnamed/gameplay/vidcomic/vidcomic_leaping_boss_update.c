#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_30.h"
#include "names/us/levels/shared.h"
#include "pvars/vidcomic_unnamed.h"

#include "vu0.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"
extern u8 *D_L30_001DF71C_00349370;
extern void moby_sounds_stop(void *, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);

/* localdecomp:start func_L30_00349370 */

__asm__(".extern D_L30_001DF71C_00349370, 16");
extern u8 hero_position_us[];
__asm__(".extern D_L30_001DD400_00349370, 4");
extern f32 D_L30_001DD400_00349370 __attribute__((section(".sdata")));
__asm__(".extern D_L30_001DD404_00349370, 4");
extern f32 D_L30_001DD404_00349370 __attribute__((section(".sdata")));
__asm__(".extern D_L30_001DD408_00349370, 4");
extern f32 D_L30_001DD408_00349370 __attribute__((section(".sdata")));
__asm__(".extern D_L30_001DD40C_00349370, 4");
extern f32 D_L30_001DD40C_00349370 __attribute__((section(".sdata")));
__asm__(".extern D_L30_001DD410_00349370, 4");
extern f32 D_L30_001DD410_00349370 __attribute__((section(".sdata")));
__asm__(".extern D_L30_001DD414_00349370, 4");
extern f32 D_L30_001DD414_00349370 __attribute__((section(".sdata")));
__asm__(".extern D_L30_001DD418_00349370, 4");
extern s32 D_L30_001DD418_00349370 __attribute__((section(".sdata")));
__asm__(".extern D_L30_001DD424_00349370, 4");
extern f32 D_L30_001DD424_00349370 __attribute__((section(".sdata")));
__asm__(".extern D_L30_001DD428_00349370, 4");
extern f32 D_L30_001DD428_00349370 __attribute__((section(".sdata")));
__asm__(".extern D_L30_001DD42C_00349370, 4");
extern f32 D_L30_001DD42C_00349370 __attribute__((section(".sdata")));
__asm__(".extern D_L30_001DD440_00349370, 4");
extern s32 D_L30_001DD440_00349370 __attribute__((section(".sdata")));
__asm__(".extern D_L30_001DD444_00349370, 4");
extern s32 D_L30_001DD444_00349370 __attribute__((section(".sdata")));
__asm__(".extern D_L30_001DD448_00349370, 4");
extern s32 D_L30_001DD448_00349370 __attribute__((section(".sdata")));
extern f32 raycast_down_height_us(void *, s32, s32, f32);
extern s32 point_in_cuboid_us(void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered(u8 *);
extern s32 timer_tick_us(void *);
extern f32 moby_anim_frame_number(void *);
extern f32 lerp_us(f32, f32, f32);
extern void moby_remove_us(void *);
extern void vidcomic_leaping_boss_set_camera(s32, s32);
extern void vidcomic_leaping_boss_fire(void *);
extern void vidcomic_leaping_boss_contact_damage(void *);
extern void vidcomic_leaping_boss_take_hits(u8 *);

/* Update of a vid-comic boss that fights from two sides of an arena: it waits for the hero to
   enter, shoots, leaps across to the other side and turns round, reacts to hits and is removed
   after its death animation. */
void vidcomic_leaping_boss_update_us(struct Moby *a0) {
    struct VidcomicLeapingBossVars *st = a0->pvar;
    s32 base;
    f32 t;
    f32 k;

    switch (a0->state) {
    case 0:
        st->unk_1C = 0;
        st->shot_frames = 0;
        st->timer = 0;
        st->invulnerable = 1;
        ((struct Moby *)D_L30_001DF71C_00349370)[st->barrier_a].mode_flags |= 0x41;
        ((struct Moby *)D_L30_001DF71C_00349370)[st->barrier_a].mode_flags &= 0xEFFF;
        ((struct Moby *)D_L30_001DF71C_00349370)[st->barrier_a].collision = 0;
        moby_sounds_stop(&((struct Moby *)D_L30_001DF71C_00349370)[st->barrier_a], 1);
        ((struct Moby *)D_L30_001DF71C_00349370)[st->barrier_b].mode_flags |= 0x41;
        ((struct Moby *)D_L30_001DF71C_00349370)[st->barrier_b].mode_flags &= 0xEFFF;
        ((struct Moby *)D_L30_001DF71C_00349370)[st->barrier_b].collision = 0;
        moby_sounds_stop(&((struct Moby *)D_L30_001DF71C_00349370)[st->barrier_b], 1);
        st->ground_z = raycast_down_height_us(&a0->position, 0, 0, 0.5f);
        if (a0->cur_seq != 1) {
            moby_anim_blend_us(a0, 1, 0, 0);
        }
        moby_set_state(a0, 1, -1);
        break;
    case 1:
        if (point_in_cuboid_us(hero_position_us, st->arena_cuboid, 0) != 0) {
            ((struct Moby *)D_L30_001DF71C_00349370)[st->barrier_a].mode_flags &= 0xFFBE;
            ((struct Moby *)D_L30_001DF71C_00349370)[st->barrier_a].mode_flags |= *(u16 *)&((struct Moby *)*(u8 **)&((struct Moby *)D_L30_001DF71C_00349370)[st->barrier_a].pclass)->anim_time & 0x1000;
            ((struct Moby *)D_L30_001DF71C_00349370)[st->barrier_a].collision = *(s32 *)&((struct Moby *)*(u8 **)&((struct Moby *)D_L30_001DF71C_00349370)[st->barrier_a].pclass)->position.x;
            ((struct Moby *)D_L30_001DF71C_00349370)[st->barrier_b].mode_flags &= 0xFFBE;
            ((struct Moby *)D_L30_001DF71C_00349370)[st->barrier_b].mode_flags |= *(u16 *)&((struct Moby *)*(u8 **)&((struct Moby *)D_L30_001DF71C_00349370)[st->barrier_b].pclass)->anim_time & 0x1000;
            ((struct Moby *)D_L30_001DF71C_00349370)[st->barrier_b].collision = *(s32 *)&((struct Moby *)*(u8 **)&((struct Moby *)D_L30_001DF71C_00349370)[st->barrier_b].pclass)->position.x;
            moby_set_state(a0, 2, -1);
        }
        break;
    case 2:
        if (moby_state_entered(a0)) {
            st->timer = D_L30_001DD440_00349370;
        }
        vidcomic_leaping_boss_set_camera((s32)a0, 0);
        if (timer_tick_us(&st->timer)) {
            moby_set_state(a0, 4, -1);
        }
        break;
    case 3:
        if (moby_state_entered(a0)) {
            st->turning = 0;
            st->timer = D_L30_001DD448_00349370;
            st->invulnerable = 0;
            a0->anim_speed = D_L30_001DD414_00349370;
            if (a0->cur_seq != 0) {
                moby_anim_blend_us(a0, 0, 0, 10);
            }
        }
        if (st->turning != 0) {
            if (st->unk_1C == 1) {
                a0->rotation.z = (1.0f - (f32)st->timer / (f32)D_L30_001DD444_00349370) * 3.1415927f;
            } else {
                a0->rotation.z = (f32)st->timer / (f32)D_L30_001DD444_00349370 * 3.1415927f;
            }
        }
        if (timer_tick_us(&st->timer)) {
            if (st->turning == 0) {
                st->invulnerable = 1;
                st->timer = D_L30_001DD444_00349370;
                st->turning = 1;
                if (a0->cur_seq != 6) {
                    moby_anim_blend_us(a0, 6, 0, 10);
                }
            } else {
                st->turning = 0;
                st->unk_1C = st->unk_1C == 0;
                moby_set_state(a0, 4, -1);
            }
        }
        break;
    case 4:
        if (moby_state_entered(a0)) {
            st->invulnerable = 1;
            a0->anim_speed = D_L30_001DD410_00349370;
            if (a0->cur_seq != (st->unk_1C == 1 ? 3 : 2)) {
                moby_anim_blend_us(a0, st->unk_1C == 1 ? 3 : 2, 0, 10);
            }
        }
        if (a0->anim_flags & 2) {
            moby_set_state(a0, 5, -1);
        }
        break;
    case 5:
        base = st->unk_1C == 1 ? 4 : 0;
        if (moby_state_entered(a0)) {
            if (a0->cur_seq != base + 8) {
                moby_anim_blend_us(a0, base + 8, 0, 10);
            }
            a0->class_byte = 0;
            a0->anim_speed = D_L30_001DD404_00349370;
            st->shot_frames = 0;
        }
        if (a0->anim_flags & 2) {
            if (a0->class_byte == 0) {
                if (a0->cur_seq != base + 10) {
                    moby_anim_blend_us(a0, base + 10, 0, 3);
                }
                a0->class_byte = 1;
                a0->anim_speed = D_L30_001DD400_00349370;
                vidcomic_leaping_boss_fire(a0);
            }
            if (a0->class_byte == 1) {
                st->shot_frames++;
                vidcomic_leaping_boss_fire(a0);
                if (st->shot_frames >= D_L30_001DD418_00349370) {
                    if (a0->cur_seq != base + 11) {
                        moby_anim_blend_us(a0, base + 11, 0, 3);
                    }
                    a0->class_byte = 2;
                    a0->anim_speed = D_L30_001DD404_00349370;
                }
            }
            if (a0->class_byte == 2) {
                moby_set_state(a0, 6, -1);
            }
        }
        break;
    case 6:
        if (moby_state_entered(a0)) {
            a0->collision = 0;
            if (a0->cur_seq != 5) {
                moby_anim_blend_us(a0, 5, 0, 5);
            }
            a0->anim_speed = D_L30_001DD408_00349370;
        }
        t = moby_anim_frame_number(a0);
        if (D_L30_001DD424_00349370 <= t && t <= D_L30_001DD428_00349370) {
            k = (t - D_L30_001DD424_00349370) / (D_L30_001DD428_00349370 - D_L30_001DD424_00349370);
            if (st->unk_1C == 1) {
                a0->position.x = lerp_us(st->near_x, st->far_x, k);
            } else {
                a0->position.x = lerp_us(st->far_x, st->near_x, k);
            }
            a0->position.z = st->ground_z + D_L30_001DD42C_00349370 * 4.0f * k * (1.0f - k);
        }
        if (D_L30_001DD428_00349370 < t) {
            st->invulnerable = 0;
            a0->collision = a0->pclass->collision;
            a0->position.z = st->ground_z;
            a0->position.x = st->unk_1C == 1 ? st->far_x : st->near_x;
        }
        if (a0->anim_flags & 2) {
            moby_set_state(a0, 3, -1);
        }
        break;
    case 7:
        if (moby_state_entered(a0)) {
            if (a0->cur_seq != 0x10) {
                moby_anim_blend_us(a0, 0x10, 0, 10);
            }
            a0->anim_speed = D_L30_001DD40C_00349370;
            st->invulnerable = 1;
        }
        if (a0->anim_flags & 2) {
            if (st->turning == 0) {
                st->timer = 0;
            }
            if (a0->cur_seq != 6) {
                moby_anim_blend_us(a0, 6, 0, 10);
            }
            a0->state = 3;
        }
        break;
    case 8:
        if (moby_state_entered(a0)) {
            if (a0->cur_seq != 0x11) {
                moby_anim_blend_us(a0, 0x11, 0, 10);
            }
        }
        vidcomic_leaping_boss_set_camera((s32)a0, 1);
        if (a0->anim_flags & 2) {
            vidcomic_leaping_boss_set_camera((s32)a0, 1);
            ((struct Moby *)D_L30_001DF71C_00349370)[st->barrier_a].mode_flags |= 0x41;
            ((struct Moby *)D_L30_001DF71C_00349370)[st->barrier_a].mode_flags &= 0xEFFF;
            ((struct Moby *)D_L30_001DF71C_00349370)[st->barrier_a].collision = 0;
            moby_sounds_stop(&((struct Moby *)D_L30_001DF71C_00349370)[st->barrier_a], 1);
            ((struct Moby *)D_L30_001DF71C_00349370)[st->barrier_b].mode_flags |= 0x41;
            ((struct Moby *)D_L30_001DF71C_00349370)[st->barrier_b].mode_flags &= 0xEFFF;
            ((struct Moby *)D_L30_001DF71C_00349370)[st->barrier_b].collision = 0;
            moby_sounds_stop(&((struct Moby *)D_L30_001DF71C_00349370)[st->barrier_b], 1);
            moby_remove_us(a0);
            return;
        }
        break;
    }
    if (a0->state != 6) {
        vidcomic_leaping_boss_contact_damage(a0);
    }
    vidcomic_leaping_boss_take_hits(a0);
}
/* localdecomp:end func_L30_00349370 */
