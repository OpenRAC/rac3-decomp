#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
typedef struct { u16 x0; u16 x2; u16 x4; u8 x6; u8 x7; } E_38ED00;
extern E_38ED00 *D_001D9EA4[];
extern s32 func_003963D0();


/* PAL candidate for func_003963D0 (US draft: rac3-uya-decomp func_00391B70).

   PAL differences from the US draft:
   - the retail reads D_001D9EA4 and D_001D9D00 with lui/lw, not through $gp,
     so both globals are declared as arrays (size > 8 / unknown) here;
   - the constant passed to func_00382468 is 0x19, not 0x1E;
   - the value added to its result is 8, not 10. */

/* localdecomp:start func_003963D0 */
extern s32 func_00382468(s32, s32);
typedef struct { s16 f0; u8 b2; u8 p3[9]; s32 fC; } O_391B70;
typedef struct { u16 h0; u16 h2; u16 h4; u8 b6; u8 b7; } E_391B70;
extern s32 D_001D9D00[4];
/* Picks the current frame of a widget's animation, stores it at +4 and returns it. Mode 0 holds
   the first frame, 1 loops, 2 plays forward and back, and 3 plays forward and back with a random
   pause between runs. */
s32 func_003963D0(O_391B70 *anim) {
    E_391B70 *entry = (E_391B70 *)((u8 *)D_001D9EA4[0] + anim->f0 * 8);
    s32 frame = 0;
    if (entry->h0 != 0xFFFF) {
        switch (anim->b2) {
        case 0:
            frame = entry->h4;
            break;
        case 1:
            frame = entry->h4 + ((D_001D9D00[0] - anim->fC) / entry->b7) % entry->h2;
            break;
        case 2: {
            s32 n = entry->h2 * 2;
            frame = ((D_001D9D00[0] - anim->fC) / entry->b7) % (n - 2);
            if (frame >= entry->h2) {
                s32 mirrored = frame + 2;
                frame = n - mirrored;
            }
            goto add;
        }
        case 3: {
            s32 start = anim->fC;
            do {
                if (start < D_001D9D00[0]) {
                    s32 n;
                    frame = (D_001D9D00[0] - start) / entry->b7;
                    n = entry->h2 * 2;
                    if (frame < n - 2) {
                        if (frame >= entry->h2) {
                            s32 mirrored = frame + 2;
                            frame = n - mirrored;
                        }
                    add:
                        frame += entry->h4;
                    } else {
                        s32 pause_end;
                        frame = entry->h4;
                        pause_end = func_00382468(0x19, start) + 8;
                        anim->fC = entry->h2 * 2 + pause_end;
                    }
                } else {
                    frame = *(s32 *)((u8 *)anim + 4);
                }
            } while (0);
        }
        }
    }
    *(s32 *)((u8 *)anim + 4) = frame;
    return frame;
}
/* localdecomp:end func_003963D0 */
