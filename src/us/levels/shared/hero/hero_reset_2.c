/* NTSC-U counterpart of func_L01_004E1020 (src/levels/shared/L01_004DF428.c). */
#include "common.h"
typedef struct {
    u8 pad0[4688];
    s32 f1250;
    u8 pad1254[36];
    s32 f1278;
    u8 pad127C[4932];
    s32 f25C0;
} G_4DD4B0;
typedef int u128_t __attribute__((mode(TI)));
#include "vu0.h"
extern G_4DD4B0 D_001A4BE0;
#include "vu0.h"
#include "vu0.h"
extern G_4DD4B0 D_001A4BE0;

/* localdecomp:start func_L01_004DD310 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x80]; u128_t pos; u128_t rot;
    u8 padA0[0x1A20-0xA0]; u8 *effect;
    u8 pad1A24[0x25C0-0x1A24]; u8 *moby; s32 state;
} Hero_004E1020;
extern G_4DD4B0 D_001A4BE0;
void func_L01_004DD310(void) {
    extern u8 *func_003BCFB0(s32, s32);
    extern void func_003C26C8(void *);
    extern void func_003BD9A0(u8 *, s32, void *);
    extern void func_00388BF0(void *, void *);
    extern void func_00388F08(void *, void *, void *);
    extern void func_00388E58(void *, void *);
    extern void func_003BE4F0(u8 *, s32, s32, s32);
    u128_t matrix[4];
    union { u128_t q; f32 v[4]; } rotation;
    u128_t rotate_matrix[4];
    if ((*(Hero_004E1020 *)&D_001A4BE0).effect == 0) {
        (*(Hero_004E1020 *)&D_001A4BE0).effect = func_003BCFB0(0x47A, 0x80);
        if ((*(Hero_004E1020 *)&D_001A4BE0).effect == 0) return;
        *(u128_t *)((*(Hero_004E1020 *)&D_001A4BE0).effect+0x10) = (*(Hero_004E1020 *)&D_001A4BE0).pos;
        *(u128_t *)((*(Hero_004E1020 *)&D_001A4BE0).effect+0xF0) = (*(Hero_004E1020 *)&D_001A4BE0).rot;
        *(s16 *)((*(Hero_004E1020 *)&D_001A4BE0).effect+0x32) = 64;
        (*(Hero_004E1020 *)&D_001A4BE0).effect[0x31] = 1;
        (*(Hero_004E1020 *)&D_001A4BE0).effect[0x30] = 0;
        *(s16 *)((*(Hero_004E1020 *)&D_001A4BE0).effect+0x34) = 0;
        func_003C26C8((*(Hero_004E1020 *)&D_001A4BE0).effect);
    }
    if ((*(Hero_004E1020 *)&D_001A4BE0).effect) {
        func_003BD9A0((*(Hero_004E1020 *)&D_001A4BE0).moby, 5, matrix);
        *(u128_t *)((*(Hero_004E1020 *)&D_001A4BE0).effect+0x10) = matrix[3];
        func_003C26C8((*(Hero_004E1020 *)&D_001A4BE0).effect);
        qzero(&rotation);
        rotation.v[2] = -((f32 *)&(*(Hero_004E1020 *)&D_001A4BE0).rot)[2];
        func_00388BF0(rotate_matrix, &rotation);
        func_00388F08(matrix, matrix, rotate_matrix);
        func_00388E58((*(Hero_004E1020 *)&D_001A4BE0).effect+0xC0, matrix);
        *(unsigned long *)((*(Hero_004E1020 *)&D_001A4BE0).effect+0x38) = *(unsigned long *)((*(Hero_004E1020 *)&D_001A4BE0).moby+0x38);
        if ((*(Hero_004E1020 *)&D_001A4BE0).state == 75) {
            if ((*(Hero_004E1020 *)&D_001A4BE0).effect[0x43] != 1) func_003BE4F0((*(Hero_004E1020 *)&D_001A4BE0).effect, 1, 0, 10);
        } else if ((*(Hero_004E1020 *)&D_001A4BE0).effect[0x43] != 0) func_003BE4F0((*(Hero_004E1020 *)&D_001A4BE0).effect, 0, 0, 17);
    }
}
/* localdecomp:end func_L01_004DD310 */
