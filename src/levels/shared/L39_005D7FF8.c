#include "common.h"

/* localdecomp:start func_L39_005D7FF8 */
extern u8 D_001D7F1C_sda;
__asm__(".extern D_001D7F1C_sda, 1");
extern f32 D_001D7F20_sda;
__asm__(".extern D_001D7F20_sda, 4");
extern s32 D_001D7F24_sda;
__asm__(".extern D_001D7F24_sda, 4");
extern f32 D_L39_0024C2B8[];
extern f32 D_L39_0024C2C0[];
extern u8 *D_L39_00241640;
__asm__(".extern D_L39_00241640, 16");

extern void func_L01_004D2110_005D7FF8(s32);
extern s32 func_003B5060(s32);
extern s32 func_003E5090(s32);
extern s32 func_003E51F8(s32);
extern s32 func_003E5360(s32);
extern s32 func_00392A18(void);
extern s32 func_L39_00611AC8(s32, s32, s32);
extern s32 func_L01_005169C8(s32, f32);
extern s32 func_L01_00516470(s32, f32, f32);
extern s32 func_L01_00517538(s32, f32, f32);
extern s32 func_L01_005170B8(s32, s32);
extern s32 func_L01_00516AA0(s32, s32, s32);
extern s32 func_L01_00516C78_005D7FF8(s32, s32, s32);
extern s32 func_L01_00517190(s32, s32);
extern s32 func_L01_00516728(s32, f32, f32);
extern s32 func_003E7F20(s32, s32);
extern s32 func_L01_00516FD8(s32, void *);
extern s32 func_003E8630(s32, s32);
extern s32 func_003E8348(s32, s32);
extern s32 func_003E6FF0(s32, s32);
extern void func_L39_005D7D80(void);

/* Opens the match HUD screen: creates its elements, sets their positions, sizes, colors and
   texts, draws the node markers and links everything under the screen's groups. */
