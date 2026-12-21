#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start sce_gs_reset_graph */
typedef struct {
    s16 interlace;
    s16 outputMode;
    s16 frameMode;
    u16 version;
    int vsyncCallback;
    int handlerId;
} GraphicsState_12BEE8;
GraphicsState_12BEE8 *gs_parameters_001393E8(void);
u64 func_001265A0(u64 imr);
void func_00126D00(int n);
void func_00125F60(int n, int id);
void func_00125E60(int inter, int omode, int ffmode);

/* sce_gs_reset_graph: Reset the graphics system and set interlace, outputMode and frameMode
 * for mode zero. Mode one flushes the GS and mode five updates video settings without a full
 * reset. */
void sce_gs_reset_graph(short mode, short interlace, short outputMode, short frameMode)
{
    GraphicsState_12BEE8 *graphics;

    switch (mode) {
    case 0:
        graphics = gs_parameters_001393E8();
        *(volatile u64 *)0x12001000 = 0x200;
        graphics->interlace = interlace;
        graphics->outputMode = outputMode;
        graphics->version = (*(volatile u64 *)0x12001000 >> 16) & 0xFF;
        func_001265A0(0xFF00);
        graphics->frameMode = frameMode != 0;
        if (graphics->vsyncCallback) {
            func_00126D00(2);
            func_00125F60(2, graphics->handlerId);
            graphics->vsyncCallback = 0;
            graphics->handlerId = 0;
        }
        func_00125E60(interlace & 1, outputMode & 0xFF, frameMode & 1);
        break;
    case 1:
        *(volatile u64 *)0x12001000 = 0x100;
        break;
    case 5:
        graphics = gs_parameters_001393E8();
        graphics->interlace = interlace;
        graphics->outputMode = outputMode;
        graphics->frameMode = frameMode != 0;
        graphics->version = (*(volatile u64 *)0x12001000 >> 16) & 0xFF;
        func_00125E60(interlace & 1, outputMode & 0xFF, frameMode & 1);
        break;
    }
}
/* localdecomp:end sce_gs_reset_graph */

extern u8 mp_gs_parameters[];

/* localdecomp:start gs_parameters */
/* gs_parameters: Return the shared graphics state containing display mode, GS revision and
 * vertical sync callback information. */
u8 * gs_parameters(void) {
    return mp_gs_parameters;
}
/* localdecomp:end gs_parameters */
TEXT_FILL(1);
