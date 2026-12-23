#include "common.h"

/* localdecomp:start func_L04_004EFEC0 */
typedef struct {
    u8 pad0[0x25E4];
    u8 mode;
    u8 pad25E5[6];
    u8 field_25EB;
    u8 pad25EC[0x288];
    s16 field_2874;
} Game;

typedef struct {
    u8 pad0[0x24];
    s32 field_24;
    u8 pad28[0xC8];
} Entry;

extern Game D_001A4BE0;
extern s32 D_L04_001DBBD4;
extern u8 D_001425C0[];
extern Entry D_L04_002C5F40[];
extern s32 func_L01_004E9238(s32);
extern s32 func_L01_004DFD60(void);

/* Picks the hero's standing animation: special ones for hero forms 1 and 3, one from the held
   item's row when a0 allows it, 74 at low health, otherwise 0. */
s32 func_L04_004EFEC0(s32 allow_item) {
    switch (D_001A4BE0.mode) {
    case 1:
        return D_L04_001DBBD4 == 0 ? 20 : 29;
    case 3:
        return 1;
    }
    if (allow_item != 0 && D_001A4BE0.field_25EB != 0 && D_001A4BE0.field_2874 == 0) {
        s32 item = func_L01_004E9238(0);
        return ((Entry *)(D_001425C0[item] * 240 + (u8 *)D_L04_002C5F40))->field_24;
    }
    return func_L01_004DFD60() ? 74 : 0;
}
/* localdecomp:end func_L04_004EFEC0 */
