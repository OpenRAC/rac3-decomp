#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct {
    u8 invertY;
    u8 invertX;
    u8 pad02[2];
    s32 speed;
} CameraOptions;

typedef struct {
    u8 pad0[4];
    CameraOptions camera[3];
    u8 mode;
    u8 pad1D[0x50 - 0x1D];
    u8 enabled;
    u8 pad51[0x1F0 - 0x51];
} PlayerOptions;

extern PlayerOptions D_001FC6B0[8];
extern void *func_0011D534(void *, s32, s32);

/* localdecomp:start func_00195010 */
void func_00195010(void)
{
    s32 i;

    for (i = 0; i < 8; i++) {
        PlayerOptions *options = &D_001FC6B0[i];

        func_0011D534(options, 0, sizeof(*options));
        options->camera[0].invertY = 1;
        options->camera[0].invertX = 1;
        options->camera[0].speed = 50;
        options->camera[1].invertY = 1;
        options->camera[1].invertX = 1;
        options->camera[1].speed = 50;
        options->camera[2].invertY = 1;
        options->camera[2].invertX = 1;
        options->camera[2].speed = 50;
        options->mode = 1;
        options->enabled = 1;
    }
}
/* localdecomp:end func_00195010 */
