/* NTSC-U counterpart of func_L01_004E0160 (src/levels/shared/L01_004DF428.c). */
#include "common.h"

/* localdecomp:start func_L01_004DC480 */
#include "vu0.h"
typedef int u128_4E0160 __attribute__((mode(TI)));
typedef struct {
    u8 joint;
    u8 active;
    u8 pad2;
    u8 set;
    u8 pad4[0xC - 4];
    f32 amount;
    u128_4E0160 a;
    u128_4E0160 b;
    u128_4E0160 c;
} Lid_4E0160;
typedef struct {
    u8 pad0[0x43];
    u8 seq;
} Moby_4E0160;
extern u8 D_001A71C4[];
void func_L01_004DC480(void *spring)
{
    extern s32 func_L01_004DC420(s32);
    extern void func_003BD778(Moby_4E0160 *, Lid_4E0160 *);
    extern void func_L01_00437350(Moby_4E0160 *, s32, Lid_4E0160 *);
    extern void func_L01_004455F0(f32 *, f32 *, f32, f32, f32, f32, s32);
    extern void func_L01_00445168(f32 *, f32 *, f32, f32, f32, f32);
    extern void func_003BEA80(void *, void *);
    u8 *s = spring;
    Moby_4E0160 *m=(Moby_4E0160 *)func_L01_004DC420(*(s16 *)(s+0xA2));
    if (!m) return;
    if (D_001A71C4[0] == 0) {
        s32 type=*(s16 *)(s+0xA2);
        if (type==4 || type==2 || type==6 || type==7 || type==3) return;
    } else if (*(s16 *)(s+0xA2)==0) return;
    if (*(f32 *)(s+0x60)==0.0f && *(f32 *)(s+0x64)==0.0f && *(f32 *)(s+0x68)==0.0f &&
        *(f32 *)(s+0x90)==0.0f && *(f32 *)(s+0x94)==0.0f && *(f32 *)(s+0x98)==0.0f &&
        fabs_asm(*(f32 *)(s+0x70))<0.003f && fabs_asm(*(f32 *)(s+0x74))<0.003f && fabs_asm(*(f32 *)(s+0x78))<0.003f &&
        *(f32 *)(s+0xAC)==1.0f &&
        fabs_asm(*(f32 *)(s+0x40))<0.005f && fabs_asm(*(f32 *)(s+0x44))<0.005f && fabs_asm(*(f32 *)(s+0x48))<0.005f) {
        if (s[1]) func_003BD778(m,(Lid_4E0160 *)spring);
    } else {
        func_L01_004455F0((f32 *)(s+0x40),(f32 *)(s+0x50),*(f32 *)(s+0x60),*(f32 *)(s+0xA4),*(f32 *)(s+0xA8),0.0f,2);
        func_L01_004455F0((f32 *)(s+0x44),(f32 *)(s+0x54),*(f32 *)(s+0x64),*(f32 *)(s+0xA4),*(f32 *)(s+0xA8),0.0f,2);
        func_L01_004455F0((f32 *)(s+0x48),(f32 *)(s+0x58),*(f32 *)(s+0x68),*(f32 *)(s+0xA4),*(f32 *)(s+0xA8),0.0f,2);
        func_L01_00445168((f32 *)(s+0x70),(f32 *)(s+0x80),*(f32 *)(s+0x90),*(f32 *)(s+0xA4),*(f32 *)(s+0xA8),0.0f);
        func_L01_00445168((f32 *)(s+0x74),(f32 *)(s+0x84),*(f32 *)(s+0x94),*(f32 *)(s+0xA4),*(f32 *)(s+0xA8),0.0f);
        func_L01_00445168((f32 *)(s+0x78),(f32 *)(s+0x88),*(f32 *)(s+0x98),*(f32 *)(s+0xA4),*(f32 *)(s+0xA8),0.0f);
        if (!s[1]) func_L01_00437350(m,*(s16 *)(s+0xA0),(Lid_4E0160 *)spring);
        func_003BEA80(s+0x10,s+0x40);
        *(u128_4E0160 *)(s+0x30)=*(u128_4E0160 *)(s+0x70);
        *(f32 *)(s+0x20)=*(f32 *)(s+0xAC);
        *(f32 *)(s+0x24)=*(f32 *)(s+0xAC);
        *(f32 *)(s+0x28)=*(f32 *)(s+0xAC);
    }
    qzero(s+0x90);
    qzero(s+0x60);
    *(f32 *)(s+0xAC)=1.0f;
}
/* localdecomp:end func_L01_004DC480 */
