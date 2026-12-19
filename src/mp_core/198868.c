#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00198868(void);
/* --- end of declarations from other files --- */

extern s32 D_002405A8[] __attribute__((section(".sdata")));
extern s32 D_002405AC[] __attribute__((section(".sdata")));
extern s32 D_002405B0[] __attribute__((section(".sdata")));
extern s32 D_002405B4[] __attribute__((section(".sdata")));
extern s32 D_002405B8[] __attribute__((section(".sdata")));
extern s32 D_002405BC[] __attribute__((section(".sdata")));
extern s32 D_002405C0[] __attribute__((section(".sdata")));
extern s32 D_002405C4[] __attribute__((section(".sdata")));
extern s32 D_002405C8[] __attribute__((section(".sdata")));
extern s32 D_002405CC[] __attribute__((section(".sdata")));
extern s32 D_002405D0[] __attribute__((section(".sdata")));
extern s32 D_002405D4[] __attribute__((section(".sdata")));
extern s32 D_002405D8[] __attribute__((section(".sdata")));
extern s32 D_002405DC[] __attribute__((section(".sdata")));
extern s32 D_002405E0[] __attribute__((section(".sdata")));
extern s32 D_002405E4[] __attribute__((section(".sdata")));

extern s32 func_00198A38(void *connection, s32 index, s32 client, void *payload);
extern s32 func_00198A98(void *connection, s32 index, s32 client, void *payload);
extern s32 func_00198AF8(void *connection, s32 index, s32 client, void *payload);
extern s32 func_00198B58(void *connection, s32 index, s32 client, void *payload);
extern s32 func_00198BB8(void *connection, s32 index, s32 client, void *payload);
extern s32 func_00198C18(void *connection, s32 index, s32 client, void *payload);
extern s32 func_00198C78(void *connection, s32 index, s32 client, void *payload);
extern s32 func_00198CD8(void *connection, s32 index, s32 client, void *payload);
extern s32 func_00198D38(void *connection, s32 index, s32 client, void *payload);
extern s32 func_00198D98(void *connection, s32 index, s32 client, void *payload);
extern s32 func_00198E10(void *connection, s32 index, s32 client, void *payload);
extern s32 func_00198E70(void *connection, s32 index, s32 client, void *payload);
extern s32 func_00198ED0(void *connection, s32 index, s32 client, void *payload);
extern s32 func_00198F30(void *connection, s32 index, s32 client, void *payload);
extern s32 func_00198F90(void *connection, s32 index, s32 client, void *payload);
extern s32 func_00198FF0(void *connection, s32 index, s32 client, void *payload);
extern s32 func_0014AB38(s32 *id, s32 (*receive)(void *connection, s32 index, s32 client, void *payload));

/* localdecomp:start func_00198868 */
/* Registration order assigns channel numbers 0 through 15. */
s32 func_00198868(void) {
    s32 result;

    if (func_0014AB38(D_002405A8, func_00198A38)) {
        result = 1;
        goto done;
    }
    if (func_0014AB38(D_002405AC, func_00198A98)) {
        result = 1;
        goto done;
    }
    if (func_0014AB38(D_002405B0, func_00198AF8)) {
        result = 1;
        goto done;
    }
    if (func_0014AB38(D_002405B4, func_00198B58)) {
        result = 1;
        goto done;
    }
    if (func_0014AB38(D_002405B8, func_00198BB8)) {
        result = 1;
        goto done;
    }
    if (func_0014AB38(D_002405BC, func_00198C18)) {
        result = 1;
        goto done;
    }
    if (func_0014AB38(D_002405C0, func_00198C78)) {
        result = 1;
        goto done;
    }
    if (func_0014AB38(D_002405C4, func_00198CD8)) {
        result = 1;
        goto done;
    }
    if (func_0014AB38(D_002405C8, func_00198D38)) {
        result = 1;
        goto done;
    }
    if (func_0014AB38(D_002405CC, func_00198D98)) {
        result = 1;
        goto done;
    }
    if (func_0014AB38(D_002405D0, func_00198E10)) {
        result = 1;
        goto done;
    }
    if (func_0014AB38(D_002405D4, func_00198E70)) {
        result = 1;
        goto done;
    }
    if (func_0014AB38(D_002405D8, func_00198ED0)) {
        result = 1;
        goto done;
    }
    if (func_0014AB38(D_002405DC, func_00198F30)) {
        result = 1;
        goto done;
    }
    if (func_0014AB38(D_002405E0, func_00198F90)) {
        result = 1;
        goto done;
    }
    result = func_0014AB38(D_002405E4, func_00198FF0) != 0;
done:
    return result;
}
/* localdecomp:end func_00198868 */
