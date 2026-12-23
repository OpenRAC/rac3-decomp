#include "common.h"

/* localdecomp:start func_L02_003BB4A0 */
extern u8 D_L02_001D66B0[8];
extern s32 func_L01_00447490(void *, s32, s32);
extern void func_003A52A0(s32, s32, void *);
extern void func_L01_00451FE0(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32,
                          f32, f32, f32, f32, f32, f32, f32, f32);
extern void func_L01_00451E78(void *, s32, f32);
extern void func_003C2880(void *);

/* Update of a breakable object: once hit it plays its sound, throws debris (part mask 63), drops
   bolts and removes itself. */
void func_L02_003BB4A0(void *self) {
    if (func_L01_00447490(self, -1, 0) != 0) {
        func_003A52A0(0, 0, self);
        func_L01_00451FE0(self, 63, D_L02_001D66B0, 255, 180, 0, 0, 35, 0, 3,
                      3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f);
        func_L01_00451E78(self, 1, 0.0f);
        func_003C2880(self);
    }
}
/* localdecomp:end func_L02_003BB4A0 */

/* localdecomp:start func_L02_003BB560 */
extern s32 func_L01_00447490(void *, s32, s32);
extern void func_003A52A0(s32, s32, void *);
extern void func_L01_00451FE0(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32);
extern void func_L01_00451E78(void *, s32, f32);
extern void func_003C2880(void *);

/* Update of a breakable object: once hit it plays its sound, throws debris (part mask 7), drops
   bolts and removes itself. */
void func_L02_003BB560(u8 *moby) {
    if (func_L01_00447490(moby, -1, 0) != 0) {
        func_003A52A0(0, 0, moby);
        func_L01_00451FE0(moby, 7, D_L02_001D66B0, 255, 180, 0, 0, 35, 0, 3, 3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f);
        func_L01_00451E78(moby, 1, 0.0f);
        func_003C2880(moby);
    }
}
/* localdecomp:end func_L02_003BB560 */

/* localdecomp:start func_L02_003BB620 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3BB620;
typedef struct {
    V4_3BB620 push;
    void *attacker;
    s32 flags;
    s32 pad28;
    f32 amount;
    s32 f30;
} S_3BB620;

extern u8 D_L02_001D66B0[];
extern s32 func_L01_00447490(void *, s32, s32);
extern void func_0038CF68(V4_3BB620 *, void *, f32);
extern void func_003D4D00(V4_3BB620 *, s32, void *, S_3BB620 *, f32);
extern void func_003A52A0(s32, s32, void *);
extern void func_L01_00451FE0(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32,
                          f32, f32, f32, f32, f32, f32, f32, f32);
extern s32 func_00382468(s32);
extern u8 *func_L01_00452460(void *, s32, s32);
extern void func_L01_00451E78(void *, s32, f32);
extern void func_003C2880(void *);

/* Update of an exploding breakable: once hit it damages what is within 1.4 units, plays its
   sound, throws debris, two times in three leaves a moby of class 0x1CE1, drops bolts and
   removes itself. */
void func_L02_003BB620(u8 *self) {
    S_3BB620 damage;
    V4_3BB620 center;
    u8 *leftover;
    S_3BB620 *damage_ptr;
    if (func_L01_00447490(self, -1, 0) != 0) {
        damage_ptr = &damage;
        damage.amount = 2.0f;
        damage.push = *(V4_3BB620 *)(self + 0xC0);
        damage.attacker = self;
        damage.f30 = 0;
        func_0038CF68(&center, self + 0xE0, 0.5f);
        center = *(V4_3BB620 *)(self + 0x10);
        damage.flags = 0x8000000;
        center.z += 1.4f;
        func_003D4D00(&center, 0x10, self, damage_ptr, 1.4f);
        func_003A52A0(0, 0, self);
        func_L01_00451FE0(self, 0x3F, D_L02_001D66B0, 0xFF, 0xB4, 0, 0, 0x23, 0, 3, 3.0f, 6.0f,
                          3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f);
        if (func_00382468(3) != 0) {
            leftover = func_L01_00452460(self, 0x1CE1, 0);
            *(s32 *)(leftover + 0x98) = *(s32 *)(*(u8 **)(leftover + 0x24) + 0x10);
        }
        func_L01_00451E78(self, 1, 0.0f);
        func_003C2880(self);
    }
}
/* localdecomp:end func_L02_003BB620 */

/* localdecomp:start func_L02_003BB790 */
extern u8 D_L02_001D66B0[];
extern s32 func_L01_00447490(void *, s32, s32);
extern void func_003A52A0(s32, s32, void *);
extern void func_L01_00451FE0(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32,
                          f32, f32, f32, f32, f32, f32, f32, f32);
extern void func_L01_00451E78(void *, s32, f32);
extern void func_003C2880(void *);

/* Update of a breakable object: once hit it plays its sound, throws debris (part mask 63), drops
   bolts and removes itself. */
void func_L02_003BB790(void *moby) {
    if (func_L01_00447490(moby, -1, 0) != 0) {
        func_003A52A0(0, 0, moby);
        func_L01_00451FE0(moby, 0x3F, D_L02_001D66B0, 0xFF, 0xB4, 0, 0, 0x23, 0, 3, 3.0f, 6.0f,
                          3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f);
        func_L01_00451E78(moby, 1, 0.0f);
        func_003C2880(moby);
    }
}
/* localdecomp:end func_L02_003BB790 */
