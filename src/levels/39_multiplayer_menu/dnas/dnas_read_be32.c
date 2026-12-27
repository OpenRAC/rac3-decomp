#include "common.h"
#include "names/levels/level_39.h"
#include "structs/multiplayer_menu_records.h"

/* localdecomp:start func_L39_004D4448 */
/* Decode four unaligned big-endian bytes into the word at output. */
void dnas_read_be32(s32 *output, struct DnasReadBe32Bytes *bytes) {
    *output = ((*(u8 *)bytes) << 0x18) | (bytes->unk_03) | (((bytes->unk_02) << 8) | ((bytes->unk_01) << 0x10));
}
/* localdecomp:end func_L39_004D4448 */
