#include "common.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));
typedef struct { s32 pad[0x14 / 4]; s32 i14; s32 i18; } S_003C5760;
typedef struct { u8 pad[0x42]; u8 f42; u8 pad43[0x25]; S_003C5760 *p68; } O_003C5760;

/* NTSC-U counterpart of func_L03_003C5968, class 0x1D53.
 * `sound_stream_state_us` is declared by the original initializer context (config/us/joins.txt). */
/* localdecomp:start func_L03_003C3B00 */
extern void phoenix_collectible_b6_pickup_start_us(u8 *);
extern void phoenix_collectible_b6_camera_move(O_003C5760 *);
extern s32 func_0039FE80(s32, s32, void *);
extern s32 D_001D545C_sda;
extern f32 phoenix_collectible_b6_pickup_radius_us;
__asm__(".extern D_L03_001DEDF0, 4");
extern s32 phoenix_collectible_pickup_active_us;
extern s32 D_L03_001DF738;
__asm__(".extern D_L03_001DF738, 16");
extern f32 coll_hit_point_z_starship_phoenix_us[];
extern u8 story_flag_b6_us[];
extern u8 hero_position_us[];
extern u8 hero_us[];
extern u16 help_slots_us[];
extern s32 func_003CE740(void *, void *, s32, void *, s32);
extern f32 func_0037E2A8(void);
extern void moby_set_state(void *, s32, s32);
extern f32 func_003887C8(void *, void *);
extern f32 func_00389380(f32, f32);
extern void phoenix_collectible_b6_glow_draw_us(void *);
extern void moby_bob(void *, void *, void *, f32, f32, f32);
extern void func_0039C710(void);
extern s32 func_0037E1D8(s32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void hero_anim_set(s32, s32, f32);
extern s32 func_00388398(void *);
extern void hero_teleport(void *, void *, s32, s32);
extern void camera_end_current(s32, s32);
extern void phoenix_collectible_b6_sparkle_burst_us(void *, s32);
extern void message_show(s32, s32, s32);
extern s32 func_00399F90(void);
extern s32 func_00399C90(s32, s32);
extern void help_show(s32, s32);
extern void moby_sounds_stop(void *, s32);
extern void func_003BD360(void *);

void phoenix_collectible_b6_update_us(u8 *self) {
    u8 *s3 = *(u8 **)(self + 0x68);
    u128_t tt[2];
    s32 i;
    u16 fl;

    if (s3 == 0) {
        return;
    }
    if (D_001D545C_sda != 3) {
        if (self[0x20] == 0) {
            if (story_flag_b6_us[0] != 0) {
                func_003BD360(self);
                return;
            }
            *(u128_t *)(s3 + 0x20) = *(u128_t *)(self + 0x10);
            *(f32 *)(s3 + 0x2C) = *(f32 *)(self + 0xF8);
            tt[0] = *(u128_t *)(self + 0x10);
            tt[1] = tt[0];
            ((f32 *)&tt[1])[2] = ((f32 *)&tt[1])[2] + 1.0f;
            ((f32 *)&tt[0])[2] = ((f32 *)&tt[0])[2] - 1.0f;
            if (func_003CE740(&tt[1], &tt[0], 2, self, 0) != 0) {
                *(f32 *)(self + 0x18) = coll_hit_point_z_starship_phoenix_us[0] + 0.5f;
            }
            *(f32 *)(self + 0xF0) = func_0037E2A8();
            *(f32 *)(self + 0xF4) = func_0037E2A8();
            *(f32 *)(self + 0xF8) = func_0037E2A8();
            *(f32 *)(self + 0xFC) = func_0037E2A8();
            *(f32 *)(s3 + 8) = *(f32 *)(self + 0x18);
            moby_set_state(self, 1, -1);
        } else if (self[0x20] == 1) {
            if (func_003887C8(hero_position_us, self + 0x10) <= phoenix_collectible_b6_pickup_radius_us) {
                phoenix_collectible_b6_pickup_start_us(self);
            }
        }
        if (self[0x20] == 1) {
            *(f32 *)(self + 0xF0) = func_00389380(*(f32 *)(self + 0xF0), 0.0349065885f);
            *(f32 *)(self + 0xF4) = func_00389380(*(f32 *)(self + 0xF4), 0.0116355289f);
            *(f32 *)(self + 0xF8) = func_00389380(*(f32 *)(self + 0xF8), 0.00581776444f);
            *(f32 *)(self + 0xFC) = func_00389380(*(f32 *)(self + 0xFC), 0.0261799414f);
            phoenix_collectible_b6_glow_draw_us(self);
            moby_bob(self, s3, s3 + 4, 0.25f, 0.0232710578f, *(f32 *)(s3 + 8));
            *(s16 *)(self + 0x96) = 0;
        } else if (self[0x20] == 2) {
            u8 *a = (u8 *)&sound_stream_state_us;
            u8 *h1;
            u8 *h2;
            if (*(s16 *)(a + 0x76) == 0) {
                if (*(s16 *)(a + 0x9E) == 3 && *(s16 *)(a + 0x98) < 0x1B58) {
                    func_0039C710();
                }
            }
            D_L03_001DF738 = 1;
            h1 = hero_us;
            *(s16 *)(h1 + 0x1DC) = 3;
            phoenix_collectible_b6_camera_move((O_003C5760 *)self);
            *(u128_t *)(self + 0x10) = *(u128_t *)(h1 + 0x80);
            *(u128_t *)(self + 0xF0) = *(u128_t *)(h1 + 0x90);
            if (self[0x42] == 1) {
                if (func_0037E1D8(10) == 0) {
                    phoenix_collectible_b6_glow_draw_us(self);
                }
                if (self[0x60] & 2) {
                    if (self[0x43] != 0) {
                        func_003BE4F0(self, 0, 0, 0);
                    }
                    self[0x31] = 0;
                    *(u16 *)(self + 0x34) |= 1;
                    for (i = 3; i >= 0; i--) {
                        phoenix_collectible_b6_glow_draw_us(self);
                    }
                }
            }
            h2 = hero_us;
            if (*(s32 *)(h2 + 0xC08) & 2) {
                hero_anim_set(0, 0, 30.0f);
            }
            if (self[0x42] == 0) {
                if (func_00388398(s3 + 0x7C) != 0) {
                    phoenix_collectible_pickup_active_us = 0;
                    hero_teleport(h2 + 0x80, h2 + 0x90, 0, 0);
                    camera_end_current(0, 0);
                    func_0039FE80(0, 0, self);
                    phoenix_collectible_b6_sparkle_burst_us(self + 0x10, 10);
                    message_show(0x12AD, 0x1F4, 0);
                    story_flag_b6_us[0] = 1;
                    func_00399F90();
                    func_00399C90(0, -1);
                    if (help_slots_us[(0x8000 + 0x4540) / 2] == 0) {
                        help_show(0x1070, 0xDF);
                    }
                    *(s32 *)(self + 0x98) = 0;
                    *(u16 *)(self + 0x34) = (*(u16 *)(self + 0x34) | 0x41) & 0xEFFF;
                    moby_sounds_stop(self, 1);
                    func_003BD360(self);
                }
            }
        }
    } else {
        if (self[0x20] == 0) {
        self[0x20] = 1;
        if (story_flag_b6_us[0] == 0) {
            *(u16 *)(self + 0x34) = (*(u16 *)(self + 0x34) | 0x41) & 0xEFFF;
            *(s32 *)(self + 0x98) = 0;
            moby_sounds_stop(self, 1);
        } else {
            u8 *o;
            *(f32 *)(self + 0xF4) = func_00389380(*(f32 *)(self + 0xF4), 1.5707964f);
            *(f32 *)(self + 0x18) = *(f32 *)(self + 0x18) + 0.35f;
            fl = *(u16 *)(self + 0x34) & 0xFFBE;
            o = *(u8 **)(self + 0x24);
            *(u16 *)(self + 0x34) = fl;
            *(u16 *)(self + 0x34) = fl | (*(u16 *)(o + 0x44) & 0x1000);
            *(s32 *)(self + 0x98) = *(s32 *)(o + 0x10);
        }
        }
    }
}
/* localdecomp:end func_L03_003C3B00 */
