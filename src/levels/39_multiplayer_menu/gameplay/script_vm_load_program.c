#include "common.h"
#include "names/levels/level_39.h"
#include "names/variants/levels/39_multiplayer_menu/gameplay/script_vm_load_program.h"

/* localdecomp:start func_L39_00516238 */
extern void *CRYPTO_malloc(s32);
extern void *crypto_realloc(void *, s32, s32);
extern void CRYPTO_free(void *);
extern void mp_memset(void *, s32, s32);

typedef struct ScriptVmProgramState {
    /* 0x00 */ u8 pad0[0x18];
    /* 0x18 */ s32 counter;
    /* 0x1C */ long *text;
    /* 0x20 */ s32 pad20;
    /* 0x24 */ s32 max_val;
    /* 0x28 */ s32 max_len;
    /* 0x2C */ u8 pad2C[0x10];
    /* 0x3C */ void *unk_3C;
    /* 0x40 */ s32 *unk_40;
    /* 0x44 */ u8 pad44[0x8C];
    /* 0xD0 */ s32 unk_D0;
} ScriptVmProgramState;

/*
 * Scans a script program (an array of instruction words ending in 0) to build the VM tables: the
 * label table (an instruction 0x20 gives the index of a label and its address) and the number of
 * variables used (instructions 0x10 to 0x13). It resets the VM position and keeps the program
 * pointer. Parameters: arg0 the VM, arg1 the program. Returns 0.
 */
s32 script_vm_load_program(void *vm, void *program) {
    ScriptVmProgramState *ctx = vm;
    long *text = program;
    s32 maxLen = 0;
    s32 maxVal = 0;
    s32 i = 0;
    s32 cap = ctx->max_len;
    s32 *buf;
    unsigned long ent;
    s32 idx;
    s32 val;
    s32 j;

    if (cap == 0) {
        buf = CRYPTO_malloc(0x10);
        cap = 4;
    } else {
        buf = ctx->unk_40;
        ctx->unk_40 = 0;
    }
    mp_memset(buf, 0xFF, cap * 4);
    ctx->unk_D0 = -1;
    ctx->counter = 0;
    ctx->text = text;
    ent = text[i++];
    ctx->counter++;
    while (ent != 0) {
        idx = -1;
        val = -1;
        switch ((u32)(u8)ent) {
        case 0x10:
        case 0x11:
        case 0x12:
        case 0x13:
            val = (ent >> 16) & 0xFFFF;
            break;
        case 0x20:
            idx = (ent >> 16) & 0xFFFF;
            break;
        case 0x92:
            i++;
            break;
        }
        if (idx >= 0) {
            if (cap < idx + 1) {
                buf = crypto_realloc(buf, (idx + 5) * 4, cap * 4);
                cap = idx + 4;
                ctx->max_len = cap;
                for (j = maxLen; j < cap; j++) {
                    buf[j] = 0xFFFF;
                }
            }
            buf[idx] = i;
            if (maxLen < idx + 1) {
                maxLen = idx + 1;
            }
        }
        if (maxVal < val) {
            maxVal = val;
        }
        ent = text[i++];
        ctx->counter++;
    }
    ctx->max_len = maxLen;
    if (ctx->unk_40 != 0) {
        CRYPTO_free(ctx->unk_40);
    }
    ctx->unk_40 = buf;
    maxVal++;
    ctx->max_val = maxVal;
    if (maxVal > 0) {
        if (ctx->unk_3C != 0) {
            CRYPTO_free(ctx->unk_3C);
        }
        ctx->unk_3C = CRYPTO_malloc(maxVal * 4);
        mp_memset(ctx->unk_3C, 0, maxVal * 4);
    } else {
        ctx->unk_3C = 0;
    }
    return 0;
}
/* localdecomp:end func_L39_00516238 */
