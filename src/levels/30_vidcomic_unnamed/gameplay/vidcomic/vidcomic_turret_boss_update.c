#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_30.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "names/variants/levels/30_vidcomic_unnamed/gameplay/vidcomic/vidcomic_turret_boss_update.h"

/* localdecomp:start func_L30_00348868 */
__asm__(".extern D_001DF71C, 16");
extern u8 *vidcomic_boss_moby_array_base;
extern u8 hero_position[];
typedef struct { u8 pad0[0x24]; u8 *p24; u8 pad28[0x34 - 0x28]; u16 h34; u8 pad36[0x98 - 0x36]; s32 w98; u8 pad9c[0x100 - 0x9C]; } VidcomicCuboidMoby;
typedef struct { u8 pad0[0x20]; f32 f20; s32 w24; s32 w28; s32 w2C; } VidcomicCameraShake;
extern VidcomicCameraShake camera_transform_vidcomic;
extern u8 vidcomic_level_request[];
extern s32 timer_tick(void *);
extern void vidcomic_turret_boss_init(void *);
extern s32 point_in_cuboid(void *, s32, s32);
extern void vidcomic_turret_boss_set_camera(s32 unused, s32 flag);
extern s32 moby_state_entered(void *);
extern s32 vidcomic_turret_boss_attack_busy(u8 *a0, u32 a1, s32 a2);
extern s32 vidcomic_turret_boss_start_random_attack(void *);
extern void vidcomic_turret_boss_pick_idle_aim(void *);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern f32 rand_range(f32, f32);
extern void explosion_l04_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, s32, s32, s32, s32);
extern void vidcomic_turret_boss_part_position(void *, void *, float *);
extern void vidcomic_turret_boss_update_droppers(u8 *a0);
extern void vidcomic_turret_boss_steer_head(u8 *a0);
extern void vidcomic_turret_boss_rest_turrets(u8 *a0);
extern void vidcomic_turret_boss_take_hits(void *);

/* Update of a vid-comic boss that carries turrets and bomber droppers: waits for the hero to
   enter its cuboid, then fights in three phases that keep one, two and three attacks running,
   moving on as its health drops, and finally explodes and sets the byte at `vidcomic_level_request`. */
