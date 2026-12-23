#include "common.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/phoenix_class.h"

typedef struct { u8 pad0[0x24]; u8 *p24; u8 pad28[4]; f32 f2C; } GlowDrawMoby;
typedef struct { s32 pad[0x14 / 4]; s32 i14; s32 i18; } GlowSequencePvars;
typedef struct { u8 pad[0x42]; u8 f42; u8 pad43[0x25]; GlowSequencePvars *p68; } GlowSequenceMoby;

/* NTSC-U counterpart of func_L02_003B5268: the class 0x1D4D update. */
/* localdecomp:start func_L02_003B3118 */
typedef struct {
    u8 pad0[0x80];
    vu0_v4 f80;
    vu0_v4 f90;
    u8 padA0[0x1DC - 0xA0];
    s16 f1DC;
    u8 pad1DE[0xC08 - 0x1DE];
    u32 fC08;
} GlowSequenceHero;

extern u8 hero_us[];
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

extern s32 func_003CE740(void *, void *, s32, void *, void *);
extern f32 func_0037E2A8(void);
extern void moby_set_state(void *, s32, s32);
extern f32 func_003887C8(void *, void *);
extern void glow_collectible_florana_sequence_start_us(u8 *);
extern f32 func_00389380(f32, f32);
extern void glow_collectible_florana_draw_us(GlowDrawMoby *);
extern void moby_bob(void *, void *, void *, f32, f32, f32);
extern void func_0039C710(void);
extern void glow_collectible_florana_sequence_camera(GlowSequenceMoby *);
extern s32 func_0037E1D8(s32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void hero_anim_set(s32, s32, f32);
extern s32 func_00388398(void *);
extern void hero_teleport(void *, void *, s32, s32);
extern void camera_end_current(s32, s32);
extern s32 func_0039FE80(s32, s32, void *);
extern void func_L02_003B35C0(f32 *, s32);
extern void message_show(s32, s32, s32);
extern s32 func_00399F90(void);
extern s32 func_00399C90(s32, s32);
extern void help_show(s32, s32);
extern void moby_sounds_stop(void *, s32);
extern void func_003BD360(void *);

void glow_collectible_florana_update_us(u8 *o) {
    u8 *st;
    u8 *sv;
    vu0_v4 v0;
    vu0_v4 v10;
    s32 i;

    st = *(u8 **)(o + 0x68);
    if (st != 0) {
        if (D_001D545C_sda != 3) {
            if (o[0x20] == 0) {
                if (glow_collectible_florana_taken_us[0] != 0) {
                    func_003BD360(o);
                    return;
                }
                *(vu0_v4 *)(st + 0x20) = *(vu0_v4 *)(o + 0x10);
                *(f32 *)(st + 0x2C) = *(f32 *)(o + 0xF8);
                v0 = *(vu0_v4 *)(o + 0x10);
                v10 = *(vu0_v4 *)(o + 0x10);
                v10.z += 1.0f;
                v0.z -= 1.0f;
                if (func_003CE740(&v10, &v0, 2, o, 0) != 0) {
                    *(f32 *)(o + 0x18) = coll_hit_point_florana_us[2] + 0.5f;
                }
                *(f32 *)(o + 0xF0) = func_0037E2A8();
                *(f32 *)(o + 0xF4) = func_0037E2A8();
                *(f32 *)(o + 0xF8) = func_0037E2A8();
                *(f32 *)(o + 0xFC) = func_0037E2A8();
                *(f32 *)(st + 8) = *(f32 *)(o + 0x18);
                moby_set_state(o, 1, -1);
            } else if (o[0x20] == 1) {
                if (func_003887C8(hero_position_us, o + 0x10) <= glow_collectible_trigger_distance_us) {
                    glow_collectible_florana_sequence_start_us(o);
                }
            }
            if (o[0x20] == 1) {
                *(f32 *)(o + 0xF0) = func_00389380(*(f32 *)(o + 0xF0), 0.0349065885f);
                *(f32 *)(o + 0xF4) = func_00389380(*(f32 *)(o + 0xF4), 0.011635529f);
                *(f32 *)(o + 0xF8) = func_00389380(*(f32 *)(o + 0xF8), 0.00581776444f);
                *(f32 *)(o + 0xFC) = func_00389380(*(f32 *)(o + 0xFC), 0.0261799414f);
                glow_collectible_florana_draw_us((GlowDrawMoby *)o);
                moby_bob(o, st, st + 4, 0.25f, 0.0232710578f, *(f32 *)(st + 8));
                *(u16 *)(o + 0x96) = 0;
            } else if (o[0x20] == 2) {
                if (sound_stream_state_us.h76 == 0 && sound_stream_state_us.h9E == 3 && sound_stream_state_us.h98 < 0x1B58) {
                    func_0039C710();
                }
                D_L02_001DE738 = 1;
                ((GlowSequenceHero *)hero_us)->f1DC = 3;
                glow_collectible_florana_sequence_camera((GlowSequenceMoby *)o);
                *(vu0_v4 *)(o + 0x10) = ((GlowSequenceHero *)hero_us)->f80;
                *(vu0_v4 *)(o + 0xF0) = ((GlowSequenceHero *)hero_us)->f90;
                if (o[0x42] == 1) {
                    if (func_0037E1D8(10) == 0) {
                        glow_collectible_florana_draw_us((GlowDrawMoby *)o);
                    }
                    if (o[0x60] & 2) {
                        if (o[0x43] != 0) {
                            func_003BE4F0(o, 0, 0, 0);
                        }
                        o[0x31] = 0;
                        *(u16 *)(o + 0x34) |= 1;
                        for (i = 3; i >= 0; i--) {
                            glow_collectible_florana_draw_us((GlowDrawMoby *)o);
                        }
                    }
                }
                if (((GlowSequenceHero *)hero_us)->fC08 & 2) {
                    hero_anim_set(0, 0, 30.0f);
                }
                if (o[0x42] == 0) {
                    if (func_00388398(st + 0x7C) != 0) {
                        titanium_bolt_sequence_active_us = 0;
                        hero_teleport(&((GlowSequenceHero *)hero_us)->f80, &((GlowSequenceHero *)hero_us)->f90, 0, 0);
                        camera_end_current(0, 0);
                        func_0039FE80(0, 0, o);
                        func_L02_003B35C0((f32 *)(o + 0x10), 10);
                        message_show(0x12A7, 500, 0);
                        glow_collectible_florana_taken_us[0] = 1;
                        func_00399F90();
                        func_00399C90(0, -1);
                        sv = (u8 *)help_slots_us;
                        if (*(u16 *)(sv + 0xC540) == 0) {
                            help_show(0x1070, 0xDF);
                        }
                        *(s32 *)(o + 0x98) = 0;
                        *(u16 *)(o + 0x34) = (*(u16 *)(o + 0x34) | 0x41) & 0xEFFF;
                        moby_sounds_stop(o, 1);
                        func_003BD360(o);
                    }
                }
            }
        } else if (o[0x20] == 0) {
            o[0x20] = 1;
            if (glow_collectible_florana_taken_us[0] == 0) {
                *(s32 *)(o + 0x98) = 0;
                *(u16 *)(o + 0x34) = (*(u16 *)(o + 0x34) | 0x41) & 0xEFFF;
                moby_sounds_stop(o, 1);
            } else {
                *(f32 *)(o + 0xF4) = func_00389380(*(f32 *)(o + 0xF4), 1.5707964f);
                *(f32 *)(o + 0x18) = *(f32 *)(o + 0x18) + 0.35f;
                *(u16 *)(o + 0x34) &= 0xFFBE;
                *(u16 *)(o + 0x34) |= *(u16 *)(*(u8 **)(o + 0x24) + 0x44) & 0x1000;
                *(s32 *)(o + 0x98) = *(s32 *)(*(u8 **)(o + 0x24) + 0x10);
            }
        }
    }
}
/* localdecomp:end func_L02_003B3118 */
