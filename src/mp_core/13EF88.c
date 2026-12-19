#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0013EF88 */
typedef struct {
    u8 pad0[0x12C];
    s32 x12C;
    u8 pad1[0x828 - 0x130];
    s32 x828;
    u32 x82C;
    u8 pad2[0x848 - 0x830];
    s32 x848;
    s32 x84C;
} S_13EF88;

extern void func_00140118_0013EF88(S_13EF88 *);
extern u64 func_0013FD88_0013EF88(S_13EF88 *);
extern s32 func_0013FF08_0013EF88(S_13EF88 *, s32);

#define IPU_CMD_13EF88 ((volatile u32 *)0x10002000)
#define IPU_BP_13EF88  ((volatile u32 *)0x10002020)
#define IPU_TOP_13EF88 ((volatile s64 *)0x10002030)

static __inline__ void cmd_13EF88(S_13EF88 *p, u32 cmd) {
    *IPU_CMD_13EF88 = cmd;
    p->x82C = cmd & 0xF0000000;
    if (p->x82C == 0x20000000 || p->x82C == 0x30000000 || p->x82C == 0x40000000) {
        p->x828 = 0;
    } else {
        p->x828 = 1;
    }
}

static __inline__ s16 vdec_13EF88(S_13EF88 *p, u32 cmd) {
    u64 r;
    u32 bp;
    s64 top;
    cmd_13EF88(p, cmd);
    r = func_0013FD88_0013EF88(p);
    bp = *IPU_BP_13EF88;
    top = *IPU_TOP_13EF88;
    p->x848 = top;
    if (top < 0) {
        p->x84C = -(bp & 0x1F) & 0x1F;
    } else {
        p->x84C = 32;
    }
    p->x12C = (s32)r == 0;
    return r;
}

static __inline__ s16 vdecw_13EF88(S_13EF88 *p, s32 tbl) {
    return vdec_13EF88(p, 0x30000000 | (tbl << 26));
}

static __inline__ void dmv_13EF88(s32 *pred, s32 r_size, s32 motion_code, s32 motion_residual, s32 full_pel_vector) {
    s32 lim, vec;
    lim = 16 << r_size;
    vec = full_pel_vector ? (*pred >> 1) : (*pred);
    if (motion_code > 0) {
        vec += ((motion_code - 1) << r_size) + motion_residual + 1;
        if (vec >= lim) vec -= lim + lim;
    } else if (motion_code < 0) {
        vec -= ((-motion_code - 1) << r_size) + motion_residual + 1;
        if (vec < -lim) vec += lim + lim;
    }
    *pred = full_pel_vector ? (vec << 1) : vec;
}

void func_0013EF88(S_13EF88 *p, s32 *PMV, s32 *dmvector, s32 h_r_size, s32 v_r_size, s32 dmv, s32 mvscale, s32 full_pel_vector) {
    s32 motion_code, motion_residual;

    func_00140118_0013EF88(p);
    motion_code = vdecw_13EF88(p, 2);
    motion_residual = (h_r_size != 0 && motion_code != 0) ? func_0013FF08_0013EF88(p, h_r_size) : 0;
    dmv_13EF88(&PMV[0], h_r_size, motion_code, motion_residual, full_pel_vector);
    if (dmv) {
        func_00140118_0013EF88(p);
        dmvector[0] = vdecw_13EF88(p, 3);
    }
    func_00140118_0013EF88(p);
    motion_code = vdecw_13EF88(p, 2);
    motion_residual = (v_r_size != 0 && motion_code != 0) ? func_0013FF08_0013EF88(p, v_r_size) : 0;
    if (mvscale) PMV[1] >>= 1;
    dmv_13EF88(&PMV[1], v_r_size, motion_code, motion_residual, full_pel_vector);
    if (mvscale) PMV[1] <<= 1;
    if (dmv) {
        func_00140118_0013EF88(p);
        dmvector[1] = vdecw_13EF88(p, 3);
    }
}
/* localdecomp:end func_0013EF88 */
