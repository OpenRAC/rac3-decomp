#include "common.h"
#include "names/levels/level_39.h"
#include "structs/multiplayer_menu_records.h"

/* localdecomp:start func_L39_004D2050 */
/* from rac4-decomp's func_003F7478, renamed */
/* Set the five starting words of the DNAS SHA-1 state. */
void dnas_sha1_init(struct DnasSha1Record *state) {
    state->unk_00 = 0x67452301;
    state->unk_04 = 0xEFCDAB89;
    state->unk_08 = 0x98BADCFE;
    state->unk_0C = 0x10325476;
    state->unk_10 = 0xC3D2E1F0;
}
/* localdecomp:end func_L39_004D2050 */
