#include "common.h"
#include "names/us/mp_core.h"

/* NTSC-U version of func_00295378 (src/mp_core/transition/draw_fade.c): 5 -> 6 */

/* localdecomp:start func_U_00295368 */
typedef struct {
    u8 pad0[0x18];
    s16 unk_18;
    u8 pad1A[0x15C - 0x1A];
    s32 unk_15C;
    u8 pad160[4];
    s32 unk_164;
    u8 pad168[0x17C - 0x168];
    s32 unk_17C;
} S_00295378;
typedef struct {
    u8 pad0[0x10];
    u32 unk_10;
} T_00295378;
typedef struct {
    u8 pad0[7];
    u8 unk_07;
    u8 pad8[0x38];
} U_00295378;
typedef struct {
    u8 pad0[0x90];
    s32 handles[6];
} V_00295378;
extern S_00295378 D_U_001A4560_00295378;
extern T_00295378 D_U_00247740_00295378;
extern U_00295378 D_U_002257E0_00295378;
extern V_00295378 D_U_001FE1A0_00295378;
extern u8 D_U_00247580[];
extern s32 D_U_002444EC;
extern s32 D_U_0024057C;
extern s32 D_U_0024145C;
__asm__(".extern D_U_0024145C, 4");
extern s32 D_U_002444C0;
extern void func_U_00280170(void *, s32, s32);
extern void func_U_0028C2E8(s32, s32, s32, s32, s32);
extern void func_U_0028C188(void);
extern void func_U_001264E0(s32);
extern s32 func_U_00194CB8(s32 a, s32 b, s32 c, s32 d, s32 e);
extern void func_U_00194760(void);
extern s32 func_U_00193680(void);
extern void func_U_00294338();
extern void func_U_0028CE18(void);
extern s32 func_U_00193C70(s32 a);
extern void func_U_00193C40(void);
extern void func_U_00288C70(void);
extern void func_U_00287B18(void);
extern s32 func_U_00194C78(s32 a);
extern s16 func_U_0028DAA8(s32);
extern s32 net_update_us(void);
extern void func_U_0027EC58(s32);
extern s32 func_U_002876E0(void);
extern s32 func_U_00194B28(s32);
extern void func_U_00299480(void);

/* Handle a negative destination. Release sound handles and finish card operations before fading
   out and reading the menu archive. */
void mp_return_to_menu_archive_us(void)
{
    s32 i;

    func_U_00280170(D_U_00247580, -1, 0x80);
    func_U_0028C2E8(6, 2, 0, 0, 0);
    func_U_0028C188();
    D_U_00247740_00295378.unk_10 |= 0x80000000;
    func_U_001264E0(0);
    func_U_00194CB8(2, 0, 0, 0, 0);
    func_U_00194760();
    func_U_00193680();
    func_U_00294338();
    func_U_0028CE18();
    D_U_002257E0_00295378.unk_07 = 1;
    for (i = 0; i < 6; i++) {
        if (D_U_001FE1A0_00295378.handles[i] != 0) {
            func_U_00193C70(D_U_001FE1A0_00295378.handles[i]);
            func_U_00193C40();
            D_U_002444EC = 0;
            D_U_001FE1A0_00295378.handles[i] = 0;
        }
    }
    while (D_U_001A4560_00295378.unk_15C >= 3 || D_U_001A4560_00295378.unk_164 >= 0) {
        func_U_00288C70();
        func_U_00287B18();
    }
    if (D_U_001A4560_00295378.unk_17C != 0)
        D_U_001A4560_00295378.unk_17C = 0;
    if (D_U_001A4560_00295378.unk_18 >= 0)
        D_U_001A4560_00295378.unk_18 = -1;
    D_U_0024057C &= ~0x200;
    func_U_00194C78(0);
    D_U_002257E0_00295378.unk_07 = 0;
    func_U_0028DAA8(1);
    while (func_U_00193680() != 0)
        net_update_us();
    D_U_002257E0_00295378.unk_07 = 1;
    func_U_0027EC58(6);
    D_U_0024145C = D_U_002444C0;
    func_U_002876E0();
    func_U_00194B28(0);
    D_U_002257E0_00295378.unk_07 = 0;
    func_U_00299480();
}
/* localdecomp:end func_U_00295368 */
