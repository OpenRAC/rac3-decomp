#include "common.h"
#include "names/levels/level_24.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L24_003A7558 */
extern s32 exhibit_fighter_pad_index;
extern u8 D_001CD0C0[];

typedef struct {
    /* 0x000 */ u8 pad_00[0x1A0];
    /* 0x1A0 */ u32 unk_1A0;
} ReadControlDpadData;


/* Reads the directions held on the controlling pad: x is -1 for right and 1 for left, y is 1 for
   down and -1 for up. An output is left unchanged when neither of its directions is held. */
void read_control_dpad(s32 *x_out, s32 *y_out) {
    {
        u8 *p = D_001CD0C0 + exhibit_fighter_pad_index * 0x5C0;
        if (((ReadControlDpadData *)p)->unk_1A0 & 0x2000) {
            *x_out = -1;
        }
    }
    {
        u8 *p = D_001CD0C0 + exhibit_fighter_pad_index * 0x5C0;
        if (((ReadControlDpadData *)p)->unk_1A0 & 0x8000) {
            *x_out = 1;
        }
    }
    {
        u8 *p = D_001CD0C0 + exhibit_fighter_pad_index * 0x5C0;
        if (((ReadControlDpadData *)p)->unk_1A0 & 0x4000) {
            *y_out = 1;
        }
    }
    {
        u8 *p = D_001CD0C0 + exhibit_fighter_pad_index * 0x5C0;
        if (((ReadControlDpadData *)p)->unk_1A0 & 0x1000) {
            *y_out = -1;
        }
    }
}
/* localdecomp:end func_L24_003A7558 */
