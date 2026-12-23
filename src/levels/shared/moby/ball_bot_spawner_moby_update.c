#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/moby/ball_bot_spawner_moby_update.h"

/* localdecomp:start func_L40_003D88A8 */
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

extern S_003D88A8g *net_game_settings;
__asm__(".extern D_00241640, 16");
extern u8 *moby_array_003D88A8;
__asm__(".extern D_L40_0024845C_003D88A8, 4");
extern u8 *moby_array;
__asm__(".extern D_L40_0024845C, 16");
extern s32 ranger_debris_pieces;
__asm__(".extern D_L40_00242930, 16");
extern s32 net_time[];
extern s32 D_001A5E00 __attribute__((section(".data")));

extern void moby_remove(void *);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern void func_L01_00451FE0(void *, s32, u8 *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32);
extern void fill_words(void *, s32, s32);
extern void moby_sounds_stop_mp(void *, s32);
extern void moby_play_sound_mp(s32, s32, void *);
extern void func_L39_0061C1E0(void *, s32);
extern s32 net_msg_header(s32, void *, s32, void *, void *);
extern s32 *net_msg_alloc(void);
extern s32 net_next_object_id(s32);
extern s32 net_class_register(s32, void *, void *, void *);
extern s32 moby_owned_by_console(s32);
extern void ball_bot_spawner_net_update(u8 *);
extern void ball_bot_spawner_net_think(u8 *);
extern void ball_bot_spawner_net_create(void);
extern void ball_bot_net_update(void);
extern void ball_bot_net_think(void);
extern void ball_bot_net_create(void);

/* ball_bot_spawner_moby_update: Moby update of the Ball Bot spawner (class 0x19F6).
 * pVar +0x1B0 is the boot state: 0 new, 1 create message due, 2 running. The function registers the spawner and Ball Bot classes (0x19F6 and
 * 0x109A) with net_class_register, sends the create message through the net message queue and shows the destroyed state.
 * State 0x25 is destroyed: debris and a sound, then a respawn counter (pVar +0x1C0) that resets the spawner after 0x1A2 frames.
 * State 0x26 is the shut-down state used when the game is not online (`net_game_settings` +0x18D is 0).
 * @param moby the spawner moby.
 */
