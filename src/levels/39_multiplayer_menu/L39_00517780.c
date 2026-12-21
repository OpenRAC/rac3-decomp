#include "common.h"

/* localdecomp:start func_L39_00517780 */
typedef struct { char _p0[0x10]; s32 f10; u8 f14; } S_00517780;
/* ber_node_check_type: Checks that a node has the given tag and no class bits, and that its constructed bit agrees with the tag (tags 0x10 and 0x11, SEQUENCE and SET, must be constructed). Returns 0, or 7 for any mismatch.
 * Parameters: p the node, a1 the wanted tag. */
s32 func_L39_00517780(S_00517780 *p, s32 tag) {
    s32 v = p->f10;
    u8 f;
    if (v != tag) {
        return 7;
    }
    f = p->f14;
    if (f & 0xC0) {
        return 7;
    }
    if (((u32)(v - 0x10) < 2) != ((f >> 5) & 1)) {
        return 7;
    }
    return 0;
}
/* localdecomp:end func_L39_00517780 */

/* localdecomp:start func_L39_005177C0 */
/* The file defines S_00517868 and func_L39_00517868 further down: when landing, hoist that typedef
   up to here and drop this copy (the prototype below must agree with that definition). */
typedef struct {
    unsigned long f0;
    s32 f8;
    u8 padC[0xA];
    u8 flags;
} S_00517868;
extern void func_L39_00517828(S_00517868 *descriptor, u32 flags, u32 type, u32 properties);
extern void func_L39_00517868(S_00517868 *p, s32 a, u32 b);

/* from rac4-decomp's func_L00_005535D0 */
/* ber_node_set: Fills a node: its tag, class and flags (ber_node_set_header), then its content pointer and length (ber_node_set_content), then adds extra flag bits.
 * Parameters: descriptor the node, flags the class bits, type the tag, data the content pointer, length its size, properties more flag bits, extraFlags flags to add. */
void func_L39_005177C0(S_00517868 *descriptor, u32 flags, u32 type, s32 data, u32 length, u32 properties, u32 extraFlags) {
    func_L39_00517828(descriptor, flags, type, properties);
    func_L39_00517868(descriptor, data, length);
    descriptor->flags |= extraFlags;
}
/* localdecomp:end func_L39_005177C0 */
