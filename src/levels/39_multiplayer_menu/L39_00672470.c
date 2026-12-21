#include "common.h"

/* localdecomp:start func_L39_00672470 */
/*
 * config_array_set: A name/value command handler of the menu's command chain, like
 * func_L39_0057D548. If the name contains the separator string D_00246430, the number after it
 * (below 26) is an index: names that begin with D_00246438 (2 chars) store the integer value in
 * D_1A6D90.a[i]; those beginning with D_00246440, D_00246448, D_00246450 or D_00246458 (3
 * chars) store the converted float in b, c, d or e. Otherwise names equal to one of five
 * strings (D_00246460 to D_00246480) store the float in D_1A6D90.f[0..4]. Returns 1 when it
 * handled the command.
 */
typedef struct {
    s16 ints[26];
    f32 floats_b[25];
    f32 floats_c[25];
    f32 floats_d[25];
    f32 floats_e[25];
    f32 floats_f[5];
} S_00672470;
extern S_00672470 D_1A6D90;
extern char D_00246430[];
extern char D_00246438[];
extern char D_00246440[];
extern char D_00246448[];
extern char D_00246450[];
extern char D_00246458[];
extern char D_00246460[];
extern char D_00246468[];
extern char D_00246470[];
extern char D_00246478[];
extern char D_00246480[];
extern char *func_120EE8(char *, char *);
extern s32 func_118F88(char *);
extern s32 func_120B70(char *, char *, s32);
extern s32 func_118F70(char *);
extern f32 func_131ED8(s32);
extern s32 func_1205B0(char *, char *);

s32 func_L39_00672470(char *key, char *value_text) {
    s32 handled = 0;
    char *sep;
    u32 index;
    f32 number;

    sep = func_120EE8(key, D_00246430);
    if (sep != 0) {
        index = func_118F88(sep + 1);
        if (index < 26) {
            if (func_120B70(key, D_00246438, 2) == 0) {
                handled = 1;
                D_1A6D90.ints[index] = func_118F88(value_text);
            } else if (func_120B70(key, D_00246440, 3) == 0) {
                handled = 1;
                D_1A6D90.floats_b[index] = func_131ED8(func_118F70(value_text));
            } else if (func_120B70(key, D_00246448, 3) == 0) {
                handled = 1;
                D_1A6D90.floats_c[index] = func_131ED8(func_118F70(value_text));
            } else if (func_120B70(key, D_00246450, 3) == 0) {
                handled = 1;
                D_1A6D90.floats_d[index] = func_131ED8(func_118F70(value_text));
            } else if (func_120B70(key, D_00246458, 3) == 0) {
                handled = 1;
                D_1A6D90.floats_e[index] = func_131ED8(func_118F70(value_text));
            }
        }
    } else {
        number = func_131ED8(func_118F70(value_text));
        if (func_1205B0(key, D_00246460) == 0) {
            handled = 1;
            D_1A6D90.floats_f[0] = number;
        } else if (func_1205B0(key, D_00246468) == 0) {
            handled = 1;
            D_1A6D90.floats_f[1] = number;
        } else if (func_1205B0(key, D_00246470) == 0) {
            handled = 1;
            D_1A6D90.floats_f[2] = number;
        } else if (func_1205B0(key, D_00246478) == 0) {
            handled = 1;
            D_1A6D90.floats_f[3] = number;
        } else if (func_1205B0(key, D_00246480) == 0) {
            handled = 1;
            D_1A6D90.floats_f[4] = number;
        }
    }
    return handled;
}
/* localdecomp:end func_L39_00672470 */
