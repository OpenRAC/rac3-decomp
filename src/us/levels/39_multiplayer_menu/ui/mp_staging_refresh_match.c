#include "common.h"
#include "names/us/levels/level_39.h"

/* NTSC-U counterpart of func_L39_006C3AA8 (src/levels/39_multiplayer_menu/L39_006C20B0.c) */
typedef struct {
    char pad0[0xE0];
    s16 hE0[8];
    s16 hF0[1];
} StagingClientsData;
extern StagingClientsData *D_001D5F30_sda_006C0F90;
extern s32 func_00120048(u8 *, u8 *, ...);
extern s32 func_0037DF98(s32);

/* localdecomp:start func_L39_006C0F90 */
/* best: 112 diff with --mode N --as ps2as (file flags: ~320 diff, float consts come from $gp
 * literals instead of lui/ori/mtc1, so this function wants ps2as / other flags).
 * Frame layout, names-array copy, switch, vtable calls now match. Still differs:
 * e lives in $s3 not $s4; trim loop: retail keeps a second copy of e->name ($s3) and puts
 * (e->name < q) into $s0; the `mp_recent_players_us_l39` loop (retail walks &f0 and loads 4($s0)).
 */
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

typedef struct StagingData {
    u8 pad0[0x134];
    u8 name[0x13];
} StagingData;

typedef struct StagingAccountIdData {
    s32 f0;
    s32 f4;
    u8 pad8[0x20];
} StagingAccountIdData;

extern u8 *D_001E1FD0_sda;
extern u8 *mp_lobby_context_us;
extern u8 mp_staging_notice_number_format_us[];
extern u8 mp_staging_empty_text_us[];
extern u8 D_001A5F0E[];
extern StagingAccountIdData mp_recent_players_us_l39[];

extern s32 func_0019B708(void);
extern u8 *func_L39_006D1BF8_006C0F90(void *, s32);
extern void *mp_game_settings_create(void *object);
extern void mp_game_settings_unpack(void *, void *);
extern s32 mp_game_settings_get(s32 *a0, s32 a1);
extern void mp_game_settings_dispose(void *object, s32 flags);
extern void mp_menu_row_bars_set(void *, s32, s32, u32, f32, f32, f32, f32);
extern s32 func_00120884(u8 *);
extern void text_from_utf8_n(u8 *, u8 *, s32);
extern void func_00388490(void *, s32);
extern u8 *func_00120D28(void *, void *, s32);
extern s32 func_00120048(u8 *, u8 *, ...);
extern void mp_player_lookup_send_private_us(void *, s32, u8 *, s32);

/* Fills a multiplayer menu page from a game-settings record: reads about 30 option values into the
 * object's fields, sets its title text from a table of ten strings by mode, and updates the text
 * lines through the object's vtable. */
