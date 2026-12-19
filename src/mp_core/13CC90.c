#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* The call at 0028ECAC targets 0013CC98, the counterpart of boot 0012F608. */
LINKER_REMNANT("asm/mp_core/remnants", func_0013CC90);

/* localdecomp:start func_0013CC98 */
typedef struct {
    u8 pad[0x30];
    u8 act[8][4];
    u8 pad50[0x14];
    u8 x64;
    u8 pad65[5];
    u8 x6A;
    u8 pad6B[7];
    u8 x72;
    u8 pad73[0xD];
} Info_13CC98;

typedef struct {
    u8 pad[0x10];
    s32 x10;
    u8 pad2[0x8];
} Slot_13CC98;

extern Slot_13CC98 D_001CC810[][4];
extern void *func_0013C930(s32, s32, void *);

s32 func_0013CC98(s32 port, s32 slot, s32 actno, s32 term) {
    Info_13CC98 info;

    if (D_001CC810[port][slot].x10 == 0) {
        return 0;
    }
    func_0013C930(port, slot, &info);
    if (info.x72 != 1) {
        return 0;
    }
    if (info.x64 < 2) {
        return 0;
    }
    if (actno >= info.x6A) {
        return 0;
    }
    if (actno == -1) {
        return info.x6A;
    }
    switch (term) {
    case 1:
        return info.act[actno][0];
    case 2:
        return info.act[actno][1];
    case 3:
        return info.act[actno][2];
    case 4:
        return info.act[actno][3];
    }
    return 0;
}
/* localdecomp:end func_0013CC98 */
/* The calls target 0013CDB8, the counterpart of boot 0012F728. */
LINKER_REMNANT("asm/mp_core/remnants", func_0013CDB0);

/* localdecomp:start func_0013CDB8 */
typedef struct {
    u8 pad[0x10];
    s32 x10;
    u8 pad2[0x8];
} Slot_13CDB8;

typedef struct {
    u8 pad[0x50];
    u16 act[0xA];
    u8 x64;
    u8 x65;
    u8 pad66[2];
    u8 x68;
    u8 x69;
    u8 pad6A[7];
    u8 x71;
    u8 x72;
    u8 pad73[0xD];
} Info_13CDB8;

s32 func_0013CDB8(s32 port, s32 slot, s32 term, s32 offs) {
    Info_13CDB8 info;
    u8 b;

    if (D_001CC810[port][slot].x10 == 0) {
        return 0;
    }
    func_0013C930(port, slot, &info);
    if (info.x72 != 1) {
        return 0;
    }
    if (info.x71 == 2) {
        return 0;
    }
    switch (term) {
    case 1:
        b = info.x65;
        if (b == 0xF3) {
            return 0;
        }
        return b >> 4;
    case 2:
        if (info.x64 == 1) {
            return 0;
        }
        return info.act[info.x69];
    case 3:
        if (info.x64 == 1) {
            return 0;
        }
        return info.x69;
    case 4:
        if (info.x64 == 1) {
            return 0;
        }
        if (offs == -1) {
            return info.x68;
        }
        if (offs < info.x68) {
            return info.act[offs];
        }
        return 0;
    }
    return 0;
}
/* localdecomp:end func_0013CDB8 */
