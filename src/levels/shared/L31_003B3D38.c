#include "common.h"

/* localdecomp:start func_L31_003B3D38 */
typedef int u128_3B22E0 __attribute__((mode(TI)));
extern u8 *func_003C24B0(s32, s32);
extern s32 func_00382468(s32);
extern void func_L01_004450F0(void *, s32, s32);
extern s32 D_L31_001DEC74;

typedef struct {
    s32 list[15];
    s16 count;
    u8 pad3E[2];
    f32 f40;
    f32 f44;
    u8 b48;
    u8 b49;
    u8 b4A;
    u8 b4B;
} Vars_3B22E0;

/* Spawns a class 7383 moby at the first of a list of mobys and stores the count and settings in
   its pvars; for filled slots, entries of the list are appended to its own list by random
   chance. Returns it, or 0. */
u8 *func_L31_003B3D38(s32 count, u8 **list, s32 unused, f32 setting_40, s32 setting_48, s32 setting_49, f32 setting_44) {
    u8 *moby;
    Vars_3B22E0 *vars;
    s32 chance;
    s32 i;

    moby = func_003C24B0(7383, 80);
    if (moby == 0) return 0;
    if (count == 0 || list == 0) return 0;
    if (list[0] == 0) return 0;
    vars = *(Vars_3B22E0 **)(moby + 104);
    {
        s32 k = 255;
        *(s16 *)(moby + 50) = k;
        moby[48] = k;
    }
    *(u128_3B22E0 *)(moby + 16) = *(u128_3B22E0 *)(list[0] + 16);
    vars->b48 = setting_48;
    vars->b49 = setting_49;
    vars->b4A = 1;
    vars->b4B = 0;
    vars->f40 = setting_40;
    vars->f44 = setting_44;
    chance = D_L31_001DEC74;
    vars->count = count;
    for (i = 0; i < count; i++) {
        if (vars->list[i] != 0 && func_00382468(100) < chance) {
            vars->list[vars->count] = (s32)list[i];
        }
    }
    func_L01_004450F0(moby, 0, -1);
    return moby;
}
/* localdecomp:end func_L31_003B3D38 */
