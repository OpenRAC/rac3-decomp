#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_ui.h"
#include "structs/globals_network.h"
#include "structs/ui_types.h"

/*
 * NTSC-U version of `mp_profiles_screen_input`: the state-7 "yes" path gains the clan/team dialogs
 * (0x1925/0x1031 by `mp_network_state_us`.f174, 0xF62/0x1946, 0x1255/0x1947), the f2BA path drops
 * func_L39_0068B478.
 */


/* declared by functions of L39_0068B768.c, which this file was cut from */

/* declared by functions of L39_0068B950.c, which this file was cut from */
extern s32 text_get_us(s32);

/* localdecomp:start func_L39_00688ED8 */
typedef struct {
    /* 0x00 */ u8 pending;
    /* 0x01 */ char pad[0xC];
    /* 0x0D */ u8 available;
    /* 0x0E */ char pad2[6];
    /* 0x14 */ MpCityList list;
} MpCityQuery;
typedef struct {
    /* 0x00 */ char pad[0x30];
    /* 0x30 */ MpLobbyPlayerView *unk_30;
    /* 0x34 */ char pad2[0x44];
    /* 0x78 */ MpCityQuery *unk_78;
} MpLobbyDataView;
typedef struct {
    /* 0x000 */ char pad[0x290];
    /* 0x290 */ s32 highlighted;
    /* 0x294 */ char pad2[0x26];
    /* 0x2BA */ u8 disconnecting;
    /* 0x2BB */ u8 signing_in;
    /* 0x2BC */ char net_status[0x30];
    /* 0x2EC */ s32 net_state;
    /* 0x2F0 */ char pad3[4];
    /* 0x2F4 */ char status_text[0x40];
    /* 0x334 */ s32 profile_count;
    /* 0x338 */ s32 timer;
} MpProfilesInputScreen;

extern s32 mp_memcard_block_us[];
extern struct MpNetworkState mp_network_state_us;
extern struct MpPlayerProfiles mp_player_profiles_us[];
extern struct MpRecentPlayers mp_recent_players_us[];
extern struct MpMenuManager *mp_menu_manager_l39_us;
__asm__(".extern D_U_00247A74, 16");
extern struct MpLobbyServices *mp_lobby_services_us;
__asm__(".extern D_U_0024D860, 16");
extern s32 D_U_0024D870;
__asm__(".extern D_U_0024D870, 16");
extern s32 D_U_0024D8A8;
__asm__(".extern D_U_0024D8A8, 16");
extern s32 D_001E1FDC_sda;
extern MpLobbyDataView *D_001E1FD0_sda;
extern struct MpMenuManager *D_001DC1E4_sda;
extern u8 D_001DC304_sda;

extern s32 mp_profiles_check_card_dialog(void);
extern void mp_profiles_screen_refresh(MpProfilesInputScreen *);
extern s32 mp_menu_two_choice_popup(struct MpMenuManager *, s32, s32, s32);
extern s32 level_sound_play_now(s32, s32, s32);
extern s32 mp_menu_message_box(struct MpMenuManager *, s32, s32, s32, s32, f32);
extern void mp_profiles_delete(MpProfilesInputScreen *, s32);
extern void mission_screen_set_mode(s32, s32);
extern s32 mp_profiles_connect_us(MpProfilesInputScreen *);
extern s32 mp_profiles_login_us(MpProfilesInputScreen *, s32);
extern void mp_skill_load_local_us(void);
extern void mp_skill_refresh_membership(void);
extern s32 mp_strcpy_us(char *, char *);
extern s32 mp_cities_request_us(s32);
extern s32 mp_lobby_stop_us(MpLobbyDataView *);
extern s32 net_stop_session_us(void);
extern char *ez_net_ctl_get_status_us(char *, char *, s32);
extern s32 mp_net_timer_start_us(void);
extern void mp_menu_status_line_set_us(MpProfilesInputScreen *, char *);
extern s32 mp_net_timer_elapsed(void);
extern s32 mp_ladder_read_stats_us(s32, s32, s32, s32 *);
extern void mp_ladder_write_stats_us(s32, s32, s32 *);
extern s32 mp_menu_run_city_select(struct MpMenuManager *, s32);
extern s32 mp_menu_entry_command_us(MpProfilesInputScreen *, s32);
extern void mp_close_session_with_message_us(MpProfilesInputScreen *);
extern MpCityEntry *mp_player_lookup_account_by_name(s32, char *);


static __inline__ s32 has_0068BAD8(s32 idx) {
    MpCityEntry *e = mp_player_lookup_account_by_name(mp_lobby_services_us->unk_48, ((s8 *)&mp_player_profiles_us[idx].name));
    s32 v = 0;
    if (e != 0) v = e->city_id >= 0;
    return v;
}

