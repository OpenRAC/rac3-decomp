#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00196700(u8 *, s32);
/* --- end of declarations from other files --- */

typedef union {
    u32 word[2];
    u8 byte[8];
} StatsBuffer;

typedef struct {
    u8 bytes[0x34];
} CareerStats;

typedef struct {
    u16 messageId;
    u8 pad02[0x15 - 2];
    char key[17];
    CareerStats stats;
    u8 tail[0x100 - sizeof(CareerStats)];
} CareerRequest;

typedef struct {
    u8 pad0[0x20];
    char key[17];
    u8 pad31[0x628 - 0x31];
    u8 pending;
    u8 pad629[3];
    s32 status;
} CareerSession;

extern CareerSession D_001A5CD0;
extern u8 D_00240410;
extern u8 D_00240418;
extern u8 D_00240420;
extern u8 D_002410C0;
extern u32 D_00244188;
extern u16 D_00241518[];
extern void *func_0011D534(void *, s32, s32);
extern char *func_001206F4(char *, const char *);
extern s32 func_0017E600(u8 *, void (*)(void *, void *), void *);
extern void func_00196CF0(void *, void *);
extern void func_001961E8(s32);
extern s32 func_001961F8(void);
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
extern void func_001953E8(void);
extern void func_00195410(void);

static __inline__ u8 readFlag(u8 *slot, StatsBuffer *buf)
{
    u8 *p = slot;
    u32 v;
    u32 hi;
    s32 start;
    s32 offset;
    s32 i;
    u8 *d;

    if (!*slot) {
        return 0;
    }
    start = ((u32)p - *p) & 7;
    offset = *p + 1;
    d = buf->byte;
    for (i = 0; i < 24; i += 3) {
        s32 o = ((start + i) & 7) * 4;

        *d++ = (&D_002410C0)[offset + o];
    }
    buf->word[0] ^= (u32)p;
    v = buf->word[1] ^ buf->word[0];
    hi = v >> 16;
    buf->word[1] = hi / (((v ^ hi) << 16) + 1);
    return buf->byte[4];
}

static __inline__ u32 readStat(u8 *slot, StatsBuffer *buf)
{
    u8 *p = slot;
    u32 v;
    u32 hi;
    s32 start;
    s32 offset;
    s32 i;
    u8 *d;

    if (!*slot) {
        return 0;
    }
    start = ((u32)p - *p) & 7;
    offset = *p + 1;
    d = buf->byte;
    for (i = 0; i < 40; i += 5) {
        s32 o = ((start + i) & 7) * 4;

        *d++ = (&D_002410C0)[offset + o];
    }
    buf->word[0] ^= (u32)p;
    v = buf->word[1] ^ buf->word[0];
    hi = v >> 16;
    buf->word[1] = ~(hi | (v ^ hi));
    return buf->word[1];
}

static __inline__ void writeFlag(u8 *slot, StatsBuffer *buf, u8 value)
{
    u8 *p = slot;
    u32 key;
    u32 raw;
    s32 start;
    s32 offset;
    s32 i;
    u8 *d;

    if (*slot == 0) {
        *slot = D_002410C0 = D_002410C0 + 1;
    } else {
        s32 old = *slot;
        *slot = (&D_002410C0)[1];
        (&D_002410C0)[1] = old;
    }
    key = ((u32 *)&D_002410C0)[((u32)slot * D_00244188) % 8];
    start = ((u32)p - *p) & 7;
    buf->byte[4] = value;
    raw = buf->word[1];
    buf->word[0] = (u32)p ^ key;
    buf->word[1] = ((raw & 0xFFFF) | (raw << 16)) ^ key;
    offset = *p + 1;
    d = buf->byte;
    for (i = 0; i < 24; i += 3) {
        s32 o = ((start + i) & 7) * 4;

        (&D_002410C0)[offset + o] = *d++;
    }
}

/* localdecomp:start func_00196700 */
s32 func_00196700(u8 *stats, s32 wait)
{
    CareerRequest request;
    StatsBuffer buf;
    u8 *p;
    s32 i;
    s32 crc;
    u32 poly = 0xF12477CD;
    s32 start;
    s32 success;
    u32 flag;

    flag = readFlag(&D_00240420, &buf);
    writeFlag(&D_00240420, &buf, flag);
    func_0011D534(&request, 0, sizeof(request));
    request.messageId = D_00241518[0];
    func_001206F4(request.key, D_001A5CD0.key);
    D_001A5CD0.pending = 1;

    crc = -1;
    poly = ~poly << 4;
    for (p = stats; p < stats + 0x28; p++) {
        crc ^= *p;
        for (i = 7; i >= 0; i--) {
            if (crc & 1) {
                crc = (crc >> 1) ^ poly;
            } else {
                crc >>= 1;
            }
        }
    }
    crc ^= 0x1725DFAD;
    *(u32 *)(stats + 0x28) = readStat(&D_00240410, &buf) ^ (crc & 0xFFFF);
    *(u32 *)(stats + 0x2C) = readStat(&D_00240418, &buf) ^ ((crc >> 16) & 0xFFFF);
    {
        u8 bit = !readFlag(&D_00240420, &buf);
        stats[0x30] = crc ^ bit;
    }
    request.stats = *(CareerStats *)stats;

    start = (s32)func_00130760(func_0012DCB0(), 0x24000);
    func_001961E8(func_0017E600((u8 *)&request, func_00196CF0, 0));
    if (wait) {
        func_001953E8();
        success = 1;
        while (D_001A5CD0.pending) {
            if (func_001961F8()) {
                success = 0;
                break;
            }
            func_00195410();
            if ((s32)func_00130760(func_0012DCB0(), 0x24000) - start > 5000) {
                success = 0;
                break;
            }
        }
        D_001A5CD0.pending = 0;
        if (success && D_001A5CD0.status) {
            success = 0;
        }
        return success;
    }
    return 1;
}
/* localdecomp:end func_00196700 */
