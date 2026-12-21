#include "common.h"

/* localdecomp:start func_L39_00508E58 */
extern s32 func_L39_00511A50(void);
extern void func_L39_00512018(void);
extern s32 func_L39_005120B0(void);
extern s32 func_L39_00512BA8(void);
extern s32 func_L39_00513808(void);
extern void func_L39_00513FA0(void);
extern s32 func_L39_00512B20(void);

/* alg_install_big_ops: Installs the big number operation functions into a table: for each non-zero argument it stores the matching function (slot 0 func_L39_00511A50, 1 func_L39_00512018, 2 func_L39_005120B0, 3 func_L39_00512BA8, 4 func_L39_00513808, 5 func_L39_00513FA0, 6 func_L39_00512B20), ignoring the argument's value.
 * Parameters: p the table of seven slots, a0 to a6 the switches. */
void func_L39_00508E58(void **table, void *a0, void *a1, void *a2, void *a3, void *a4, void *a5, void *a6) {
    if (a0) {
        table[0] = a0;
    } else {
        table[0] = (void *)func_L39_00511A50;
    }
    if (a1) {
        table[1] = a1;
    } else {
        table[1] = (void *)func_L39_00512018;
    }
    if (a2) {
        table[2] = a2;
    } else {
        table[2] = (void *)func_L39_005120B0;
    }
    if (a3) {
        table[3] = a3;
    } else {
        table[3] = (void *)func_L39_00512BA8;
    }
    if (a4) {
        table[4] = a4;
    } else {
        table[4] = (void *)func_L39_00513808;
    }
    if (a5) {
        table[5] = a5;
    } else {
        table[5] = (void *)func_L39_00513FA0;
    }
    if (a6) {
        table[6] = a6;
    } else {
        table[6] = (void *)func_L39_00512B20;
    }
}
/* localdecomp:end func_L39_00508E58 */