static __inline__ u8 swap_0068BAD8(struct MpMenuManager *w, u8 v) { u8 o = w->idle_disabled; w->idle_disabled = v; return o; }

/* Input of the profile screen: picks, makes, changes or deletes a profile, or connects with it.
   */
s32 mp_profiles_screen_input_us(MpProfilesLeaveWithConfirmView *a, s32 *state) {
    MpProfilesInputScreen *p = (MpProfilesInputScreen *)a;
    s32 buf[100];
    s32 buf2[100];

    /* FAKEMATCH: state tied to $16 through an empty asm ("0" operand), so state takes $s0 and &`mp_memcard_block_us` $s1 as on
     * NTSC-U (PAL's do { s = *state; } while (0) does the same but adds a loop-alignment nop here). */
    state = ({ register s32 *b __asm__("$16"); __asm__("" : "=r"(b) : "0"(state)); b; });
    if (mp_memcard_block_us[0x57] >= 3) goto done;
    if (mp_memcard_block_us[0x59] >= 0) goto done;
    if (mp_profiles_check_card_dialog() != 0) goto done;
    mp_profiles_screen_refresh(p);
    if (p->timer == 0 && p->signing_in == 0) {
        s32 s;
        s = *state;
        if (s == 7) {
            s32 idx = p->highlighted - 1;
            s = idx == p->profile_count;
            if (!s && mp_memcard_block_us[2] == 2) {
                s32 cancel;
                s32 ok;
                struct MpMenuManager *m = mp_menu_manager_l39_us;
                s32 r = mp_menu_two_choice_popup(m, text_get_us(0x1923), text_get_us(0x1255), 1);
                if (r != 0) {
                    if (r != 1) goto done;
                    level_sound_play_now(4, 0, 0);
                    m = D_001DC1E4_sda;
                    if (mp_network_state_us.game_type != 0) {
                        r = mp_menu_message_box(m, text_get_us(0x1255), text_get_us(0x1925), 0x43, 0, 0.6f);
                    } else {
                        r = mp_menu_message_box(m, text_get_us(0x1255), text_get_us(0x1031), 0x43, 0, 0.6f);
                    }
                    cancel = 0x40;
                    if (r == cancel) goto done;
                    if (r != 1) goto done;
                    if (mp_network_state_us.game_type != 0) goto last;
                    if (mp_profiles_connect_us(p) == 0) goto done;
                    ok = (u8)has_0068BAD8(idx);
                    if (ok != r) goto fail;
                    {
                        struct MpMenuManager *m2;
                        s32 t = text_get_us(0x1946);
                        m2 = mp_menu_manager_l39_us;
                        {
                            f32 k = 0.6f;
                            register s32 v __asm__("$2") = func_00381FF0(0xF62);
                            /* FAKEMATCH: asm body: this call's argument setup, so mov.s $f12 comes before the jal and
                             * move $t0, $zero sits in its delay slot as on NTSC-U (sched put them the other way round). */
                            __asm__(".set noreorder\n\tmove $4, %1\n\tmove $5, $2\n\tmove $6, %2\n\taddiu $7, $0, 0x43\n\t"
                                             "mov.s $f12, %3\n\tjal %4\n\tmove $8, $0\n\t.set reorder"
                                             : "+r"(v) : "r"(m2), "r"(t), "f"(k), "i"(mp_menu_message_box)
                                             : "$3","$4","$5","$6","$7","$8","$9","$10","$11","$12","$13","$14","$15","$24","$25","$f0","$f1","$f2","$f3","$f4","$f5","$f6","$f7","$f8","$f9","$f10","$f11","$f12","$f13","$f14","$f15","$f16","$f17","$f18","$f19","memory");
                            r = v;
                        }
                    }
                    if (r == cancel) goto fail;
                    if (r != ok) goto fail;
                    if (mp_menu_entry_command_us(p, idx) != 0) goto fail;
                    {
                        struct MpMenuManager *m3;
                        s32 t = text_get_us(0x1947);
                        m3 = mp_menu_manager_l39_us;
                        if (mp_menu_message_box(m3, text_get_us(0x1255), t, 3, 0, 0.6f) != 2) goto fail;
                    }
                    mp_close_session_with_message_us(p);
                done:
                    return 1;
                fail:
                    mp_close_session_with_message_us(p);
                last:
                    mp_profiles_delete(p, idx);
                    goto done;
                }
            }
            level_sound_play_now(4, 0, 0);
            mission_screen_set_mode(idx, s);
            mp_menu_manager_l39_us->goto_id = 0x1D;
            goto done;
        }
        if (s == 6 && mp_network_state_us.game_type == 0) {
            s32 idx = p->highlighted - 1;
            s32 off = idx * 0x1F0;
            if (((struct MpPlayerProfiles *)((char *)mp_player_profiles_us + off))->active != 0) {
                s32 i;
                level_sound_play_now(4, 0, 0);
                if (mp_profiles_connect_us(p) == 0) goto done;
                if (mp_profiles_login_us(p, idx) == 0) goto done;
                p->timer++;
                mp_skill_load_local_us();
                mp_skill_refresh_membership();
                mp_strcpy_us(mp_network_state_us.name, ((s8 *)&mp_player_profiles_us[idx].name));
                if (mp_cities_request_us(mp_lobby_services_us->service)) p->signing_in = 1;
                for (i = 0; i < 11; i++) {
                    mp_recent_players_us[i].id = -1;
                    mp_recent_players_us[i].unk_04 = 0;
                    mp_recent_players_us[i].name = 0;
                }
                p->timer--;
                D_U_0024D870 = 0;
                D_U_0024D8A8 = 0;
                D_001E1FDC_sda = 0;
                goto done;
            }
            level_sound_play_now(5, 0, 0);
            {
                struct MpMenuManager *m = mp_menu_manager_l39_us;
                mp_menu_message_box(m, text_get_us(0x1EBF), 0, 4, 0, 0.6f);
            }
        } else if (s == 5) {
            level_sound_play_now(0x17, 0, 0);
            if (mp_network_state_us.game_type == 0) {
                struct MpMenuManager *m = mp_menu_manager_l39_us;
                s32 r = mp_menu_message_box(m, text_get_us(0xF5F), text_get_us(0x1031), 3, 0, 0.6f);
                if (r == 1) {
                    s32 old = swap_0068BAD8(mp_menu_manager_l39_us, r);
                    p->timer++;
                    if (mp_network_state_us.active == r) mp_lobby_stop_us(D_001E1FD0_sda);
                    net_stop_session_us();
                    mp_menu_manager_l39_us->idle_disabled = old;
                    ez_net_ctl_get_status_us(p->net_status, p->status_text, 0x40);
                    if (p->net_state != 5) {
                        p->disconnecting = r;
                        mp_net_timer_start_us();
                    } else {
                        D_001DC1E4_sda->goto_id = 0x18;
                    }
                }
            } else {
                D_001DC304_sda = 1;
                return 1;
            }
            goto done;
        }
    }
    if (p->disconnecting) {
        ez_net_ctl_get_status_us(p->net_status, p->status_text, 0x40);
        mp_menu_status_line_set_us(p, p->status_text);
        if (p->net_state != 5) {
            if (mp_net_timer_elapsed() < 30001) goto done;
        }
        p->disconnecting = 0;
        mp_menu_manager_l39_us->goto_id = 0x18;
        goto done;
    }
    if (p->signing_in) {
        MpCityQuery *q = D_001E1FD0_sda->unk_78;
        if (q->pending == 0) {
            s32 v = 0;
            s32 found;
            p->signing_in = 0;
            found = mp_ladder_read_stats_us(mp_lobby_services_us->ladder, *mp_lobby_services_us->unk_30, 0, buf);
            if (found == 1) {
                MpCityList *l;
                s32 i;
                v = buf[0];
                l = q->available ? &q->list : 0;
                found = 0;
                for (i = 0; i < l->n; i++) {
                    s32 x = l->arr[i]->city_id;
                    if ((u32)(x - 0x28) < 0x3C && v == x) {
                        found = 1;
                        break;
                    }
                }
            }
            if (v == 0 || !found) {
                s32 h;
                goto test;
                do {
                    v = mp_menu_run_city_select(D_001DC1E4_sda, 0);
                test:;
                } while ((u32)(v - 0x28) >= 0x3C);
                h = mp_lobby_services_us->ladder;
                if (mp_ladder_read_stats_us(h, *mp_lobby_services_us->unk_30, 0, buf2)) {
                    buf2[0] = v;
                    mp_ladder_write_stats_us(h, 0, buf2);
                }
            }
            if (v) {
                D_001E1FD0_sda->unk_30->city = v;
                mp_network_state_us.city_id = v;
                if (D_001E1FD0_sda->unk_30->unk_2C == 0) D_001DC1E4_sda->goto_id = 0x14;
                else D_001DC1E4_sda->goto_id = 2;
            }
        }
    }
    if (p->timer != 0 || p->signing_in != 0) goto done;
    return 0;
}
/* localdecomp:end func_L39_00688ED8 */
