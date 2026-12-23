#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_08.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_08.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/collectable_sparkle.h"

/* localdecomp:start func_L08_00308978 */
#include "vu0.h"

__asm__(".extern D_L08_001DC4CC, 4");
__asm__(".extern D_L08_001DC4D0, 4");
__asm__(".extern D_L08_001DC4D4, 4");
__asm__(".extern D_L08_001DC4D8, 4");
__asm__(".extern D_L08_001DC4DC, 4");
__asm__(".extern D_L08_001DC4E0, 4");
__asm__(".extern D_L08_001DC4E4, 4");
__asm__(".extern D_L08_001DC4E8, 4");
__asm__(".extern D_L08_001DC4EC, 4");
__asm__(".extern D_L08_001DC4F0, 4");
__asm__(".extern D_L08_001DC4F4, 4");
__asm__(".extern D_L08_001DC4F8, 4");
__asm__(".extern D_L08_001DC4FC, 4");
extern f32 sewer_crystal_spark_speed_min;
extern f32 sewer_crystal_spark_speed_max;
extern f32 sewer_crystal_scatter_speed_min;
extern f32 sewer_crystal_scatter_speed_max;
extern s32 sewer_crystal_spark_life;
extern s32 sewer_crystal_spark_color;
extern s32 sewer_crystal_scatter_color;
extern f32 sewer_crystal_spark_size;
extern f32 sewer_crystal_scatter_size;
extern s32 sewer_crystal_glow_color_from;
extern s32 sewer_crystal_glow_color_to;
extern s32 sewer_crystal_glow_blend_flag;
extern s32 sewer_crystal_glow_texture;
extern s32 frame_counter;
extern vu0_v4 D_L08_001E1CC0;

extern s32 rand_below(s32);
extern void vec_random_direction_length(void *, f32, f32);
extern void particle_spawn_drift(void *, void *, s32, f32, s32, s32, s32, s32, s32);
extern void particle_spawn_still(void *, s32, s32, s32, s32, s32, s32, s32, f32);
extern void vec_set_length(void *, void *, f32);
extern s32 colour_lerp(s32, s32, f32);

/* Sparkle effect of a collectable moby: sometimes throws a few drifting particles and draws four
   pulsing glows in a line beside it. */
void collectable_sparkle(u8 *moby) {
    vu0_v4 pos, velocity, v20, glow_pos, glow_step;
    s32 i, j;
    s32 c;
    f32 q;

    *(vu0_q *)&pos = *(vu0_q *)(moby + 0x10);
    if (rand_below(4) == 0) {
        vec_random_direction_length(&velocity, sewer_crystal_spark_speed_min * 0.020000001f, sewer_crystal_spark_speed_max * 0.020000001f);
        i = 2;
        particle_spawn_drift(&pos, &velocity, sewer_crystal_spark_color, sewer_crystal_spark_size, sewer_crystal_spark_life, rand_below(0xFF) & 0xFF, 0, 0x40, 0);
        do {
            vec_random_direction_length(&v20, sewer_crystal_scatter_speed_min * 0.020000001f, sewer_crystal_scatter_speed_max * 0.020000001f);
            vec_add_ab(&velocity, &velocity, &v20);
            particle_spawn_drift(&pos, &velocity, sewer_crystal_scatter_color, sewer_crystal_scatter_size, sewer_crystal_spark_life, rand_below(0xFF) & 0xFF, 0, 0x40, 0);
        } while (--i >= 0);
    }
    vec_sub_ba(&glow_pos, &D_L08_001E1CC0, &pos);
    vec_set_length(&glow_pos, &glow_pos, -0.3f);
    vec_set_length(&glow_step, &glow_pos, 0.1f);
    vec_add_ab(&glow_pos, &glow_pos, &pos);
    for (j = 0; j < 4; j++) {
        s32 x = (frame_counter + j * 20) & 0xFF;
        s32 r = colour_lerp(sewer_crystal_glow_color_from, sewer_crystal_glow_color_to, fabs_asm(0.5f - (f32)(212 - (x * 5 + 2) / 6) / 212.0f));
        c = *(u8 *)&frame_counter;
        if (j & 2) c = c << 1;
        if (j & 1) c = 255 - c;
        particle_spawn_still(&glow_pos, r, c & 0xFF, sewer_crystal_glow_texture, sewer_crystal_glow_blend_flag, 2, 0,
                          0, ((f32)j + 3.0f) * (*(f32 *)(moby + 0x2C) / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24)));
        vec_add_ab(&glow_pos, &glow_pos, &glow_step);
    }
}
/* localdecomp:end func_L08_00308978 */

