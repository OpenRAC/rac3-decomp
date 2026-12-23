#include "common.h"

/* declared by functions of L40_003D88A8.c, which this file was cut from */
extern void func_0038CB78(void *, s32, s32);

/* localdecomp:start func_L40_003D8E88 */
typedef struct {
    u8 pad0[0x20];
    u8 f20;
    u8 pad21[0xF];
    u8 f30;
    u8 pad31;
    u16 f32;
    u16 f34;
    u8 pad36[0x2C];
    u8 f62;
    u8 pad63[5];
    u8 *f68;
} M_003D8E88;
__asm__(".extern D_L40_00241120, 16");
extern s32 *D_L40_00241120;
extern s32 func_L40_0053F2D8(u8 *msg);
extern M_003D8E88 *func_L40_0053F570(s32 cls, s32 uid, s32 sender, s32 a3, s32 index);
extern void func_003C7C38(void *m);
extern void func_0038CB78(void *, s32, s32);

/* ball_bot_spawner_net_create: the Ball Bot spawner class's (0x19F6) network create callback: attaches the moby (moby_guber_attach with the message's index), then sets it up,
 * keeping the pVar's +0x1C4/+0x1C8/+0x1CC/+0x1D0 values across a clear of +0x1A4.. (0x48 bytes) and a minimum of 0xFA in +0x1CC.
 * @param create_msg the create message
 * @return the moby, or 0 */
M_003D8E88 *func_L40_003D8E88(s32 unused0, s32 unused1, u8 *create_msg) {
    M_003D8E88 *moby;
    u8 *pvar;
    f32 saved_health, saved_range;
    s32 saved_spawn_delay, s17;

    s32 index = *(s32 *)(create_msg + 0x18);
    s32 *h = (s32 *)(create_msg + 8);
    moby = func_L40_0053F570(0x19F6, h[1], *(s32 *)(create_msg + 4), func_L40_0053F2D8(create_msg), index);
    if (moby != 0) {
        moby->f30 = 0x7F;
        moby->f32 = 0x7F;
        moby->f34 |= 0x20;
        pvar = moby->f68;
        if (*D_L40_00241120 >= 2) {
            moby->f62 = 1;
        }
        *(s32 *)(pvar + 0x1C0) = 0;
        moby->f20 = 0;
        *(s32 *)(pvar + 0x1B4) = 0;
        saved_health = *(f32 *)(pvar + 0x1C4);
        saved_spawn_delay = *(s32 *)(pvar + 0x1CC);
        saved_range = *(f32 *)(pvar + 0x1C8);
        s17 = *(s32 *)(pvar + 0x1D0);
        func_0038CB78(pvar + 0x1A4, 0, 0x48);
        *(s32 *)(pvar + 0x1D0) = s17;
        *(s32 *)(pvar + 0x1B0) = 2;
        *(f32 *)(pvar + 0x1C8) = saved_range;
        *(f32 *)(pvar + 0x1C4) = saved_health;
        *(f32 *)(pvar + 0x30) = saved_health;
        *(s32 *)(pvar + 0x1CC) = (saved_spawn_delay > 0xF9) ? saved_spawn_delay : 0xFA;
        *(s16 *)(pvar + 0x34) = (s32)saved_health;
        func_003C7C38(moby);
    }
    return moby;
}
/* localdecomp:end func_L40_003D8E88 */
