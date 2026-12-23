#include "common.h"

/* localdecomp:start func_L40_00420BC8 */
typedef struct { u8 pad[0x128]; s32 w128; u8 pad12C[0x168 - 0x12C]; u8 b168; } G_00420BC8;

extern G_00420BC8 D_001A5CD0;
__asm__(".extern D_L40_00241640_00420BC8, 16");
extern s8 *D_L40_00241640_00420BC8;
__asm__(".extern D_L40_0024845C, 16");
extern u8 *D_L40_0024845C;
extern s16 *D_L40_0028EA20[];
extern s32 D_L40_00248498;
extern void func_003C2880(u8 *a0);
extern void func_L39_0061C1E0(u8 *, s32);
extern void func_L39_005F2FF8(void *, s32);
extern s32 func_L40_0053D8C8(s32, s32, s32, s32);
extern void func_L40_00421C08();
extern void func_L40_00421550();
extern u8 *func_L40_00421148(s32, s32, u8 *);
extern void func_L40_003F47B0();
extern void func_L40_003F3C60();
extern u8 *func_L40_003F4638();
extern f32 func_003C3D30(void *, s32, s32, f32);
extern u8 *func_L39_0066C2B8(void);
extern s32 func_00197498(s32);
extern s32 func_L39_0066C280(s32, s32, s32, s32, u8 *);
extern void func_0038CB78(void *, s32, s32);

/* droid_spawner_update: update of the Shock Droid spawner moby: when its network state (pVar +0x2A0) is 0 it removes itself if the match setting D_L40_00241640 +0x18D is off, otherwise it makes its guber, registers the spawner and droid classes
 * (net_class_register 0x1A91 and 0x1A1B), puts the mobys it links (the table D_L40_0028EA20) into the autoaim table, and, on the host, sends its create message. State 0x25 waits 0x1A2 frames then
 * resets the spawner; state 0x27 re-sends the create message at once.
 * @param moby the spawner */
