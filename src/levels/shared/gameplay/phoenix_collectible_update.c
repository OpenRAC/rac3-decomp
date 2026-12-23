#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/phoenix_collectible_update.h"

/* localdecomp:start func_L03_003C0DD8 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x80];
    vu0_v4 f80;
    vu0_v4 f90;
    u8 padA0[0x1DC - 0xA0];
    s16 f1DC;
    u8 pad1DE[0xC08 - 0x1DE];
    u32 fC08;
} GlowSequenceHero;

extern u8 hero[];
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
extern void phoenix_collectible_pickup_start(u8 *);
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
void phoenix_collectible_update(u8 *moby) {
    u8 *pvars;
    u8 *help_entries;
    vu0_v4 probe_bottom;
    vu0_v4 probe_top;
    s32 i;
    s32 one;

    pvars = *(u8 **)(moby + 0x68);
    if (pvars != 0) {
        if (level_current_holostar != 3) {
            if (moby[0x20] == 0) {
                if (phoenix_collectible_taken_flag[0] != 0) {
                    goto kill;
                }
                *(vu0_v4 *)(pvars + 0x20) = *(vu0_v4 *)(moby + 0x10);
                *(f32 *)(pvars + 0x2C) = *(f32 *)(moby + 0xF8);
                probe_bottom = *(vu0_v4 *)(moby + 0x10);
                probe_top = *(vu0_v4 *)(moby + 0x10);
                probe_top.z += 1.0f;
                probe_bottom.z -= 1.0f;
                if (coll_line(&probe_top, &probe_bottom, 2, moby, 0) != 0) {
                    *(f32 *)(moby + 0x18) = coll_hit_point_starship_phoenix[2] + 1.5f;
                }
                *(f32 *)(moby + 0xF0) = rand_angle();
                *(f32 *)(moby + 0xF4) = rand_angle();
                *(f32 *)(moby + 0xF8) = rand_angle();
                *(f32 *)(moby + 0xFC) = rand_angle();
                *(f32 *)(pvars + 8) = *(f32 *)(moby + 0x18);
                moby_set_state(moby, 1, -1);
            } else if (moby[0x20] == 1) {
                if (vec_distance(hero_position, moby + 0x10) <= phoenix_collectible_pickup_radius) {
                    phoenix_collectible_pickup_start(moby);
                }
            }
            if (moby[0x20] == 1) {
                *(f32 *)(moby + 0xF0) = angle_add(*(f32 *)(moby + 0xF0), 0.041887905f);
                *(f32 *)(moby + 0xF4) = angle_add(*(f32 *)(moby + 0xF4), 0.013962635f);
                *(f32 *)(moby + 0xF8) = angle_add(*(f32 *)(moby + 0xF8), 0.0069813174f);
                *(f32 *)(moby + 0xFC) = angle_add(*(f32 *)(moby + 0xFC), 0.03141593f);
                phoenix_collectible_glow_draw((void *)moby);
                moby_bob(moby, pvars, pvars + 4, 0.25f, 0.02792527f, *(f32 *)(pvars + 8));
                *(u16 *)(moby + 0x96) = 0;
            } else if (moby[0x20] == 2) {
                if (sound_stream_state.h76 == 0 && sound_stream_state.h9E == 3 && sound_stream_state.h98 < 0x1B58) {
                    stream_voice_play_preloaded();
                }
                one = 1;
                D_L03_001DF6B8 = one;
                ((GlowSequenceHero *)hero)->f1DC = 3;
                phoenix_collectible_pickup_camera((void *)moby);
                *(vu0_v4 *)(moby + 0x10) = ((GlowSequenceHero *)hero)->f80;
                *(vu0_v4 *)(moby + 0xF0) = ((GlowSequenceHero *)hero)->f90;
                if (moby[0x42] == one) {
                    if (rand_below(10) == 0) {
                        phoenix_collectible_glow_draw((void *)moby);
                    }
                    if (moby[0x60] & 2) {
                        if (moby[0x43] != 0) {
                            moby_anim_blend(moby, 0, 0, 0);
                        }
                        moby[0x31] = 0;
                        *(u16 *)(moby + 0x34) |= 1;
                        for (i = 3; i >= 0; i--) {
                            phoenix_collectible_glow_draw((void *)moby);
                        }
                    }
                }
                if (((GlowSequenceHero *)hero)->fC08 & 2) {
                    hero_anim_set(0, 0, 25.0f);
                }
                if (moby[0x42] == 0) {
                    if (timer_tick(pvars + 0x7C) != 0) {
                        phoenix_collectible_pickup_active = 0;
                        hero_teleport(&((GlowSequenceHero *)hero)->f80, &((GlowSequenceHero *)hero)->f90, 0, 0);
                        camera_end_current(0, 0);
                        moby_play_sound(0, 0, moby);
                        phoenix_collectible_b1_sparkle_burst(moby + 0x10, 10);
                        message_show(0x12A8, 417, 0);
                        phoenix_collectible_taken_flag[0] = 1;
                        objectives_refresh_all();
                        autosave_request(0, -1);
                        help_entries = (u8 *)help_slots;
                        if (*(u16 *)(help_entries + 0xC540) == 0) {
                            help_show(0x1070, 0xDF);
                        }
                        *(s32 *)(moby + 0x98) = 0;
                        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
                        moby_sounds_stop(moby, 1);
                    kill:
                        moby_remove(moby);
                    }
                }
            }
        } else if (moby[0x20] == 0) {
            moby[0x20] = 1;
            if (phoenix_collectible_taken_flag[0] == 0) {
                *(s32 *)(moby + 0x98) = 0;
                *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
                moby_sounds_stop(moby, 1);
            } else {
                *(f32 *)(moby + 0xF4) = angle_add(*(f32 *)(moby + 0xF4), 1.5707964f);
                *(f32 *)(moby + 0x18) = *(f32 *)(moby + 0x18) + 0.35f;
                *(u16 *)(moby + 0x34) &= 0xFFBE;
                *(u16 *)(moby + 0x34) |= *(u16 *)(*(u8 **)(moby + 0x24) + 0x44) & 0x1000;
                *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
            }
        }
    }
}
/* localdecomp:end func_L03_003C0DD8 */
