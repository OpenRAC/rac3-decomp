#include "common.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L03_003C1CF8 (src/levels/shared/L03_003C1CF8.c), a Phoenix state
 * handler: its C with NTSC's 60 Hz values (25.0f -> 30.0f, 417 -> 500, and five turn rates
 * five-sixths of PAL's). Compiled after its class's functions (config/us/joins.txt). */

/* localdecomp:start func_L03_003BFEF0 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x80];
    vu0_v4 f80;
    vu0_v4 f90;
    u8 padA0[0x1DC - 0xA0];
    s16 f1DC;
    u8 pad1DE[0xC08 - 0x1DE];
    u32 fC08;
} PhoenixCollectibleHero;

extern u8 hero_us[];
extern s32 D_001D545C_sda;
__asm__(".extern D_001D545C_sda, 4");
extern f32 phoenix_collectible_b2_pickup_radius_us;
__asm__(".extern D_L03_001DECB0, 4");
extern s32 phoenix_collectible_pickup_active_us;
__asm__(".extern D_L03_001DF35C, 4");
extern u8 story_flag_b2_us[];
__asm__(".extern D_00142792, 16");
extern f32 coll_hit_point_starship_phoenix_us[];
__asm__(".extern D_L03_001E92A0, 16");
extern s32 D_L03_001DF738;
__asm__(".extern D_L03_001DF738, 16");
extern u8 hero_position_us[];
#include "structs/phoenix_class.h"
extern u16 help_slots_us[];

extern s32 fe_func_003D3CB0(void *, void *, s32, void *, void *);
extern f32 fe_func_00382538(void);
extern void moby_set_state(void *, s32, s32);
extern f32 fe_func_0038CF00(void *, void *);
extern void phoenix_collectible_b2_pickup_start_us(u8 *);
extern f32 fe_func_0038DAB8(f32, f32);
extern void phoenix_collectible_b2_glow_draw_us();
extern void moby_bob(void *, void *, void *, f32, f32, f32);
extern void fe_func_003A1798(void);
extern void phoenix_collectible_b2_camera_move();
extern s32 fe_func_00382468(s32);
extern void fe_func_003C3A10(void *, s32, s32, s32);
extern void hero_anim_set(s32, s32, f32);
extern s32 fe_func_0038CAD0(void *);
extern void hero_teleport(void *, void *, s32, s32);
extern void camera_end_current(s32, s32);
extern void fe_func_003A52A0(s32, s32, void *);
extern void phoenix_collectible_b2_sparkle_burst_us(void *, s32);
extern void message_show(s32, s32, s32);
extern void fe_func_0039EF28(void);
extern s32 fe_func_0039EC28(s32, s32);
extern void help_show(s32, s32);
extern void moby_sounds_stop(void *, s32);
extern void fe_func_003C2880(void *);

void phoenix_collectible_b2_update_us(u8 *o) {
    u8 *st;
    u8 *sv;
    vu0_v4 v0;
    vu0_v4 v10;
    s32 i;
    s32 one;

    st = *(u8 **)(o + 0x68);
    if (st != 0) {
        if (D_001D545C_sda != 3) {
            if (o[0x20] == 0) {
                if (story_flag_b2_us[0] != 0) {
                    goto kill;
                }
                *(vu0_v4 *)(st + 0x20) = *(vu0_v4 *)(o + 0x10);
                *(f32 *)(st + 0x2C) = *(f32 *)(o + 0xF8);
                v0 = *(vu0_v4 *)(o + 0x10);
                v10 = *(vu0_v4 *)(o + 0x10);
                v10.z += 1.0f;
                v0.z -= 1.0f;
                if (fe_func_003D3CB0(&v10, &v0, 2, o, 0) != 0) {
                    *(f32 *)(o + 0x18) = coll_hit_point_starship_phoenix_us[2] + 0.5f;
                }
                *(f32 *)(o + 0xF0) = fe_func_00382538();
                *(f32 *)(o + 0xF4) = fe_func_00382538();
                *(f32 *)(o + 0xF8) = fe_func_00382538();
                *(f32 *)(o + 0xFC) = fe_func_00382538();
                *(f32 *)(st + 8) = *(f32 *)(o + 0x18);
                moby_set_state(o, 1, -1);
            } else if (o[0x20] == 1) {
                if (fe_func_0038CF00(hero_position_us, o + 0x10) <= phoenix_collectible_b2_pickup_radius_us) {
                    phoenix_collectible_b2_pickup_start_us(o);
                }
            }
            if (o[0x20] == 1) {
                *(f32 *)(o + 0xF0) = fe_func_0038DAB8(*(f32 *)(o + 0xF0), 0.03490659f);
                *(f32 *)(o + 0xF4) = fe_func_0038DAB8(*(f32 *)(o + 0xF4), 0.011635529f);
                *(f32 *)(o + 0xF8) = fe_func_0038DAB8(*(f32 *)(o + 0xF8), 0.0058177644f);
                *(f32 *)(o + 0xFC) = fe_func_0038DAB8(*(f32 *)(o + 0xFC), 0.026179941f);
                phoenix_collectible_b2_glow_draw_us((void *)o);
                moby_bob(o, st, st + 4, 0.25f, 0.023271058f, *(f32 *)(st + 8));
                *(u16 *)(o + 0x96) = 0;
            } else if (o[0x20] == 2) {
                if (sound_stream_state_us.h76 == 0 && sound_stream_state_us.h9E == 3 && sound_stream_state_us.h98 < 0x1B58) {
                    fe_func_003A1798();
                }
                one = 1;
                D_L03_001DF738 = one;
                ((PhoenixCollectibleHero *)hero_us)->f1DC = 3;
                phoenix_collectible_b2_camera_move((void *)o);
                *(vu0_v4 *)(o + 0x10) = ((PhoenixCollectibleHero *)hero_us)->f80;
                *(vu0_v4 *)(o + 0xF0) = ((PhoenixCollectibleHero *)hero_us)->f90;
                if (o[0x42] == one) {
                    if (fe_func_00382468(10) == 0) {
                        phoenix_collectible_b2_glow_draw_us((void *)o);
                    }
                    if (o[0x60] & 2) {
                        if (o[0x43] != 0) {
                            fe_func_003C3A10(o, 0, 0, 0);
                        }
                        o[0x31] = 0;
                        *(u16 *)(o + 0x34) |= 1;
                        for (i = 3; i >= 0; i--) {
                            phoenix_collectible_b2_glow_draw_us((void *)o);
                        }
                    }
                }
                if (((PhoenixCollectibleHero *)hero_us)->fC08 & 2) {
                    hero_anim_set(0, 0, 30.0f);
                }
                if (o[0x42] == 0) {
                    if (fe_func_0038CAD0(st + 0x7C) != 0) {
                        phoenix_collectible_pickup_active_us = 0;
                        hero_teleport(&((PhoenixCollectibleHero *)hero_us)->f80, &((PhoenixCollectibleHero *)hero_us)->f90, 0, 0);
                        camera_end_current(0, 0);
                        fe_func_003A52A0(0, 0, o);
                        phoenix_collectible_b2_sparkle_burst_us(o + 0x10, 10);
                        message_show(0x12A9, 500, 0);
                        story_flag_b2_us[0] = 1;
                        fe_func_0039EF28();
                        fe_func_0039EC28(0, -1);
                        sv = (u8 *)help_slots_us;
                        if (*(u16 *)(sv + 0xC540) == 0) {
                            help_show(0x1070, 0xDF);
                        }
                        *(s32 *)(o + 0x98) = 0;
                        *(u16 *)(o + 0x34) = (*(u16 *)(o + 0x34) | 0x41) & 0xEFFF;
                        moby_sounds_stop(o, 1);
                    kill:
                        fe_func_003C2880(o);
                    }
                }
            }
        } else if (o[0x20] == 0) {
            o[0x20] = 1;
            if (story_flag_b2_us[0] == 0) {
                *(s32 *)(o + 0x98) = 0;
                *(u16 *)(o + 0x34) = (*(u16 *)(o + 0x34) | 0x41) & 0xEFFF;
                moby_sounds_stop(o, 1);
            } else {
                *(f32 *)(o + 0xF4) = fe_func_0038DAB8(*(f32 *)(o + 0xF4), 1.5707964f);
                *(f32 *)(o + 0x18) = *(f32 *)(o + 0x18) + 0.35f;
                *(u16 *)(o + 0x34) &= 0xFFBE;
                *(u16 *)(o + 0x34) |= *(u16 *)(*(u8 **)(o + 0x24) + 0x44) & 0x1000;
                *(s32 *)(o + 0x98) = *(s32 *)(*(u8 **)(o + 0x24) + 0x10);
            }
        }
    }
}
/* localdecomp:end func_L03_003BFEF0 */
