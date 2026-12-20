#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0016CA28(void *, s32, s32, const void *, u32, s32);
extern s32 func_0016C908();
/* --- end of declarations from other files --- */

/* Built without gcse and without cse following jumps (its text_parts.txt line):
 * with them, out would be folded into D_1D7DE8 + n, while retail advances it
 * step by step from a copy of the buffer address. */
/* localdecomp:start func_0016C908 */
typedef struct {
    s32 id;
    u8 pad04[0xC];
    u32 address;
    u16 port;
    u8 pad16[2];
    u16 slot;
    u8 pad1a[0x3A];
    u16 capacity;
    u8 pad56[0x12];
    DmeTime timer;
} HelloPeer_0016C908;

typedef struct {
    u8 pad00[8];
    s32 id;
} HelloLink_0016C908;

extern u8 D_1D7DE8[];
extern s32 func_0016C900(void);
extern void func_0016EA80(u8 *major, u8 *minor, u8 *revision);
extern s32 func_00152418(u8 *dst, u16 value);
extern s32 func_00152478(u8 *dst, u32 value);
extern void func_00152028(char *dst, u32 address);
extern s32 func_0014BD00(void);
extern s32 func_001532B0(DmeTime *timer);

s32 func_0016C908(HelloPeer_0016C908 *peer, HelloLink_0016C908 *link) {
    u8 version[3];
    u8 *out;
    u8 *base;
    s32 result;

    base = D_1D7DE8;
    out = base;
    if (peer->id != link->id) {
        return 2;
    }
    if (func_0016C900() != 0x1D) {
        return 1;
    }
    func_0016EA80(&version[0], &version[1], &version[2]);
    out[0] = version[0];
    out[1] = version[1];
    out[2] = version[2];
    out += 3;
    func_00152418(out, peer->slot);
    out += 2;
    func_00152478(out, func_0014BD00());
    out += 4;
    func_00152028((char *)out, peer->address);
    out += 16;
    func_00152418(out, peer->port);
    func_00152418(out + 2, peer->capacity);
    result = func_0016CA28(link, 0x16, 0xFFFF, base, 0x1D, 1);
    if (result != 0) {
        return result;
    }
    func_001532B0(&peer->timer);
    return 0;
}
/* localdecomp:end func_0016C908 */
