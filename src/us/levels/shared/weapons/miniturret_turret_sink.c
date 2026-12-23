#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L01_0032BCB0 (src/levels/shared/L01_0032B408.c): 0.0004 -> 0.000277778 */
#include "vu0.h"

/* localdecomp:start func_L01_0032B848 */
typedef int s128 __attribute__((mode(TI)));

extern f32 miniturret_gravity_us;
__asm__(".extern D_L01_001DCE70, 4");
extern s32 level_current_us;
__asm__(".extern D_001D545C, 16");
typedef struct {
    u8 pad0[0x100];
    s32 w100[0x40];
} T_0032BCB0;
extern T_0032BCB0 miniturret_list_us;
extern void projectile_gravity(void *, void *, f32);
extern s32 func_003CE740(void *, void *, s32, void *, s32);
extern s32 moby_list_add(void *, void *);
extern void miniturret_list_pick_nearest(void);
extern s32 func_0039FE80(s32, s32, void *);
extern void moby_anim_blend_flags(void *, s32, s32, s32, s32);

void miniturret_turret_sink_us(u8 *self) {
    f32 old[4] __attribute__((aligned(16)));
    u8 *s;

    *(s128 *)old = *(s128 *)(self + 0x10);
    s = *(u8 **)(self + 0x68);
    vec_add_ab(self + 0x10, self + 0x10, s);
    projectile_gravity(self + 0x10, s, miniturret_gravity_us * 0.000277777785f * 0.1f);
    if (func_003CE740(old, self + 0x10, 0x10, self, 0) != 0) {
        self[0x20] = 8;
        if (level_current_us == 0x1C) {
            s[0x4E] = moby_list_add(&miniturret_list_us, self);
            miniturret_list_pick_nearest();
            if (miniturret_list_us.w100[(s8)s[0x4E]] != 0) {
                self[0x20] = 2;
                func_0039FE80(1, 0, self);
                moby_anim_blend_flags(self, 1, 0, 0, 0);
            } else {
                self[0x20] = 6;
            }
        }
    }
}
/* localdecomp:end func_L01_0032B848 */
