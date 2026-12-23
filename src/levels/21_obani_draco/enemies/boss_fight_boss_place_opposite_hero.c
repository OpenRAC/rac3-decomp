#include "common.h"

/* declared by functions of L21_00336EF0.c, which this file was cut from */
extern s32 func_L01_0043B568(s32, s32, s32);

/* localdecomp:start func_L21_003381D8 */
#include "vu0.h"
extern s32 func_L01_0043B568(s32, s32, s32);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_003C3D30(void *, s32, s32, f32);
extern void func_L21_00337BF0(void *arg0);
extern u8 *D_L21_001DED9C_003381D8;
extern u8 D_001A4BE0[];
extern vu0_v4 D_L21_001D66B0 __attribute__((section(".sdata")));
extern f32 D_L21_001DCF40;
__asm__(".extern D_L21_001DCF40, 4");
extern f32 D_L21_001DCF44;

typedef s32 (*Fn1_003381D8)(u8 *);

/* Unless the boss is already occupied, moves it to a point 9 units from the arena center on the
   side away from the hero, facing the center. */
void func_L21_003381D8(void *moby) {
    u8 *boss;
    u8 *boss_funcs;
    vu0_v4 position;
    vu0_v4 facing;
    u8 *hero_data;

    boss = D_L21_001DED9C_003381D8 + (*(s32 *)(*(u8 **)((u8 *)moby + 0x68) + 0x24) << 8);
    boss_funcs = (u8 *)func_L01_0043B568(0x1BC5, 0, 0x44);
    if (boss_funcs == 0) {
        return;
    }
    if (((Fn1_003381D8)(*(void **)(boss_funcs + 0x1C)))(boss) != 0) {
        return;
    }
    hero_data = D_001A4BE0;
    position.x = func_0038D098(func_0038DAB8(func_0038D160(*(f32 *)(hero_data + 0x80) - D_L21_001DCF40,
                                                      *(f32 *)(hero_data + 0x84) - D_L21_001DCF44), 3.1415927f)) * 9.0f;
    position.y = func_0038D0B0(func_0038DAB8(func_0038D160(*(f32 *)(hero_data + 0x80) - D_L21_001DCF40,
                                                      *(f32 *)(hero_data + 0x84) - D_L21_001DCF44), 3.1415927f)) * 9.0f;
    position.z = 0.0f;
    vec_add_ab(&position, &D_L21_001DCF40, &position);
    position.z = func_003C3D30(&position, 0, 0, 0.5f);
    facing = D_L21_001D66B0;
    facing.z = func_0038D160(D_L21_001DCF40 - position.x, D_L21_001DCF44 - position.y);
    ((void (*)(u8 *, s32, void *, void *))(*(void **)(boss_funcs + 0xC)))(boss, 3, &position, &facing);
    ((void (*)(u8 *, s32))(*(void **)(boss_funcs + 0x18)))(boss, 3);
    ((void (*)(u8 *, s32))(*(void **)(boss_funcs + 0x10)))(boss, 1);
    func_L21_00337BF0(moby);
}
/* localdecomp:end func_L21_003381D8 */
