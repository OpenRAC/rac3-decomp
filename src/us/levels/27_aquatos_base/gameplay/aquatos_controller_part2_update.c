#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_27.h"
#include "names/us/levels/shared.h"

#include "vu0.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"
extern u8 *D_L27_001DED1C_003A0CD0;
extern struct S_L27_001DEE00 *D_L27_001DEE00_003A0CD0;
extern struct S_L27_001A4C60 hero_position_us;
extern u8 D_L27_001E8180_003A0CD0[];
extern void moby_sounds_stop(void *, s32);
extern s32 point_in_cuboid_us(void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 popup_queue_push_us(void *, s32);
extern s32 popup_queue_show_next_us(void *);
extern void aquatos_controller_part2_update_us(struct Moby *);

/* localdecomp:start func_L27_003A0CD0 */
typedef struct {
    /* 0x00 */ u8 pad[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 pad14[0x30];
    /* 0x44 */ u16 unk_44;
} S_2548_Q;
typedef struct {
    /* 0x00 */ u8 pad[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20;
    /* 0x21 */ u8 pad21[3];
    /* 0x24 */ S_2548_Q *unk_24;
    /* 0x28 */ u8 pad28[0xC];
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 pad36[0x32];
    /* 0x68 */ AquatosControllerPart2UpdateView *unk_68;
    /* 0x6C */ u8 pad6C[0x2C];
    /* 0x98 */ s32 unk_98;
    /* 0x9C */ u8 pad9C[0x54];
    /* 0xF0 */ vu0_v4 unk_F0;
} S_2548_E;
typedef struct {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ f32 unk_04;
} S_2548_F;
typedef struct {
    /* 0x000 */ u8 unk_00[4];
    /* 0x004 */ s32 moby_index;
    /* 0x008 */ u8 unk_08[0x28];
    /* 0x030 */ s32 flag;
    /* 0x034 */ u8 unk_34[4];
    /* 0x038 */ s32 flag2;
    /* 0x03C */ u8 unk_3C[0x15];
    /* 0x051 */ u8 unk_51;
    /* 0x052 */ u8 unk_52;
    /* 0x053 */ u8 unk_53;
    /* 0x054 */ s32 cuboid_index;
    /* 0x058 */ s32 unk_58;
    /* 0x05C */ u8 unk_5C[4];
    /* 0x060 */ s32 unk_60;
    /* 0x064 */ s32 cuboid_index2;
    /* 0x068 */ u8 unk_68[0xC];
    /* 0x074 */ s32 unk_74;
    /* 0x078 */ s32 cuboid_index3;
    /* 0x07C */ u8 unk_7C[0x28];
    /* 0x0A4 */ s32 unk_A4;
    /* 0x0A8 */ s32 unk_A8;
    /* 0x0AC */ s32 cuboid_index4;
    /* 0x0B0 */ s32 cuboid_index5;
    /* 0x0B4 */ s32 unk_B4;
    /* 0x0B8 */ S_2548_F *volume;
    /* 0x0BC */ s32 unk_BC;
    /* 0x0C0 */ s32 unk_C0;
    /* 0x0C4 */ u8 unk_C4[0x14];
    /* 0x0D8 */ s32 unk_D8;
    /* 0x0DC */ s32 counter;
    /* 0x0E0 */ u8 unk_E0[0xC];
    /* 0x0EC */ s32 unk_EC;
    /* 0x0F0 */ s32 unk_F0;
    /* 0x0F4 */ u8 unk_F4[0xC];
    /* 0x100 */ s32 unk_100;
    /* 0x104 */ s32 unk_104;
    /* 0x108 */ s32 unk_108;
    /* 0x10C */ s32 unk_10C;
    /* 0x110 */ s32 unk_110;
    /* 0x114 */ s32 unk_114;
    /* 0x118 */ u8 unk_118[0x14];
    /* 0x12C */ s32 unk_12C;
} S_2548_D;
typedef struct {
    /* 0x000 */ u8 unk_00[0x29C];
    /* 0x29C */ s32 unk_29C;
    /* 0x2A0 */ u8 unk_2A0[0xA4];
    /* 0x344 */ s32 unk_344;
    /* 0x348 */ u8 unk_348[8];
    /* 0x350 */ u32 unk_350;
    /* 0x354 */ u8 unk_354[8];
    /* 0x35C */ s32 unk_35C;
    /* 0x360 */ u8 unk_360[0x944];
    /* 0xCA4 */ s32 unk_CA4;
} S_2548_G;
extern S_2548_G help_slots_us;
extern s32 D_001A663C[];
extern f32 D_L27_001DE6D0_003A0CD0;
extern s32 moby_substate_entered(void *);
extern void help_show(s32, s32);
extern S_2548_F *camera_volume_add_us(s32, s32);
extern void camera_volume_remove(s32, void *);
extern s32 moby_is_triggered(void *);
extern void progress_flag_set(s32);
extern void camera_timed_blend_start(s32, s32, f32);
extern void screen_fade_in_start(s32, f32);
extern void aquatos_controller_part2_enter();

typedef struct {
    /* 0x0000 */ u8 pad_00[0x19DC];
    /* 0x19DC */ f32 unk_19DC;
} AquatosControllerPart2UpdateHeroPosition;

typedef struct {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ vu0_q unk_30;
    /* 0x40 */ u8 pad_40[0x30];
    /* 0x70 */ vu0_q unk_70;
} AquatosControllerPart2UpdateDataEntry;


/* Per-frame update of a puzzle-like moby: copies activation flags between linked mobys, adds or
 * removes camera volumes and shows help messages when the hero is inside a cuboid, and moves its
 * state. */
void aquatos_controller_part2_update_us(struct Moby *self) {
    S_2548_D *d = self->pvar;
    S_2548_F *f;
    if (moby_substate_entered(self) != 0) {
        aquatos_controller_part2_enter(self);
        d->counter = 0;
    }
    ((S_2548_E *)((d->unk_EC << 8) + (s32)D_L27_001DED1C_003A0CD0))->unk_68->unk_0C = ((S_2548_E *)((d->unk_104 << 8) + (s32)D_L27_001DED1C_003A0CD0))->unk_68->unk_00 != 0 || ((S_2548_E *)((d->unk_108 << 8) + (s32)D_L27_001DED1C_003A0CD0))->unk_68->unk_00 != 0;
    ((S_2548_E *)((d->unk_F0 << 8) + (s32)D_L27_001DED1C_003A0CD0))->unk_68->unk_0C = ((S_2548_E *)((d->unk_110 << 8) + (s32)D_L27_001DED1C_003A0CD0))->unk_68->unk_00 != 0 || ((S_2548_E *)((d->unk_114 << 8) + (s32)D_L27_001DED1C_003A0CD0))->unk_68->unk_00 != 0;
    ((S_2548_E *)((d->unk_A8 << 8) + (s32)D_L27_001DED1C_003A0CD0))->unk_68->unk_98 = ((S_2548_E *)((d->unk_12C << 8) + (s32)D_L27_001DED1C_003A0CD0))->unk_68->unk_00;
    if (d->cuboid_index >= 0 && point_in_cuboid_us(&hero_position_us, d->cuboid_index, 0) != 0) {
        if (help_slots_us.unk_CA4 >= 0) help_show(0x140B, 0x10D);
        d->cuboid_index = -1;
    }
    if (d->volume == 0 && point_in_cuboid_us(&hero_position_us, d->unk_BC, 0) != 0) {
        f = camera_volume_add_us(0, 5);
        d->volume = f;
        if (f != 0) f->unk_04 = 3.0f;
    } else if (d->volume != 0 && point_in_cuboid_us(&hero_position_us, d->unk_BC, 0) == 0) {
        camera_volume_remove(0, d->volume);
        d->volume = 0;
    }
    if (((S_2548_E *)((d->unk_A4 << 8) + (s32)D_L27_001DED1C_003A0CD0))->unk_68->unk_00 == 0) {
        if (point_in_cuboid_us(&hero_position_us, d->cuboid_index4, 0) != 0) {
            ((AquatosControllerPart2UpdateHeroPosition *)(&hero_position_us))->unk_19DC = DEG_TO_RAD(25.0f);
            if (d->unk_51 == 0 && popup_queue_push_us(D_L27_001E8180_003A0CD0, 0xC7) != 0) {
                popup_queue_show_next_us(D_L27_001E8180_003A0CD0);
                d->unk_51 = 1;
            } else if (d->unk_51 != 0) {
                if (d->unk_60 >= 0) {
                    *(vu0_q *)&((S_2548_E *)((d->moby_index << 8) + (s32)D_L27_001DED1C_003A0CD0))->unk_10 = ((AquatosControllerPart2UpdateDataEntry *)D_L27_001DEE00_003A0CD0)[d->unk_60].unk_30;
                    *(vu0_q *)&((S_2548_E *)((d->moby_index << 8) + (s32)D_L27_001DED1C_003A0CD0))->unk_F0 = ((AquatosControllerPart2UpdateDataEntry *)D_L27_001DEE00_003A0CD0)[d->unk_60].unk_70;
                    ((S_2548_E *)((d->moby_index << 8) + (s32)D_L27_001DED1C_003A0CD0))->unk_34 &= 0xFFBE;
                    ((S_2548_E *)((d->moby_index << 8) + (s32)D_L27_001DED1C_003A0CD0))->unk_34 |= ((S_2548_E *)((d->moby_index << 8) + (s32)D_L27_001DED1C_003A0CD0))->unk_24->unk_44 & 0x1000;
                    ((S_2548_E *)((d->moby_index << 8) + (s32)D_L27_001DED1C_003A0CD0))->unk_98 = ((S_2548_E *)((d->moby_index << 8) + (s32)D_L27_001DED1C_003A0CD0))->unk_24->unk_10;
                    ((S_2548_E *)((d->moby_index << 8) + (s32)D_L27_001DED1C_003A0CD0))->unk_34 &= 0xFFFD;
                    ((S_2548_E *)((d->unk_58 << 8) + (s32)D_L27_001DED1C_003A0CD0))->unk_34 |= 0x41;
                    ((S_2548_E *)((d->unk_58 << 8) + (s32)D_L27_001DED1C_003A0CD0))->unk_34 &= 0xEFFF;
                    ((S_2548_E *)((d->unk_58 << 8) + (s32)D_L27_001DED1C_003A0CD0))->unk_98 = 0;
                    moby_sounds_stop(D_L27_001DED1C_003A0CD0 + (d->unk_58 << 8), 1);
                    d->unk_60 = -1;
                }
                if ((help_slots_us.unk_344 & 0x80000000) == 0) help_show(0xBA2, 0x45);
                if (++d->counter >= 0x709 && (help_slots_us.unk_350 & 0x80000000) == 0) help_show(0xBA3, 0x46);
            }
        }
        if (((S_2548_E *)((d->unk_10C << 8) + (s32)D_L27_001DED1C_003A0CD0))->unk_68->unk_00 != 0) {
            ((S_2548_E *)((d->unk_A4 << 8) + (s32)D_L27_001DED1C_003A0CD0))->unk_68->unk_00 = 1;
            D_001A663C[0] = 0;
            d->counter = 0;
        }
    }
    if (d->cuboid_index5 >= 0 && point_in_cuboid_us(&hero_position_us, d->cuboid_index5, 0) != 0) {
        if (++d->counter >= 0x12D) {
            if (help_slots_us.unk_35C >= 0) help_show(0xBA4, 0x47);
            d->counter = 0;
            d->cuboid_index5 = -1;
        }
    }
    if (d->unk_B4 >= 0 && point_in_cuboid_us(&hero_position_us, d->unk_B4, 0) != 0 && d->unk_C0 != -1
        && ((S_2548_E *)((d->unk_C0 << 8) + (s32)D_L27_001DED1C_003A0CD0))->unk_20 != 0xFE && ((S_2548_E *)((d->unk_C0 << 8) + (s32)D_L27_001DED1C_003A0CD0))->unk_20 != 0xFD) {
        if (++d->counter >= 0x259) {
            if (help_slots_us.unk_29C >= 0) help_show(0xB94, 0x37);
            d->unk_B4 = -1;
            d->counter = 0;
        }
    }
    ((S_2548_E *)((d->unk_100 << 8) + (s32)D_L27_001DED1C_003A0CD0))->unk_68->unk_0C = moby_is_triggered(D_L27_001DED1C_003A0CD0 + (d->unk_D8 << 8));
    if (d->unk_74 == 0 && point_in_cuboid_us(&hero_position_us, d->cuboid_index3, 0) != 0) {
        if (d->unk_52 == 0 && popup_queue_push_us(D_L27_001E8180_003A0CD0, 0xC8) != 0) {
            popup_queue_show_next_us(D_L27_001E8180_003A0CD0);
            d->unk_52 = 1;
        } else if (d->unk_52 != 0) {
            progress_flag_set(d->flag);
            moby_set_state(self, 5, 1);
        }
    }
    if (point_in_cuboid_us(&hero_position_us, d->cuboid_index2, 0) != 0) {
        camera_timed_blend_start(0, 1, 30.0f);
        if (1.0f <= D_L27_001DE6D0_003A0CD0) {
            screen_fade_in_start(0, 30.0f);
            progress_flag_set(d->flag2);
            moby_set_state(self, 7, 1);
        }
    }
}
/* localdecomp:end func_L27_003A0CD0 */
