#include "common.h"

/* localdecomp:start func_L41_003EDA60 */
extern s32 func_L40_0053F2D8(u8 *msg);
extern u8 *func_L40_0053F570(s32 cls, s32 uid, s32 sender, s32 a3, s32 index);
extern void func_0038CB78(void *dst, s32 val, s32 size);
extern void func_L40_003ED980(u8 *m, s32 a1);
extern f32 func_003C3D30(void *pos, s32 a1, s32 a2, f32 f);
extern void func_L40_0053DAE8(s32 a0, s32 team);
extern s32 func_L39_005B4398(s32 n);
extern void func_003C7C38(u8 *m);
extern s32 *D_00241120;
__asm__(".extern D_00241120, 16");
/* what D_L41_003575AC points to: a table of s32 at +0x88 */
typedef struct {
    s32 pad[0x22];
    s32 x[1];
} T_003EDA60;
extern T_003EDA60 *D_L41_003575AC[];

/* squad_bot_net_create: Create callback of the squad bot class 0x109D (registered with net_class_register by the group maps): takes or spawns the moby the message names, clears its pVar (0x3E0 bytes), sets team colour, position, pointer table, leader flag (0x539 from the message), team and the follow data, adds it to the target registry and hides it unless it is the leader.
 * @param a0 the new guber's UID.
 * @param a1 not used.
 * @param msg the create message.
 * @return the squad bot moby, or 0.
 */
u8 *func_L41_003EDA60(s32 uid, s32 a1, u8 *msg) {
    s32 *hdr = (s32 *)(msg + 8);
    s32 *body = (s32 *)(msg + 0x28);
    f32 *start = (f32 *)(msg + 0x18);
    u8 *moby;
    u8 *pvar;
    u8 *cls;

    moby = func_L40_0053F570(0x109D, hdr[1], *(s32 *)(msg + 4), func_L40_0053F2D8(msg), body[6]);
    if (moby != 0) {
        *(u16 *)(moby + 0x34) |= 0x20;
        func_0038CB78(*(u8 **)(moby + 0x68), 0, 0x3E0);
        func_L40_003ED980(moby, -1);
        if (*D_00241120 >= 2) {
            *(u8 *)(moby + 0x62) = 1;
        }
        *(f32 *)(moby + 0x10) = start[0];
        *(f32 *)(moby + 0x14) = start[1];
        *(f32 *)(moby + 0x18) = start[2];
        *(f32 *)(moby + 0x1C) = start[3];
        *(f32 *)(moby + 0x18) = func_003C3D30(moby + 0x10, 0, 0, 0.5f);
        pvar = *(u8 **)(moby + 0x68);
        *(s32 *)(pvar + 0x2A8) = body[0];
        *(s32 *)(pvar + 0x2AC) = body[1];
        *(u8 **)(pvar + 0x1C) = pvar + 0x70;
        *(u8 **)(pvar + 0xC) = pvar + 0x220;
        *(u8 **)(pvar + 0x0) = pvar + 0x30;
        *(u8 **)(pvar + 0x10) = pvar + 0x160;
        *(s32 *)(pvar + 0x264) = body[2];
        *(u8 *)(pvar + 0x33D) = *(u8 *)(body + 3);
        *(s32 *)(pvar + 0x2C0) = body[4];
        if (*(u8 *)(pvar + 0x33D) == 1) {
            *(s32 *)(pvar + 0x2B8) = body[5];
            *(s32 *)(pvar + 0x30C) = 0;
            *(s32 *)(pvar + 0x280) = 0;
            func_L40_003ED980(moby, *(s32 *)(pvar + 0x2C0));
        } else {
            if (*(s32 *)(pvar + 0x2A8) != -1) {
                *(s32 *)(pvar + 0x2C0) = D_L41_003575AC[0]->x[*(s32 *)(pvar + 0x2A8)];
            }
            *(s32 *)(pvar + 0x2B8) = -1;
            *(u8 *)(pvar + 0x33D) = 1;
            *(s32 *)(pvar + 0x2C4) = body[5];
            func_L40_003ED980(moby, *(s32 *)(pvar + 0x2C0));
        }
        if (*(s32 *)(pvar + 0x2A8) != -1) {
            *(s32 *)(pvar + 0x2C0) = D_L41_003575AC[0]->x[*(s32 *)(pvar + 0x2A8)];
        }
        if (*(s32 *)(pvar + 0x2C0) != -1) {
            func_L40_0053DAE8(uid, *(s32 *)(pvar + 0x2C0));
        }
        if (func_L39_005B4398(4000) > 3000) {
            *(u16 *)(moby + 0x34) |= 0x8000;
        }
        if (*(s32 *)(pvar + 0x264) != 0x539) {
            cls = *(u8 **)(moby + 0x24);
            *(u16 *)(moby + 0x34) &= ~0x41;
            *(u16 *)(moby + 0x34) |= *(u16 *)(cls + 0x44) & 0x1000;
            *(s32 *)(moby + 0x98) = *(s32 *)(cls + 0x10);
        }
        func_003C7C38(moby);
    }
    return moby;
}
/* localdecomp:end func_L41_003EDA60 */
