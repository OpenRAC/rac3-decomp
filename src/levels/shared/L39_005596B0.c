#include "common.h"

typedef struct Obj_00559980 {
    u8 pad0[0x10];
    u8 *ptr[5];
    u8 pad1[0xE0 - 0x24];
    u8 item[5][0x10];
} Obj_00559980;

/* localdecomp:start func_L39_005596B0 */
typedef struct { u8 p0[0x14C]; u8 f14C; u8 p1; s16 f14E; } V_005596B0;
typedef struct { u8 p0[0x68]; V_005596B0 *v; } M_005596B0;
/* While the squad's flag at pvars +0x14C is 1, counts frames at +0x14E and clears both after
   251. */
void func_L39_005596B0(M_005596B0 *controller) {
    V_005596B0 *vars = controller->v;
    if (vars->f14C == 1) {
        vars->f14E++;
        if (vars->f14E >= 0xFB) {
            vars->f14C = 0;
            vars->f14E = 0;
        }
    }
}
/* localdecomp:end func_L39_005596B0 */

/* localdecomp:start func_L39_005596F0 */
typedef struct { s32 w0; u8 p0[0x74]; s32 w78; u8 p1[0xC4]; s32 w140; } V_558C78;
typedef struct { u8 p0[0x68]; V_558C78 *v; } M_558C78;
extern void func_L39_00559588(M_558C78 *);
/* Reorders the squad when the formation-ready word is set and either it has five members or the
   hero is in a tight spot (pvars +0x140 is 1). */
void func_L39_005596F0(M_558C78 *controller) {
    V_558C78 *squad = controller->v;
    s32 count;
    if (squad->w78 != 0) {
        count = squad->w0;
        if (count == 5 || squad->w140 == 1) {
            if (count != 0) {
                func_L39_00559588(controller);
            }
        }
    }
}
/* localdecomp:end func_L39_005596F0 */
