#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/ui_types.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/globals_network.h"
#include "structs/globals_ui.h"
#include "structs/hero.h"
#include "structs/mp_match.h"

extern struct MpMatchSettings *D_001D5F30_sda_006C0F90;
extern s32 mp_sprintf_us(u8 *, u8 *, ...);
extern s32 text_get_us(s32);

/* localdecomp:start func_L39_006C0F90 */
__asm__(".extern D_L39_0024D860, 16");
__asm__(".extern D_L39_002496C0, 16");
__asm__(".extern D_L39_002496A0, 16");

typedef struct StagingWidgetMethods16 {
    u8 pad0[0x24];
    void (*fn24)(void *, void *);
    u8 pad28[0xDC - 0x28];
    void (*fnDC)(void *, s32);
} StagingWidgetMethods16;

typedef struct StagingWidget17 {
    u8 pad0[0x60];
    StagingWidgetMethods16 *vt;
} StagingWidget17;


extern struct MpMenuNoticeHandlerD001E1FD0Sda *D_001E1FD0_sda;
extern struct MpLobbyContext *mp_lobby_context_us;
extern u8 mp_staging_notice_number_format_us[];
extern u8 mp_staging_empty_text_us[];
extern u8 D_001A5F0E[];
extern struct MpRecentPlayers mp_recent_players_us_l39[];

extern s32 net_get_world_id_us(void);
extern struct MpStagingRefreshListing *func_L39_006D1BF8_006C0F90(void *, s32);
extern void *mp_game_settings_create(void *object);
extern void mp_game_settings_unpack(void *, void *);
extern s32 mp_game_settings_get(s32 *a0, s32 a1);
extern void mp_game_settings_dispose(void *object, s32 flags);
extern void mp_menu_row_bars_set(void *, s32, s32, u32, f32, f32, f32, f32);
extern s32 mp_strlen_us(u8 *);
extern void text_from_utf8_n(u8 *, u8 *, s32);
extern void fast_mem_zero_us(void *, s32);
extern u8 *mp_strncpy_us(void *, void *, s32);
extern void mp_player_lookup_send_private_us(void *, s32, u8 *, s32);

/* Fills a multiplayer menu page from a game-settings record: reads about 30 option values into the
 * object's fields, sets its title text from a table of ten strings by mode, and updates the text
 * lines through the object's vtable. */
