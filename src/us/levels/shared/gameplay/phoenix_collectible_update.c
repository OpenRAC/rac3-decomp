#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/hero.h"
#include "structs/shared_gameplay_records.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"
#include "structs/globals_ui.h"

/*
 * NTSC-U version of `phoenix_collectible_update`, a Phoenix state handler: its C with NTSC's 60 Hz
 * values (25.0f -> 30.0f, 417 -> 500, and five turn rates five-sixths of PAL's). Compiled after
 * its class's functions (config/us/joins.txt).
 */

/* localdecomp:start func_L03_003BEFE8 */
#include "vu0.h"

extern struct Hero hero_us;
extern s32 D_001D545C_sda;
__asm__(".extern D_001D545C_sda, 4");
extern f32 phoenix_collectible_pickup_radius_us;
__asm__(".extern D_L03_001DEC60, 4");
extern s32 phoenix_collectible_pickup_active_us;
__asm__(".extern D_L03_001DF35C, 4");
extern u8 phoenix_collectible_taken_flag_us[];
__asm__(".extern D_00142791, 16");
extern f32 coll_hit_point_starship_phoenix_us[];
__asm__(".extern D_L03_001E92A0, 16");
extern s32 D_L03_001DF738;
__asm__(".extern D_L03_001DF738, 16");
extern u8 hero_position_us[];
#include "structs/phoenix_class.h"
extern u16 help_slots_us[];

extern s32 coll_line_us(void *, void *, s32, void *, void *);
extern f32 rand_angle_us(void);
extern void moby_set_state(void *, s32, s32);
extern f32 vec_distance_us(void *, void *);
extern void phoenix_collectible_pickup_start_us();
extern f32 angle_add_us(f32, f32);
extern void phoenix_collectible_glow_draw_us();
extern void moby_bob(void *, void *, void *, f32, f32, f32);
extern void stream_voice_play_preloaded_us(void);
extern void phoenix_collectible_pickup_camera();
extern s32 fe_func_00382468(s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void hero_anim_set(s32, s32, f32);
extern s32 fe_func_0038CAD0(void *);
extern void hero_teleport(void *, void *, s32, s32);
extern void camera_end_current(s32, s32);
extern void moby_play_sound_us(s32, s32, void *);
extern void phoenix_collectible_b1_sparkle_burst_us(void *, s32);
extern void message_show(s32, s32, s32);
extern void objectives_refresh_all_us(void);
extern s32 autosave_request_us(s32, s32);
extern void help_show(s32, s32);
extern void moby_sounds_stop(void *, s32);
extern void moby_remove_us(void *);


/* Updates one of a set of spinning, bobbing collectibles that are also put on show on the
   Starship Phoenix (level 3), probably trophies; `phoenix_collectible_taken_flag` records that
   this one was taken. In a level it starts the pickup (`phoenix_collectible_pickup_start`) when
   the hero is near, then holds itself to the hero, shows message 0x12A8 and deletes itself; on
   the Phoenix it only appears once taken. */
void phoenix_collectible_update_us(struct Moby *o) {
    struct PhoenixCollectibleVars *st;
    struct HelpSlots *sv;
    vu0_v4 v0;
    vu0_v4 v10;
    s32 i;
    s32 one;

    st = o->pvar;
    if (st != 0) {
        if (D_001D545C_sda != 3) {
            if (o->state == 0) {
                if (phoenix_collectible_taken_flag_us[0] != 0) {
                    goto kill;
                }
                st->position = o->position;
                st->position.w = o->rotation.z;
                v0 = o->position;
                v10 = o->position;
                v10.z += 1.0f;
                v0.z -= 1.0f;
                if (coll_line_us(&v10, &v0, 2, o, 0) != 0) {
                    o->position.z = coll_hit_point_starship_phoenix_us[2] + 1.5f;
                }
                o->rotation.x = rand_angle_us();
                o->rotation.y = rand_angle_us();
                o->rotation.z = rand_angle_us();
                o->rotation.w = rand_angle_us();
                st->position_z = o->position.z;
                moby_set_state(o, 1, -1);
            } else if (o->state == 1) {
                if (vec_distance_us(hero_position_us, &o->position) <= phoenix_collectible_pickup_radius_us) {
                    phoenix_collectible_pickup_start_us(o);
                }
            }
            if (o->state == 1) {
                o->rotation.x = angle_add_us(o->rotation.x, DEG_TO_RAD(120.0f) * NTSC_FRAME_TIME);
                o->rotation.y = angle_add_us(o->rotation.y, DEG_TO_RAD(40.0f) * NTSC_FRAME_TIME);
                o->rotation.z = angle_add_us(o->rotation.z, DEG_TO_RAD(20.0f) * NTSC_FRAME_TIME);
                o->rotation.w = angle_add_us(o->rotation.w, DEG_TO_RAD(90.0f) * NTSC_FRAME_TIME);
                phoenix_collectible_glow_draw_us(o);
                moby_bob(o, st, st->offset, 0.25f, DEG_TO_RAD(80.0f) * NTSC_FRAME_TIME, st->position_z);
                o->state_time = 0;
            } else if (o->state == 2) {
                if (sound_stream_state_us.unk_76 == 0 && sound_stream_state_us.unk_9E == 3 && sound_stream_state_us.unk_98 < 0x1B58) {
                    stream_voice_play_preloaded_us();
                }
                one = 1;
                D_L03_001DF738 = one;
                hero_us.invulnerable_frames = 3;
                phoenix_collectible_pickup_camera(o);
                o->position = hero_us.pos;
                o->rotation = hero_us.rot;
                if (o->prev_seq == one) {
                    if (fe_func_00382468(10) == 0) {
                        phoenix_collectible_glow_draw_us(o);
                    }
                    if (o->anim_flags & 2) {
                        if (o->cur_seq != 0) {
                            moby_anim_blend_us(o, 0, 0, 0);
                        }
                        o->in_view = 0;
                        o->mode_flags |= 1;
                        for (i = 3; i >= 0; i--) {
                            phoenix_collectible_glow_draw_us(o);
                        }
                    }
                }
                if (hero_us.anim_flags & 2) {
                    hero_anim_set(0, 0, 30.0f);
                }
                if (o->prev_seq == 0) {
                    if (fe_func_0038CAD0(&st->timer) != 0) {
                        phoenix_collectible_pickup_active_us = 0;
                        hero_teleport(&hero_us.pos, &hero_us.rot, 0, 0);
                        camera_end_current(0, 0);
                        moby_play_sound_us(0, 0, o);
                        phoenix_collectible_b1_sparkle_burst_us(&o->position, 10);
                        message_show(0x12A8, 500, 0);
                        phoenix_collectible_taken_flag_us[0] = 1;
                        objectives_refresh_all_us();
                        autosave_request_us(0, -1);
                        sv = (struct HelpSlots *)help_slots_us;
                        if (((PhoenixCollectibleUpdateHelpEntries *)sv)->unk_C540 == 0) {
                            help_show(0x1070, 0xDF);
                        }
                        o->collision = 0;
                        o->mode_flags = (o->mode_flags | 0x41) & 0xEFFF;
                        moby_sounds_stop(o, 1);
                    kill:
                        moby_remove_us(o);
                    }
                }
            }
        } else if (o->state == 0) {
            o->state = 1;
            if (phoenix_collectible_taken_flag_us[0] == 0) {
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
/* localdecomp:end func_L03_003BEFE8 */
