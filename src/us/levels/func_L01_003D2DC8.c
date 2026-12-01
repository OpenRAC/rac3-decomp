/* NTSC-U counterpart of func_L01_003D4828 (src/levels/shared/L01_003D0D48.c). */
#include "common.h"
#include "vu0.h"
typedef int u128_t __attribute__((mode(TI)));
#include "vu0.h"
#include "structs/hero.h"
extern u8 D_001A4C60[];
extern u8 D_001A4C60[];
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/hero.h"
typedef struct { u8 p0[1]; u8 b1; u8 p2[0xEE]; } R_003D3100;
extern R_003D3100 D_L01_002C5640[];
extern u8 D_001425C0[];
#include "vu0.h"
#include "vu0.h"
#include "structs/hero.h"
#include "vu0.h"

/* localdecomp:start func_L01_003D2DC8 */
#include "vu0.h"
extern u8 D_001A4C60[];
extern u8 *D_L01_00221288 __attribute__((section(".data")));
extern u8 D_001425C0[];
extern s32 D_L01_001DFDB4[] __attribute__((section(".sdata")));
void func_L01_003D2DC8(u8 *m) {
    extern u8 D_L01_001D66B0;
    extern s32 func_0037E1D8(s32);
    extern f32 func_L01_00440918(f32, f32);
    extern u8 *func_L01_00466F98(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
    extern void func_0037E2F0(void *, f32, f32);
    extern void func_00388830(vu0_v4 *, vu0_v4 *, f32);
    extern u8 *func_L01_0046FE70(void *, void *, s32, f32);
    extern f32 func_00388800(void *, void *);
    extern s32 func_L01_004166F8(s32);
    extern void func_L01_004C5910(s32, s32);
    extern void func_L01_00416CC8(s32);
    extern void func_L01_00416640(s32, s32);
    extern void func_L01_00390208(void);
    extern void func_003BD360(u8 *);
    vu0_v4 pos, jitter, origin, delta;
    u8 *effect;
    s32 state, n;
    R_003D3100 *table;
    f32 duration = 105000.0f;
    if (*(u8 **)(m+0xB8))
        *(u128_t *)(m+0x10) = *(u128_t *)(*(u8 **)(m+0xB8)+0x10);
    *(u128_t *)&pos = *(u128_t *)(m+0x10);
    pos.z += 0.5f;
    if (func_0037E1D8(2)) {
        effect = func_L01_00466F98(&pos, &D_L01_001D66B0, 15, 6, 0x409020,
            (s32)func_L01_00440918(1.0f,-1.0f),420000.0f,500.0f,1.0f,0.0f,0.0f);
        if (effect) effect[2] = D_L01_00221288[1];
    }
    jitter.x = pos.x + func_L01_00440918(0.0f,0.04f);
    jitter.y = pos.y + func_L01_00440918(0.0f,0.04f);
    jitter.z = pos.z + func_L01_00440918(0.0f,0.04f);
    effect = func_L01_00466F98(&jitter,&D_L01_001D66B0,15,127,0x408020,
        (s32)func_L01_00440918(1.0f,-1.0f),duration*2.4f,500.0f,1.0f,0.0f,0.0f);
    if (effect) {
        effect[3] = func_0037E1D8(2) ? 72 : 68;
        effect[2] = D_L01_00221288[0];
    }
    func_0037E2F0(&origin,0.025f,0.15f);
    vec_add_ab(&origin,&origin,&pos);
    vec_sub_ab(&delta,&pos,&origin);
    func_00388830(&delta,&delta,0.0125000011f);
    func_L01_0046FE70(&origin,&delta,15,1.0f);
    if (m[0xBC] && func_00388800(m+0x10,D_001A4C60)<10.0f) {
        state = *(s32 *)(D_001A4C60+0x11A8);
        if (state != 9) {
            n = func_L01_004166F8(state);
            table = D_L01_002C5640;
            if (table[D_001425C0[state]].b1 != n) {
                if (table[D_001425C0[state]].b1 == n-1 && state != 127) {
                    D_L01_001DFDB4[1] = 1;
                    func_L01_004C5910(state,*(s16 *)((u8 *)&table[D_001425C0[state]] + 0x46));
                    func_L01_00416CC8(*(s16 *)((u8 *)&table[D_001425C0[state]] + 0x46));
                    D_L01_001DFDB4[1] = 0;
                } else {
                    func_L01_00416640(state,0);
                    func_L01_00416CC8(state);
                    func_L01_00390208();
                }
                func_003BD360(m);
            }
        }
    }
}
/* localdecomp:end func_L01_003D2DC8 */
