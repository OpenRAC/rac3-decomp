#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
/* localdecomp:start func_L01_0030F1F8 */
#include "vu0.h"
extern s32 item_ammo_us[];
extern u8 item_weapon_rows_us[];
extern u8 weapon_table_l01_us[];
extern s32 D_L01_001DFBC0_0030F1F8;
extern s32 D_L01_001E17A8_0030F1F8;
extern s32 item_ammo_owner(s32);
extern s32 ammo_add(s32, s32);
extern void hud_message_count(s32, s32, s32, s32);
extern s32 moby_play_sound_us(s32, s32, void *);


/* Gives the pickup's rounds to its item and shows the ammo message. If any rounds fitted, it can
   switch the pickup to flying toward the hero and play the pickup sound, and it returns 1;
   otherwise, or if already flying, it returns 0. */
s32 pickup_ammo_take_us(struct Moby *m) {
    struct ClassL01_0030f1f8Vars *v;
    s32 *tbl;
    s32 a;
    s32 diff;
    f32 lim;
    s32 d;
    s32 arg;
    struct Moby *row;
    s32 r;

    v = m->pvar;
    if (m->state == 2) {
        return 0;
    }
    tbl = item_ammo_us;
    a = tbl[item_ammo_owner(v->unk_68)];
    lim = (f32)ammo_add(v->unk_68, v->rounds);
    if (a < tbl[item_ammo_owner(v->unk_68)]) {
        diff = tbl[item_ammo_owner(v->unk_68)] - a;
        if (diff == 1) {
            row = weapon_table_l01_us + item_weapon_rows_us[item_ammo_owner(v->unk_68)] * 0xF0;
            arg = (s16)row->occlusion;
        } else {
            row = weapon_table_l01_us + item_weapon_rows_us[item_ammo_owner(v->unk_68)] * 0xF0;
            arg = (s16)row->mode_flags;
        }
        hud_message_count(arg, diff, -1, 0);
        if (lim < (f32)v->rounds) {
            m->state = 2;
            m->scale = m->scale * 1.20000005f;
            qzero(v);
            v->unk_70 = 0.13333334f;
            d = D_L01_001DFBC0_0030F1F8 - D_L01_001E17A8_0030F1F8;
            if (abs_asm(d) >= 11) {
                moby_play_sound_us(0, 0, m);
                D_L01_001E17A8_0030F1F8 = D_L01_001DFBC0_0030F1F8;
            }
        }
        r = 1;
    } else {
        r = 0;
    }
    return r;
}
/* localdecomp:end func_L01_0030F1F8 */