void func_L40_00420BC8(u8 *moby) {
    u8 *pvar = *(u8 **)(moby + 0x68);
    s16 *group_entry;
    u8 *linked_moby;
    u8 *msg;
    u8 *write_ptr;
    s32 st;

    if (*(s32 *)(pvar + 0x290) == -1 && moby[0x20] == 0) {
        if (D_L40_00241640_00420BC8[0x18D] == 0) {
            func_003C2880(moby);
            return;
        }
        func_L39_0061C1E0(moby, -1);
        moby[0x20] = 0x26;
        *(s32 *)(pvar + 0x2A0) = 2;
        *(s32 *)(moby + 0x98) = 0;
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
        func_L39_005F2FF8(moby, 1);
        func_L40_0053D8C8(0x1A91, (s32)func_L40_00421C08, (s32)func_L40_00421550, (s32)func_L40_00421148);
        func_L40_0053D8C8(0x1A1B, (s32)func_L40_003F47B0, (s32)func_L40_003F3C60, (s32)func_L40_003F4638);
        *(s32 *)(pvar + 0x2AC) = -1;
        group_entry = D_L40_0028EA20[*(s32 *)(pvar + 0x464)];
        while ((*(s32 *)(pvar + 0x464) & 0xFF) != 0xFF && *(s32 *)(pvar + 0x464) <= D_L40_00248498 && group_entry != 0
               && (group_entry[-1] >= 0 || group_entry == D_L40_0028EA20[*(s32 *)(pvar + 0x464)])) {
            linked_moby = D_L40_0024845C + ((*group_entry & 0x7FFF) << 8);
            if (linked_moby == 0) {
                break;
            }
            func_L39_0061C1E0(linked_moby, -1);
            group_entry++;
        }
        return;
    }
    if (*(s32 *)(pvar + 0x2A0) == 0) {
        if (D_L40_00241640_00420BC8[0x18D] == 0) {
            func_003C2880(moby);
            return;
        }
        *(s32 *)(pvar + 0x2AC) = -1;
        func_L39_0061C1E0(moby, -1);
        *(s32 *)(pvar + 0x2A0) = 1;
        moby[0x30] = 0xFF;
        func_L40_0053D8C8(0x1A91, (s32)func_L40_00421C08, (s32)func_L40_00421550, (s32)func_L40_00421148);
        func_L40_0053D8C8(0x1A1B, (s32)func_L40_003F47B0, (s32)func_L40_003F3C60, (s32)func_L40_003F4638);
        *(f32 *)(moby + 0x18) = func_003C3D30(moby + 0x10, 0, 0, 0.5f) + 0.6f;
        group_entry = D_L40_0028EA20[*(s32 *)(pvar + 0x464)];
        while ((*(s32 *)(pvar + 0x464) & 0xFF) != 0xFF && *(s32 *)(pvar + 0x464) <= D_L40_00248498 && group_entry != 0
               && (group_entry[-1] >= 0 || group_entry == D_L40_0028EA20[*(s32 *)(pvar + 0x464)])) {
            linked_moby = D_L40_0024845C + ((*group_entry & 0x7FFF) << 8);
            if (linked_moby == 0) {
                break;
            }
            func_L39_0061C1E0(linked_moby, -1);
            group_entry++;
        }
    } else if (D_001A5CD0.b168 != 0) {
        if (*(s32 *)(pvar + 0x2A0) == 1) {
            msg = func_L39_0066C2B8();
            if (msg == 0) {
                return;
            }
            write_ptr = msg + func_L39_0066C280(0, func_00197498(2), D_001A5CD0.w128 + 500, 0x1A91, msg);
            *(s32 *)write_ptr = (moby - D_L40_0024845C) >> 8;
            write_ptr += 4;
            *(s32 *)msg = write_ptr - msg;
            *(s32 *)(pvar + 0x2A0) = 2;
            func_L40_0053D8C8(0x1A91, (s32)func_L40_00421C08, (s32)func_L40_00421550, (s32)func_L40_00421148);
            func_L40_0053D8C8(0x1A1B, (s32)func_L40_003F47B0, (s32)func_L40_003F3C60, (s32)func_L40_003F4638);
            *(s32 *)(pvar + 0x2B0) = 0;
            *(u16 *)(moby + 0x34) &= 0xFFBE;
            *(u16 *)(moby + 0x34) |= *(u16 *)(*(u8 **)(moby + 0x24) + 0x44) & 0x1000;
            *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
        }
    } else if (*(s32 *)(pvar + 0x2A0) == 1) {
        func_L40_0053D8C8(0x1A91, (s32)func_L40_00421C08, (s32)func_L40_00421550, (s32)func_L40_00421148);
        func_L40_0053D8C8(0x1A1B, (s32)func_L40_003F47B0, (s32)func_L40_003F3C60, (s32)func_L40_003F4638);
        *(s32 *)(pvar + 0x2B0) = 0;
        *(s32 *)(pvar + 0x2A0) = 2;
        *(u16 *)(moby + 0x34) &= 0xFFBE;
        *(u16 *)(moby + 0x34) |= *(u16 *)(*(u8 **)(moby + 0x24) + 0x44) & 0x1000;
        *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
    }
    if (moby[0x20] == 0x25) {
        func_003C2880(moby);
        if (++*(s32 *)(pvar + 0x2B0) >= 0x1A2) {
            *(s32 *)(pvar + 0x2B0) = 0;
            moby[0x20] = 0;
            *(s32 *)(pvar + 0x2A4) = 0;
            *(s32 *)(pvar + 0x2A0) = 1;
            func_0038CB78(pvar + 0x294, 0, 0x1D8);
        }
    }
    if (moby[0x20] == 0x27) {
        *(s32 *)(pvar + 0x2B0) = 0;
        moby[0x20] = 0;
        *(s32 *)(pvar + 0x2A4) = 0;
        *(s32 *)(pvar + 0x2A0) = 1;
        func_0038CB78(pvar + 0x294, 0, 0x1D8);
        msg = func_L39_0066C2B8();
        if (msg == 0) {
            return;
        }
        write_ptr = msg + func_L39_0066C280(0, func_00197498(2), D_001A5CD0.w128 + 500, 0x1A91, msg);
        *(s32 *)write_ptr = (moby - D_L40_0024845C) >> 8;
        write_ptr += 4;
        *(s32 *)msg = write_ptr - msg;
        *(s32 *)(pvar + 0x2A0) = 2;
        func_L40_0053D8C8(0x1A91, (s32)func_L40_00421C08, (s32)func_L40_00421550, (s32)func_L40_00421148);
        func_L40_0053D8C8(0x1A1B, (s32)func_L40_003F47B0, (s32)func_L40_003F3C60, (s32)func_L40_003F4638);
        *(s32 *)(pvar + 0x2B0) = 0;
        *(u16 *)(moby + 0x34) &= 0xFFBE;
        *(u16 *)(moby + 0x34) |= *(u16 *)(*(u8 **)(moby + 0x24) + 0x44) & 0x1000;
        *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
    }
}
/* localdecomp:end func_L40_00420BC8 */

