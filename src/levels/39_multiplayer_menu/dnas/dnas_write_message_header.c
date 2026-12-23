#include "common.h"

/* localdecomp:start func_L39_004D7508 */
extern void func_L39_004B4AA0(void *);
extern void func_L39_004D73E0(void *, void *, void *);
extern void func_L39_004B4420(void *);
/* dnas_write_message_header: Write the session fields, type and flag into header. Return 40
 * bytes including the reserved length word. */
s32 func_L39_004D7508(void *type, void *flag, void *header) {
    func_L39_004B4AA0(header);
    func_L39_004D73E0(type, flag, header);
    func_L39_004B4420((u8 *)header + 4);
    return 0x28;
}
/* localdecomp:end func_L39_004D7508 */

/* localdecomp:start func_L39_004D7568 */
extern u8 D_L39_004543E4[];
extern s32 D_L39_00464668 __attribute__((section(".data")));
extern s32 func_L39_004B40C8(u8 *);
extern s32 func_L39_004B4108(u8 *);
extern s32 func_L39_004CCF68(u8 *, u8 *);
extern s32 func_L39_004CDC00(void);
extern s32 func_L39_004B4620(u8 *);
extern s32 func_L39_004CD8E8(u8 *);
extern s32 func_L39_004CDA00(u8 *);
/* dnas_write_initial_request: Append version, ID and device report to buf for the first POST.
 * Return the byte count or a negative status. */
s32 func_L39_004D7568(u8 *buf) {
    u8 *cursor;
    u8 *input;
    u8 *report;
    s32 result;
    u32 i;
    u8 tmp[16];

    cursor = buf + func_L39_004B40C8(buf);
    cursor += func_L39_004B4108(cursor);
    input = D_L39_004543E4; report = input + 0x10000; result = func_L39_004CCF68(input, report);
    if (result < 0) return result;
    for (i = 0; i < 256; i++) {
        cursor[i] = report[i];
    }
    cursor += result;
    result = func_L39_004CDC00();
    if (result < 0) {
        tmp[0] = 0;
        return func_L39_004B4620(tmp);
    }
    if (result > 0 && !(D_L39_00464668 & 1)) {
        result = func_L39_004CD8E8(cursor);
        if (result < 0) return result;
        cursor += result;
        result = func_L39_004CDA00(cursor);
        if (result < 0) return result;
        cursor += result;
    }
    return cursor - buf;
}
/* localdecomp:end func_L39_004D7568 */

/* localdecomp:start func_L39_004D7658 */
extern u8 D_L39_004543E4[];
extern s32 func_L39_004CD638(void *, void *, void *, void *, void *);

/* dnas_write_challenge_reply: Fill output with the reply to the saved challenge. Return 144
 * bytes or a negative status. */
s32 func_L39_004D7658(void *output)
{
    u8 *input = D_L39_004543E4;
    s32 result = func_L39_004CD638(input, input + 0x10000, input + 0x10130, output, input + 0x10100);

    if (result >= 0) {
        result = 0x90;
    }
    return result;
}
/* localdecomp:end func_L39_004D7658 */

/* localdecomp:start func_L39_004D76B0 */
extern s32 func_L39_004B4BA0(u8 *);
extern s32 func_L39_004B4C88(u8 *, u8 *);

/* dnas_write_tagged_request: Write the request word and six-byte tag from request to output.
 * Return the payload length. */
s32 func_L39_004D76B0(u8 *output, u8 *request)
{
    u8 *cursor = output;

    cursor += func_L39_004B4BA0(cursor);
    cursor += func_L39_004B4C88(cursor, request);
    return cursor - output;
}
/* localdecomp:end func_L39_004D76B0 */