void vidcomic_turret_boss_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    VidcomicCuboidMoby *mobys;
    f32 spark_position[4];

    switch (moby[0x20]) {
    case 0:
        vidcomic_turret_boss_init(moby);
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (point_in_cuboid(hero_position, *(s32 *)(pvars + 0x98), 0)) {
            mobys = (VidcomicCuboidMoby *)vidcomic_boss_moby_array_base;
            mobys[*(s32 *)(pvars + 0x90)].h34 &= 0xFFBE;
            mobys[*(s32 *)(pvars + 0x90)].h34 |= *(u16 *)(mobys[*(s32 *)(pvars + 0x90)].p24 + 0x44) & 0x1000;
            mobys[*(s32 *)(pvars + 0x90)].w98 = *(s32 *)(mobys[*(s32 *)(pvars + 0x90)].p24 + 0x10);
            vidcomic_turret_boss_set_camera((s32)moby, 1);
            moby_set_state(moby, 3, -1);
        }
        break;
    case 3:
        moby_state_entered(moby);
        {
            /* Replace each finished attack with a new one; pvars +0x9C holds the attack slot of
               each. */
            s32 *t = (s32 *)(pvars + 0x9C);
            s32 i;

            for (i = 0; i < 1; i++) {
                if (!vidcomic_turret_boss_attack_busy(moby, t[i], 1)) {
                    t[i] = vidcomic_turret_boss_start_random_attack(moby);
                }
            }
        }
        if (!vidcomic_turret_boss_attack_busy(moby, 0, 0)) {
            vidcomic_turret_boss_pick_idle_aim(moby);
        }
        if (*(s32 *)(pvars + 0xB0) <= *(s32 *)(pvars + 0xB4)) {
            moby_set_state(moby, 4, -1);
        }
        break;
    case 4:
        if (moby_state_entered(moby)) {
            camera_transform_vidcomic.f20 = 2.0f;
            camera_transform_vidcomic.w28 = 0x1E;
            camera_transform_vidcomic.w2C = 0;
        }
        {
            s32 *t = (s32 *)(pvars + 0x9C);
            s32 i;

            for (i = 0; i < 2; i++) {
                if (!vidcomic_turret_boss_attack_busy(moby, t[i], 1)) {
                    t[i] = vidcomic_turret_boss_start_random_attack(moby);
                }
            }
        }
        if (!vidcomic_turret_boss_attack_busy(moby, 0, 0)) {
            vidcomic_turret_boss_pick_idle_aim(moby);
        }
        if (*(s32 *)(pvars + 0xB0) <= *(s32 *)(pvars + 0xB8)) {
            moby_set_state(moby, 5, -1);
        }
        break;
    case 5:
        if (moby_state_entered(moby)) {
            camera_transform_vidcomic.f20 = 2.0f;
            camera_transform_vidcomic.w28 = 0x1E;
            camera_transform_vidcomic.w2C = 0;
        }
        {
            s32 *t = (s32 *)(pvars + 0x9C);
            s32 i;

            for (i = 0; i < 3; i++) {
                if (!vidcomic_turret_boss_attack_busy(moby, t[i], 1)) {
                    t[i] = vidcomic_turret_boss_start_random_attack(moby);
                }
            }
        }
        if (!vidcomic_turret_boss_attack_busy(moby, 0, 0)) {
            vidcomic_turret_boss_pick_idle_aim(moby);
        }
        if (*(s32 *)(pvars + 0xB0) <= 0) {
            moby_set_state(moby, 6, -1);
        }
        break;
    case 6:
        if (moby_state_entered(moby)) {
            *(s32 *)(pvars + 0xD0) = 0x19;
            *(s32 *)(pvars + 0xF0) = 0x1F4;
            if (moby[0x43] != 1) {
                moby_anim_blend(moby, 1, 0, 8);
            }
        }
        if (timer_tick(pvars + 0xD0)) {
            vidcomic_turret_boss_part_position(moby, 0, spark_position);
            spark_position[0] += rand_range(-1.5f, 1.5f);
            *(s32 *)(pvars + 0xD0) = 0x19;
            explosion_l04_spawn(spark_position, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 1, 1.0f, 20.0f, 1, 1, 0, 0);
        }
        if (timer_tick(pvars + 0xF0)) {
            vidcomic_level_request[0] = 1;
        }
        break;
    }
    vidcomic_turret_boss_update_droppers(moby);
    vidcomic_turret_boss_steer_head(moby);
    vidcomic_turret_boss_rest_turrets(moby);
    vidcomic_turret_boss_take_hits(moby);
}
/* localdecomp:end func_L30_00348868 */

/* localdecomp:start func_L30_00348C30 */
#include "vu0.h"
typedef struct { vu0_v4 v; u8 p10[8]; u8 b18; u8 b19; u16 h1A; u8 p1C[0x14]; } VidcomicBeamDamage;
extern u8 hero_position[];
extern vu0_v4 crawler_coll_hit_point;
extern f32 vidcomic_turret_boss_beam_length;
__asm__(".extern D_L30_001DD308, 4");
extern void moby_joint_matrix(void *, s32, void *);
extern void vidcomic_turret_boss_aim_direction(void *, void *);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void vec_set_length(void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, void *);
extern void vec_jitter(void *, f32);
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern void particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern void fx_beam(void *, void *, s32, s32, u32, u32, u32, u32, f32, f32, f32);

/* Fires the boss's beam for one frame: from joint 4 along the head's current aim, in the hero's
   depth plane. Where it hits something it throws flames; it then draws the beam as two quads of
   different widths. */