void ball_bot_spawner_moby_update(u8 *moby) {
    u8 *pvar = *(u8 **)(moby + 0x68);
    S_003D88A8m *unit;

    if (*(s32 *)(pvar + 0x1A0) == -1 && moby[0x20] == 0) {
        if (net_game_settings->f18D == 0) {
            if (*(s32 *)(pvar + 0x1D0) != -1) {
                moby_remove(moby_array_003D88A8 + (*(s32 *)(pvar + 0x1D0) << 8));
            }
            moby_remove(moby);
            return;
        }
        func_L39_0061C1E0(moby, -1);
        moby[0x20] = 0x26;
        *(s32 *)(pvar + 0x1B0) = 2;
        net_class_register(0x19F6, ball_bot_spawner_net_update, ball_bot_spawner_net_think, ball_bot_spawner_net_create);
        net_class_register(0x109A, ball_bot_net_update, ball_bot_net_think, ball_bot_net_create);
        if (*(s32 *)(pvar + 0x1D0) != -1) {
            func_L39_0061C1E0(moby_array_003D88A8 + (*(s32 *)(pvar + 0x1D0) << 8), -1);
        }
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
        *(s32 *)(moby + 0x98) = 0;
        moby_sounds_stop_mp(moby, 1);
        return;
    }
    if (*(s32 *)(pvar + 0x1B0) == 0) {
        if (net_game_settings->f18D == 0) {
            if (*(s32 *)(pvar + 0x1D0) != -1) {
                moby_remove(moby_array_003D88A8 + (*(s32 *)(pvar + 0x1D0) << 8));
            }
            moby_remove(moby);
            return;
        }
        func_L39_0061C1E0(moby, -1);
        net_class_register(0x19F6, ball_bot_spawner_net_update, ball_bot_spawner_net_think, ball_bot_spawner_net_create);
        net_class_register(0x109A, ball_bot_net_update, ball_bot_net_think, ball_bot_net_create);
        *(s32 *)(pvar + 0x1B0) = 1;
        *(f32 *)(moby + 0x18) = raycast_down_height_front(moby + 0x10, 0, 0, 0.5f);
        *(s32 *)(moby + 0x98) = 0;
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
        moby[0x30] = 0xFF;
        moby_sounds_stop_mp(moby, 1);
        if (*(s32 *)(pvar + 0x1D0) != -1) {
            func_L39_0061C1E0(moby_array_003D88A8 + (*(s32 *)(pvar + 0x1D0) << 8), -1);
            unit = (S_003D88A8m *)moby_array;
            unit[*(s32 *)(pvar + 0x1D0)].f34 |= 0x41;
            unit[*(s32 *)(pvar + 0x1D0)].f34 &= 0xEFFF;
            unit[*(s32 *)(pvar + 0x1D0)].f98 = 0;
            moby_sounds_stop_mp((u8 *)unit + (*(s32 *)(pvar + 0x1D0) << 8), 1);
        }
    } else if (moby_owned_by_console((moby - moby_array_003D88A8) >> 8) != 0) {
        if (*(s32 *)(pvar + 0x1B0) == 1) {
            if (*(s32 *)(pvar + 0x1D8) == 1 && D_001A5E00 >= 3) {
                moby_remove(moby);
                return;
            }
            {
            u8 *msg = (u8 *)net_msg_alloc();
            u8 *q;
            s32 off;

            if (msg == 0) {
                return;
            }
            off = ((s32 (*)(s32, s32, s32, s32, void *))net_msg_header)(0, net_next_object_id(2), net_time[0] + 0x1F4, 0x19F6, msg);
            q = msg + off;
            *(s32 *)q = (moby - moby_array) >> 8;
            q += 4;
            *(s32 *)msg = q - msg;
            }
            *(s32 *)(pvar + 0x1B0) = 2;
            net_class_register(0x19F6, ball_bot_spawner_net_update, ball_bot_spawner_net_think, ball_bot_spawner_net_create);
            net_class_register(0x109A, ball_bot_net_update, ball_bot_net_think, ball_bot_net_create);
            *(s32 *)(pvar + 0x1C0) = 0;
            *(u16 *)(moby + 0x34) &= 0xFFBE;
            *(u16 *)(moby + 0x34) |= *(u16 *)(*(u8 **)(moby + 0x24) + 0x44) & 0x1000;
            *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
        }
    } else if (*(s32 *)(pvar + 0x1B0) == 1) {
        if (*(s32 *)(pvar + 0x1D8) == 1 && D_001A5E00 >= 3) {
            moby_remove(moby);
            return;
        }
        net_class_register(0x19F6, ball_bot_spawner_net_update, ball_bot_spawner_net_think, ball_bot_spawner_net_create);
        net_class_register(0x109A, ball_bot_net_update, ball_bot_net_think, ball_bot_net_create);
        *(s32 *)(pvar + 0x1C0) = 0;
        *(s32 *)(pvar + 0x1B0) = 2;
        *(u16 *)(moby + 0x34) &= 0xFFBE;
        *(u16 *)(moby + 0x34) |= *(u16 *)(*(u8 **)(moby + 0x24) + 0x44) & 0x1000;
        *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
    }

    if (moby[0x20] == 0x25) {
        func_L01_00451FE0(moby, 0xF, (u8 *)&ranger_debris_pieces, 0xFF, 0xB4, 0, 0, 0x23,
                          3.0f, 7.0f, 4.0f, 7.0f, -1.0f, -1.0f, 1.0f, 1.0f, 0, 3);
        ((s32 (*)(s32, s32, u8 *))moby_play_sound_mp)(2, 0, moby);
        moby_remove(moby);
        if (++*(s32 *)(pvar + 0x1C0) >= 0x1A2) {
            *(s32 *)(pvar + 0x1C0) = 0;
            moby[0x20] = 0;
            *(s32 *)(pvar + 0x1B4) = 0;
            *(s32 *)(pvar + 0x1B0) = 1;
            fill_words(pvar + 0x1A4, 0, 0x48);
        }
    }
    if (moby[0x20] == 0x27) {
        *(s32 *)(pvar + 0x1C0) = 0;
        moby[0x20] = 0;
        *(s32 *)(pvar + 0x1B4) = 0;
        *(s32 *)(pvar + 0x1B0) = 1;
        fill_words(pvar + 0x1A4, 0, 0x48);
        {
        u8 *msg = (u8 *)net_msg_alloc();
        u8 *q;
        s32 off;

        if (msg == 0) {
            return;
        }
        off = ((s32 (*)(s32, s32, s32, s32, void *))net_msg_header)(0, net_next_object_id(2), net_time[0] + 0x1F4, 0x19F6, msg);
        q = msg + off;
        *(s32 *)q = (moby - moby_array) >> 8;
        q += 4;
        *(s32 *)msg = q - msg;
        }
        *(s32 *)(pvar + 0x1B0) = 2;
        net_class_register(0x19F6, ball_bot_spawner_net_update, ball_bot_spawner_net_think, ball_bot_spawner_net_create);
        net_class_register(0x109A, ball_bot_net_update, ball_bot_net_think, ball_bot_net_create);
        *(s32 *)(pvar + 0x1C0) = 0;
        *(u16 *)(moby + 0x34) &= 0xFFBE;
        *(u16 *)(moby + 0x34) |= *(u16 *)(*(u8 **)(moby + 0x24) + 0x44) & 0x1000;
        *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
    }
}
/* localdecomp:end func_L40_003D88A8 */
