#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"

typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    /* 0x00 */ s32 pad[0x14 / 4];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
} S_003C5760;
typedef struct {
    /* 0x00 */ u8 pad[0x42];
    /* 0x42 */ u8 unk_42;
    /* 0x43 */ u8 pad43[0x25];
    /* 0x68 */ S_003C5760 *unk_68;
} O_003C5760;

/*
 * NTSC-U version of `phoenix_collectible_b6_update` in
 * src/levels/shared/gameplay/phoenix_collectible_b6_update.c, class 0x1D53.
 * `sound_stream_state_us` is declared by the original initializer context (config/us/joins.txt).
 */
/* localdecomp:start func_L03_003C3B00 */
extern void phoenix_collectible_b6_pickup_start_us();
extern void phoenix_collectible_b6_camera_move(O_003C5760 *);
extern s32 moby_play_sound_us(s32, s32, void *);
extern s32 D_001D545C_sda;
extern f32 phoenix_collectible_b6_pickup_radius_us;
__asm__(".extern D_L03_001DEDF0, 4");
extern s32 phoenix_collectible_pickup_active_us;
extern s32 D_L03_001DF738;
__asm__(".extern D_L03_001DF738, 16");
extern f32 coll_hit_point_z_starship_phoenix_us[];
extern u8 story_flag_b6_us[];
extern u8 hero_position_us[];
extern struct Hero hero_us;
extern u16 help_slots_us[];
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern f32 rand_angle_us(void);
extern void moby_set_state(void *, s32, s32);
extern f32 vec_distance_us(void *, void *);
extern f32 angle_add_us(f32, f32);
extern void phoenix_collectible_b6_glow_draw_us(void *);
extern void moby_bob(void *, void *, void *, f32, f32, f32);
extern void stream_voice_play_preloaded_us(void);
extern s32 rand_below_us(s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void hero_anim_set(s32, s32, f32);
extern s32 timer_tick_us(void *);
extern void hero_teleport(void *, void *, s32, s32);
extern void camera_end_current(s32, s32);
extern void phoenix_collectible_b6_sparkle_burst_us(void *, s32);
extern void message_show(s32, s32, s32);
extern s32 objectives_refresh_all_us(void);
extern s32 autosave_request_us(s32, s32);
extern void help_show(s32, s32);
extern void moby_sounds_stop(void *, s32);
extern void moby_remove_us(void *);

typedef struct {
    /* 0x000 */ u8 pad_00[0x1DC];
    /* 0x1DC */ s16 unk_1DC;
} PhoenixCollectibleB6Update2Data;

typedef struct {
    /* 0x000 */ u8 pad_00[0xC08];
    /* 0xC08 */ s32 unk_C08;
} PhoenixCollectibleB6Update2DataView;

typedef struct {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ vu0_q unk_20;
} PhoenixCollectibleB6Update2DataView2View;

typedef struct {
    /* 0x00 */ u8 pad_00[0x80];
    /* 0x80 */ vu0_q unk_80;
    /* 0x90 */ vu0_q unk_90;
} PhoenixCollectibleB6Update2DataView2;





/* Updates one of a set of spinning, bobbing collectibles that are also put on show on the
   Starship Phoenix (level 3), probably trophies; `story_flag_b6` records that this one was taken.
   In a level it starts the pickup (`phoenix_collectible_b6_pickup_start`) when the hero is near,
   then holds itself to the hero, shows message 0x12AD and deletes itself; on the Phoenix it only
   appears once taken. */
void phoenix_collectible_b6_update_us(u8 *self) {
    u8 *s3 = ((struct Moby *)self)->pvar;
    u128_t tt[2];
    s32 i;
    u16 fl;

    if (s3 == 0) {
        return;
    }
    if (D_001D545C_sda != 3) {
        if (self[0x20] == 0) {
            if (story_flag_b6_us[0] != 0) {
                moby_remove_us(self);
                return;
            }
            ((PhoenixCollectibleB6Update2DataView2View *)s3)->unk_20 = *(u128_t *)&((struct Moby *)self)->position;
            ((struct PhoenixCollectibleB6Record7 *)s3)->rotation_z = ((struct Moby *)self)->rotation.z;
            tt[0] = *(u128_t *)&((struct Moby *)self)->position;
            tt[1] = tt[0];
            ((f32 *)&tt[1])[2] = ((f32 *)&tt[1])[2] + 1.0f;
            ((f32 *)&tt[0])[2] = ((f32 *)&tt[0])[2] - 1.0f;
            if (coll_line_us(&tt[1], &tt[0], 2, self, 0) != 0) {
                ((struct Moby *)self)->position.z = coll_hit_point_z_starship_phoenix_us[0] + 0.5f;
            }
            ((struct Moby *)self)->rotation.x = rand_angle_us();
            ((struct Moby *)self)->rotation.y = rand_angle_us();
            ((struct Moby *)self)->rotation.z = rand_angle_us();
            ((struct Moby *)self)->rotation.w = rand_angle_us();
            ((struct PhoenixCollectibleB6Record7 *)s3)->position_z = ((struct Moby *)self)->position.z;
            moby_set_state(self, 1, -1);
        } else if (self[0x20] == 1) {
            if (vec_distance_us(hero_position_us, self + 0x10) <= phoenix_collectible_b6_pickup_radius_us) {
                phoenix_collectible_b6_pickup_start_us(self);
            }
        }
        if (self[0x20] == 1) {
            ((struct Moby *)self)->rotation.x = angle_add_us(((struct Moby *)self)->rotation.x, DEG_TO_RAD(120.0f) * NTSC_FRAME_TIME);
            ((struct Moby *)self)->rotation.y = angle_add_us(((struct Moby *)self)->rotation.y, DEG_TO_RAD(40.0f) * NTSC_FRAME_TIME);
            ((struct Moby *)self)->rotation.z = angle_add_us(((struct Moby *)self)->rotation.z, DEG_TO_RAD(20.0f) * NTSC_FRAME_TIME);
            ((struct Moby *)self)->rotation.w = angle_add_us(((struct Moby *)self)->rotation.w, DEG_TO_RAD(90.0f) * NTSC_FRAME_TIME);
            phoenix_collectible_b6_glow_draw_us(self);
            moby_bob(self, s3, s3 + 4, 0.25f, DEG_TO_RAD(80.0f) * NTSC_FRAME_TIME, ((struct PhoenixCollectibleB6Record7 *)s3)->position_z);
            ((struct Moby *)self)->state_time = 0;
        } else if (self[0x20] == 2) {
            struct PhoenixCollectibleB6Record *a = (u8 *)&sound_stream_state_us;
            PhoenixCollectibleB6Update2DataView2 *h1;
            u8 *h2;
            if (a->unk_76 == 0) {
                if (a->unk_9E == 3 && a->sound_id < 0x1B58) {
                    stream_voice_play_preloaded_us();
                }
            }
            D_L03_001DF738 = 1;
            h1 = (u8 *)&hero_us;
            ((PhoenixCollectibleB6Update2Data *)h1)->unk_1DC = 3;
            phoenix_collectible_b6_camera_move((O_003C5760 *)self);
            *(u128_t *)&((struct Moby *)self)->position = h1->unk_80;
            *(u128_t *)&((struct Moby *)self)->rotation = h1->unk_90;
            if (self[0x42] == 1) {
                if (rand_below_us(10) == 0) {
                    phoenix_collectible_b6_glow_draw_us(self);
                }
                if (self[0x60] & 2) {
                    if (self[0x43] != 0) {
                        moby_anim_blend_us(self, 0, 0, 0);
                    }
                    self[0x31] = 0;
                    ((struct Moby *)self)->mode_flags |= 1;
                    for (i = 3; i >= 0; i--) {
                        phoenix_collectible_b6_glow_draw_us(self);
                    }
                }
            }
            h2 = (u8 *)&hero_us;
            if (((PhoenixCollectibleB6Update2DataView *)h2)->unk_C08 & 2) {
                hero_anim_set(0, 0, 30.0f);
            }
            if (self[0x42] == 0) {
                if (timer_tick_us(s3 + 0x7C) != 0) {
                    phoenix_collectible_pickup_active_us = 0;
                    hero_teleport(h2 + 0x80, h2 + 0x90, 0, 0);
                    camera_end_current(0, 0);
                    moby_play_sound_us(0, 0, self);
                    phoenix_collectible_b6_sparkle_burst_us(self + 0x10, 10);
                    message_show(0x12AD, 0x1F4, 0);
                    story_flag_b6_us[0] = 1;
                    objectives_refresh_all_us();
                    autosave_request_us(0, -1);
                    if (help_slots_us[(0x8000 + 0x4540) / 2] == 0) {
                        help_show(0x1070, 0xDF);
                    }
                    ((struct Moby *)self)->collision = 0;
                    ((struct Moby *)self)->mode_flags = (((struct Moby *)self)->mode_flags | 0x41) & 0xEFFF;
                    moby_sounds_stop(self, 1);
                    moby_remove_us(self);
                }
            }
        }
    } else {
        if (self[0x20] == 0) {
        self[0x20] = 1;
        if (story_flag_b6_us[0] == 0) {
            ((struct Moby *)self)->mode_flags = (((struct Moby *)self)->mode_flags | 0x41) & 0xEFFF;
            ((struct Moby *)self)->collision = 0;
            moby_sounds_stop(self, 1);
        } else {
            struct PhoenixCollectibleB6Record2 *o;
            ((struct Moby *)self)->rotation.y = angle_add_us(((struct Moby *)self)->rotation.y, 1.5707964f);
            ((struct Moby *)self)->position.z = ((struct Moby *)self)->position.z + 0.35f;
            fl = ((struct Moby *)self)->mode_flags & 0xFFBE;
            o = ((struct Moby *)self)->pclass;
            ((struct Moby *)self)->mode_flags = fl;
            ((struct Moby *)self)->mode_flags = fl | (o->mode_flags & 0x1000);
            ((struct Moby *)self)->collision = o->collision;
        }
        }
    }
}
/* localdecomp:end func_L03_003C3B00 */
