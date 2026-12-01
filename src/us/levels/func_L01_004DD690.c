/* NTSC-U counterpart of func_L01_004E13A0 (src/levels/shared/L01_004DF428.c). */
#include "common.h"
typedef struct {
    u8 pad0[4688];
    s32 f1250;
    u8 pad1254[36];
    s32 f1278;
    u8 pad127C[4932];
    s32 f25C0;
} G_4DD4B0;
#include "vu0.h"
extern G_4DD4B0 D_001A4BE0;
#include "vu0.h"
#include "vu0.h"
extern f32 D_L01_001DBD7C __attribute__((section(".sdata")));
extern G_4DD4B0 D_001A4BE0;
#include "vu0.h"
extern G_4DD4B0 D_001A4BE0;
extern G_4DD4B0 D_001A4BE0;

/* localdecomp:start func_L01_004DD690 */
typedef struct {
    u8 p0[0x238]; s32 mode;
    u8 p23C[0x25C0-0x23C]; u8 *moby;
    u8 p25C4[0x25E4-0x25C4]; u8 critter;
    u8 p25E5[0x25F8-0x25E5]; s32 active;
    u8 p25FC[0x286C-0x25FC]; u8 *effect;
    u8 p2870[0x2888-0x2870]; s16 a, b, c;
    u8 p288E[0x28A8-0x288E]; s16 timer, type;
} Hero_004E13A0;
extern G_4DD4B0 D_001A4BE0;
extern f32 D_L01_001DBD7C __attribute__((section(".sdata")));
extern f32 D_L01_002F575C __attribute__((section(".data")));
__asm__(".extern D_L01_001DBD7C, 4");
void func_L01_004DD690(void) {
    extern void func_L01_0050BF58(void);
    extern void func_L01_004EA708(void);
    extern void func_L01_004E3EF0_004DD690(void);
    extern void func_L01_004E4550(void *, void *, void *);
    extern void func_L01_004EFDD8(void);
    extern void func_L01_004DCF08(void);
    extern void func_L01_004DCFA0(void);
    extern void func_L01_00503B68_004DD690(void);
    extern void func_L01_004E5688(void);
    extern void func_L01_004F1208(void);
    extern void func_L01_004DC790(void);
    extern void func_L01_004E09A8(void);
    extern void func_L01_004DF380(void);
    extern void func_L01_0050EE90(void);
    extern void func_L01_004DF108(void);
    extern void func_L01_004DCC10(void);
    extern void func_L01_004DCFC8(void);
    extern void func_L01_004DD310(void);
    extern void func_0039FE80(s32, s32, u8 *);
    extern void func_L01_0042D288(void *);
    extern void func_L01_004E0B00(void);
    extern void func_L01_004405F4(u8 *);
    func_L01_0050BF58();
    func_L01_004EA708();
    func_L01_004E3EF0_004DD690();
    if ((*(Hero_004E13A0 *)&D_001A4BE0).critter == 1) {
        func_L01_004E4550((u8 *)&D_001A4BE0 + 0x80, (u8 *)&D_001A4BE0 + 0x90, (u8 *)&D_001A4BE0 + 0x500);
        func_L01_004EFDD8();
        if ((*(Hero_004E13A0 *)&D_001A4BE0).critter == 1) {
            func_L01_004DCF08();
            func_L01_004DCFA0();
        }
    }
    (*(Hero_004E13A0 *)&D_001A4BE0).mode = 4;
    func_L01_00503B68_004DD690();
    func_L01_004E5688();
    if ((*(Hero_004E13A0 *)&D_001A4BE0).critter == 0) return;
    func_L01_004F1208();
    func_L01_004DC790();
    if ((*(Hero_004E13A0 *)&D_001A4BE0).critter == 0) return;
    func_L01_004E09A8();
    func_L01_004DF380();
    func_L01_0050EE90();
    func_L01_004DF108();
    if ((*(Hero_004E13A0 *)&D_001A4BE0).critter == 1) {
        D_L01_002F575C = D_L01_001DBD7C;
        func_L01_004DCC10();
        func_L01_004DCFC8();
        func_L01_004DD310();
        if ((*(Hero_004E13A0 *)&D_001A4BE0).effect) {
            func_0039FE80((s32)((*(Hero_004E13A0 *)&D_001A4BE0).effect + 0x10), 0, (*(Hero_004E13A0 *)&D_001A4BE0).moby);
            (*(Hero_004E13A0 *)&D_001A4BE0).timer = 57;
            (*(Hero_004E13A0 *)&D_001A4BE0).type = *(u16 *)&(*(Hero_004E13A0 *)&D_001A4BE0).effect;
        }
        (*(Hero_004E13A0 *)&D_001A4BE0).effect = 0;
    }
    func_L01_0042D288((u8 *)&D_001A4BE0 + 0x80);
    if ((*(Hero_004E13A0 *)&D_001A4BE0).critter == 3) {
        if ((*(Hero_004E13A0 *)&D_001A4BE0).active == 0 || (*(Hero_004E13A0 *)&D_001A4BE0).active == 30) {
            goto clear_active;
        } else if ((*(Hero_004E13A0 *)&D_001A4BE0).c == 0) {
            (*(Hero_004E13A0 *)&D_001A4BE0).a = 1;
            (*(Hero_004E13A0 *)&D_001A4BE0).c = 18;
            (*(Hero_004E13A0 *)&D_001A4BE0).b = 1;
        }
        goto after_active;
clear_active:
        (*(Hero_004E13A0 *)&D_001A4BE0).active = 0;
    }
after_active:
    func_L01_004E0B00();
    func_L01_004405F4((*(Hero_004E13A0 *)&D_001A4BE0).moby);
}
/* localdecomp:end func_L01_004DD690 */
