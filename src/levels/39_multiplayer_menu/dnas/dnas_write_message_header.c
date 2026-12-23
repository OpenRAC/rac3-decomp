#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004D7508 */
extern void dnas_write_header_pair(void *);
extern void dnas_set_message_type(void *, void *, void *);
extern void dnas_write_token(void *);
/* dnas_write_message_header: Write the session fields, type and flag into header. Return 40
 * bytes including the reserved length word. */
s32 dnas_write_message_header(void *type, void *flag, void *header) {
    dnas_write_header_pair(header);
    dnas_set_message_type(type, flag, header);
    dnas_write_token((u8 *)header + 4);
    return 0x28;
}
/* localdecomp:end func_L39_004D7508 */

/* localdecomp:start func_L39_004D7568 */
extern u8 dnas_input_block[];
extern s32 dnas_request_flags __attribute__((section(".data")));
extern s32 dnas_write_version(u8 *);
extern s32 dnas_write_id(u8 *);
extern s32 dnas_build_device_report(u8 *, u8 *);
extern s32 dnas_optional_mode(void);
extern s32 dnas_save_challenge_flag(u8 *);
extern s32 dnas_write_empty_word(u8 *);
extern s32 dnas_write_empty_id(u8 *);
/* dnas_write_initial_request: Append version, ID and device report to buf for the first POST.
 * Return the byte count or a negative status. */
s32 dnas_write_initial_request(u8 *buf) {
    u8 *cursor;
    u8 *input;
    u8 *report;
    s32 result;
    u32 i;
    u8 tmp[16];

    cursor = buf + dnas_write_version(buf);
    cursor += dnas_write_id(cursor);
    input = dnas_input_block; report = input + 0x10000; result = dnas_build_device_report(input, report);
    if (result < 0) return result;
    for (i = 0; i < 256; i++) {
        cursor[i] = report[i];
    }
    cursor += result;
    result = dnas_optional_mode();
    if (result < 0) {
        tmp[0] = 0;
        return dnas_save_challenge_flag(tmp);
    }
    if (result > 0 && !(dnas_request_flags & 1)) {
        result = dnas_write_empty_word(cursor);
        if (result < 0) return result;
        cursor += result;
        result = dnas_write_empty_id(cursor);
        if (result < 0) return result;
        cursor += result;
    }
    return cursor - buf;
}
/* localdecomp:end func_L39_004D7568 */

/* localdecomp:start func_L39_004D7658 */
extern u8 dnas_input_block[];
extern s32 dnas_process_challenge(void *, void *, void *, void *, void *);

/* dnas_write_challenge_reply: Fill output with the reply to the saved challenge. Return 144
 * bytes or a negative status. */
s32 dnas_write_challenge_reply(void *output)
{
    u8 *input = dnas_input_block;
    s32 result = dnas_process_challenge(input, input + 0x10000, input + 0x10130, output, input + 0x10100);

    if (result >= 0) {
        result = 0x90;
    }
    return result;
}
/* localdecomp:end func_L39_004D7658 */

/* localdecomp:start func_L39_004D76B0 */
extern s32 dnas_write_request_word(u8 *);
extern s32 dnas_write_tag(u8 *, u8 *);

/* dnas_write_tagged_request: Write the request word and six-byte tag from request to output.
 * Return the payload length. */
s32 dnas_write_tagged_request(u8 *output, u8 *request)
{
    u8 *cursor = output;

    cursor += dnas_write_request_word(cursor);
    cursor += dnas_write_tag(cursor, request);
    return cursor - output;
}
/* localdecomp:end func_L39_004D76B0 */
