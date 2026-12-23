#include "common.h"
#include "names/us/levels/level_39.h"

/* NTSC-U counterpart of func_L39_00694C70 (src/levels/39_multiplayer_menu/L39_00694C70.c): 750 -> 900 */
extern void *func_0037DF98(s32);

/* localdecomp:start func_L39_00692580 */
typedef struct MpClanHeaderWidget MpClanHeaderWidget;
typedef struct {
    u8 pad0[0x1C];
    void (*set)(MpClanHeaderWidget *, s32, s32);
    u8 pad1[0xB4 - 0x20];
    void (*clear)(MpClanHeaderWidget *);
    void (*text)(MpClanHeaderWidget *, char *);
} MpClanHeaderWidgetVtbl;
struct MpClanHeaderWidget {
    u8 pad[0x60];
    MpClanHeaderWidgetVtbl *vt;
            char *str;
};
typedef struct {
    u8 pad0[0x124];
    MpClanHeaderWidget *f124;
    MpClanHeaderWidget *f128;
    MpClanHeaderWidget *f12c;
    u8 pad1[4];
    MpClanHeaderWidget *f134;
    u8 pad2[0x3CC - 0x138];
    s32 f3cc;
} MpClanHeaderScreen;
typedef struct {
    u8 pad0[0x14];
    s32 f14;
    u8 pad1[0x38 - 0x18];
    s32 *f38;
    u8 pad2[0x44 - 0x3C];
    s32 f44;
} MpClanHeaderLobby;
extern MpClanHeaderLobby *D_L39_0024D860_00692580;
extern char mp_clan_stats_pair_format_us[];
extern s32 func_00388398(void *);
extern s32 mp_clan_refresh_us(void *, s32);
extern void mp_menu_set_title(MpClanHeaderScreen *, s32 *);
extern s32 mp_clan_get_opponent(s32 *, s32 *, s32 *);
extern u8 *mp_clan_find_by_id_us(s32 *, s32, s32);
extern s32 mp_ladder_read_stats_us(s32, s32, s32, s32 *);
extern int func_00120048(char *, char *, ...);

/* Refreshes a menu panel every 900 ticks: looks up an entry with `mp_clan_get_opponent` and shows its
 * name or an error text on the panel's labels, then shows two formatted numbers or clears them. */
void mp_clan_screen_update_header_us(MpClanHeaderScreen *p)
{
    s32 *s = D_L39_0024D860_00692580->f38;
    s32 a;
    s32 b;
    s32 st[100];
    char buf[16];

    func_00388398(&p->f3cc);
    if (p->f3cc > 0) {
        return;
    }
    mp_clan_refresh_us(s, 0);
    p->f3cc = 900;
    mp_menu_set_title(p, s + 1);
    if (mp_clan_get_opponent(s, &a, &b)) {
        u8 *r = mp_clan_find_by_id_us(s, b, a);
        if (r) {
            p->f12c->vt->text(p->f12c, (char *)(r + 0x20));
            p->f134->vt->set(p->f134, 3, 0);
        } else {
            D_L39_0024D860_00692580->f14 = 0;
            p->f12c->vt->text(p->f12c, (char *)func_0037DF98(0x1328));
            p->f134->vt->set(p->f134, 2, 0);
        }
    } else {
        p->f134->vt->set(p->f134, 2, 0);
        p->f12c->vt->text(p->f12c, (char *)func_0037DF98(0x1328));
    }
    if (mp_ladder_read_stats_us(D_L39_0024D860_00692580->f44, *s, 1, st)) {
        func_00120048(buf, mp_clan_stats_pair_format_us, st[2], st[3]);
        p->f124->vt->text(p->f124, buf);
        func_00120048(buf, mp_clan_stats_pair_format_us, st[0], st[1]);
        p->f128->vt->text(p->f128, buf);
    } else {
        p->f124->vt->clear(p->f124);
        p->f128->vt->clear(p->f128);
    }
}
/* localdecomp:end func_L39_00692580 */
