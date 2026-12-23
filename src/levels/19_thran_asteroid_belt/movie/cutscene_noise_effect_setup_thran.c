#include "common.h"

/* localdecomp:start func_L19_00418E68 */
typedef struct { u8 pad0[0x20]; void *f20; u8 pad24[0xC]; s32 f30; } S_418E68a;
typedef struct { u8 pad0[0x30]; s32 f30; s32 f34; } S_418E68b;
extern S_418E68a D_L19_002E9320;
extern S_418E68b D_L19_001E6440;
extern u8 D_L19_002E9370[];
extern s32 D_001D545C;
__asm__(".extern D_L19_001D6B84, 4");
extern f32 D_L19_001D6B84;
__asm__(".extern D_L19_001D6AE5, 1");
extern u8 D_L19_001D6AE5;
__asm__(".extern D_L19_001D6AF0, 4");
extern s32 D_L19_001D6AF0;
__asm__(".extern D_L19_001D6BC8, 4");
extern s32 D_L19_001D6BC8;
__asm__(".extern D_L19_001D6BE0, 4");
extern s32 D_L19_001D6BE0;
__asm__(".extern D_L19_001D6BB0, 4");
extern s32 D_L19_001D6BB0;
extern void func_L01_00423068(void *, s32, void *, s32, s32, s32, s32);

/* Sets up this level's in-scene screen effect. In scene 1 of level 19 the screen is drawn
   through func_L01_00423068, with noise while the scene frame is inside one of six windows. */
void func_L19_00418E68(void) {
    S_418E68a *effect = &D_L19_002E9320;
    void *picture = 0;
    void *noise = 0;
    s32 show_noise = 0;
    s32 i;
    s32 frame = 0;
    s32 *window_start;
    s32 *window_end;
    D_L19_001D6B84 = 1.0f;
    effect->f20 = &D_L19_001D6AF0;
    D_L19_001D6AE5 = 0;
    effect->f30 = 1;
    if (D_001D545C == 0x13 && D_L19_001E6440.f30 == 1) {
        effect->f30 = 0;
        show_noise = 1;
        frame = D_L19_001E6440.f34;
        D_L19_001D6B84 = -1.0f;
        window_start = &D_L19_001D6BC8;
        window_end = &D_L19_001D6BE0;
        for (i = 0; i < 6 && D_L19_001D6AE5 == 0; i++) {
            if (frame >= (window_start[i] * 5 + 2) / 6) {
                if (frame <= (window_end[i] * 5 + 2) / 6) {
                    D_L19_001D6AE5 = 1;
                }
            }
        }
        noise = &D_L19_001D6BB0;
        picture = D_L19_002E9370;
    }
    if (picture) {
        func_L01_00423068(picture, 0, noise, show_noise, 0, 1, 0);
    }
}
/* localdecomp:end func_L19_00418E68 */
