#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_00677D90 */
typedef struct {
    u8 pad0[0x10];
    s32 **unk_10;
} Obj;

extern u8 D_001A5FF2[];
extern s32 func_L01_0041D288(s32);
extern Obj *text_width_font1_forward(void *);
extern s32 hud_message_count(s32);
extern void mp_strcpy_us(void *, s32);
extern void moby_ground_probe_thunk(s32);
extern void mp_exit_thread_us(void);

/* Resets a menu: calls func_L01_0041D288(0), then for two objects found near D_001A5FF2 calls
 * `mp_strcpy_us` with the object's resource, then calls `moby_ground_probe_thunk`(0) and `mp_exit_thread_us`. */
void mp_dnas_success_thread_us(void) {
    Obj *o;

    func_L01_0041D288(0);
    o = text_width_font1_forward(D_001A5FF2);
    if (o != 0) {
        mp_strcpy_us(D_001A5FF2 - 0x20, hud_message_count(**o->unk_10));
    }
    o = text_width_font1_forward(D_001A5FF2 + 0x60);
    if (o != 0) {
        mp_strcpy_us(D_001A5FF2 + 0x40, hud_message_count(**o->unk_10));
    }
    moby_ground_probe_thunk(0);
    mp_exit_thread_us();
}
/* localdecomp:end func_L39_00677D90 */
