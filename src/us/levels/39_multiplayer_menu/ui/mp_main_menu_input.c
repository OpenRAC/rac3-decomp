#include "common.h"
#include "version.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/mp_widgets.h"
#include "structs/ui_types.h"

/* localdecomp:start func_L39_006AE328 */
typedef struct S_006B0C90_C {
#ifdef VERSION_KR
    u8 b[0x1D];
#else
    u8 b[0x21];
#endif
} S_006B0C90_C;
typedef struct S_006B0C90_G {
    u8 pad0[0x17C];
    s32 unk_17C;
    u8 unk_180;
    u8 unk_181;
    u8 pad182[0x1A2 - 0x182];
    S_006B0C90_C unk_1A2;
    u8 pad1C3[0x2C4 - 0x1A2 - sizeof(S_006B0C90_C)];
    s32 unk_2C4;
    u8 unk_2C8;
} S_006B0C90_G;
extern S_006B0C90_G mp_network_state_us;
extern S_006B0C90_C mp_master_server_address_us;
extern s32 D_001A5FC4[];
extern u8 mp_menu_transition_pending_us;
__asm__(".extern D_L39_00247B94, 16");
extern f32 mp_menu_transition_time_us;
__asm__(".extern D_L39_00247B90, 16");
extern s32 mp_pending_game_mode_us;
__asm__(".extern D_L39_00242A90, 16");
extern u8 D_001DC304_sda;
extern u8 *D_L39_00247A74_006AE328;
__asm__(".extern D_L39_00247A74_006AE328, 16");
extern void mp_menu_elements_free(void);
extern void game_mode_push_mp(int, int, int, int, int);
extern void sce_cd_read_clock_us(void *);
extern void mp_srand_us(u32);
extern void mp_entry_us(s32, s32);
extern s32 level_sound_play_now(s32, s32, s32);
extern s32 mp_menu_input(void *, s32);
void mp_menu_highlight_move(void *, s32, s32, s32, f32, f32);

typedef struct S_006B0C90_VT {
    u8 pad[0x30];
    void (*getpos)(void *, f32 *, f32 *);
    u8 pad34[0xF0 - 0x34];
    void (*unk_F0)(void *);
} S_006B0C90_VT;


/* Queue the selected play mode, profile editor or exit. Complete the transition once the fade
   finishes. Return 1 for a handled event, 0 otherwise. */
s32 mp_main_menu_input_us(struct MpMainMenuInputItem *this, s32 arg)
{
    u8 buf[8];
    f32 pos[2];
    MpMainMenuInputItemView *p;
    u8 **items;
    s32 j;
    s32 sel;
    s32 st;
    S_006B0C90_C *c;
    s32 first;
    s32 last;
    s32 flags;

    if (mp_menu_transition_pending_us) {
        if (mp_menu_transition_time_us <= 0.0f) {
            sel = this->unk_290;
            if (sel == 0) {
                D_001A5FC4[0] = 0;
                (*(S_006B0C90_VT **)&this->unk_60)->unk_F0(this);
                mp_menu_elements_free();
                game_mode_push_mp(0xB, 2, 0, 0, 0);
            } else if (sel == 1) {
                D_001A5FC4[0] = sel;
                sce_cd_read_clock_us(buf);
                mp_srand_us(((buf[1] << 24) | (buf[2] << 16) | (buf[3] << 8) | buf[5]) ^ *(volatile u32 *)0x10000800);
                ((DataView2View2View2View2 *)D_L39_00247A74_006AE328)->unk_284 = 0x15;
            } else if (sel == 2) {
                D_001A5FC4[0] = 1;
                ((DataView2View2View2View2 *)D_L39_00247A74_006AE328)->unk_284 = 0;
            } else if (sel == 3) {
                mp_entry_us(0, 0);
            } else {
                D_001DC304_sda = 0;
            }
        }
        return 1;
    }
    if (arg == 5) {
        level_sound_play_now(0x17, 0, 0);
        return 1;
    }
    if (arg == 7 KOREA_ONLY(|| arg == 6)) {
        level_sound_play_now(4, 0, 0);
        st = this->unk_290;
        if (st == 0) {
            c = &mp_network_state_us.unk_1A2;
            *c = mp_master_server_address_us;
            mp_network_state_us.unk_2C4 = BY_VERSION(0x275B, 0x275B, 0x2747);
            mp_network_state_us.unk_17C = 0;
            mp_network_state_us.unk_181 = 0;
            mp_network_state_us.unk_180 = 1;
            mp_network_state_us.unk_2C8 = 1;
            mp_pending_game_mode_us = -2;
            mp_menu_transition_pending_us = 1;
            return 1;
        }
        if (st == 1) {
            D_001DC304_sda = 1;
            return 1;
        }
        if (st == 2) {
            D_001DC304_sda = 1;
            return 1;
        }
        if (st == 3) {
            D_001DC304_sda = 1;
            return 1;
        }
    }
    if (mp_menu_input(this, arg)) {
        return 1;
    }
    sel = this->unk_290;
    if (sel == -1) {
        return 0;
    }
    items = (u8 **)(this->unk_110);
    p = *(u8 **)((u8 *)items + (sel << 2));
    (((S_006B0C90_VT *)p->unk_60))->getpos(p, &pos[0], &pos[1]);
    first = -1;
    last = -1;
    for (j = 0; j < 4; j++) {
        if (((struct MpWidget *)items[j])->state == 3) {
            if (first == -1) {
                first = j;
            }
            last = j;
        } else if (((struct MpWidget *)items[j])->state == 4) {
            if (first == -1) {
                first = j;
            }
            last = j;
        } else if (((struct MpWidget *)items[j])->state == 5) {
            if (first == -1) {
                first = j;
            }
            last = j;
        }
    }
    flags = this->unk_290 != first;
    if (this->unk_290 != last) {
        flags |= 2;
    }
    mp_menu_highlight_move(this, flags, 3, 3, pos[0], pos[1]);
    return 0;
}
/* localdecomp:end func_L39_006AE328 */
