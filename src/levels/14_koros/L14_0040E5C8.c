#include "common.h"

/* localdecomp:start func_L14_0040E5C8 */
typedef struct {
    u8 pad0[170];
    s16 id;
} Item403490;

typedef struct {
    u8 pad0[68];
    s16 count;
    u8 pad46[416 - 70];
    Item403490 *items[1];
} List403490;

extern List403490 D_L10_001E5F00;

/* Returns the first moby of the given class in the playing cutscene's moby list, or 0. */
Item403490 *func_L14_0040E5C8(s32 class_id) {
    s32 i;
    for (i = 0; i < D_L10_001E5F00.count; i++) {
        Item403490 *moby = D_L10_001E5F00.items[i];
        if (moby != 0 && moby->id == class_id) {
            return moby;
        }
    }
    return 0;
}
/* localdecomp:end func_L14_0040E5C8 */

/* localdecomp:start func_L14_0040E620 */
typedef struct { u8 p0[0x20]; void *f20; u8 p24[0xC]; s32 f30; } S_0040E620;
typedef struct { u8 p0[0x38]; s32 start_frame; s32 end_frame; } T_0040E620;
typedef struct { u8 p0[0x30]; s32 f30; s32 f34; } U_0040E620;
extern S_0040E620 D_L14_002E85E0;
extern T_0040E620 D_L14_002E8630;
extern T_0040E620 D_L14_002E8690;
extern T_0040E620 D_L14_002E86F0;
extern T_0040E620 D_L14_002E8750;
extern U_0040E620 D_L14_001E6480;
extern s32 D_001D545C;
__asm__(".extern D_001D545C, 16");
extern u8 D_001D6AB0_sda;
__asm__(".extern D_001D6AB0_sda, 4");
extern u8 D_001D6AA5_sda;
__asm__(".extern D_001D6AA5_sda, 4");
extern f32 D_001D6B44_sda;
__asm__(".extern D_001D6B44_sda, 4");
extern u8 D_001D6B70_sda;
__asm__(".extern D_001D6B70_sda, 4");
extern void func_L01_00423068(void *, s32, s32, s32, s32, s32, s32);

/* Resets screen effect settings and, in scene 1 on level 14, picks the screen effect record for
   the current scene frame and starts it. */
void func_L14_0040E620(void)
{
    T_0040E620 *effect = 0;
    s32 picture = 0;
    D_001D6B44_sda = 1.0f;
    D_L14_002E85E0.f20 = &D_001D6AB0_sda;
    D_L14_002E85E0.f30 = 1;
    D_001D6AA5_sda = 0;
    if (D_001D545C == 14 && D_L14_001E6480.f30 == 1) {
        if (D_L14_001E6480.f34 >= (D_L14_002E8750.start_frame * 5 + 2) / 6
            && D_L14_001E6480.f34 <= (D_L14_002E8750.end_frame * 5 + 2) / 6) {
            picture = (s32)&D_001D6B70_sda;
            effect = &D_L14_002E8750;
        } else if (D_L14_001E6480.f34 < (D_L14_002E8690.start_frame * 5 + 2) / 6) {
            effect = &D_L14_002E8630;
        } else if (D_L14_001E6480.f34 < (D_L14_002E86F0.start_frame * 5 + 2) / 6) {
            effect = &D_L14_002E8690;
        } else {
            effect = &D_L14_002E86F0;
        }
    }
    if (effect != 0) {
        func_L01_00423068(effect, picture, 0, 0, 0, 1, 0);
    }
}
/* localdecomp:end func_L14_0040E620 */
