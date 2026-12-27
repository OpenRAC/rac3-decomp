#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start sce_gs_put_draw_env */
extern char mp_gs_draw_timeout[];
extern s32 func_00128BF0_00139D20(char *, ...);

/*
 * Submit the draw environment at tag through GIF DMA. Return zero when started or -1 if the
 * channel stays busy.
 */
s32 sce_gs_put_draw_env(u64 *tag)
{
    u32 polls = 0;

    while (*(volatile u32 *)0x1000A000 & 0x100) {
        if (polls++ > 0x1000000) {
            func_00128BF0_00139D20(mp_gs_draw_timeout);
            return -1;
        }
    }
    /* The low 15 bits count the payload. Include the leading GIF tag itself. */
    *(volatile u32 *)0x1000A020 = (s32)(*tag & 0x7FFF) + 1;
    if (((u32)tag & 0x70000000) == 0x70000000) {
        *(volatile u32 *)0x1000A010 = ((u32)tag & 0x0FFFFFFF) | 0x80000000;
    } else {
        *(volatile u32 *)0x1000A010 = (u32)tag & 0x0FFFFFFF;
    }
    *(volatile u32 *)0x1000A000 = 0x101;
    return 0;
}
/* localdecomp:end sce_gs_put_draw_env */

/* localdecomp:start mp_sce_gs_sync_v */
#include "cpu.h"
extern void *gs_parameters(void);

/* libgraph: 2.9-ee-991111, @ee29 -O2 -G0 */
extern long wait_vblank_flag();
extern void mp_wait_vblank_start();

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ s32 unk_08;
} GsPutDrawEnvGraphics;


/*
 * Wait for vertical blank using the installed callback flag or by polling. Return the GS field bit
 * for interlaced output and one otherwise.
 */
s32 mp_sce_gs_sync_v(void)
{
    GsPutDrawEnvGraphics *graphics;
    graphics = gs_parameters();
    if (graphics->unk_08 == 0)
    {
        mp_wait_vblank_start();
        if (*(s16 *)graphics != 1)
        {
            return 1;
        }
        return (s32)((*(volatile unsigned long *)0x12001000 >> 13) & 1);
    }
    else
    {
        long status = wait_vblank_flag();
        long field = (status >> 13) & 1;
        if (*(s16 *)graphics != 1)
        {
            return 1;
        }
        return field;
    }
}
/* localdecomp:end mp_sce_gs_sync_v */
TEXT_FILL(1);
