#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/phoenix_collectible_update.h"
#include "pvars/shared_gameplay.h"
#include "structs/hero.h"
#include "structs/shared_gameplay_records.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"
#include "structs/globals_ui.h"

/* localdecomp:start func_L03_003C0DD8 */
#include "vu0.h"

extern struct Hero hero;
extern s32 level_current_holostar;
__asm__(".extern D_001D545C_sda, 4");
extern f32 phoenix_collectible_pickup_radius;
__asm__(".extern D_L03_001DEC20, 4");
extern s32 phoenix_collectible_pickup_active;
__asm__(".extern D_L03_001DF2DC, 4");
extern u8 phoenix_collectible_taken_flag[];
__asm__(".extern D_00142791, 16");
extern f32 coll_hit_point_starship_phoenix[];
__asm__(".extern D_L03_001E9220, 16");
extern s32 D_L03_001DF6B8;
__asm__(".extern D_L03_001DF6B8, 16");
extern u8 hero_position[];
#include "structs/phoenix_class.h"
extern u16 help_slots[];

extern s32 coll_line(void *, void *, s32, void *, void *);
extern f32 rand_angle(void);
extern void moby_set_state(void *, s32, s32);
extern f32 vec_distance(void *, void *);
extern void phoenix_collectible_pickup_start();
extern f32 angle_add(f32, f32);
extern void phoenix_collectible_glow_draw();
extern void moby_bob(void *, void *, void *, f32, f32, f32);
extern void stream_voice_play_preloaded(void);
extern void phoenix_collectible_pickup_camera();
extern s32 rand_below(s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void hero_anim_set(s32, s32, f32);
extern s32 timer_tick(void *);
extern void hero_teleport(void *, void *, s32, s32);
extern void camera_end_current(s32, s32);
extern void moby_play_sound(s32, s32, void *);
extern void phoenix_collectible_b1_sparkle_burst(void *, s32);
extern void message_show(s32, s32, s32);
extern void objectives_refresh_all(void);
extern s32 autosave_request(s32, s32);
extern void help_show(s32, s32);
extern void moby_sounds_stop(void *, s32);
extern void moby_remove(void *);


/* Updates one of a set of spinning, bobbing collectibles that are also put on show on the
   Starship Phoenix (level 3), probably trophies; `phoenix_collectible_taken_flag` records that this one was taken. In
   a level it starts the pickup (`phoenix_collectible_pickup_start`) when the hero is near, then holds itself to
   the hero, shows message 0x12A8 and deletes itself; on the Phoenix it only appears once taken. */
void phoenix_collectible_update(struct Moby *moby) {
    struct PhoenixCollectibleVars *pvars;
    struct HelpSlots *help_entries;
    vu0_v4 probe_bottom;
    vu0_v4 probe_top;
    s32 i;
    s32 one;

    pvars = moby->pvar;
    if (pvars != 0) {
        if (level_current_holostar != 3) {
            if (moby->state == 0) {
                if (phoenix_collectible_taken_flag[0] != 0) {
                    goto kill;
                }
                pvars->position = moby->position;
                pvars->position.w = moby->rotation.z;
                probe_bottom = moby->position;
                probe_top = moby->position;
                probe_top.z += 1.0f;
                probe_bottom.z -= 1.0f;
                if (coll_line(&probe_top, &probe_bottom, 2, moby, 0) != 0) {
                    moby->position.z = coll_hit_point_starship_phoenix[2] + 1.5f;
                }
                moby->rotation.x = rand_angle();
                moby->rotation.y = rand_angle();
                moby->rotation.z = rand_angle();
                moby->rotation.w = rand_angle();
                pvars->position_z = moby->position.z;
                moby_set_state(moby, 1, -1);
            } else if (moby->state == 1) {
                if (vec_distance(hero_position, &moby->position) <= phoenix_collectible_pickup_radius) {
                    phoenix_collectible_pickup_start(moby);
                }
            }
            if (moby->state == 1) {
                moby->rotation.x = angle_add(moby->rotation.x, 0.041887905f);
                moby->rotation.y = angle_add(moby->rotation.y, 0.013962635f);
                moby->rotation.z = angle_add(moby->rotation.z, 0.0069813174f);
                moby->rotation.w = angle_add(moby->rotation.w, 0.03141593f);
                phoenix_collectible_glow_draw(moby);
                moby_bob(moby, pvars, pvars->offset, 0.25f, 0.02792527f, pvars->position_z);
                moby->state_time = 0;
            } else if (moby->state == 2) {
                if (sound_stream_state.unk_76 == 0 && sound_stream_state.unk_9E == 3 && sound_stream_state.unk_98 < 0x1B58) {
                    stream_voice_play_preloaded();
                }
                one = 1;
                D_L03_001DF6B8 = one;
                hero.invulnerable_frames = 3;
                phoenix_collectible_pickup_camera(moby);
                moby->position = hero.pos;
                moby->rotation = hero.rot;
                if (moby->prev_seq == one) {
                    if (rand_below(10) == 0) {
                        phoenix_collectible_glow_draw(moby);
                    }
                    if (moby->anim_flags & 2) {
                        if (moby->cur_seq != 0) {
                            moby_anim_blend(moby, 0, 0, 0);
                        }
                        moby->in_view = 0;
                        moby->mode_flags |= 1;
                        for (i = 3; i >= 0; i--) {
                            phoenix_collectible_glow_draw(moby);
                        }
                    }
                }
                if (hero.anim_flags & 2) {
                    hero_anim_set(0, 0, 25.0f);
                }
                if (moby->prev_seq == 0) {
                    if (timer_tick(&pvars->timer) != 0) {
                        phoenix_collectible_pickup_active = 0;
                        hero_teleport(&hero.pos, &hero.rot, 0, 0);
                        camera_end_current(0, 0);
                        moby_play_sound(0, 0, moby);
                        phoenix_collectible_b1_sparkle_burst(&moby->position, 10);
                        message_show(0x12A8, 417, 0);
                        phoenix_collectible_taken_flag[0] = 1;
                        objectives_refresh_all();
                        autosave_request(0, -1);
                        help_entries = (struct HelpSlots *)help_slots;
                        if (((PhoenixCollectibleUpdateHelpEntries *)help_entries)->unk_C540 == 0) {
                            help_show(0x1070, 0xDF);
                        }
                        moby->collision = 0;
                        moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
                        moby_sounds_stop(moby, 1);
                    kill:
                        moby_remove(moby);
                    }
                }
            }
        } else if (moby->state == 0) {
            moby->state = 1;
            if (phoenix_collectible_taken_flag[0] == 0) {
                moby->collision = 0;
                moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
                moby_sounds_stop(moby, 1);
            } else {
                moby->rotation.y = angle_add(moby->rotation.y, 1.5707964f);
                moby->position.z = moby->position.z + 0.35f;
                moby->mode_flags &= 0xFFBE;
                moby->mode_flags |= moby->pclass->mode_flags & 0x1000;
                moby->collision = moby->pclass->collision;
            }
        }
    }
}
/* localdecomp:end func_L03_003C0DD8 */
