#include "common.h"
#include "names/levels/level_39.h"
#include "structs/multiplayer_menu_records.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 callback;
} BioAddFlagsBio;


/* localdecomp:start func_L39_004BB3F0 */
/* Set the requested flags in bio without disturbing existing flags. */
void bio_add_flags(struct BioRecord *bio, s32 flags) {
    bio->unk_14 = (s32) ((bio->unk_14) | flags);
}
/* localdecomp:end func_L39_004BB3F0 */

/* localdecomp:start func_L39_004BB400 */
/* Mark bio for another read by setting the read and retry bits. */
void bio_mark_read_retry(struct BioRecord *bio) {
    bio->unk_14 = (s32) ((bio->unk_14) | 9);
}
/* localdecomp:end func_L39_004BB400 */

/* localdecomp:start func_L39_004BB410 */
/* Mark bio for another write by setting the write and retry bits. */
void bio_mark_write_retry(struct BioRecord *bio) {
    bio->unk_14 = (s32) ((bio->unk_14) | 0xA);
}
/* localdecomp:end func_L39_004BB410 */

LINKER_REMNANT("asm/levels", func_L39_004BB420);

/* localdecomp:start func_L39_004BB428 */
/* Clear the low four retry and direction bits before reporting the next BIO operation. */
void bio_reset_retry_flags(struct BioRecord *bio) {
    bio->unk_14 = (s32) ((bio->unk_14) & ~0xF);
}
/* localdecomp:end func_L39_004BB428 */

/* localdecomp:start func_L39_004BB440 */
/* Return the low four retry and direction bits of bio. */
s32 bio_retry_flags(struct BioRecord *bio) {
    return (bio->unk_14) & 0xF;
}
/* localdecomp:end func_L39_004BB440 */

/* localdecomp:start func_L39_004BB450 */
/* Return the read bit of bio for SSL error classification. */
s32 bio_read_flag(struct BioRecord *bio) {
    return (bio->unk_14) & 1;
}
/* localdecomp:end func_L39_004BB450 */

/* localdecomp:start func_L39_004BB460 */
/* Return the write bit of bio for SSL error classification. */
s32 bio_write_flag(struct BioRecord *bio) {
    return (bio->unk_14) & 2;
}
/* localdecomp:end func_L39_004BB460 */

/* localdecomp:start func_L39_004BB470 */
/* Return the special retry bit of bio for SSL error classification. */
s32 bio_special_flag(struct BioRecord *bio) {
    return (bio->unk_14) & 4;
}
/* localdecomp:end func_L39_004BB470 */

LINKER_REMNANT("asm/levels", func_L39_004BB480);

/* localdecomp:start func_L39_004BB490 */
/* Install the callback that observes I/O on bio. */
void bio_install_callback(BioAddFlagsBio *bio, s32 callback) {
    bio->callback = callback;
}
/* localdecomp:end func_L39_004BB490 */

LINKER_REMNANT("asm/levels", func_L39_004BB498);
