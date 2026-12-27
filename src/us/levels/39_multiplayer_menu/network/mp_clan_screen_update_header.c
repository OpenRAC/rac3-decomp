#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/network_types.h"

/*
 * NTSC-U version of `mp_clan_screen_update_header`. Constants changed from PAL to NTSC-U: 750 ->
 * 900.
 */
extern void *text_get_us(s32);

/* localdecomp:start func_L39_00692580 */
typedef struct MpClanHeaderWidget MpClanHeaderWidget;
typedef struct {
    u8 pad0[0x124];
    MpClanHeaderWidget *unk_124;
    MpClanHeaderWidget *unk_128;
    MpClanHeaderWidget *f12c;
    u8 pad1[4];
    MpClanHeaderWidget *unk_134;
    u8 pad2[0x3CC - 0x138];
    s32 f3cc;
} MpClanHeaderScreen;
typedef struct {
    u8 pad0[0x14];
    s32 unk_14;
    u8 pad1[0x38 - 0x18];
    s32 *unk_38;
    u8 pad2[0x44 - 0x3C];
    s32 unk_44;
} MpClanHeaderLobby;
extern MpClanHeaderLobby *D_L39_0024D860_00692580;
extern char mp_clan_stats_pair_format_us[];
extern s32 timer_tick_us(void *);
extern s32 mp_clan_refresh_us(void *, s32);
extern void mp_menu_set_title(MpClanHeaderScreen *, s32 *);
extern s32 mp_clan_get_opponent(s32 *, s32 *, s32 *);
extern u8 *mp_clan_find_by_id_us(s32 *, s32, s32);
extern s32 mp_ladder_read_stats_us(s32, s32, s32, s32 *);
extern int mp_sprintf_us(char *, char *, ...);

/* Refreshes a menu panel every 900 ticks: looks up an entry with `mp_clan_get_opponent` and shows its
 * name or an error text on the panel's labels, then shows two formatted numbers or clears them. */
void mp_clan_screen_update_header_us(MpClanHeaderScreen *p)
{
    s32 *s = D_L39_0024D860_00692580->unk_38;
    s32 a;
    s32 b;
    s32 st[100];
    char buf[16];

    timer_tick_us(&p->f3cc);
    if (p->f3cc > 0) {
        return;
    }
    mp_clan_refresh_us(s, 0);
    p->f3cc = 900;
    mp_menu_set_title(p, s + 1);
    if (mp_clan_get_opponent(s, &a, &b)) {
        u8 *r = mp_clan_find_by_id_us(s, b, a);
        if (r) {
            p->f12c->vt->text(p->f12c, (r + 0x20));
            p->unk_134->vt->set(p->unk_134, 3, 0);
        } else {
            D_L39_0024D860_00692580->unk_14 = 0;
            p->f12c->vt->text(p->f12c, text_get_us(0x1328));
            p->unk_134->vt->set(p->unk_134, 2, 0);
        }
    } else {
        p->unk_134->vt->set(p->unk_134, 2, 0);
        p->f12c->vt->text(p->f12c, text_get_us(0x1328));
    }
    if (mp_ladder_read_stats_us(D_L39_0024D860_00692580->unk_44, *s, 1, st)) {
        mp_sprintf_us(buf, mp_clan_stats_pair_format_us, st[2], st[3]);
        p->unk_124->vt->text(p->unk_124, buf);
        mp_sprintf_us(buf, mp_clan_stats_pair_format_us, st[0], st[1]);
        p->unk_128->vt->text(p->unk_128, buf);
    } else {
        p->unk_124->vt->clear(p->unk_124);
        p->unk_128->vt->clear(p->unk_128);
    }
}
/* localdecomp:end func_L39_00692580 */
