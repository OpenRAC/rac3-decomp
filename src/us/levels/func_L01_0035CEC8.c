/* NTSC-U counterpart of func_L01_0035DC18 (src/levels/shared/L01_0035C8D0.c). */
#include "common.h"
#include "vu0.h"
typedef int s128 __attribute__((mode(TI)));
extern u8 D_001A4BE0[];
#include "vu0.h"
extern s32 D_L01_001DD728;
extern u8 *func_L01_003C0F78(void *, void *);
extern s32 D_L01_001DD728;

/* localdecomp:start func_L01_0035CEC8 */
extern s32 D_L01_001DD728;
__asm__(".extern D_L01_001DD728, 4");
void func_L01_0035CEC8(u8 *m) {
    extern s32 func_L01_004C7670(void);
    extern void func_L01_004C6EC8(void *, void *);
    extern f32 func_00389380(f32, f32);
    extern void func_L01_0035D2C0(u8 *);
    extern void func_L01_0035D738_0035CEC8(u8 *);
    extern f32 func_0037E250(f32, f32);
    extern void func_00388830(void *, void *, f32);
    extern u8 *func_L01_003C0F78(void *, void *);
    extern void func_L01_00441FB8(void *, s32, s32);
    s128 position;
    u8 *agent;
    u8 *hero;
    if (func_L01_004C7670()) func_L01_004C6EC8(m+0x10,m+0x10);
    switch (m[0x20]) {
    case 0:
        *(f32 *)(m+0xF0) = func_00389380(*(f32 *)(m+0xF0),0.069813177f);
        *(f32 *)(m+0xF4) = func_00389380(*(f32 *)(m+0xF4),0.189077333f);
        func_L01_0035D2C0(m);
        break;
    case 2:
        if (D_L01_001DD728 >= 8) goto finished;
        hero = D_001A4BE0;
        position = *(s128 *)(*(u8 **)(hero+0x25C0)+0xC0);
        func_00388830(&position,&position,func_0037E250(0.25f,0.75f));
        vec_add_ba(&position, m + 0x10, &position);
        agent = func_L01_003C0F78(m,&position);
        if (agent) *(s32 *)(agent+0xB8) = *(s32 *)(m+0xB8);
        D_L01_001DD728++;
        if (D_L01_001DD728 >= 8) goto finished;
        position = *(s128 *)(*(u8 **)(hero+0x25C0)+0xC0);
        func_00388830(&position,&position,-func_0037E250(0.25f,0.75f));
        vec_add_ba(&position, m + 0x10, &position);
        agent = func_L01_003C0F78(m,&position);
        if (agent) *(s32 *)(agent+0xB8) = *(s32 *)(m+0xB8);
        D_L01_001DD728++;
        if (D_L01_001DD728 >= 8) goto finished;
        position = *(s128 *)(*(u8 **)(hero+0x25C0)+0xD0);
        func_00388830(&position,&position,func_0037E250(0.25f,0.75f));
        vec_add_ba(&position, m + 0x10, &position);
        agent = func_L01_003C0F78(m,&position);
        if (agent) *(s32 *)(agent+0xB8) = *(s32 *)(m+0xB8);
        D_L01_001DD728++;
        if (D_L01_001DD728 >= 8) goto finished;
        position = *(s128 *)(*(u8 **)(hero+0x25C0)+0xD0);
        func_00388830(&position,&position,-func_0037E250(0.25f,0.75f));
        vec_add_ba(&position, m + 0x10, &position);
        agent = func_L01_003C0F78(m,&position);
        if (agent) *(s32 *)(agent+0xB8) = *(s32 *)(m+0xB8);
        D_L01_001DD728++;
finished:
        func_L01_00441FB8(m,1,-1);
        break;
    case 1:
        func_L01_0035D738_0035CEC8(m);
        break;
    }
}
/* localdecomp:end func_L01_0035CEC8 */