void mp_staging_refresh_match_us(u8 *obj) {
    s32 buf[0x1E0 / 4];
    u8 *e;
    u8 *q;
    void *s;
    s32 mode;
    s32 i;
    void *h;

    if ((obj[0x2B5] || obj[0x2B4]) && D_001D5F30_sda_006C0F90 != 0) {
        h = *(void **)(D_001E1FD0_sda + 0x3C);
        e = func_L39_006D1BF8_006C0F90(h, func_0019B708());
        if (e != 0 && *(s32 *)(e + 0x18) == 0) {
            mp_game_settings_create(buf);
            mp_game_settings_unpack(buf, e);
            obj[0x2B5] = 0;
            mp_menu_row_bars_set(obj, 1, mp_game_settings_get(buf, 1), 0x332299DE, 0.5f, 0.48677778f, 0.045777798f, 0.805f);
            *(s32 *)(obj + 0x2CC) = mp_game_settings_get(buf, 0xC);
            *(s32 *)(obj + 0x2D0) = mp_game_settings_get(buf, 3);
            *(s32 *)(obj + 0x2D4) = mp_game_settings_get(buf, 0xF) * 5;
            *(s32 *)(obj + 0x2E0) = mp_game_settings_get(buf, 0x11);
            obj[0x2E4] = mp_game_settings_get(buf, 0x13) == 0;
            obj[0x2E5] = mp_game_settings_get(buf, 0x14) == 1;
            *(s32 *)(obj + 0x2E8) = mp_game_settings_get(buf, 0x15) * 5;
            *(s32 *)(obj + 0x2EC) = mp_game_settings_get(buf, 0x17);
            *(s32 *)(obj + 0x2F0) = mp_game_settings_get(buf, 0x18);
            obj[0x302] = mp_game_settings_get(buf, 0x19) == 1;
            obj[0x300] = mp_game_settings_get(buf, 0x1A) == 1;
            obj[0x301] = mp_game_settings_get(buf, 0x1B) == 1;
            obj[0x303] = mp_game_settings_get(buf, 0x1C) == 1;
            obj[0x2F4] = mp_game_settings_get(buf, 0x16) == 1;
            obj[0x2D8] = mp_game_settings_get(buf, 4) == 0;
            obj[0x2D9] = mp_game_settings_get(buf, 5) == 0;
            obj[0x2DA] = mp_game_settings_get(buf, 6) == 0;
            obj[0x2DB] = mp_game_settings_get(buf, 7) == 0;
            obj[0x2DC] = mp_game_settings_get(buf, 8) == 0;
            obj[0x2DD] = mp_game_settings_get(buf, 9) == 0;
            obj[0x2DE] = mp_game_settings_get(buf, 0xA) == 0;
            obj[0x2DF] = mp_game_settings_get(buf, 0xB) == 0;
            *(s32 *)(obj + 0x2F8) = mp_game_settings_get(buf, 1);
            mode = mp_game_settings_get(buf, 0x10);
            {
                void *names[10] = {
                    (void *)func_0037DF98(0xBB1), (void *)func_0037DF98(0xBB2), (void *)func_0037DF98(0xDA),
                    (void *)func_0037DF98(0xBB4), (void *)func_0037DF98(0xD8), (void *)func_0037DF98(0xD4),
                    (void *)func_0037DF98(0x18C4), (void *)func_0037DF98(0x18C5), (void *)func_0037DF98(0x18C6),
                    (void *)func_0037DF98(0x18C7),
                };
                (*(StagingWidget17 **)(obj + 0x114))->vt->fn24(*(StagingWidget17 **)(obj + 0x114), names[(mode - 1) % 10]);
                {
                    u8 text[0x20];

                    s = (void *)func_0037DF98(0x1328);
                    switch (*(s32 *)(obj + 0x2E0)) {
                    case 0:
                        s = (void *)func_0037DF98(0x1024);
                        break;
                    case 1:
                        s = (void *)func_0037DF98(0x10E2);
                        break;
                    case 2:
                        if (((s8 *)D_001D5F30_sda_006C0F90)[0x19D]) {
                            s = (void *)func_0037DF98(0x162A);
                        } else {
                            s = (void *)func_0037DF98(0x1026);
                        }
                        break;
                    }
                    (*(StagingWidget17 **)(obj + 0x118))->vt->fn24(*(StagingWidget17 **)(obj + 0x118), s);
                    e[0x146] = 0;
                    q = &((StagingData *)e)->name[func_00120884(((StagingData *)e)->name) - 1];
                    while (((StagingData *)e)->name < q && *q == ' ') {
                        q--;
                    }
                    q[1] = 0;
                    text_from_utf8_n(text, ((StagingData *)e)->name, func_00120884(((StagingData *)e)->name));
                    (*(StagingWidget17 **)(obj + 0x110))->vt->fn24(*(StagingWidget17 **)(obj + 0x110), text);
                    func_00388490(D_001A5F0E, 0x40);
                    func_00120D28(D_001A5F0E, ((StagingData *)e)->name, 0x11);
                    *(s32 *)(D_001A5F0E + 0x546) = *(s32 *)(e + 0x180);
                    (*(StagingWidget17 **)(obj + 0x128))->vt->fnDC(*(StagingWidget17 **)(obj + 0x128), mode + 0x24);
                    if (obj[0x2B4]) {
                        s32 me = func_0019B708();
                        s32 other = *(s32 *)(e + 0x188);
                        u8 tmp[0x50];

                        for (i = 0; i < 11; i++) {
                            if (mp_recent_players_us_l39[i].f4 == 1) {
                                tmp[0] = 'N';
                                func_00120048(tmp + 1, mp_staging_notice_number_format_us, me);
                                func_00120048(tmp + 9, mp_staging_notice_number_format_us, other);
                                mp_player_lookup_send_private_us(*(void **)(mp_lobby_context_us + 0x48), mp_recent_players_us_l39[i].f0, tmp, 1);
                            }
                        }
                        obj[0x2B4] = 0;
                    }
                }
            }
            mp_game_settings_dispose(buf, 2);
        } else {
            (*(StagingWidget17 **)(obj + 0x110))->vt->fn24(*(StagingWidget17 **)(obj + 0x110), mp_staging_empty_text_us);
        }
    }
}
/* localdecomp:end func_L39_006C0F90 */
