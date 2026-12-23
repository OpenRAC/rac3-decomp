#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_004E1020 (src/levels/shared/L01_004DF428.c). */
#include "common.h"
typedef struct {
    u8 pad0[4688];
    s32 f1250;
    u8 pad1254[36];
    s32 f1278;
    u8 pad127C[4932];
    s32 f25C0;
} HeroBlock;
typedef int u128_t __attribute__((mode(TI)));
#include "vu0.h"
extern HeroBlock hero_us;
#include "vu0.h"
#include "vu0.h"
extern HeroBlock hero_us;

/* localdecomp:start func_L01_004DD310 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x80]; u128_t pos; u128_t rot;
    u8 padA0[0x1A20-0xA0]; u8 *effect;
    u8 pad1A24[0x25C0-0x1A24]; u8 *moby; s32 state;
} HeroJoint5AttachmentState;
extern HeroBlock hero_us;
void hero_joint5_attachment_update_us(void) {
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
    if ((*(HeroJoint5AttachmentState *)&hero_us).effect == 0) {
        (*(HeroJoint5AttachmentState *)&hero_us).effect = func_003BCFB0(0x47A, 0x80);
        if ((*(HeroJoint5AttachmentState *)&hero_us).effect == 0) return;
        *(u128_t *)((*(HeroJoint5AttachmentState *)&hero_us).effect+0x10) = (*(HeroJoint5AttachmentState *)&hero_us).pos;
        *(u128_t *)((*(HeroJoint5AttachmentState *)&hero_us).effect+0xF0) = (*(HeroJoint5AttachmentState *)&hero_us).rot;
        *(s16 *)((*(HeroJoint5AttachmentState *)&hero_us).effect+0x32) = 64;
        (*(HeroJoint5AttachmentState *)&hero_us).effect[0x31] = 1;
        (*(HeroJoint5AttachmentState *)&hero_us).effect[0x30] = 0;
        *(s16 *)((*(HeroJoint5AttachmentState *)&hero_us).effect+0x34) = 0;
        func_003C26C8((*(HeroJoint5AttachmentState *)&hero_us).effect);
    }
    if ((*(HeroJoint5AttachmentState *)&hero_us).effect) {
        func_003BD9A0((*(HeroJoint5AttachmentState *)&hero_us).moby, 5, matrix);
        *(u128_t *)((*(HeroJoint5AttachmentState *)&hero_us).effect+0x10) = matrix[3];
        func_003C26C8((*(HeroJoint5AttachmentState *)&hero_us).effect);
        qzero(&rotation);
        rotation.v[2] = -((f32 *)&(*(HeroJoint5AttachmentState *)&hero_us).rot)[2];
        func_00388BF0(rotate_matrix, &rotation);
        func_00388F08(matrix, matrix, rotate_matrix);
        func_00388E58((*(HeroJoint5AttachmentState *)&hero_us).effect+0xC0, matrix);
        *(unsigned long *)((*(HeroJoint5AttachmentState *)&hero_us).effect+0x38) = *(unsigned long *)((*(HeroJoint5AttachmentState *)&hero_us).moby+0x38);
        if ((*(HeroJoint5AttachmentState *)&hero_us).state == 75) {
            if ((*(HeroJoint5AttachmentState *)&hero_us).effect[0x43] != 1) func_003BE4F0((*(HeroJoint5AttachmentState *)&hero_us).effect, 1, 0, 10);
        } else if ((*(HeroJoint5AttachmentState *)&hero_us).effect[0x43] != 0) func_003BE4F0((*(HeroJoint5AttachmentState *)&hero_us).effect, 0, 0, 17);
    }
}
/* localdecomp:end func_L01_004DD310 */
