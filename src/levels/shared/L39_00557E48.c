#include "common.h"

typedef struct Obj_00559980 {
    u8 pad0[0x10];
    u8 *ptr[5];
    u8 pad1[0xE0 - 0x24];
    u8 item[5][0x10];
} Obj_00559980;

/* localdecomp:start func_L39_00557E48 */
extern u8 *D_L39_0024BF68;
__asm__(".extern D_L39_0024BF68, 16");
extern f32 func_0038CF00(void *, void *);
/* Returns the moby of class 0x166F nearest to the given moby, searching the list at
   D_L39_0024BF68, or 0 if none is within 9999. */
void *func_L39_00557E48(u8 *moby) {
    u8 *best = 0;
    u8 *other;
    f32 best_dist = 9999.0f;
    f32 dist;
    for (other = D_L39_0024BF68; other != 0; other = *(u8 **)(other + 0x28)) {
        if (*(s16 *)(other + 0xAA) == 0x166F) {
            dist = func_0038CF00(moby + 0x10, other + 0x10);
            if (dist < best_dist) {
                best_dist = dist;
                best = other;
            }
        }
    }
    return best;
}
/* localdecomp:end func_L39_00557E48 */

/* localdecomp:start func_L39_00557EF0 */
extern s32 func_L39_0066B870(s32 a0);
extern u8 *func_L39_0066B8A8(u8 *a0, s32 *a1);
typedef struct { s32 w0; } W_00557EF0;
typedef struct { u8 p0[0x90]; W_00557EF0 *w90; } E_00557EF0;
typedef struct { u8 p0[0x68]; u8 *sub; } B_00557EF0;
typedef struct { u8 p0[0x70]; s32 w70[1]; } BS_00557EF0;
typedef struct { u8 p0[0x2AC]; s32 w2AC; u8 p1[0x4C]; s32 w2FC; u8 p2[0x10]; E_00557EF0 *w310[1]; } V_00557EF0;
typedef struct { u8 p0[0x68]; V_00557EF0 *v; } M_00557EF0;
typedef struct { u8 p0[0x68]; BS_00557EF0 *s; } Best_00557EF0;
/* Rebuilds the moby's member list from the members of its group (pvars +0x2AC). Unless the
   second argument is set, also copies each member's UID into the pvars of the nearest class
   0x166F moby. */
void func_L39_00557EF0(M_00557EF0 *moby, s32 skip_record) {
    V_00557EF0 *pvars = moby->v;
    Best_00557EF0 *record;
    u8 *group;
    u8 *item;
    E_00557EF0 *member;
    s32 i;
    s32 n = 0;
    pvars->w2FC = 0;
    record = func_L39_00557E48((u8 *)moby);
    group = func_L39_0066B870(pvars->w2AC);
    for (i = 0; (item = func_L39_0066B8A8(group, &i)) != 0 && (member = *(E_00557EF0 **)(item + 0x1C)) != 0; i++) {
        pvars->w310[pvars->w2FC] = member;
        if (record != 0 && skip_record == 0) {
            record->s->w70[n++] = member->w90->w0;
        }
        pvars->w2FC++;
    }
}
/* localdecomp:end func_L39_00557EF0 */
