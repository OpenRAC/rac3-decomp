#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_00677D90 */
typedef struct {
    u8 pad0[0x10];
    s32 **f10;
} Obj_L39_00677D90;

extern u8 D_001A5FF2[];
extern s32 func_L01_0041D288(s32);
extern Obj_L39_00677D90 *func_L01_00410190(void *);
extern s32 func_L01_0044ED38(s32);
extern void func_001206F4(void *, s32);
extern void moby_ground_probe_thunk(s32);
extern void func_001260A0(void);

/* Resets a menu: calls func_L01_0041D288(0), then for two objects found near D_001A5FF2 calls
 * func_001206F4 with the object's resource, then calls `moby_ground_probe_thunk`(0) and func_001260A0. */
void mp_dnas_success_thread_us(void) {
    Obj_L39_00677D90 *o;

    func_L01_0041D288(0);
    o = func_L01_00410190(D_001A5FF2);
    if (o != 0) {
        func_001206F4(D_001A5FF2 - 0x20, func_L01_0044ED38(**o->f10));
    }
    o = func_L01_00410190(D_001A5FF2 + 0x60);
    if (o != 0) {
        func_001206F4(D_001A5FF2 + 0x40, func_L01_0044ED38(**o->f10));
    }
    moby_ground_probe_thunk(0);
    func_001260A0();
}
/* localdecomp:end func_L39_00677D90 */
