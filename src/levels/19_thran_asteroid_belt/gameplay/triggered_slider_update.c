#include "common.h"
#include "vu0.h"

typedef struct { u8 pad[0x30]; vu0_v4 v; u8 pad2[0x40]; } P_33ECB8;
typedef struct {
    u8 pad0[0x70];
    vu0_v4 home;
    vu0_v4 away;
    s32 start_on;
    s32 move_ticks;
    s32 wanted;
    s32 sound_slot;
    s32 progress;
    s32 away_cuboid;
} V_33ECB8;

/* localdecomp:start func_L19_0033ECB8 */
__asm__(".extern D_L19_001DD204, 4");
extern f32 D_L19_001DD204;
extern P_33ECB8 *D_L19_001DF800;
extern u8 D_001A30B0[];
extern s32 func_L01_00456250(u8 *);
extern f32 func_003C3D30(void *, s32, void *, f32);
extern void func_L01_004450F0(void *, s32, s32);
extern s32 func_003A52A0(s32, s32, u8 *);
extern void func_003A4F28(s32);
extern void func_0038CE20(void *, void *, f32);
extern s32 func_0038CAD0(void *);
extern void func_003C4DA8(u8 *, void *, void *, void *);

/* Update of a moby that slides between its placed position and a second one (a cuboid's, or a
   point below derived from the ground height) as it is triggered, over a set number of seconds,
   with a looping sound while moving and a motion record for whatever rides it. */
void func_L19_0033ECB8(u8 *moby) {
    V_33ECB8 *pvars = *(V_33ECB8 **)(moby + 0x68);
    u8 *position = moby + 0x10;
    vu0_v4 old_position;
    vu0_v4 delta;
    f32 fraction;

    old_position = *(vu0_v4 *)(moby + 0x10);
    if (moby[0x21] != 0xFF)
        pvars->wanted = func_L01_00456250(moby);
    switch (moby[0x20]) {
    case 0:
        pvars->sound_slot = -1;
        pvars->home = *(vu0_v4 *)(moby + 0x10);
        pvars->away = *(vu0_v4 *)(moby + 0x10);
        if (pvars->away_cuboid != -1)
            pvars->away = D_L19_001DF800[pvars->away_cuboid].v;
        else
            pvars->away.z = func_003C3D30(position, 0, 0, 0.5f)
                + D_L19_001DD204 * *(f32 *)(moby + 0x2C) / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);
        pvars->move_ticks = (f32)pvars->move_ticks * 50.0f;
        pvars->wanted = pvars->start_on;
        if (pvars->wanted != 0) {
            *(vu0_v4 *)(moby + 0x10) = pvars->home;
            pvars->progress = pvars->move_ticks;
        } else {
            *(vu0_v4 *)(moby + 0x10) = pvars->away;
            pvars->progress = 0;
        }
        func_L01_004450F0(moby, 1, -1);
        break;
    case 1:
        if (pvars->wanted != 0 && pvars->progress < pvars->move_ticks)
            func_L01_004450F0(moby, 2, -1);
        else if (pvars->wanted == 0 && pvars->progress > 0)
            func_L01_004450F0(moby, 3, -1);
        break;
    case 2: {
        s32 slot_index;
        s32 n;
        u8 *slot;

        if (pvars->sound_slot == -1 || (slot = D_001A30B0 + (pvars->sound_slot << 7), *(u8 **)(slot + 0xDC) != moby) || slot[0xD0] == 0)
            pvars->sound_slot = func_003A52A0(0, 4, moby);
        n = pvars->progress + 1;
        pvars->progress = n;
        fraction = (f32)n / (f32)pvars->move_ticks;
        vec_sub_ab(&delta, &pvars->home, &pvars->away);
        func_0038CE20(&delta, &delta, fraction);
        vec_add_ba(moby + 0x10, &delta, &pvars->away);
        if (pvars->wanted == 0) {
            slot_index = pvars->sound_slot;
            if (slot_index != -1 && (slot = D_001A30B0 + (slot_index << 7), *(u8 **)(slot + 0xDC) == moby) && slot[0xD0] != 0)
                func_003A4F28(slot_index);
            pvars->sound_slot = -1;
            func_L01_004450F0(moby, 3, -1);
        } else if (pvars->progress > pvars->move_ticks) {
            pvars->progress = pvars->move_ticks;
            slot_index = pvars->sound_slot;
            if (slot_index != -1 && (slot = D_001A30B0 + (slot_index << 7), *(u8 **)(slot + 0xDC) == moby) && slot[0xD0] != 0)
                func_003A4F28(slot_index);
            pvars->sound_slot = -1;
            func_L01_004450F0(moby, 1, -1);
        }
        break;
    }
    case 3: {
        s32 slot_index;
        u8 *slot;

        if (*(u16 *)(moby + 0x96) >= 0x33) {
            if (pvars->sound_slot == -1 || (slot = D_001A30B0 + (pvars->sound_slot << 7), *(u8 **)(slot + 0xDC) != moby) || slot[0xD0] == 0)
                pvars->sound_slot = func_003A52A0(0, 4, moby);
            func_0038CAD0(&pvars->progress);
            fraction = (f32)pvars->progress / (f32)pvars->move_ticks;
            vec_sub_ab(&delta, &pvars->home, &pvars->away);
            func_0038CE20(&delta, &delta, fraction);
            vec_add_ba(moby + 0x10, &delta, &pvars->away);
        }
        if (pvars->wanted != 0) {
            func_L01_004450F0(moby, 2, -1);
        } else if (pvars->progress <= 0) {
            pvars->progress = 0;
            slot_index = pvars->sound_slot;
            if (slot_index != -1 && (slot = D_001A30B0 + (slot_index << 7), *(u8 **)(slot + 0xDC) == moby) && slot[0xD0] != 0)
                func_003A4F28(slot_index);
            pvars->sound_slot = -1;
            func_L01_004450F0(moby, 1, -1);
        }
        break;
    }
    }
    if (*(u16 *)(moby + 0x96) < 0xFFFF)
        *(u16 *)(moby + 0x96) = *(u16 *)(moby + 0x96) + 1;
    vec_sub_ba(&delta, moby + 0x10, &old_position);
    func_003C4DA8((u8 *)pvars + 0x30, &delta, moby + 0xF0, moby + 0xF0);
}
/* localdecomp:end func_L19_0033ECB8 */
