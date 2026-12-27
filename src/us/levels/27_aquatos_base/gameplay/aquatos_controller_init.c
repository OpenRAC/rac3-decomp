#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_27.h"
#include "names/us/levels/shared.h"

/*
 * NTSC-U version of `aquatos_controller_init` in
 * src/levels/27_aquatos_base/gameplay/aquatos_controller_update.c. Constants changed from PAL to
 * NTSC-U: 250 -> 300.
 */
#include "vu0.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"
extern u8 *D_L27_001DED1C_0039FF38;
extern struct S_L27_001DEE00 *D_L27_001DEE00_0039FF38;
extern void moby_sounds_stop(void *, s32);
extern void aquatos_controller_init_us(struct Moby *);
extern void moby_set_state(void *, s32, s32);

/* localdecomp:start func_L27_0039FF38 */
typedef struct {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 moby_index;
    /* 0x08 */ u8 unk_08[0xC];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 slot;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ u8 unk_28[4];
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ s32 flag;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ u8 unk_3C[0x14];
    /* 0x50 */ u8 unk_50;
    /* 0x51 */ u8 unk_51;
    /* 0x52 */ u8 unk_52;
    /* 0x53 */ u8 unk_53;
    /* 0x54 */ u8 unk_54[4];
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ u8 unk_5C[4];
    /* 0x60 */ s32 unk_60;
    /* 0x64 */ u8 unk_64[8];
    /* 0x6C */ s32 unk_6C;
    /* 0x70 */ u8 unk_70[4];
    /* 0x74 */ s32 unk_74;
    /* 0x78 */ u8 unk_78[8];
    /* 0x80 */ vu0_v4 unk_80;
    /* 0x90 */ s32 unk_90;
    /* 0x94 */ u8 unk_94[0x24];
    /* 0xB8 */ s32 unk_B8;
    /* 0xBC */ u8 unk_BC[0x20];
    /* 0xDC */ s32 counter;
} S_17B0_D;
extern u8 progress_flags_us[];
extern s32 level_current_us;
extern s32 game_mode_cooldown_active(void);
extern void refresh_moby_spatial_bounds_from_basis_us(void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ vu0_q unk_30;
    /* 0x40 */ u8 pad_40[0x30];
    /* 0x70 */ vu0_q unk_70;
} AquatosControllerInitDataEntry;


/* Initialises a moby's state block: clears flags, sets defaults, saves and lowers a linked object's
 * position, sets up or hides a pair of linked objects, then moves to states 4-7 for each progress
 * flag that is set in a global table. */
void aquatos_controller_init_us(struct Moby *self) {
    S_17B0_D *d = self->pvar;
    AquatosControllerUpdateView *e;
    d->unk_50 = 0;
    d->unk_51 = 0;
    d->unk_52 = 0;
    d->unk_53 = 0;
    e = (AquatosControllerUpdateView *)(D_L27_001DED1C_0039FF38 + (d->unk_90 << 8));
    d->unk_18 = 0;
    d->unk_14 = 0x12C;
    d->slot = -1;
    d->unk_24 = -1;
    d->unk_1C = 0;
    d->unk_74 = 0;
    d->unk_6C = 0;
    d->unk_B8 = 0;
    d->counter = 0;
    d->unk_80 = e->unk_10;
    e->unk_36 = 0x7F80;
    e->unk_10.z += -15.0f;
    moby_set_state(self, 1, 0);
    if (game_mode_cooldown_active() != 0) {
        d->unk_51 = 1;
        *(vu0_q *)&((AquatosControllerUpdateView *)((d->moby_index << 8) + (s32)D_L27_001DED1C_0039FF38))->unk_10 = ((AquatosControllerInitDataEntry *)D_L27_001DEE00_0039FF38)[d->unk_60].unk_30;
        *(vu0_q *)&((AquatosControllerUpdateView *)((d->moby_index << 8) + (s32)D_L27_001DED1C_0039FF38))->unk_F0 = ((AquatosControllerInitDataEntry *)D_L27_001DEE00_0039FF38)[d->unk_60].unk_70;
        ((AquatosControllerUpdateView *)((d->moby_index << 8) + (s32)D_L27_001DED1C_0039FF38))->unk_34 &= 0xFFBE;
        ((AquatosControllerUpdateView *)((d->moby_index << 8) + (s32)D_L27_001DED1C_0039FF38))->unk_34 |= ((AquatosControllerUpdateView *)((d->moby_index << 8) + (s32)D_L27_001DED1C_0039FF38))->unk_24->unk_44 & 0x1000;
        ((AquatosControllerUpdateView *)((d->moby_index << 8) + (s32)D_L27_001DED1C_0039FF38))->unk_98 = ((AquatosControllerUpdateView *)((d->moby_index << 8) + (s32)D_L27_001DED1C_0039FF38))->unk_24->unk_10;
        ((AquatosControllerUpdateView *)((d->moby_index << 8) + (s32)D_L27_001DED1C_0039FF38))->unk_34 &= 0xFFFD;
        ((AquatosControllerUpdateView *)((d->unk_58 << 8) + (s32)D_L27_001DED1C_0039FF38))->unk_34 |= 0x41;
        ((AquatosControllerUpdateView *)((d->unk_58 << 8) + (s32)D_L27_001DED1C_0039FF38))->unk_34 &= 0xEFFF;
        ((AquatosControllerUpdateView *)((d->unk_58 << 8) + (s32)D_L27_001DED1C_0039FF38))->unk_98 = 0;
        moby_sounds_stop(D_L27_001DED1C_0039FF38 + (d->unk_58 << 8), 1);
    } else {
        d->unk_51 = 0;
        ((AquatosControllerUpdateView *)((d->moby_index << 8) + (s32)D_L27_001DED1C_0039FF38))->unk_34 |= 0x41;
        ((AquatosControllerUpdateView *)((d->moby_index << 8) + (s32)D_L27_001DED1C_0039FF38))->unk_34 &= 0xEFFF;
        ((AquatosControllerUpdateView *)((d->moby_index << 8) + (s32)D_L27_001DED1C_0039FF38))->unk_98 = 0;
        moby_sounds_stop(D_L27_001DED1C_0039FF38 + (d->moby_index << 8), 1);
        ((AquatosControllerUpdateView *)((d->moby_index << 8) + (s32)D_L27_001DED1C_0039FF38))->unk_34 |= 2;
    }
    if (progress_flags_us[d->unk_2C + (level_current_us << 4)] & 0x80) {
        d->unk_50 = 1;
        moby_set_state(self, 4, 2);
    }
    if (progress_flags_us[d->flag + (level_current_us << 4)] & 0x80) {
        d->unk_52 = 1;
        moby_set_state(self, 5, 1);
    }
    if (progress_flags_us[d->unk_34 + (level_current_us << 4)] & 0x80) {
        e->unk_10 = d->unk_80;
        d->unk_74 = 1;
        moby_set_state(self, 6, 2);
    }
    if (progress_flags_us[d->unk_38 + (level_current_us << 4)] & 0x80) {
        moby_set_state(self, 7, 1);
    }
    refresh_moby_spatial_bounds_from_basis_us(e);
}
/* localdecomp:end func_L27_0039FF38 */
