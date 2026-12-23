#include "common.h"

/* localdecomp:start func_L39_00672400 */
typedef struct {
    u8 pad0[0x88];
    f32 f88[4];
    u8 pad98[0xBC - 0x98];
    u8 bBC;
    u8 bBD;
} S_00672400;

typedef struct {
    u8 pad0[0x180];
    s32 f180;
} T_00672400;

extern S_00672400 D_001A5CD0;
extern f32 D_001A6A48[];
extern T_00672400 *D_001D5F30_sda;
extern s32 func_00197550(s32);
extern void func_00196208(void);

/* If the match is rated and a penalty is pending, adds it back to the rating and requests a
   report. */
void func_L39_00672400(void) {
    S_00672400 *net = &D_001A5CD0;
    if (net->bBD != 0) {
        if (net->bBC != 0) {
            s32 rating_index = func_00197550(D_001D5F30_sda->f180);
            net->bBC = 0;
            net->f88[rating_index] += D_001A6A48[0];
            func_00196208();
        }
    }
}
/* localdecomp:end func_L39_00672400 */
