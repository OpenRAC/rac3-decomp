#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L21_003B1960 */
s32 func_0038CB00(void *);
void func_003C2880(void *);
void func_L01_00404808(void *, void *);
void func_L21_003B1B58(void *, void *);
extern u8 D_L21_003B1F10[];

/* Update of the arc shock wave: counts its age, starts a 12 frame fade after 120 frames and
   removes it when the fade ends. On other frames it applies the wave's damage, and it queues the
   draw. */
void func_L21_003B1960(void *moby) {
    void *pvars;

    pvars = *(void **)((u8 *)moby + 0x68);
    *(u16 *)((u8 *)pvars + 0x7A) = (u16) ((*(u16 *)((u8 *)pvars + 0x7A)) + 1);
    if (((*(s16 *)((u8 *)pvars + 0x78)) != 0) && (func_0038CB00(pvars + 0x78) != 0)) {
        func_003C2880(moby);
        return;
    }
    if (((s16) (*(u16 *)((u8 *)pvars + 0x7A)) >= 0x79) && ((*(s16 *)((u8 *)pvars + 0x78)) == 0)) {
        *(s16 *)((u8 *)pvars + 0x78) = 0xC;
    } else {
        func_L21_003B1B58(moby, pvars);
    }
    func_L01_00404808(D_L21_003B1F10, moby);
}
/* localdecomp:end func_L21_003B1960 */
