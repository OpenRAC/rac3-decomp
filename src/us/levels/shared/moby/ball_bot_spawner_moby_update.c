#include "common.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L40_003D88A8 (src/levels/shared/L40_003D88A8.c): 418 -> 501 */
/* localdecomp:start func_L40_003D86B8 */
typedef struct {
    u8 pad0[0x18D];
    s8 f18D;
} S_003D88A8g;

typedef struct {
    u8 pad0[0x34];
    u16 f34;
    u8 pad36[0x62];
    s32 f98;
    u8 pad9C[0x64];
} S_003D88A8m;

extern S_003D88A8g *D_L40_002417C0;
__asm__(".extern D_L40_002417C0, 16");
extern u8 *D_L40_002485DC_003D86B8;
__asm__(".extern D_L40_002485DC_003D86B8, 4");
extern u8 *moby_array_base_us;
__asm__(".extern D_L40_002485DC, 16");
extern s32 ranger_debris_pieces_us;
__asm__(".extern D_L40_00242AB0, 16");
extern s32 net_time_us[];
extern s32 hand_ticks_us __attribute__((section(".data")));

extern void func_003BD360(void *);
extern f32 func_003BE7F0(void *, s32, s32, f32);
extern void func_L01_0044ED60(void *, s32, u8 *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32);
extern void func_00388440(void *, s32, s32);
extern void moby_sounds_stop_mp(void *, s32);
extern void moby_play_sound_mp(s32, s32, void *);
extern void func_L39_00619A68(void *, s32);
extern s32 net_msg_header_us(s32, void *, s32, void *, void *);
extern s32 *net_msg_alloc(void);
extern s32 func_00197588(s32);
extern s32 net_class_register(s32, void *, void *, void *);
extern s32 moby_owned_by_console_us(s32);
extern void ball_bot_spawner_net_update_us(u8 *);
extern void ball_bot_spawner_net_think_us(u8 *);
extern void ball_bot_spawner_net_create(void);
extern void ball_bot_net_update_us(void);
extern void ball_bot_net_think_us(void);
extern void ball_bot_net_create(void);

/* Multiplayer net-sync update for a moby: while setting up it registers message handlers (0x19F6,
 * 0x109A), sends its index in a message, tracks a sync state at +0x1B0, and on state 0x25 spawns
 * debris and removes it. */
