#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0012CD60(void);
extern s32 func_0012CD60();
extern s32 func_00129E18(void *, s32, s32, void *, s32, void *, s32, void *, void *);
extern s32 func_00129E18();
int func_0012CD60(void);
extern void func_00129018();
extern int func_0012CD60();
extern s32 func_0013C3F0(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0013C3F0 */
typedef struct { u8 pad[0x10]; s32 a, b, c; } Slot_0013C3F0;
extern Slot_0013C3F0 D_001CC810_0013C3F0[2][4];
typedef struct { s32 command, a, b, result; void *start; s32 mode; s32 pad[26]; } Packet_0013C3F0;
extern s32 D_001CCA00_0013C3F0[];
extern u8 D_001CC7C0_0013C3F0[];
extern s32 D_001A1864;
extern s32 D_001A1860;
s32 func_0013C3F0(s32 unused) {
    extern s32 func_00129E18(void *, s32, s32, void *, s32, void *, s32, void *, void *);
    extern s32 func_0012CD60(void);
    extern void func_0012CDB0_0013C3F0(void);
    extern void func_00129018();
    extern void func_0013C3A8();
    s32 i, state;
    for (i = 0; i < 4; i++) {
        D_001CC810_0013C3F0[0][i].a = 0;
        D_001CC810_0013C3F0[0][i].c = 0;
        D_001CC810_0013C3F0[0][i].b = 0;
        D_001CC810_0013C3F0[1][i].a = 0;
        D_001CC810_0013C3F0[1][i].c = 0;
        D_001CC810_0013C3F0[1][i].b = 0;
    }
    ((Packet_0013C3F0 *)D_001CCA00_0013C3F0)->start = 0;
    ((Packet_0013C3F0 *)D_001CCA00_0013C3F0)->command = 16;
    ((Packet_0013C3F0 *)D_001CCA00_0013C3F0)->mode = D_001A1864;
    if (func_00129E18(D_001CC7C0_0013C3F0, 1, 0, (void *)D_001CCA00_0013C3F0, 128, (void *)D_001CCA00_0013C3F0, 128, 0, 0) < 0) return 0;
    D_001A1860 = 0;
    state = func_0012CD60();
    func_00129018(0x80000019, func_0013C3A8, 0);
    if (state == 1) func_0012CDB0_0013C3F0();
    return ((Packet_0013C3F0 *)D_001CCA00_0013C3F0)->result;
}
/* localdecomp:end func_0013C3F0 */
