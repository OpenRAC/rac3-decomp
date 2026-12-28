#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/hero.h"
#include "structs/shared_gameplay_records.h"
#include "vu0.h"
#include "structs/phoenix_class.h"
#include "structs/moby.h"
#include "structs/globals_ui.h"


/*
 * NTSC-U version of `glow_collectible_florana_update` in
 * src/levels/shared/gameplay/sparkle_burst_spawn.c: the class 0x1D4D update.
 */
/* localdecomp:start func_L02_003B3118 */

extern struct Hero hero_us;
extern s32 D_001D545C_sda;
__asm__(".extern D_001D545C_sda, 4");
extern f32 glow_collectible_trigger_distance_us;
__asm__(".extern D_L02_001DDF50, 4");
extern s32 titanium_bolt_sequence_active_us;
__asm__(".extern D_L02_001DE35C, 4");
extern u8 glow_collectible_florana_taken_us[];
__asm__(".extern D_00142790, 16");
extern f32 coll_hit_point_florana_us[];
__asm__(".extern D_L02_001E80E0, 16");
extern s32 D_L02_001DE738;
__asm__(".extern D_L02_001DE738, 16");
extern u8 hero_position_us[];
extern u16 help_slots_us[];

extern s32 coll_line_us(void *, void *, s32, void *, void *);
extern f32 rand_angle_us(void);
extern void moby_set_state(void *, s32, s32);
extern f32 vec_distance_us(void *, void *);
extern void glow_collectible_florana_sequence_start_us();
extern f32 angle_add_us(f32, f32);
extern void glow_collectible_florana_draw_us();
extern void moby_bob(void *, void *, void *, f32, f32, f32);
extern void stream_voice_play_preloaded_us(void);
extern void glow_collectible_florana_sequence_camera(struct Moby *);
extern s32 rand_below_us(s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void hero_anim_set(s32, s32, f32);
extern s32 timer_tick_us(void *);
extern void hero_teleport(void *, void *, s32, s32);
extern void camera_end_current(s32, s32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void phoenix_collectible_b1_sparkle_burst_2_us(f32 *, s32);
extern void message_show(s32, s32, s32);
extern s32 objectives_refresh_all_us(void);
extern s32 autosave_request_us(s32, s32);
extern void help_show(s32, s32);
extern void moby_sounds_stop(void *, s32);
extern void moby_remove_us(void *);

typedef struct {
    /* 0x0000 */ u8 pad_00[0xC540];
    /* 0xC540 */ u16 unk_C540;
} SparkleBurstSpawn3Data;


/* Update of the class 0x1D4D object: on setup drops it to the ground; state 1 spins and glows
   until the hero comes near; state 2 plays the sequence, then hides the object, hands control
   back, shows a message and sets a saved flag. Level 3 uses a simpler path. */
void glow_collectible_florana_update_us(struct Moby *o) {
    struct GlowCollectibleFloranaVars *st;
    struct HelpSlots *sv;
    vu0_v4 v0;
    vu0_v4 v10;
    s32 i;

    st = o->pvar;
    if (st != 0) {
        if (D_001D545C_sda != 3) {
            if (o->state == 0) {
                if (glow_collectible_florana_taken_us[0] != 0) {
                    moby_remove_us(o);
                    return;
                }
                st->position = o->position;
                st->position.w = o->rotation.z;
                v0 = o->position;
                v10 = o->position;
                v10.z += 1.0f;
                v0.z -= 1.0f;
                if (coll_line_us(&v10, &v0, 2, o, 0) != 0) {
                    o->position.z = coll_hit_point_florana_us[2] + 0.5f;
                }
                o->rotation.x = rand_angle_us();
                o->rotation.y = rand_angle_us();
                o->rotation.z = rand_angle_us();
                o->rotation.w = rand_angle_us();
                st->position_z = o->position.z;
                moby_set_state(o, 1, -1);
            } else if (o->state == 1) {
                if (vec_distance_us(hero_position_us, &o->position) <= glow_collectible_trigger_distance_us) {
                    glow_collectible_florana_sequence_start_us(o);
                }
            }
            if (o->state == 1) {
                o->rotation.x = angle_add_us(o->rotation.x, DEG_TO_RAD(120.0f) * NTSC_FRAME_TIME);
                o->rotation.y = angle_add_us(o->rotation.y, DEG_TO_RAD(40.0f) * NTSC_FRAME_TIME);
                o->rotation.z = angle_add_us(o->rotation.z, DEG_TO_RAD(20.0f) * NTSC_FRAME_TIME);
                o->rotation.w = angle_add_us(o->rotation.w, DEG_TO_RAD(90.0f) * NTSC_FRAME_TIME);
                glow_collectible_florana_draw_us(o);
                moby_bob(o, st, st->offset, 0.25f, DEG_TO_RAD(80.0f) * NTSC_FRAME_TIME, st->position_z);
                o->state_time = 0;
            } else if (o->state == 2) {
                if (sound_stream_state_us.unk_76 == 0 && sound_stream_state_us.unk_9E == 3 && sound_stream_state_us.unk_98 < 0x1B58) {
                    stream_voice_play_preloaded_us();
                }
                D_L02_001DE738 = 1;
                hero_us.invulnerable_frames = 3;
                glow_collectible_florana_sequence_camera(o);
                o->position = hero_us.pos;
                o->rotation = hero_us.rot;
                if (o->prev_seq == 1) {
                    if (rand_below_us(10) == 0) {
                        glow_collectible_florana_draw_us(o);
                    }
                    if (o->anim_flags & 2) {
                        if (o->cur_seq != 0) {
                            moby_anim_blend_us(o, 0, 0, 0);
                        }
                        o->in_view = 0;
                        o->mode_flags |= 1;
                        for (i = 3; i >= 0; i--) {
                            glow_collectible_florana_draw_us(o);
                        }
                    }
                }
                if (hero_us.anim_flags & 2) {
                    hero_anim_set(0, 0, 30.0f);
                }
                if (o->prev_seq == 0) {
                    if (timer_tick_us(&st->timer) != 0) {
                        titanium_bolt_sequence_active_us = 0;
                        hero_teleport(&hero_us.pos, &hero_us.rot, 0, 0);
                        camera_end_current(0, 0);
                        moby_play_sound_us(0, 0, o);
                        phoenix_collectible_b1_sparkle_burst_2_us((f32 *)(&o->position), 10);
                        message_show(0x12A7, 500, 0);
                        glow_collectible_florana_taken_us[0] = 1;
                        objectives_refresh_all_us();
                        autosave_request_us(0, -1);
                        sv = (struct HelpSlots *)help_slots_us;
                        if (((SparkleBurstSpawn3Data *)sv)->unk_C540 == 0) {
                            help_show(0x1070, 0xDF);
                        }
                        o->collision = 0;
                        o->mode_flags = (o->mode_flags | 0x41) & 0xEFFF;
                        moby_sounds_stop(o, 1);
                        moby_remove_us(o);
                    }
                }
            }
        } else if (o->state == 0) {
            o->state = 1;
            if (glow_collectible_florana_taken_us[0] == 0) {
                o->collision = 0;
                o->mode_flags = (o->mode_flags | 0x41) & 0xEFFF;
                moby_sounds_stop(o, 1);
            } else {
                o->rotation.y = angle_add_us(o->rotation.y, 1.5707964f);
                o->position.z = o->position.z + 0.35f;
                o->mode_flags &= 0xFFBE;
                o->mode_flags |= o->pclass->mode_flags & 0x1000;
                o->collision = o->pclass->collision;
            }
        }
    }
}
/* localdecomp:end func_L02_003B3118 */