void ball_bot_spawner_moby_update_us(u8 *moby) {
    u8 *pv = *(u8 **)(moby + 0x68);
    S_003D88A8m *m;

    if (*(s32 *)(pv + 0x1A0) == -1 && moby[0x20] == 0) {
        if (D_L40_002417C0->f18D == 0) {
            if (*(s32 *)(pv + 0x1D0) != -1) {
                func_003BD360(D_L40_002485DC_003D86B8 + (*(s32 *)(pv + 0x1D0) << 8));
            }
            func_003BD360(moby);
            return;
        }
        func_L39_00619A68(moby, -1);
        moby[0x20] = 0x26;
        *(s32 *)(pv + 0x1B0) = 2;
        net_class_register(0x19F6, ball_bot_spawner_net_update_us, ball_bot_spawner_net_think_us, ball_bot_spawner_net_create);
        net_class_register(0x109A, ball_bot_net_update_us, ball_bot_net_think_us, ball_bot_net_create);
        if (*(s32 *)(pv + 0x1D0) != -1) {
            func_L39_00619A68(D_L40_002485DC_003D86B8 + (*(s32 *)(pv + 0x1D0) << 8), -1);
        }
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
        *(s32 *)(moby + 0x98) = 0;
        moby_sounds_stop_mp(moby, 1);
        return;
    }
    if (*(s32 *)(pv + 0x1B0) == 0) {
        if (D_L40_002417C0->f18D == 0) {
            if (*(s32 *)(pv + 0x1D0) != -1) {
                func_003BD360(D_L40_002485DC_003D86B8 + (*(s32 *)(pv + 0x1D0) << 8));
            }
            func_003BD360(moby);
            return;
        }
        func_L39_00619A68(moby, -1);
        net_class_register(0x19F6, ball_bot_spawner_net_update_us, ball_bot_spawner_net_think_us, ball_bot_spawner_net_create);
        net_class_register(0x109A, ball_bot_net_update_us, ball_bot_net_think_us, ball_bot_net_create);
        *(s32 *)(pv + 0x1B0) = 1;
        *(f32 *)(moby + 0x18) = func_003BE7F0(moby + 0x10, 0, 0, 0.5f);
        *(s32 *)(moby + 0x98) = 0;
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
        moby[0x30] = 0xFF;
        moby_sounds_stop_mp(moby, 1);
        if (*(s32 *)(pv + 0x1D0) != -1) {
            func_L39_00619A68(D_L40_002485DC_003D86B8 + (*(s32 *)(pv + 0x1D0) << 8), -1);
            m = (S_003D88A8m *)moby_array_base_us;
            m[*(s32 *)(pv + 0x1D0)].f34 |= 0x41;
            m[*(s32 *)(pv + 0x1D0)].f34 &= 0xEFFF;
            m[*(s32 *)(pv + 0x1D0)].f98 = 0;
            moby_sounds_stop_mp((u8 *)m + (*(s32 *)(pv + 0x1D0) << 8), 1);
        }
    } else if (moby_owned_by_console_us((moby - D_L40_002485DC_003D86B8) >> 8) != 0) {
        if (*(s32 *)(pv + 0x1B0) == 1) {
            if (*(s32 *)(pv + 0x1D8) == 1 && hand_ticks_us >= 3) {
                func_003BD360(moby);
                return;
            }
            {
            u8 *msg = (u8 *)net_msg_alloc();
            u8 *q;
            s32 off;

            if (msg == 0) {
                return;
            }
            off = ((s32 (*)(s32, s32, s32, s32, void *))net_msg_header_us)(0, func_00197588(2), net_time_us[0] + 0x1F4, 0x19F6, msg);
            q = msg + off;
            *(s32 *)q = (moby - moby_array_base_us) >> 8;
            q += 4;
            *(s32 *)msg = q - msg;
            }
            *(s32 *)(pv + 0x1B0) = 2;
            net_class_register(0x19F6, ball_bot_spawner_net_update_us, ball_bot_spawner_net_think_us, ball_bot_spawner_net_create);
            net_class_register(0x109A, ball_bot_net_update_us, ball_bot_net_think_us, ball_bot_net_create);
            *(s32 *)(pv + 0x1C0) = 0;
            *(u16 *)(moby + 0x34) &= 0xFFBE;
            *(u16 *)(moby + 0x34) |= *(u16 *)(*(u8 **)(moby + 0x24) + 0x44) & 0x1000;
            *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
        }
    } else if (*(s32 *)(pv + 0x1B0) == 1) {
        if (*(s32 *)(pv + 0x1D8) == 1 && hand_ticks_us >= 3) {
            func_003BD360(moby);
            return;
        }
        net_class_register(0x19F6, ball_bot_spawner_net_update_us, ball_bot_spawner_net_think_us, ball_bot_spawner_net_create);
        net_class_register(0x109A, ball_bot_net_update_us, ball_bot_net_think_us, ball_bot_net_create);
        *(s32 *)(pv + 0x1C0) = 0;
        *(s32 *)(pv + 0x1B0) = 2;
        *(u16 *)(moby + 0x34) &= 0xFFBE;
        *(u16 *)(moby + 0x34) |= *(u16 *)(*(u8 **)(moby + 0x24) + 0x44) & 0x1000;
        *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
    }

    if (moby[0x20] == 0x25) {
        func_L01_0044ED60(moby, 0xF, (u8 *)&ranger_debris_pieces_us, 0xFF, 0xB4, 0, 0, 0x23,
                          3.0f, 7.0f, 4.0f, 7.0f, -1.0f, -1.0f, 1.0f, 1.0f, 0, 3);
        ((s32 (*)(s32, s32, u8 *))moby_play_sound_mp)(2, 0, moby);
        func_003BD360(moby);
        if (++*(s32 *)(pv + 0x1C0) >= 0x1F5) {
            *(s32 *)(pv + 0x1C0) = 0;
            moby[0x20] = 0;
            *(s32 *)(pv + 0x1B4) = 0;
            *(s32 *)(pv + 0x1B0) = 1;
            func_00388440(pv + 0x1A4, 0, 0x48);
        }
    }
    if (moby[0x20] == 0x27) {
        *(s32 *)(pv + 0x1C0) = 0;
        moby[0x20] = 0;
        *(s32 *)(pv + 0x1B4) = 0;
        *(s32 *)(pv + 0x1B0) = 1;
        func_00388440(pv + 0x1A4, 0, 0x48);
        {
        u8 *msg = (u8 *)net_msg_alloc();
        u8 *q;
        s32 off;

        if (msg == 0) {
            return;
        }
        off = ((s32 (*)(s32, s32, s32, s32, void *))net_msg_header_us)(0, func_00197588(2), net_time_us[0] + 0x1F4, 0x19F6, msg);
        q = msg + off;
        *(s32 *)q = (moby - moby_array_base_us) >> 8;
        q += 4;
        *(s32 *)msg = q - msg;
        }
        *(s32 *)(pv + 0x1B0) = 2;
        net_class_register(0x19F6, ball_bot_spawner_net_update_us, ball_bot_spawner_net_think_us, ball_bot_spawner_net_create);
        net_class_register(0x109A, ball_bot_net_update_us, ball_bot_net_think_us, ball_bot_net_create);
        *(s32 *)(pv + 0x1C0) = 0;
        *(u16 *)(moby + 0x34) &= 0xFFBE;
        *(u16 *)(moby + 0x34) |= *(u16 *)(*(u8 **)(moby + 0x24) + 0x44) & 0x1000;
        *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
    }
}
/* localdecomp:end func_L40_003D86B8 */
