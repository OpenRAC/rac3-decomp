#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L19_00323000 */
typedef struct { u8 pad[0x10]; vu0_v4 position; u8 pad2[0xE0]; } N_323000;
typedef struct { u8 pad[0x30]; vu0_v4 v; u8 pad2[0x40]; } P_323000;
typedef struct {
    s32 moby_a;
    s32 moby_b;
    s32 cuboid_a;
    s32 cuboid_b;
    vu0_v4 end_a;
    vu0_v4 end_b;
    u8 x30, x31, x32, x33;
    u8 pad34[0x10];
    s32 sound_slot;
    s32 hit_sound_timer;
    u8 pad4C[0x24];
    vu0_v4 curve_start;
    vu0_v4 curve_end;
    s32 x90;
    s32 x94;
    s32 x98;
    s32 x9C;
} V_323000;
__asm__(".extern D_L19_001DF71C, 4");
__asm__(".extern D_L19_001DF800, 4");
extern N_323000 *D_L19_001DF71C;
extern P_323000 *D_L19_001DF800;
extern s32 D_00142668[];
extern u8 *D_L19_001E8E58[];
extern u8 D_001A30B0[];
extern u8 D_L19_001D66F0[8];
extern char D_L19_001D64E0[] __attribute__((section(".sdata")));
extern void func_003C2880(void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_003C7DD8(void *);
extern void func_L01_0040C7A0(void *, void *);
extern void func_L01_004450F0(void *, s32, s32);
extern s32 func_003A52A0(s32, s32, u8 *);
extern u8 *func_L01_0046B458(u8 *position, s32 life, f32 size, f32 start_size, s32 colour, s32 roll_kind,
                             s32 spin, void *velocity, f32 unk, s32 delay);
extern void func_L01_0040C8A0(void *, void *);
extern void func_L01_00404A10(void *, void *);
extern int func_L19_00323398(char *a);
extern s32 func_0038CAD0(void *);
extern s32 func_L19_003D0130(s32 a);
extern s32 func_L03_00433C70(void *, void *, void *, s32, s32, s32, s32, f32, f32);

/* Update of a damaging beam between two points, each a moby or a cuboid: draws jagged curves and
   sparkles between them, loops a sound, and tests a collision line whose damage grows with the
   hero's maximum health, with a sound at most every 17 frames on a hit. */
void func_L19_00323000(u8 *moby) {
    V_323000 *pvars = *(V_323000 **)(moby + 0x68);
    vu0_v4 middle;
    u8 *slot;

    switch (moby[0x20]) {
    case 0:
        if (pvars->moby_a != -1)
            pvars->end_a = D_L19_001DF71C[pvars->moby_a].position;
        else if (pvars->cuboid_a != -1)
            pvars->end_a = D_L19_001DF800[pvars->cuboid_a].v;
        else
            pvars->end_a = *(vu0_v4 *)(moby + 0x10);
        if (pvars->moby_b != -1)
            pvars->end_b = D_L19_001DF71C[pvars->moby_b].position;
        else if (pvars->cuboid_b != -1)
            pvars->end_b = D_L19_001DF800[pvars->cuboid_b].v;
        else {
            func_003C2880(moby);
            return;
        }
        vec_add_ba(&middle, &pvars->end_a, &pvars->end_b);
        func_0038CE20(&middle, &middle, 0.5f);
        *(vu0_v4 *)(moby + 0x10) = middle;
        func_003C7DD8(moby);
        moby[0x31] = 0;
        *(u16 *)(moby + 0x34) |= 1;
        pvars->x90 = -1;
        pvars->curve_start = pvars->end_a;
        pvars->curve_end = pvars->end_b;
        pvars->x98 = (pvars->x33 << 24) | (pvars->x32 << 16) | (pvars->x31 << 8) | pvars->x30;
        pvars->x9C = (pvars->x33 << 24) | (pvars->x32 << 16) | (pvars->x31 << 8) | pvars->x30;
        pvars->x94 = -1;
        func_L01_0040C7A0(&pvars->curve_start, D_L19_001D64E0);
        func_L01_004450F0(moby, 1, -1);
        break;
    case 1:
        if (pvars->sound_slot == -1 || (slot = D_001A30B0 + (pvars->sound_slot << 7), *(u8 **)(slot + 0xDC) != moby) || slot[0xD0] == 0)
            pvars->sound_slot = func_003A52A0(0, 4, moby);
        func_L01_0046B458((u8 *)&pvars->end_a, 1, 1.0f, 1.0f, (pvars->x33 << 24) | (pvars->x32 << 16) | (pvars->x31 << 8) | pvars->x30,
                          0, 0, D_L19_001D66F0, 0.0f, 0);
        func_L01_0046B458((u8 *)&pvars->end_b, 1, 1.0f, 1.0f, (pvars->x33 << 24) | (pvars->x32 << 16) | (pvars->x31 << 8) | pvars->x30,
                          0, 0, D_L19_001D66F0, 0.0f, 0);
        func_L01_0040C8A0(&pvars->curve_start, D_L19_001D64E0);
        func_L01_00404A10(func_L19_00323398, moby);
        func_0038CAD0(&pvars->hit_sound_timer);
        if (func_L03_00433C70(moby, &pvars->end_a, &pvars->end_b, 0x410001, 0, 1, 0,
                              (f32)func_L19_003D0130(D_00142668[0] / 5 + 1), 1.0f) != 0
            && D_L19_001E8E58[0] != 0 && pvars->hit_sound_timer <= 0) {
            func_003A52A0(1, 0, moby);
            pvars->hit_sound_timer = 0x11;
        }
        break;
    }
}
/* localdecomp:end func_L19_00323000 */

/* localdecomp:start func_L19_00323398 */
extern int func_L01_0040C948(void *, void *);
extern char D_L19_001D64E0[] __attribute__((section(".sdata")));
/* Draw callback for the beam above: draws the jagged curve stored at pvars +0x70. */
int func_L19_00323398(char *moby)
{
    return func_L01_0040C948(*(char **)(moby + 0x68) + 0x70, D_L19_001D64E0);
}
/* localdecomp:end func_L19_00323398 */
