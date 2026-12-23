#include "common.h"

/* localdecomp:start func_L39_0059D8F0 */
/*
 * mp_service_start: Runs two kernel-service calls on the handle a0 (func_0012BF88 with 0, 0 and
 * a scratch buffer, then func_0012C190) and returns 0 when both succeed, or the negative error.
 * Returns -1 for a negative handle. Called by func_L39_0059D940, which passes it the id from
 * func_0012C220.
 */
extern s32 func_12BF88(s32, s32, s32, void *);
extern s32 func_12C190(s32);

s32 func_L39_0059D8F0(s32 module_id) {
    s32 stop_result[2];
    s32 result = -1;

    if (module_id >= 0) {
        /* These two calls are module_stop and module_unload: the handle is an IOP module id. */
        result = func_12BF88(module_id, 0, 0, stop_result);
        if (result >= 0) {
            result = func_12C190(module_id);
            if (result >= 0) {
                result = 0;
            }
        }
    }
    return result;
}
/* localdecomp:end func_L39_0059D8F0 */

/* localdecomp:start func_L39_0059D940 */
/*
 * mp_service_start_current: Gets an id from func_0012C220 and, if it is not negative, runs
 * func_L39_0059D8F0 on it. Returns that result, or 0 when there is no id. Same code as
 * rac4-decomp's func_0045F460.
 */
s32 func_0012C220();
s32 func_L39_0059D8F0(s32);

/* from rac4-decomp's func_0045F460 */
s32 func_L39_0059D940(void) {
    s32 module_id;
    module_id = func_0012C220();
    if (module_id >= 0) {
        return func_L39_0059D8F0(module_id);
    }
    return 0;
}
/* localdecomp:end func_L39_0059D940 */

/* localdecomp:start func_L39_0059D978 */
/*
 * mp_startup: Start-up of the multiplayer program, run from its entry (func_L39_0059DAD0) with
 * the program name, an argument count and an argument list. It fades to black
 * (func_L39_0058A5D0, 5), runs a long fixed series of engine initialisers (a loop
 * over 8 slots in two groups of four is among them), calls func_L39_0059D940, and
 * finally passes the arguments on to func_0012D318 (the C runtime's start).
 */
s32 func_L39_0059D940(void);
extern void func_L39_0058A5D0(s32);
extern void func_00194670(void);
extern void func_00193590(void);
extern void func_L39_005F3948(void);
extern void func_L39_005C2960(void);
extern void func_L39_005C1E10(void);
extern void func_001372E8(s32);
extern void func_00136E48(void);
extern void func_001331A0(s32, s32);
extern void func_0013A9D8(s32);
extern void func_00126D00(s32);
extern void func_0013C878(s32, s32);
extern void func_0013C120(s32);
extern void func_0013C4E8(void);
extern void func_0013C090(void);
extern void func_0013B838(s32, s32, s32);
extern void func_0013B188(void);
extern void func_00195338(void);
extern void func_00138748(s32);
extern u8 D_L39_00242B88[];
extern void func_00192570(void);
extern void func_00128FE0(void);
extern void func_0012D318(void *, s32, void *);

void func_L39_0059D978(void *prog_name, s32 argc, void *argv)
{
    s32 i;

    func_L39_0058A5D0(5);
    func_00194670();
    func_00193590();
    func_L39_005F3948();
    func_L39_005C2960();
    func_L39_005C1E10();
    func_001372E8(0);
    func_00136E48();
    func_001331A0(0, 0);
    func_0013A9D8(0);
    func_00126D00(2);
    for (i = 0; i < 8; i++) {
        func_0013C878(i >= 4, i % 4);
    }
    func_0013C120(0);
    func_0013C120(1);
    func_0013C4E8();
    func_0013C090();
    func_0013B838(0, 0, 0);
    func_0013B188();
    func_00195338();
    func_00138748(5);
    ((s32 (*)(void *))func_L39_0059D940)(D_L39_00242B88);
    func_00192570();
    func_00128FE0();
    func_0012D318(prog_name, argc, argv);
}
/* localdecomp:end func_L39_0059D978 */