void vidcomic_turret_boss_beam(u8 *moby) {
    vu0_v4 end;
    vu0_v4 start;
    VidcomicBeamDamage damage;
    vu0_v4 joint_matrix[4];
    vu0_v4 hit;
    vu0_v4 velocity;
    s32 i;
    f32 size;

    moby_joint_matrix(moby, 4, joint_matrix);
    start = joint_matrix[3];
    vidcomic_turret_boss_aim_direction(moby, &end);
    damage_info_fill(&damage, moby, 1, 1.0f, &end);
    damage.h1A = *(u16 *)(moby + 0xAA);
    vec_set_length(&end, &end, vidcomic_turret_boss_beam_length);
    vec_add_ab(&end, &end, &start);
    start.y = ((f32 *)hero_position)[1];
    end.y = ((f32 *)hero_position)[1];
    if (coll_line(&start, &end, 0, moby, &damage)) {
        for (i = 0; i < 2; i++) {
            hit = crawler_coll_hit_point;
            vec_jitter(&hit, 0.3f);
            velocity.x = rand_range(0.0f, 1.2f * (1.0f / 60.0f));
            velocity.y = rand_range(0.0f, 1.2f * (1.0f / 60.0f));
            velocity.z = rand_range(2.4f * (1.0f / 60.0f), 2.4f * (1.0f / 60.0f) + 6.0f * (1.0f / 60.0f));
            {
                s32 n = rand_int(0, 2) - 1;

                size = rand_range(0.25f, 1.25f) * 210000.0f;
                particle_spawn_flame(&hit, &velocity, 0x25, 0x808080, n, 0x60, 0, 0, size, size * 0.1f, 0.002f);
            }
        }
    }
    fx_beam(&start, &hit, 0x15, 1, 0x3F2020FF, 0x3F2020FF, 0x3F2020FF, 0x3F2020FF, 0.3f, 1.0f, 0.0f);
    fx_beam(&start, &hit, 0x15, 1, 0x3F2020FF, 0x3F2020FF, 0x3F2020FF, 0x3F2020FF, 0.1f, 1.0f, 0.0f);
}
/* localdecomp:end func_L30_00348C30 */

/* localdecomp:start func_L30_00348EE0 */
__asm__(".extern D_001DF71C, 16");
extern u8 *vidcomic_boss_moby_array_base;
extern s32 vidcomic_turret_boss_attack_frames[] __attribute__((section(".sdata")));
__asm__(".extern D_L30_001DD1F0_00348EE0, 8");
extern f32 D_L30_001DD368;
__asm__(".extern D_L30_001DD368, 4");
extern f32 D_L30_001DD36C;
__asm__(".extern D_L30_001DD36C, 4");
extern u8 zero_vector;
extern s32 timer_tick(void *);
extern f32 vidcomic_turret_boss_attack_progress(void *, s32);
extern f32 lerp(f32, f32, f32);
extern void func_L30_00321070(void *arg0, f32 fparg0);
extern void vidcomic_turret_boss_drop_bomber(void *a, s32 unused, void *c);

/* Runs the boss's two bomber droppers while their attacks are timed: moves a value in each
   dropper's pvars with the attack's progress and drops up to two bombers from each over its
   length. */
void vidcomic_turret_boss_update_droppers(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 duration = vidcomic_turret_boss_attack_frames[moby[0x20] - 3];
    u8 *dropper;

    if (!timer_tick(pvars + 0xF0)) {
        dropper = vidcomic_boss_moby_array_base;
        dropper += *(s32 *)(pvars + 0xE4) << 8;
        func_L30_00321070(dropper, lerp(D_L30_001DD36C, D_L30_001DD368, vidcomic_turret_boss_attack_progress(moby, 3)));
        if ((f32)*(s32 *)(pvars + 0xE8) < (1.0f - (f32)*(s32 *)(pvars + 0xF0) / (f32)duration) * 2) {
            *(s32 *)(pvars + 0xE8) += 1;
            vidcomic_turret_boss_drop_bomber(moby, (s32)&zero_vector, (void *)3);
        }
    } else {
        *(s32 *)(pvars + 0xE8) = 0;
    }
    if (!timer_tick(pvars + 0x100)) {
        dropper = vidcomic_boss_moby_array_base;
        dropper += *(s32 *)(pvars + 0xF4) << 8;
        func_L30_00321070(dropper, lerp(D_L30_001DD36C, D_L30_001DD368, vidcomic_turret_boss_attack_progress(moby, 4)));
        if ((f32)*(s32 *)(pvars + 0xF8) < (1.0f - (f32)*(s32 *)(pvars + 0x100) / (f32)duration) * 2) {
            *(s32 *)(pvars + 0xF8) += 1;
            vidcomic_turret_boss_drop_bomber(moby, (s32)&zero_vector, (void *)4);
        }
    } else {
        *(s32 *)(pvars + 0xF8) = 0;
    }
}
/* localdecomp:end func_L30_00348EE0 */

