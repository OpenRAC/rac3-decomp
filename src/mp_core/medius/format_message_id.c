#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 medius_format_message_id(char *, s32, s32, char *);
/* --- end of declarations from other files --- */

extern char medius_message_id_format[];
extern s32 func_00120048(char *, const char *, ...);

/* localdecomp:start medius_format_message_id */
/* medius_format_message_id: Write the session key and sequence into dst using the lobby format.
 * Return 0. requestType is unused. */
s32 medius_format_message_id(char *sessionKey, s32 sequence, s32 requestType, char *dst) {
    func_00120048(dst, medius_message_id_format, sessionKey, sequence);
    return 0;
}
/* localdecomp:end medius_format_message_id */

/* localdecomp:start medius_copy_config_block */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 40 diffs:
 * retail's first word, `addiu $sp, $sp, 0x20`, frees a frame nothing allocated (no C
 * function begins that way; it looks like a stray epilogue word, so the body after it may be a
 * hand-edited or relinked copy), and every word after it is shifted. The rest is this struct copy.
 * Retail's instructions, with symbol names. */
#if 0 /* C version (40 diffs) */
typedef struct {
    u8 bytes[0x40];
} MediusConfigBlock_183B38;

extern MediusConfigBlock_183B38 medius_config_block;

/* medius_copy_config_block: Copy the fixed 64-byte block to out. Return 0 or -1 for null out. */
s32 medius_copy_config_block(MediusConfigBlock_183B38 *out) {
    if (out == 0) {
        return -1;
    }
    *out = medius_config_block;
    return 0;
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl medius_copy_config_block\n"
    ".ent medius_copy_config_block\n"
    "medius_copy_config_block:\n"
    ".set noreorder\n"
    ".set noat\n"
    "	addiu $sp, $sp, 0x20\n"
    "	beqz $4, .L00183BD4\n"
    "	nop\n"
    "	lui $2, %hi(medius_config_block_short)\n"
    "	addiu $7, $2, %lo(medius_config_block_short)\n"
    "	ldl $3, 0x7($7)\n"
    "	ldr $3, 0x0($7)\n"
    "	ldl $5, 0xF($7)\n"
    "	ldr $5, 0x8($7)\n"
    "	ldl $6, 0x17($7)\n"
    "	ldr $6, 0x10($7)\n"
    "	sdl $3, 0x7($4)\n"
    "	sdr $3, 0x0($4)\n"
    "	sdl $5, 0xF($4)\n"
    "	sdr $5, 0x8($4)\n"
    "	sdl $6, 0x17($4)\n"
    "	sdr $6, 0x10($4)\n"
    "	ldl $3, 0x1F($7)\n"
    "	ldr $3, 0x18($7)\n"
    "	ldl $5, 0x27($7)\n"
    "	ldr $5, 0x20($7)\n"
    "	ldl $6, 0x2F($7)\n"
    "	ldr $6, 0x28($7)\n"
    "	sdl $3, 0x1F($4)\n"
    "	sdr $3, 0x18($4)\n"
    "	sdl $5, 0x27($4)\n"
    "	sdr $5, 0x20($4)\n"
    "	sdl $6, 0x2F($4)\n"
    "	sdr $6, 0x28($4)\n"
    "	ldl $3, 0x37($7)\n"
    "	ldr $3, 0x30($7)\n"
    "	ldl $5, 0x3F($7)\n"
    "	ldr $5, 0x38($7)\n"
    "	sdl $3, 0x37($4)\n"
    "	sdr $3, 0x30($4)\n"
    "	sdl $5, 0x3F($4)\n"
    "	sdr $5, 0x38($4)\n"
    "	jr $31\n"
    "	daddu $2, $0, $0\n"
    ".L00183BD4:\n"
    "	jr $31\n"
    "	addiu $2, $0, -0x1\n"
    ".set at\n"
    ".set reorder\n"
    ".end medius_copy_config_block\n"
);
#endif
/* localdecomp:end medius_copy_config_block */

/* localdecomp:start medius_get_application_id */
extern s32 medius_application_id;
/* medius_get_application_id: Return the application ID used by DME and lobby requests. */
s32 medius_get_application_id(void) {
    return medius_application_id;
}
/* localdecomp:end medius_get_application_id */
