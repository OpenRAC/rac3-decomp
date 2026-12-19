/* PAL mp_core near miss for src/mp_core/172248.c (the SessionApi table setup).
 * Measured with the file's committed flags `-O2 -G8 -fopt-stack -mno-check-zero-division`: 190 differing words
 * (tools/check.py). The assembly is ee-gcc 2.96's (every function address loaded into
 * saved registers ahead of the stores, sd saves, no $gp), and with `@ee296 @newas -O2 -G0` the same C
 * gives 188: the shape (s0-s7/fp loaded with the addresses first) is retail's, but the
 * order of the 51 stores and the registers holding the addresses are not. The flags
 * line was not changed because nothing in the file matches with either line. */
#include "common.h"

typedef void (*ApiFn_172248)(void);

typedef struct {
    ApiFn_172248 fn[51];
    u8 padCC[0xDC - 0xCC];
    s32 fieldDC;
    s32 fieldE0;
    s32 fieldE4;
    u8 padE8[0xF4 - 0xE8];
    s32 fieldF4;
    u8 padF8[4];
    s32 fieldFC;
    s32 field100;
    s32 field104;
    s32 field108;
    s32 field10C;
} Api_172248;

extern Api_172248 D_001D86A0;
extern Api_172248 *D_001A1B70;
extern void func_0014A490(void);
extern void func_001508D0(void);
extern void func_0016F020(void);
extern void func_0016F050(void);
extern void func_0016F110(void);
extern void func_0016F1E0(void);
extern void func_0016F278(void);
extern void func_0016F378(void);
extern void func_0016F510(void);
extern void func_0016F700(void);
extern void func_0016F770(void);
extern void func_0016FB78(void);
extern void func_0016FD68(void);
extern void func_00170118(void);
extern void func_00170320(void);
extern void func_00170388(void);
extern void func_001704D8(void);
extern void func_00170AE0(void);
extern void func_00170DF8(void);
extern void func_001717F0(void);
extern void func_00171878(void);
extern void func_00171B58(void);
extern void func_00171B78(void);
extern void func_00171D18(void);
extern void func_00171D30(void);
extern void func_00171EE8(void);
extern void func_00172020(void);
extern void func_001720B0(void);
extern void func_00172528(void);
extern void func_001725C0(void);
extern void func_00172B30(void);
extern void func_00172B58(void);
extern void func_00172DC0(void);
extern void func_00173210(void);
extern void func_00173558(void);
extern void func_001737A8(void);
extern void func_00173898(void);
extern void func_00173960(void);
extern void func_00173BF0(void);
extern void func_00173D28(void);
extern void func_00173DE0(void);
extern void func_00173E90(void);
extern void func_00173ED8(void);
extern void func_00173FC0(void);
extern void func_00174198(void);
extern void func_001741A8(void);
extern void func_00174408(void);
extern void func_001745C0(void);
extern void func_00174610(void);
extern void func_00174650(void);

s32 func_00172248(void) {
    Api_172248 *api = &D_001D86A0;

    api->fn[0] = (ApiFn_172248)func_001717F0;
    api->fn[1] = (ApiFn_172248)func_00170DF8;
    api->fn[2] = (ApiFn_172248)func_001725C0;
    api->fn[3] = (ApiFn_172248)func_00172020;
    api->fn[4] = (ApiFn_172248)func_00170320;
    api->fn[5] = (ApiFn_172248)func_00170118;
    api->fn[6] = (ApiFn_172248)func_0016F050;
    api->fn[7] = (ApiFn_172248)func_00171EE8;
    api->fn[8] = (ApiFn_172248)func_00174650;
    api->fn[9] = (ApiFn_172248)func_001720B0;
    api->fn[10] = (ApiFn_172248)func_0016F020;
    api->fn[11] = (ApiFn_172248)func_0016F770;
    api->fn[12] = (ApiFn_172248)func_0016F1E0;
    api->fn[13] = (ApiFn_172248)func_0016F110;
    api->fn[14] = (ApiFn_172248)func_0016F378;
    api->fn[15] = (ApiFn_172248)func_0016F278;
    api->fn[16] = (ApiFn_172248)func_00173ED8;
    api->fn[17] = (ApiFn_172248)func_00171D18;
    api->fn[18] = (ApiFn_172248)func_0014A490;
    api->fn[20] = (ApiFn_172248)func_00174198;
    api->fn[21] = (ApiFn_172248)func_001741A8;
    api->fn[22] = (ApiFn_172248)func_00174408;
    api->fn[23] = (ApiFn_172248)func_00174610;
    api->fn[24] = (ApiFn_172248)func_001745C0;
    api->fn[25] = (ApiFn_172248)func_0016FD68;
    api->fn[26] = (ApiFn_172248)func_0016FB78;
    api->fn[27] = (ApiFn_172248)func_00170AE0;
    api->fn[28] = (ApiFn_172248)func_00172528;
    api->fn[29] = (ApiFn_172248)func_0016F510;
    api->fn[30] = (ApiFn_172248)func_00170388;
    api->fn[31] = (ApiFn_172248)func_001704D8;
    api->fn[32] = (ApiFn_172248)func_00172B58;
    api->fn[33] = (ApiFn_172248)func_00171B78;
    api->fn[34] = (ApiFn_172248)func_00171878;
    api->fn[35] = (ApiFn_172248)func_00171D30;
    D_001A1B70 = api;
    api->fn[36] = (ApiFn_172248)func_0016F700;
    api->fn[37] = (ApiFn_172248)func_00173FC0;
    api->fieldDC = 0;
    api->fn[38] = (ApiFn_172248)func_00173210;
    api->fieldE0 = 0;
    api->fn[39] = (ApiFn_172248)func_00172DC0;
    api->fieldE4 = 0;
    api->fn[40] = (ApiFn_172248)func_00173BF0;
    api->fieldF4 = 0;
    api->fn[41] = (ApiFn_172248)func_001508D0;
    api->fieldFC = 0;
    api->fn[42] = (ApiFn_172248)func_00172B30;
    api->field100 = 0;
    api->fn[43] = (ApiFn_172248)func_00173558;
    api->field104 = 0;
    api->fn[44] = (ApiFn_172248)func_001737A8;
    api->fn[45] = (ApiFn_172248)func_00173898;
    api->fn[46] = (ApiFn_172248)func_00173960;
    api->fn[47] = (ApiFn_172248)func_00173D28;
    api->fn[48] = (ApiFn_172248)func_00173DE0;
    api->fn[49] = (ApiFn_172248)func_00173E90;
    api->fn[50] = (ApiFn_172248)func_00171B58;
    api->field108 = 0;
    api->field10C = 0;
    return (s32)api;
}
