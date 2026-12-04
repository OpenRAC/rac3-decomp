/* w2 (2026-12-02): 8 diff, one register: retail keeps the low halves of the two products in $a2, ee29 uses $v1. rac5 matched this exact C with its sdk991111 compiler. 12 wordings (8 at best); @ee296 24, @ee29 @ps2as 8, -O1 25, -fno-schedule-insns 26; -fno-gcse, -fno-expensive-optimizations, -fno-cse-follow-jumps, -fno-rerun-cse-after-loop, -mlong64, -fomit-frame-pointer all 8. Likely a compiler build difference. */
/* PAL near miss (Codex wave 4): near miss: 8 words differ with the file's flags.
 * Worker's note: sister build/codex/pool/X4/pal_func_00125BE8_rac4.c; best log build/codex/w165/func_00125BE8.check01.log; 8 word diffs: ee29 allocates v1 instead of retail a2 in both unsigned product halves; direct division, explicit sibling helper call and unsigned-long ...
 */
#include "common.h"

/* localdecomp:start func_00125BE8 */
/* Ported from rac5-sm-decomp/src/boot/TimerUSec2BusClock.c. */
u64 func_00125BE8(u32 sec, u32 usec) {
    return (u64)sec * 0x08CA0000u + (u64)usec * 0x08CA0000u / 1000000u;
}
/* localdecomp:end func_00125BE8 */
