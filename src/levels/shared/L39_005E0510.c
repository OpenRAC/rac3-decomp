#include "common.h"

/* localdecomp:start func_L39_005E0510 */
extern u8 D_L39_00243970[8];
__asm__(".extern D_L39_00243970, 8");
extern f32 D_L39_00243950;
__asm__(".extern D_L39_00243950, 4");
extern s32 *D_00241120;
__asm__(".extern D_00241120, 16");
extern u8 D_L39_0024C5A0[] __attribute__((section(".sdata")));
extern u8 D_L39_0024C5A8[] __attribute__((section(".sdata")));
extern s32 func_L01_00517688(void);
extern void func_L01_004D2110();
extern void func_003B5060(s32);
extern void func_003E5090(s32);
extern void func_003E51F8(s32);
extern void func_003E5360(s32);
extern s32 func_00392A18(void);
extern s32 func_L39_00611AC8(s32, s32, s32);
extern void func_L01_00516470(s32, f32, f32);
extern void func_L01_005170B8(s32, s32);
extern void func_L01_00517538(s32, f32, f32);
extern void func_L01_00516AA0(s32, s32, s32);
extern void func_L01_00516C78_005E0510(s32, s32, s32);
extern void func_L01_00517190(s32, s32);
extern void func_L01_00516728(s32, f32, f32);
extern void func_003E7F20(s32, s32);
extern void func_L01_00516FD8(s32, void *);
extern void func_003E8630(s32, s32);
extern void func_003E8348(s32, s32);
extern void func_003E6FF0(s32, s32);

/* Start callback of the multiplayer radar: creates its frame models, eight blips, the two team
   bars and their labels and the other elements around them, and places them for the number of
   players. */
