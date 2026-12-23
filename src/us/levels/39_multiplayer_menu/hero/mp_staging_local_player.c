#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_006C45C8 (src/levels/39_multiplayer_menu/L39_006C45C8.c) */
typedef struct {
    char pad0[4];
    s32 w4;
    char pad8[0x164];
    s32 w16C;
} MpSlotRequestNetState;
extern MpSlotRequestNetState mp_network_state_us;

/* localdecomp:start func_L39_006C1AB0 */
/* best: 1 diff under --mode S --as ps2as (file flags: ~60). Only the final return: retail nor+slti $v0,$v0,0, mine srl 0x1f. Tried >=0, >-1, -1<, !(<0), ~x<0, ?:, (<0)^1, != -1 (sltu), return types u8/s8/s16/u32/long. */
typedef struct {
    char name[8][16];
    char _p0[0xE0 - 0x80];
    s16 hE0[8];
} S_006C45C8_p;

extern S_006C45C8_p *D_001D5F30_sda_006C1AB0;
extern MpSlotRequestNetState mp_network_state_us;
typedef struct {
    s32 w0;
    s32 w4;
    s32 w8;
} S_006C45C8_g;
extern s32 func_001205B0(u8 *, char *);
typedef struct {
    char _p0[0x110];
    u8 *f110[1];
} S_006C45C8_o;

/* Looks up a name at a0->f110[a1 + 15] + 0x14 in the table D_001D5F30 and writes a match index to
 * out (-1 when none); returns nonzero when the matching entry is found. */
s32 mp_staging_local_player_us(S_006C45C8_o *a0, s32 a1, s32 *out) {
    u8 *name;
    s32 i;

    *out = -1;
    name = a0->f110[a1 + 15] + 0x14;
    if (name == 0) {
        return 0;
    }
    if (name[0] != 0) {
        for (i = 0; i < 8; i++) {
            if (D_001D5F30_sda_006C1AB0 != 0 && D_001D5F30_sda_006C1AB0->hE0[i] != -1) {
                if (D_001D5F30_sda_006C1AB0->hE0[i] == ((S_006C45C8_g *)&mp_network_state_us)->w8) {
                    (*out)++;
                }
                if (func_001205B0(name, D_001D5F30_sda_006C1AB0->name[i]) == 0) {
                    if (D_001D5F30_sda_006C1AB0->hE0[i] != ((S_006C45C8_g *)&mp_network_state_us)->w8) {
                        *out = -1;
                    }
                    return ~*out >> 31 != 0;
                }
            }
        }
    }
    return 0;
}
/* localdecomp:end func_L39_006C1AB0 */
