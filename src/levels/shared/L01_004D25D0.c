#include "common.h"

typedef struct Obj_004CE458 Obj_004CE458;
typedef struct {
    u8 pad[8];
    void (*fn8)(Obj_004CE458 *);
} Vt_004CE458;
struct Obj_004CE458 {
    u8 pad[36];
    Vt_004CE458 *vt;
    u8 pad2[20];
};

/* localdecomp:start func_L01_004D25D0 */
/* Returns the address of player b's block in the table at a (1560 bytes a block); the third
   argument is unused. */
s32 func_L01_004D25D0(s32 table, s32 player, s32 unused) {
    return table + player * 1560;
}
/* localdecomp:end func_L01_004D25D0 */
