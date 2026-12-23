#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004BB3F0 */
/* bio_add_flags: Set the requested flags in bio without disturbing existing flags. */
void bio_add_flags(void *bio, s32 flags) {
    *(s32 *)((u8 *)bio + 0x14) = (s32) ((*(s32 *)((u8 *)bio + 0x14)) | flags);
}
/* localdecomp:end func_L39_004BB3F0 */

/* localdecomp:start func_L39_004BB400 */
/* bio_mark_read_retry: Mark bio for another read by setting the read and retry bits. */
void bio_mark_read_retry(void *bio) {
    *(s32 *)((u8 *)bio + 0x14) = (s32) ((*(s32 *)((u8 *)bio + 0x14)) | 9);
}
/* localdecomp:end func_L39_004BB400 */

/* localdecomp:start func_L39_004BB410 */
/* bio_mark_write_retry: Mark bio for another write by setting the write and retry bits. */
void bio_mark_write_retry(void *bio) {
    *(s32 *)((u8 *)bio + 0x14) = (s32) ((*(s32 *)((u8 *)bio + 0x14)) | 0xA);
}
/* localdecomp:end func_L39_004BB410 */

LINKER_REMNANT("asm/levels", func_L39_004BB420);

/* localdecomp:start func_L39_004BB428 */
/* bio_reset_retry_flags: Clear the low four retry and direction bits before reporting the next
 * BIO operation. */
void bio_reset_retry_flags(void *bio) {
    *(s32 *)((u8 *)bio + 0x14) = (s32) ((*(s32 *)((u8 *)bio + 0x14)) & ~0xF);
}
/* localdecomp:end func_L39_004BB428 */

/* localdecomp:start func_L39_004BB440 */
/* bio_retry_flags: Return the low four retry and direction bits of bio. */
s32 bio_retry_flags(void *bio) {
    return (*(s32 *)((u8 *)bio + 0x14)) & 0xF;
}
/* localdecomp:end func_L39_004BB440 */

/* localdecomp:start func_L39_004BB450 */
/* bio_read_flag: Return the read bit of bio for SSL error classification. */
s32 bio_read_flag(void *bio) {
    return (*(s32 *)((u8 *)bio + 0x14)) & 1;
}
/* localdecomp:end func_L39_004BB450 */

/* localdecomp:start func_L39_004BB460 */
/* bio_write_flag: Return the write bit of bio for SSL error classification. */
s32 bio_write_flag(void *bio) {
    return (*(s32 *)((u8 *)bio + 0x14)) & 2;
}
/* localdecomp:end func_L39_004BB460 */

/* localdecomp:start func_L39_004BB470 */
/* bio_special_flag: Return the special retry bit of bio for SSL error classification. */
s32 bio_special_flag(void *bio) {
    return (*(s32 *)((u8 *)bio + 0x14)) & 4;
}
/* localdecomp:end func_L39_004BB470 */

LINKER_REMNANT("asm/levels", func_L39_004BB480);

/* localdecomp:start func_L39_004BB490 */
/* bio_install_callback: Install the callback that observes I/O on bio. */
void bio_install_callback(void *bio, s32 callback) {
    *(s32 *)((u8 *)bio + 0x4) = callback;
}
/* localdecomp:end func_L39_004BB490 */

LINKER_REMNANT("asm/levels", func_L39_004BB498);
