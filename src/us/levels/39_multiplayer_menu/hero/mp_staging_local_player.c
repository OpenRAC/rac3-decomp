#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_network.h"
#include "structs/mp_match.h"

extern struct MpNetworkState mp_network_state_us;

/* localdecomp:start func_L39_006C1AB0 */
extern struct MpMatchSettings *D_001D5F30_sda_006C1AB0;
extern s32 mp_strcmp_us(u8 *, char *);
typedef struct {
    char _p0[0x110];
    u8 *unk_110[1];
} S_006C45C8_o;

/*
 * Looks up a name at a0->f110[a1 + 15] + 0x14 in the table D_001D5F30 and writes a match index to
 * out (-1 when none); returns nonzero when the matching entry is found. Tried >=0, >-1, -1<,
 * !(<0), ~x<0, ?:, (<0)^1, != -1 (sltu), return types u8/s8/s16/u32/long.
 */
s32 mp_staging_local_player_us(S_006C45C8_o *a0, s32 a1, s32 *out) {
    u8 *name;
    s32 i;

    *out = -1;
    name = a0->unk_110[a1 + 15] + 0x14;
    if (name == 0) {
        return 0;
    }
    if (name[0] != 0) {
        for (i = 0; i < 8; i++) {
            if (D_001D5F30_sda_006C1AB0 != 0 && D_001D5F30_sda_006C1AB0->clients[i] != -1) {
                if (D_001D5F30_sda_006C1AB0->clients[i] == ((struct MpNetworkState *)&mp_network_state_us)->client) {
                    (*out)++;
                }
                if (mp_strcmp_us(name, D_001D5F30_sda_006C1AB0->names[i]) == 0) {
                    if (D_001D5F30_sda_006C1AB0->clients[i] != ((struct MpNetworkState *)&mp_network_state_us)->client) {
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