/* localdecomp:start func_L08_00308C30 */
#include "vu0.h"
typedef vu0_v4 V_00308C30;
typedef struct { f32 scale; u8 *source; } SewerCrystalVars;
__asm__(".extern D_L08_001DC4B4, 4");
__asm__(".extern D_L08_001DC4B8, 4");
__asm__(".extern D_L08_001DC4BC, 4");
__asm__(".extern D_L08_001DC4C0, 4");
__asm__(".extern D_L08_001DC4C4, 4");
__asm__(".extern D_L08_001DC4C8, 4");
extern f32 sewer_crystal_attract_range, sewer_crystal_fly_speed, sewer_crystal_fly_speed_state_49, sewer_crystal_scale_ease, sewer_crystal_start_scale, sewer_crystal_shrink_rate;
typedef struct { u8 p0[0x25C4]; s32 f25C4; u8 p1[4]; s32 f25CC; } SewerCrystalHeroView;
typedef struct { u8 p0[0x42]; u16 f42; } G_00308C30;
extern u8 D_L08_001DF080[] __attribute__((section(".sdata")));
typedef struct { u8 p0[0x464]; u8 a[1]; } CheckpointTakenMobys;
extern CheckpointTakenMobys checkpoint_live_record, checkpoint_saved_record;
extern SewerCrystalHeroView hero;
extern G_00308C30 player_bolts;
__asm__(".extern D_001A4BE0, 16");
__asm__(".extern D_00142660, 16");
extern u8 hero_position[], hero_beam_target_block[], progress_flags[], moby_kill_counts[];
extern s32 level_current_sda, level_current;
__asm__(".extern D_001D545C, 16");
__asm__(".extern D_001D545C_sda, 4");
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern f32 vec_distance_xy(void *, void *);
extern f32 vec_length_xy(void *);
extern void clamp_vector_length(void *, void *, f32);
extern void moby_play_sound(s32, s32, void *);
extern void message_show(s32, s32, s32);
extern void moby_remove(void *);
/* Update of a collectable: waits until the hero comes near, then flies to the hero, shrinking.
   On arrival it plays a sound, adds to a counter, shows message 0xD99, records its source moby
   as collected and removes itself. */
void collectable_update(u8 *moby) {
    SewerCrystalVars *vars = *(SewerCrystalVars **)(moby+0x68);
    ++*(u16 *)(moby+0x96);
    switch (moby[0x20]) {
    case 0:
        moby_set_state(moby,1,-1);
        if (moby[0x43]) moby_anim_blend(moby,0,0,0);
        break;
    case 1:
        if (vec_distance_xy(moby+0x10,hero_position) < sewer_crystal_attract_range) {
            vars->scale = sewer_crystal_start_scale;
            *(f32 *)(moby+0x48) = sewer_crystal_start_scale * 2.0f;
            moby_set_state(moby,2,-1);
        }
        if (moby[0x31]) collectable_sparkle(moby);
        break;
    case 2: {
        V_00308C30 to_hero;
        f32 distance, speed, threshold=0.12f;
        vars->scale += (1.0f-vars->scale)*sewer_crystal_scale_ease;
        *(f32 *)(moby+0x48)=vars->scale*2.0f;
        vec_sub_ba(&to_hero, hero_beam_target_block, moby+0x10);
        to_hero.z+=0.6f;
        distance=vec_length_xy(&to_hero);
        if (*(u16 *)(moby+0x96)<150) {
            if (*(s32 *)(hero_beam_target_block+0x24F4)!=49) speed=sewer_crystal_fly_speed*0.020000001f*vars->scale;
            else { speed=sewer_crystal_fly_speed_state_49*0.020000001f*vars->scale; threshold=0.8f; }
        } else speed=vars->scale*2.4f;
        clamp_vector_length(&to_hero,&to_hero,speed);
        vec_add_ab(moby+0x10, moby+0x10, &to_hero);
        if (*(f32 *)(moby+0x2C)>0.1f || distance<threshold || distance<speed) {
            *(f32 *)(moby+0x2C)-=sewer_crystal_shrink_rate*1.2f**(f32 *)(*(u8 **)(moby+0x24)+0x24);
        }
        if ((distance<speed && *(f32 *)(moby+0x2C)<*(f32 *)(*(u8 **)(moby+0x24)+0x24)*0.01f) || hero.f25CC==20 || hero.f25CC==25 || hero.f25C4==57 || hero.f25C4==116) {
            u8 *obj, *obj2;
            moby_play_sound(1,0,moby);
            ++player_bolts.f42;
            message_show(0xD99,-1,0);
            obj=vars->source;
            if (obj) {
                u16 idx;
                u8 *q;
                checkpoint_live_record.a[*(s16 *)(obj+0xB2)]=obj[0xB0]+2;
                obj2=vars->source;
                if (obj2[0xB0]==255 || (!(D_L08_001DF080[obj2[0xB0]]&0x80) && (progress_flags[obj2[0xB0]+level_current*16]&0x80))) {
                    checkpoint_saved_record.a[*(s16 *)(obj2+0xB2)]=obj2[0xB0]+2;
                }
                idx=*(u16 *)(vars->source+0xB2);
                if (idx&1) {
                    q=&moby_kill_counts[((s16)idx>>1)+level_current_sda*1024];
                    if (((*q>>4)&7)!=7) *q+=16;
                } else {
                    q=&moby_kill_counts[((s16)idx>>1)+level_current_sda*1024];
                    if ((*q&7)!=7) ++*q;
                }
            }
            moby_remove(moby);
        } else collectable_sparkle(moby);
        break;
    }
    }
}
/* localdecomp:end func_L08_00308C30 */