/* localdecomp:start func_L40_00421148 */
typedef struct { u8 pad[0x30]; u8 x30; u8 x31; u16 x32; u16 x34; } S_00421148;
extern s32 func_L40_0053F2D8(u8 *msg);
extern u8 *func_L40_0053F570(s32 cls, s32 uid, s32 sender, s32 a3, s32 index);
extern void func_0038CB78(void *, s32, s32);
extern void func_003C7C38(u8 *m);
extern void func_L01_0045BD78(void *, f32, f32, f32, f32);
extern s32 *D_L40_00241120;

/* droid_spawner_net_create: the Shock Droid spawner class's (0x1A91) network create callback: attaches the moby, clears its state from +0x294 (0x1D8 bytes, keeping the target, team and path words) and sets walker limits, health 1.3 and a spawn count of at least 100.
 * @return the moby, or 0 */
u8 *func_L40_00421148(s32 unused0, s32 unused1, u8 *create_msg) {
    s32 index = *(s32 *)(create_msg + 0x18);
    u8 *moby;
    u8 *pvar;
    s32 *uid_words = (s32 *)(create_msg + 8);
    s32 spawn_count;
    f32 max_health;
    s32 w2c0;
    f32 f2b8;
    s32 group_index;
    s32 w468;
    s32 path_index;

    moby = func_L40_0053F570(0x1A91, uid_words[1], *(s32 *)(create_msg + 4), func_L40_0053F2D8(create_msg), index);
    if (moby != 0) {
        ((S_00421148 *)moby)->x30 = 0x7F;
        ((S_00421148 *)moby)->x34 |= 0x20;
        ((S_00421148 *)moby)->x32 = 0x7F;
        pvar = *(u8 **)(moby + 0x68);
        if (*D_L40_00241120 >= 2) {
            *(u8 *)(moby + 0x62) = 1;
        }
        *(s32 *)(pvar + 0x2B0) = 0;
        *(u8 *)(moby + 0x20) = 0;
        *(s32 *)(pvar + 0x2A4) = 0;
        spawn_count = *(s32 *)(pvar + 0x44C);
        if (spawn_count < 100) {
            spawn_count = 100;
        }
        max_health = *(f32 *)(pvar + 0x2B4);
        w2c0 = *(s32 *)(pvar + 0x2C0);
        f2b8 = *(f32 *)(pvar + 0x2B8);
        group_index = *(s32 *)(pvar + 0x464);
        w468 = *(s32 *)(pvar + 0x468);
        path_index = *(s32 *)(pvar + 0x454);
        func_0038CB78(pvar + 0x294, 0, 0x1D8);
        *(f32 *)(pvar + 0x2B4) = max_health;
        *(s32 *)(pvar + 0x2C0) = w2c0;
        *(f32 *)(pvar + 0x2B8) = f2b8;
        *(s32 *)(pvar + 0x468) = w468;
        *(s32 *)(pvar + 0x464) = group_index;
        *(s32 *)(pvar + 0x454) = path_index;
        *(s32 *)(pvar + 0x2A0) = 2;
        func_003C7C38(moby);
        func_L01_0045BD78(moby, 0.0012f, 0.060000002f, 0.0025132743f, 0.12566371f);
        *(f32 *)(pvar + 0x1B0) = 1.3f;
        *(f32 *)(pvar + 0x1AC) = 2.5f;
        *(f32 *)(pvar + 0x1A8) = 1.0f;
        *(s32 *)(pvar + 0x44C) = spawn_count;
        *(f32 *)(pvar + 0x30) = *(f32 *)(pvar + 0x2B4);
        *(s16 *)(pvar + 0x34) = *(f32 *)(pvar + 0x2B4);
    }
    return moby;
}
/* localdecomp:end func_L40_00421148 */
