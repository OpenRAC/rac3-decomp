#include "common.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L41_0053D1A8 */
extern void *func_L41_0053EB80(void);
extern s32 func_L41_0053EB48(s32, s32, s32, s32, void *);
extern s32 net_time_us[];

/* Appends count words from source to a buffer from func_L41_0053EB80 after a header from
 * func_L41_0053EB48, updates the buffer's length at offset 0, and returns arg0; returns -1 when
 * count is negative or no buffer is available. */
s32 guber_group_send_us(s32 group_uid, s32 count, s32 *source) {
    u8 *buffer;
    s32 *dest;
    s32 *src;
    s32 remaining;
    s32 offset;

    if (count < 0) {
        return -1;
    }
    buffer = func_L41_0053EB80();
    if (buffer == 0) {
        return -1;
    }
    offset = func_L41_0053EB48(3, group_uid, net_time_us[0], count, buffer);
    dest = (s32 *)(buffer + offset);
    if (count > 0) {
        src = source;
        remaining = count;
        do {
            *dest++ = *src++;
        } while (--remaining != 0);
    }
    *(s32 *)buffer = (s32)dest - (s32)buffer;
    return group_uid;
}
/* localdecomp:end func_L41_0053D1A8 */
