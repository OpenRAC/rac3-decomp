#include "common.h"

/* localdecomp:start func_L39_005794E0 */
__asm__(".extern D_L39_0024B850, 16");
typedef struct { u8 p0[0x7C]; u8 priority; u8 p7D; s16 ending; } P_005794E0;
typedef struct { u32 type; u8 p4[4]; u8 priority; u8 asked_for; } G_005794E0;
typedef struct {
    u8 p0[0x74];
    G_005794E0 g;
    u8 p80[0x84 - 0x80];
    s16 record_index;
    s16 cam_class;
    u8 p88[4];
    s16 mode_row;
} S_005794E0;
typedef struct { u8 p0[4]; s32 (*f4)(void *, void *); u8 p8[0x14 - 8]; } T_005794E0;
typedef struct { u8 p0[0x1C]; u8 *f1C; } R_005794E0;
typedef struct { u8 p0[0x40]; u8 f40[0x10]; } V_005794E0;
typedef struct { u8 p0[0x150]; V_005794E0 v150; u8 p1A0[0x24C - 0x1A0]; s32 f24C; u8 p250[0x460 - 0x250]; } E_005794E0;
extern T_005794E0 D_L39_004B2F80[];
extern R_005794E0 *D_L39_0024B850;
extern E_005794E0 D_L39_0024DE80[];
extern s32 func_L39_005B42B0(void *, void *, s32);

/* Decides whether a camera mode object may take over from the current camera for a player:
   returns 1 if so. Asks the mode's own condition first, then applies the object's activation
   rule (always over a lower priority or an ending camera, only if asked for, inside its cuboid,
   or on a matching request). */
s32 func_L39_005794E0(s32 player, S_005794E0 *candidate, P_005794E0 *current) {
    G_005794E0 *activation = &candidate->g;
    s32 answer;
    s32 cam_class;
    u8 *pvars;
    E_005794E0 *camera;

    if (candidate->g.priority == 0) {
        return 0;
    }
    if (D_L39_004B2F80[candidate->mode_row].f4 != 0) {
        answer = D_L39_004B2F80[candidate->mode_row].f4(candidate, current);
        if (answer == -1) return 0;
        if (answer == 1) return 1;
    }
    switch (activation->type) {
    case 1:
    case 2:
        if (activation->asked_for == 0) break;
    case 0:
        if (current == 0) return 1;
        if (current->ending != 0) return 1;
        if (activation->priority > current->priority) return 1;
        break;
    case 4:
        pvars = D_L39_0024B850[candidate->record_index].f1C;
        if (current != 0 && current->ending == 0 && !(activation->priority > current->priority)) break;
        if (func_L39_005B42B0(D_L39_0024DE80[player].v150.f40, *(void **)(pvars + 0xC), 0)) return 1;
        break;
    case 7:
        camera = &D_L39_0024DE80[player];
        cam_class = candidate->cam_class;
        if (cam_class != camera->f24C) break;
        if (current->ending == 0 && !(activation->priority > current->priority)) break;
        return cam_class != 3;
    }
    return 0;
}
/* localdecomp:end func_L39_005794E0 */
