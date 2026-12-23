#include "common.h"

/* localdecomp:start func_L03_00411220 */
typedef struct { u8 p0[0x20]; void *f20; u8 p24[0xC]; s32 f30; } S_00411220;
typedef struct { u8 p0[0x30]; s32 f30; s32 f34; } S2_00411220;
typedef struct { u8 p0[4]; s32 f4; } R_00411220;
extern S_00411220 D_L03_002E5CA0;
extern S2_00411220 D_L03_001E6800;
extern f32 D_L03_001D6B64;
extern u8 D_L03_001D6AD0;
extern u8 D_L03_001D6AC5;
extern u8 D_L03_001D6B90;
extern u8 D_L03_001D6BA8;
extern u8 D_L03_001D6BC0;
extern u8 D_L03_001D6BD8;
extern u8 D_L03_001D6BF0;
extern u8 D_L03_001D6C08;
extern u8 D_L03_001D6C20;
extern R_00411220 D_L03_001D6B90_00411220;
__asm__(".extern D_L03_001D6B90_00411220, 16");
extern R_00411220 D_L03_001D6BA8_00411220;
__asm__(".extern D_L03_001D6BA8_00411220, 16");
extern R_00411220 D_L03_001D6BC0_00411220;
__asm__(".extern D_L03_001D6BC0_00411220, 16");
extern R_00411220 D_L03_001D6BD8_00411220;
__asm__(".extern D_L03_001D6BD8_00411220, 16");
extern R_00411220 D_L03_001D6BF0_00411220;
__asm__(".extern D_L03_001D6BF0_00411220, 16");
extern R_00411220 D_L03_001D6C08_00411220;
__asm__(".extern D_L03_001D6C08_00411220, 16");
extern s32 D_L03_001D6C38;
extern u8 D_L03_001D6C50;
extern s32 D_L03_001D6C68;
extern s32 D_L03_001D6C78;
extern s32 D_L03_002E5CF0[];
extern s32 D_L03_002E5D50[];
extern s32 D_L03_002E5DC0[];
extern s32 D_L03_002E5E30[];
extern s32 D_L03_002E5E90[];
extern s32 D_L03_002E5EF0[];
extern s32 D_L03_002E5F50[];
extern s32 D_001D545C;
__asm__(".extern D_001D545C, 16");
extern void func_L01_00423068(void *, s32, s32, s32, s32, s32, s32);
extern void func_L03_004109D8(void *, void *, void *, s32);

/* Per-frame screen effects for the scenes on level 3: picks which effect records, picture and
   noise to use from the scene number and frame, then hands them to func_L01_00423068 or
   func_L03_004109D8. Frame limits are stored for 60 Hz and converted to 50 Hz. */
void func_L03_00411220(void) {
    void *screen;
    void *picture;
    void *noise;
    void *quad;
    s32 show_noise;
    s32 i;
    s32 frame;
    s32 *limit;

    D_L03_001D6B64 = 1.0f;
    D_L03_002E5CA0.f20 = &D_L03_001D6AD0;
    D_L03_002E5CA0.f30 = 1;
    screen = 0;
    noise = 0;
    picture = 0;
    quad = 0;
    show_noise = 0;
    D_L03_001D6AC5 = 0;
    if (D_001D545C == 3) {
        switch (D_L03_001E6800.f30) {
        case 0:
            frame = D_L03_001E6800.f34;
            screen = D_L03_002E5CF0;
            if (frame < (D_L03_001D6B90_00411220.f4 * 5 + 2) / 6) picture = &D_L03_001D6B90;
            else if (frame < (D_L03_001D6BA8_00411220.f4 * 5 + 2) / 6) picture = &D_L03_001D6BA8;
            else if (frame < (D_L03_001D6BC0_00411220.f4 * 5 + 2) / 6) picture = &D_L03_001D6BC0;
            else if (frame < (D_L03_001D6BD8_00411220.f4 * 5 + 2) / 6) picture = &D_L03_001D6BD8;
            else if (frame < (D_L03_001D6BF0_00411220.f4 * 5 + 2) / 6) picture = &D_L03_001D6BF0;
            else if (frame < (D_L03_001D6C08_00411220.f4 * 5 + 2) / 6) picture = &D_L03_001D6C08;
            else picture = &D_L03_001D6C20;
            break;
        case 2:
            limit = &D_L03_001D6C38;
            if (D_L03_001E6800.f34 < (*limit * 5 + 2) / 6) {
                D_L03_002E5CA0.f30 = 0;
                show_noise = 1;
                for (i = 0; i < 4 && D_L03_001D6AC5 == 0; i++) {
                    if (D_L03_001E6800.f34 >= ((&D_L03_001D6C68)[i] * 5 + 2) / 6) {
                        if (D_L03_001E6800.f34 <= ((&D_L03_001D6C78)[i] * 5 + 2) / 6) {
                            D_L03_001D6AC5 = 1;
                        }
                    }
                }
                noise = &D_L03_001D6C50;
            } else {
                picture = limit;
            }
            if (D_L03_001E6800.f34 <= (D_L03_002E5D50[21] * 5 + 2) / 6) quad = D_L03_002E5D50;
            else quad = D_L03_002E5DC0;
            break;
        case 12:
            if (D_L03_001E6800.f34 >= (D_L03_002E5E30[14] * 5 + 2) / 6) screen = D_L03_002E5E30;
            break;
        case 13:
            if (D_L03_001E6800.f34 < (D_L03_002E5E90[15] * 5 + 2) / 6) screen = D_L03_002E5E90;
            else screen = D_L03_002E5EF0;
            break;
        case 17:
            screen = D_L03_002E5F50;
            break;
        }
    }
    if (screen != 0) {
        func_L01_00423068(screen, (s32)picture, (s32)noise, show_noise, 0, 1, 0);
    } else if (quad != 0) {
        func_L03_004109D8(quad, picture, noise, show_noise);
    }
}
/* localdecomp:end func_L03_00411220 */