void func_L39_005E0510(s32 screen) {
    s32 i;
    do { s32 idx = func_L01_00517688(); s32 v = 1; D_L39_00243970[idx] = v; func_L01_004D2110(1, v); } while (0);
    func_003B5060(0x30000);
    func_003B5060(0x3000c);
    func_003E5090(0x30001);
    func_003E5090(0x30002);
    func_003E5090(0x30003);
    func_003E5090(0x3000d);
    func_003E5090(0x3000e);
    func_003E51F8(0x30004);
    func_003E51F8(0x30005);
    func_003E51F8(0x30006);
    func_003E51F8(0x30007);
    func_003E51F8(0x30008);
    func_003E51F8(0x30009);
    func_003E51F8(0x3000a);
    func_003E51F8(0x3000b);
    func_003E51F8(0x3000f);
    func_003E51F8(0x30010);
    func_003E51F8(0x30011);
    func_003E51F8(0x30012);
    func_003E51F8(0x30013);
    func_003E5360(0x30014);
    func_003E5360(0x30015);
    func_003E5360(0x30016);
    func_003E5360(0x30017);
    func_L39_00611AC8(0x30001, func_00392A18(), 0x2f);
    func_L39_00611AC8(0x30002, func_00392A18(), 0x30);
    func_L39_00611AC8(0x30003, func_00392A18(), 0x31);
    func_L39_00611AC8(0x3000d, func_00392A18(), 0x24);
    func_L39_00611AC8(0x3000e, func_00392A18(), 0x23);
    if (*D_00241120 >= 3) {
        func_L01_00516470(0x30001, 0.865f, 0.93f);
        func_L01_00516470(0x30002, 0.865f, 0.93f);
        func_L01_00516470(0x30003, 0.865f, 0.93f);
    } else {
        func_L01_00516470(0x30001, 0.865f, 0.83f);
        func_L01_00516470(0x30002, 0.865f, 0.83f);
        func_L01_00516470(0x30003, 0.865f, 0.83f);
    }
    func_L01_005170B8(0x30001, 0x332299de);
    func_L01_005170B8(0x30002, 0x331465b7);
    func_L01_005170B8(0x30003, 0x331465b7);
    func_L01_00517538(0x30001, 1.75f, 1.75f);
    func_L01_00517538(0x30002, 1.75f, 1.75f);
    func_L01_00517538(0x30003, 1.75f, 1.75f);
    for (i = 0x30004; i <= 0x3000B; i++) {
        func_L01_00517538(i, 0.03f, D_L39_00243950 * 0.03f);
        func_L01_00516AA0(i, 1, 0);
        func_L01_00516C78_005E0510(i, 3, 3);
        func_L01_00517190(i, 0xED35);
    }
    func_L01_00516470(0x3000f, 0.925f, 0.095f);
    func_L01_00516470(0x3000d, 0.5f, 0.5f);
    func_L01_00516470(0x3000e, 0.5f, 0.5f);
    func_L01_00516470(0x30011, 0.375f, -0.405f);
    func_L01_00516470(0x30010, 0.375f, -0.43f);
    func_L01_00516470(0x30012, 0.83f, 0.08f);
    func_L01_00516470(0x30013, 0.74f, 0.08f);
    func_L01_00516470(0x30014, 0.825f, 0.062f);
    func_L01_00516470(0x30015, 0.74f, 0.062f);
    func_L01_00516470(0x30016, 0.77f, 0.12f);
    func_L01_00516470(0x30017, 0.78f, 0.06f);
    func_L01_00516AA0(0x3000d, 1, 1);
    func_L01_00516AA0(0x3000e, 1, 1);
    func_L01_00516AA0(0x3000f, 1, 1);
    func_L01_00516AA0(0x30011, 1, 1);
    func_L01_00516AA0(0x30010, 1, 1);
    func_L01_00516AA0(0x30014, 1, 1);
    func_L01_00516AA0(0x30015, 1, 1);
    func_L01_00517538(0x3000d, 1.0f, 1.0f);
    func_L01_00517538(0x3000e, 1.0f, 1.0f);
    func_L01_00517538(0x3000f, 0.06f, 0.06f);
    func_L01_00517538(0x30012, 0.073f, 0.055f);
    func_L01_00517538(0x30013, 0.073f, 0.055f);
    func_L01_00517538(0x30014, 0.7f, 0.75f);
    func_L01_00517538(0x30015, 0.7f, 0.75f);
    func_L01_00517538(0x30016, 0.55f, 0.7f);
    func_L01_00517538(0x30017, 0.6f, 0.7f);
    func_L01_005170B8(0x3000d, 0x331465b7);
    func_L01_005170B8(0x3000e, 0x332299de);
    func_L01_005170B8(0x3000f, 0x706ec8ff);
    func_L01_005170B8(0x30011, 0x600000ff);
    func_L01_005170B8(0x30010, 0x60ff0000);
    func_L01_005170B8(0x30012, 0x600000ff);
    func_L01_005170B8(0x30013, 0x60ff0000);
    func_L01_005170B8(0x30014, 0x8066ccff);
    func_L01_005170B8(0x30015, 0x8066ccff);
    func_L01_005170B8(0x30016, 0x8066ccff);
    func_L01_005170B8(0x30017, 0x8066ccff);
    func_L01_00516728(0x30014, 0.003f, 0.003f);
    func_003E7F20(0x30014, 2);
    func_L01_00516FD8(0x30014, D_L39_0024C5A0);
    func_L01_00516C78_005E0510(0x30014, 3, 3);
    func_L01_00516728(0x30014, 0.003f, 0.003f);
    func_003E7F20(0x30014, 2);
    func_L01_00516FD8(0x30015, D_L39_0024C5A8);
    func_L01_00516C78_005E0510(0x30014, 3, 3);
    func_L01_00516C78_005E0510(0x30011, 2, 3);
    func_L01_00516C78_005E0510(0x30010, 2, 3);
    func_003E8630(0x30000, 0x30002);
    func_003E8630(0x30000, 0x30001);
    func_003E8630(0x30000, 0x30003);
    func_003E8630(0x30000, 0x30016);
    func_003E8630(0x30000, 0x30017);
    func_003E8630(0x30000, 0x3000c);
    func_003E8630(0x3000C, 0x3000d);
    func_003E8630(0x3000C, 0x3000e);
    func_003E8630(0x3000C, 0x3000f);
    func_003E8630(0x3000C, 0x30011);
    func_003E8630(0x3000C, 0x30010);
    func_003E8630(0x3000C, 0x30012);
    func_003E8630(0x3000C, 0x30013);
    func_003E8630(0x3000C, 0x30014);
    func_003E8630(0x3000C, 0x30015);
    for (i = 0x30004; i <= 0x3000B; i++) {
        func_003E8630(0x30000, i);
    }
    func_003E8348(0x15, 0x30000);
    func_003E6FF0(screen, 1);
    func_L01_004D2110(0);
}
/* localdecomp:end func_L39_005E0510 */