void func_L39_005D7FF8(s32 screen) {
    s32 i;
    f32 y;
long first_marker_id = 0x7000B;

    D_001D7F1C_sda = 1;
    func_L01_004D2110_005D7FF8(1);
    func_003B5060(0x70000);
    func_003B5060(0x70001);
    func_003B5060(0x70012);
    func_003B5060(0x7001A);
    func_003E5090(0x70002);
    func_003E5090(0x70003);
    func_003E51F8(0x70007);
    func_003E51F8(0x70006);
    func_003E51F8(0x70005);
    func_003E51F8(0x70004);
    func_003E51F8(0x70008);
    func_003E51F8(0x70009);
    func_003E51F8(0x7000A);
    func_003E51F8(0x7000B);
    func_003E51F8(0x7000C);
    func_003E51F8(0x7000D);
    func_003E51F8(0x7000E);
    func_003E51F8(0x7000F);
    func_003E51F8(0x70010);
    func_003E51F8(0x70011);
    func_003E51F8(0x7001B);
    func_003E51F8(0x7001C);
    func_003E51F8(0x7001D);
    func_003E51F8(0x7001E);
    func_003E51F8(0x7001F);
    func_003E51F8(0x70020);
    func_003E51F8(0x70021);
    func_003E51F8(0x70022);
    func_003E5090(0x70013);
    func_003E5090(0x70014);
    func_003E51F8(0x70016);
    func_003E51F8(0x70017);
    func_003E51F8(0x70015);
    func_003E5360(0x70018);
    func_003E5360(0x70019);

    func_L39_00611AC8(0x70003, func_00392A18(), 0x60);
    func_L39_00611AC8(0x70002, func_00392A18(), 0x61);
    func_L39_00611AC8(0x70013, func_00392A18(), 0x90);
    func_L39_00611AC8(0x70014, func_00392A18(), 0x91);

    func_L01_005169C8(0x70002, D_001D7F20_sda);
    func_L01_005169C8(0x70003, D_001D7F20_sda);
    func_L01_005169C8(0x70013, 0.4f);
    func_L01_005169C8(0x70014, 0.4f);
    func_L01_00516470(0x70002, 0.92f, 0.25f);
    func_L01_00516470(0x70003, 0.92f, 0.25f);
    func_L01_00516470(0x70008, 0.934f, 0.315f);
    func_L01_00516470(0x70005, 0.95f, 0.256f);
    func_L01_00516470(0x70004, 0.923000038f, 0.256f);
    func_L01_00516470(0x7000A, 0.935f, 0.36f);
    func_L01_00516470(0x70009, 0.935f, 0.36f);
    func_L01_00516470(0x70007, 0.95f, 0.256f);
    func_L01_00516470(0x70006, 0.92f, 0.256f);
    func_L01_00517538(0x70002, 1.0f, 1.0f);
    func_L01_00517538(0x70003, 1.0f, 1.0f);
    func_L01_00517538(0x70008, 0.044f, 0.044f);
    func_L01_00517538(0x70005, 0.016f, 0.184f);
    func_L01_00517538(0x70004, 0.016f, 0.184f);
    func_L01_00517538(0x70007, 0.022f, 0.184f);
    func_L01_00517538(0x70006, 0.022f, 0.184f);
    func_L01_00517538(0x7000A, 0.048f, 0.086f);
    func_L01_00517538(0x70009, 0.048f, 0.086f);
    func_L01_005170B8(0x70002, 0x331465B7);
    func_L01_005170B8(0x70003, 0x332299DE);
    func_L01_005170B8(0x70008, 0x706EC8FF);
    func_L01_005170B8(0x70007, 0x63141527);
    func_L01_005170B8(0x70006, 0x63141527);
    func_L01_005170B8(0x70005, 0x400000FF);
    func_L01_005170B8(0x70004, 0x40FF0000);
    func_L01_005170B8(0x7000A, 0x40FF0000);
    func_L01_005170B8(0x70009, 0x63141527);

    y = -0.159f;
    for (i = 0; i < 7; i++) {
        s32 id = i + (s32)first_marker_id;
        func_L01_00516AA0(id, 1, 1);
        func_L01_00516470(id, 0.887f, y + 0.25f);
        y += 0.041f;
        func_L01_00517538(id, 0.02f, 0.03f);
        func_L01_005170B8(id, D_001D7F24_sda);
    }
    func_L01_00516C78_005D7FF8(0x70007, 3, 2);
    func_L01_00516C78_005D7FF8(0x70006, 3, 2);
    func_L01_00516C78_005D7FF8(0x70005, 3, 2);
    func_L01_00516C78_005D7FF8(0x70004, 3, 2);
    func_L01_00516C78_005D7FF8(0x7000A, 3, 2);
    func_L01_00516C78_005D7FF8(0x70009, 3, 2);
    func_L01_00516C78_005D7FF8(0x70016, 3, 2);
    func_L01_00516C78_005D7FF8(0x70017, 3, 2);
    func_L01_00517190(0x70008, 0xED33);
    func_L01_00516470(0x70013, 0.93f, 0.2f);
    func_L01_00516470(0x70014, 0.93f, 0.2f);
    func_L01_00516470(0x70015, 0.933f, 0.265f);
    func_L01_00516470(0x70016, 0.93f, 0.13f);
    func_L01_00516470(0x70017, 0.932f, 0.210000008f);
    func_L01_00517538(0x70013, 1.0f, 1.0f);
    func_L01_00517538(0x70014, 1.0f, 1.0f);
    func_L01_00517538(0x70015, 0.044f, 0.044f);
    func_L01_00517538(0x70016, 0.05f, 0.075f);
    func_L01_00517538(0x70017, 0.05f, 0.075f);
    func_L01_005170B8(0x70013, 0x332299DE);
    func_L01_005170B8(0x70014, 0x331465B7);
    func_L01_005170B8(0x70015, 0x706EC8FF);
    func_L01_005170B8(0x70016, 0x400000FF);
    func_L01_005170B8(0x70017, 0x40FF0000);
    func_L39_005D7D80();

    func_L01_00516470(0x70018, 0.905000031f, 0.078f);
    func_L01_00516728(0x70018, 0.003f, 0.003f);
    func_003E7F20(0x70018, 2);
    func_L01_00517538(0x70018, 0.95f, 1.0f);
    func_L01_005170B8(0x70018, 0x8066CCFF);
    func_L01_00516FD8(0x70018, D_L39_0024C2B8);
    func_L01_00516C78_005D7FF8(0x70018, 1, 1);
    func_L01_00516AA0(0x70018, 0x40, 1);
    func_L01_00516470(0x70019, 0.905000031f, 0.165f);
    func_L01_00516728(0x70019, 0.003f, 0.003f);
    func_003E7F20(0x70019, 2);
    func_L01_00517538(0x70019, 0.95f, 1.0f);
    func_L01_005170B8(0x70019, 0x8066CCFF);
    func_L01_00516FD8(0x70019, D_L39_0024C2C0);
    func_L01_00516C78_005D7FF8(0x70019, 1, 1);
    func_L01_00516AA0(0x70019, 0x40, 1);
    func_L01_00517190(0x70015, 0xED5B);

    func_003E8630(0x70000, 0x70001);
    func_003E8630(0x70001, 0x70002);
    func_003E8630(0x70001, 0x70003);
    func_003E8630(0x70001, 0x70009);
    func_003E8630(0x70001, 0x7000A);
    func_003E8630(0x70001, 0x70008);
    func_003E8630(0x70001, 0x70007);
    func_003E8630(0x70001, 0x70006);
    func_003E8630(0x70001, 0x70005);
    func_003E8630(0x70001, 0x70004);
    func_003E8630(0x70001, 0x7000B);
    func_003E8630(0x70001, 0x7000C);
    func_003E8630(0x70001, 0x7000D);
    func_003E8630(0x70001, 0x7000E);
    func_003E8630(0x70001, 0x7000F);
    func_003E8630(0x70001, 0x70010);
    func_003E8630(0x70001, 0x70011);
    func_003E8630(0x70000, 0x70012);
    func_003E8630(0x70012, 0x70014);
    func_003E8630(0x70012, 0x70016);
    func_003E8630(0x70012, 0x70017);
    func_003E8630(0x70012, 0x70015);
    func_003E8630(0x70012, 0x70013);
    func_003E8630(0x70012, 0x70018);
    func_003E8630(0x70012, 0x70019);
    func_003E8630(0x70000, 0x7001A);
    func_003E8630(0x7001A, 0x70022);
    func_003E8630(0x7001A, 0x7001B);
    func_003E8630(0x7001A, 0x7001C);
    func_003E8630(0x7001A, 0x7001D);
    func_003E8630(0x7001A, 0x7001E);
    func_003E8630(0x7001A, 0x7001F);
    func_003E8630(0x7001A, 0x70020);
    func_003E8630(0x7001A, 0x70021);
    func_003E8348(0x19, 0x70000);

    if (D_L39_00241640 != 0 && *(s8 *)(D_L39_00241640 + 0x196) != 0) {
        func_L01_00516AA0(0x7000A, 1, 1);
    } else {
        func_L01_00516AA0(0x7000A, 1, 0);
    }
    func_003E6FF0(screen, 1);
    func_L01_004D2110_005D7FF8(0);
}
/* localdecomp:end func_L39_005D7FF8 */