/* localdecomp:start func_L30_00349098 */
extern u8 hero_position[];
extern f32 vidcomic_turret_boss_head_spring_gain;
__asm__(".extern D_L30_001DD2E4, 4");
extern f32 vidcomic_turret_boss_head_spring_damping;
__asm__(".extern D_L30_001DD2E8, 4");
extern f32 vidcomic_turret_boss_beam_sweep_margin;
__asm__(".extern D_L30_001DD2EC, 4");
extern f32 vidcomic_turret_boss_beam_sweep_angle;
__asm__(".extern D_L30_001DD304, 4");
extern s32 timer_tick(void *);
extern void vidcomic_turret_boss_aim_at(u8 *a0, void *a1);
extern void vidcomic_turret_boss_part_position(void *, void *, float *);
extern f32 vidcomic_turret_boss_attack_progress(void *, s32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void func_L01_004DB8A8(s32 a0);
extern void joint_layer_drive(f32, f32, void *, void *, s32);

/* Steers the boss's head. While no timer runs it is level; otherwise, by kind, it aims at the
   hero (1), at the part in the first attack slot (2) or sweeps across below itself (4). It then
   drives the joint that turns it. */
void vidcomic_turret_boss_steer_head(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 target[4];
    f32 sweep_target[4];
    f32 progress;
    f32 offset;
    s32 beam_on;

    if (timer_tick(pvars + 0xD0)) {
        *(f32 *)(pvars + 0x64) = 0.0f;
        *(f32 *)(pvars + 0x68) = 0.0f;
    } else {
        switch (*(s32 *)(pvars + 0xCC)) {
        case 1:
            vidcomic_turret_boss_aim_at(moby, hero_position);
            break;
        case 2:
            vidcomic_turret_boss_part_position(moby, *(void **)(pvars + 0x9C), target);
            vidcomic_turret_boss_aim_at(moby, target);
            break;
        case 4:
            progress = vidcomic_turret_boss_attack_progress(moby, 0);
            beam_on = 0;
            vidcomic_turret_boss_part_position(moby, 0, sweep_target);
            if (*(s32 *)(pvars + 0xC0) == 0) {
                progress = 1.0f - progress;
            }
            if (progress < vidcomic_turret_boss_beam_sweep_margin) {
                progress = 0.0f;
            } else if (1.0f - vidcomic_turret_boss_beam_sweep_margin < progress) {
                progress = 1.0f;
            } else {
                beam_on = 1;
                progress = (progress - vidcomic_turret_boss_beam_sweep_margin) / (1.0f - (vidcomic_turret_boss_beam_sweep_margin + vidcomic_turret_boss_beam_sweep_margin));
            }
            offset = progress - 0.5f;
            sweep_target[0] += fast_cos(vidcomic_turret_boss_beam_sweep_angle * offset + 4.712389f);
            sweep_target[2] += fast_sin(vidcomic_turret_boss_beam_sweep_angle * offset + 4.712389f);
            vidcomic_turret_boss_aim_at(moby, sweep_target);
            if (beam_on) {
                func_L01_004DB8A8((s32)moby);
            }
            break;
        case 3:
        case 5:
        case 6:
            break;
        }
    }
    joint_layer_drive(vidcomic_turret_boss_head_spring_gain, vidcomic_turret_boss_head_spring_damping, moby, pvars, 3);
}
/* localdecomp:end func_L30_00349098 */
