#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00128CF0 */
typedef struct { u8 pad[0x10]; s32 x10; s32 x14; } A_121860;
typedef struct { u8 pad[0x1C]; s32 *x1C; } B_121860;
void func_00128CF0(A_121860 *a, B_121860 *b) {
    b->x1C[a->x10] = a->x14;
}
/* localdecomp:end func_00128CF0 */

/* localdecomp:start func_00128D10 */
typedef struct { u8 pad[0x10]; s32 x10; } A_121880;
typedef struct { u8 pad[0x8]; s32 x8; } B_121880;
void func_00128D10(A_121880 *a, B_121880 *b) {
    b->x8 = a->x10;
}
/* localdecomp:end func_00128D10 */