void mp_staging_refresh_match_us(struct MpStagingRefreshScreen *obj) {
    s32 buf[0x1E0 / 4];
    struct MpStagingRefreshListing *e;
    u8 *q;
    void *s;
    s32 mode;
    s32 i;
    void *h;

    if ((obj->unk_2B5 || ((u8 *)obj)[0x2B4]) && D_001D5F30_sda_006C0F90 != 0) {
        h = D_001E1FD0_sda->unk_3C;
        e = func_L39_006D1BF8_006C0F90(h, net_get_world_id_us());
        if (e != 0 && e->unk_18 == 0) {
            mp_game_settings_create(buf);
            mp_game_settings_unpack(buf, e);
            obj->unk_2B5 = 0;
            mp_menu_row_bars_set(obj, 1, mp_game_settings_get(buf, 1), 0x332299DE, 0.5f, 0.48677778f, 0.045777798f, 0.805f);
            obj->unk_2CC = mp_game_settings_get(buf, 0xC);
            obj->unk_2D0 = mp_game_settings_get(buf, 3);
            obj->unk_2D4 = mp_game_settings_get(buf, 0xF) * 5;
            obj->state = mp_game_settings_get(buf, 0x11);
            obj->unk_2E4 = mp_game_settings_get(buf, 0x13) == 0;
            obj->unk_2E5 = mp_game_settings_get(buf, 0x14) == 1;
            obj->unk_2E8 = mp_game_settings_get(buf, 0x15) * 5;
            obj->unk_2EC = mp_game_settings_get(buf, 0x17);
            obj->unk_2F0 = mp_game_settings_get(buf, 0x18);
            obj->unk_302 = mp_game_settings_get(buf, 0x19) == 1;
            obj->unk_300 = mp_game_settings_get(buf, 0x1A) == 1;
            obj->unk_301 = mp_game_settings_get(buf, 0x1B) == 1;
            obj->unk_303 = mp_game_settings_get(buf, 0x1C) == 1;
            obj->unk_2F4 = mp_game_settings_get(buf, 0x16) == 1;
            obj->unk_2D8 = mp_game_settings_get(buf, 4) == 0;
            obj->unk_2D9 = mp_game_settings_get(buf, 5) == 0;
            obj->unk_2DA = mp_game_settings_get(buf, 6) == 0;
            obj->unk_2DB = mp_game_settings_get(buf, 7) == 0;
            obj->unk_2DC = mp_game_settings_get(buf, 8) == 0;
            obj->unk_2DD = mp_game_settings_get(buf, 9) == 0;
            obj->unk_2DE = mp_game_settings_get(buf, 0xA) == 0;
            obj->unk_2DF = mp_game_settings_get(buf, 0xB) == 0;
            obj->unk_2F8 = mp_game_settings_get(buf, 1);
            mode = mp_game_settings_get(buf, 0x10);
            {
                void *names[10] = {
                    (void *)text_get_us(0xBB1), (void *)text_get_us(0xBB2), (void *)text_get_us(0xDA),
                    (void *)text_get_us(0xBB4), (void *)text_get_us(0xD8), (void *)text_get_us(0xD4),
                    (void *)text_get_us(0x18C4), (void *)text_get_us(0x18C5), (void *)text_get_us(0x18C6),
                    (void *)text_get_us(0x18C7),
                };
                ((struct StagingWidget17 *)obj->unk_114)->vt->fn24(obj->unk_114, names[(mode - 1) % 10]);
                {
                    u8 text[0x20];

                    s = (void *)text_get_us(0x1328);
                    switch (obj->state) {
                    case 0:
                        s = (void *)text_get_us(0x1024);
                        break;
                    case 1:
                        s = (void *)text_get_us(0x10E2);
                        break;
                    case 2:
                        if (D_001D5F30_sda_006C0F90->options.team_play) {
                            s = (void *)text_get_us(0x162A);
                        } else {
                            s = (void *)text_get_us(0x1026);
                        }
                        break;
                    }
                    ((struct StagingWidget17 *)obj->unk_118)->vt->fn24(obj->unk_118, s);
                    e->unk_146 = 0;
                    q = &(&e->unk_1C[280])[mp_strlen_us(&e->unk_1C[280]) - 1];
                    while ((u8 *)&e->unk_1C[280] < q && *q == ' ') {
                        q--;
                    }
                    q[1] = 0;
                    text_from_utf8_n(text, &e->unk_1C[280], mp_strlen_us(&e->unk_1C[280]));
                    ((struct StagingWidget17 *)obj->unk_110)->vt->fn24(obj->unk_110, text);
                    fast_mem_zero_us(D_001A5F0E, 0x40);
                    mp_strncpy_us(D_001A5F0E, &e->unk_1C[280], 0x11);
                    /* KEPT: the name is at 0xBE of the network state and this word at 0x604. The code reaches
                       the word from the name, so it was one struct. */
                    *(s32 *)(D_001A5F0E + 0x546) = e->unk_180;
                    ((struct StagingWidget17 *)obj->unk_128)->vt->fnDC(obj->unk_128, mode + 0x24);
                    if (obj->unk_2B4) {
                        s32 me = net_get_world_id_us();
                        s32 other = e->unk_188;
                        u8 tmp[0x50];

                        for (i = 0; i < 11; i++) {
                            if (mp_recent_players_us_l39[i].unk_04 == 1) {
                                tmp[0] = 'N';
                                mp_sprintf_us(tmp + 1, mp_staging_notice_number_format_us, me);
                                mp_sprintf_us(tmp + 9, mp_staging_notice_number_format_us, other);
                                mp_player_lookup_send_private_us(mp_lobby_context_us->accounts, mp_recent_players_us_l39[i].id, tmp, 1);
                            }
                        }
                        obj->unk_2B4 = 0;
                    }
                }
            }
            mp_game_settings_dispose(buf, 2);
        } else {
            ((struct StagingWidget17 *)obj->unk_110)->vt->fn24(obj->unk_110, mp_staging_empty_text_us);
        }
    }
}
/* localdecomp:end func_L39_006C0F90 */
