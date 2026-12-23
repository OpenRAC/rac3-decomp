#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_006BBD80 (src/levels/39_multiplayer_menu/L39_006BBD80.c) */
extern u8 *mp_lobby_context_us;
void mp_menu_highlight_move(void *, s32, s32, s32, f32, f32);
void mp_menu_select_item_us(void *, s32, s32);

/* localdecomp:start func_L39_006B9268 */
/* the widgets' virtual methods, by the offset of their slot in the vtable */
typedef void (*VI_006BBD80)(void *, s32);
typedef void (*VII_006BBD80)(void *, s32, s32);
typedef void (*VS_006BBD80)(void *, char *);
typedef void (*VFF_006BBD80)(void *, f32, f32);
typedef void (*VPP_006BBD80)(void *, f32 *, f32 *);
typedef s32 (*GET_006BBD80)(void *);
typedef void (*VF_006BBD80)(void *, f32);

typedef struct CityWidget {
    u8 pad0[0x60];
    u8 *vt;
} CityWidget;

typedef struct CityScreen {
    u8 pad0[0x110];
    CityWidget *objs[12];
    u8 pad140[0x150];
    s32 state;          /* 0x290 */
    u8 pad294[0x14];
    s32 f2A8;
    char name[0x44];    /* 0x2AC */
    s32 mode;           /* 0x2F0 */
    s32 f2F4;
    s32 f2F8;
    s32 f2FC;
    s32 f300;
    s32 f304;
    s32 f308;
    s32 f30C;
    u8 pad310[0x4];
    u8 f314;
    u8 pad315[0xB];
    s32 count;          /* 0x320 */
    s32 ids[1];         /* 0x324, count entries */
    u8 pad328[0x7EDC];
    u8 f8204;
    u8 pad8205[0x7];
    s32 f820C;
    u8 *f8210[1];       /* 0x8210, one per list row */
    u8 pad8214[0x550];
    s32 f8764;
} CityScreen;

__asm__(".extern D_L39_00249564, 4");
__asm__(".extern D_L39_00249568, 4");
__asm__(".extern D_L39_00249574, 4");
__asm__(".extern D_L39_0024957C, 4");
__asm__(".extern D_L39_00249580, 4");
__asm__(".extern D_L39_00249598, 4");
__asm__(".extern D_L39_0024959C, 4");
__asm__(".extern D_L39_002495A0, 4");
extern f32 mp_city_button_arrow_offset_us;
extern f32 D_L39_00249568;
extern f32 mp_city_row_highlight_width_scale_us;
extern f32 mp_city_focus10_arrow_offset_us;
extern f32 mp_staging_skill_icon_2_x;
extern f32 mp_city_focus7_9_arrow_offset_us;
extern f32 mp_staging_arrow_column_x;
extern f32 mp_city_focus8_arrow_offset_us;
__asm__(".extern D_L39_0024D860, 16");
extern u8 *mp_lobby_context_us;
extern s32 *D_L39_00247A74_006B9268;
extern s32 D_L39_0024D258_006B9268;
extern u32 D_L39_0024D25C_006B9268[] __attribute__((section(".sdata")));
extern u8 mp_network_state_us[];
extern char mp_city_empty_text_us[];
extern char mp_city_title_format_us[];
extern char mp_city_channel_title_format_us[];
extern char mp_city_chat_line_format_us[];

extern long func_0012DCB0(void);
extern long func_00130760(long, long);
extern void func_00195500(void);
extern s32 func_00120048(char *, char *, ...);
extern void func_0011D534(void *, s32, s32);
extern s32 func_001205B0(char *, char *);
long mp_city_is_active(void *);
void mp_menu_highlight_move(void *, s32, s32, s32, f32, f32);
void mp_menu_select_item_us(void *, s32, s32);
s32 mp_city_check_membership_us(void *);
void mp_city_refresh_chat(void *);
void mp_city_refresh_players(void *);
void mp_city_refresh_games(void *);
s32 mp_channel_join_game_chat_us(void *, s32 *);
s32 mp_channel_neighbors(void *, s32, void *, void *);
void mp_city_poll_channels_us(u8 *);
void mp_menu_set_title(void *, char *);
s32 mp_channel_auto_pick_us(void *, s32, s32, s32, s32);
void mp_city_set_channel_us(s32);
void mp_city_reset_lists(void *);
s32 level_sound_play_now(s32, s32, s32);
s32 mp_menu_input(void *, s32);
void mp_menu_highlight_set(void *, s32, s32, s32, f32, f32, f32, f32, f32, f32);
void mp_player_details_select(void *, s32, s32);
u8 *mp_news_world_security_us(void *, s32, s32);
void mp_create_prepare_us(void *, s32, s32, s32, s32);
void mp_find_game_select_filters(void *, s32, s32);
s32 mp_menu_run_city_select(void *, s32);
s32 mp_menu_text_input(void *, char *, char *, s32, s32, s32, s32);
s32 mp_channel_send_chat_us(void *, char *);
void mp_chat_text_add(s32, char *);
s32 mp_city_choose_channel_us(u8 *, s32, s32, s32);
s32 mp_city_reload_channel(void);

s32 mp_city_input_us(u8 *arg0, s32 input) {
    CityScreen *self = (CityScreen *)arg0;
    char text[0x20];
    char entry[0x40];
    char msg[0x70];
    s32 err0;
    s32 slot;
    s32 err1;
    s32 slot2;
    f32 x;
    f32 y;
    f32 w;
    f32 h;
    s32 st;

    (*(VFF_006BBD80 *)(self->objs[11]->vt + 0x28))(self->objs[11], 0.885f, 0.173f);
    if (!mp_city_is_active(self)) {
        *(s32 *)((u8 *)D_L39_00247A74_006B9268 + 0x284) = 0x19;
        return 0;
    }
    if (!mp_city_check_membership_us(self)) {
        return 1;
    }
    mp_city_refresh_chat(self);
    mp_city_refresh_players(self);
    mp_city_refresh_games(self);

    if (self->mode != 0) {
        if (self->mode != 1) {
            (*(VII_006BBD80 *)(self->objs[5]->vt + 0x20))(self->objs[5], 0, 0);
            func_00120048(text, mp_city_title_format_us, *(u8 **)(mp_lobby_context_us + 0x38) + 4);
        } else {
            u8 *net = *(u8 **)(mp_lobby_context_us + 0x4C);
            (*(VII_006BBD80 *)(self->objs[5]->vt + 0x20))(self->objs[5], 3, 0);
            self->f2F8 = mp_channel_neighbors(net, self->f2A8, &self->f2FC, &self->f300);
            func_00120048(text, mp_city_channel_title_format_us, self->name, self->f2F8 + 1);
            mp_city_poll_channels_us(arg0);
        }
        (*(VS_006BBD80 *)(self->objs[0]->vt + 0x24))(self->objs[0], text);
        (*(VI_006BBD80 *)(self->objs[0]->vt + 0x40))(self->objs[0], 2);
        mp_menu_set_title(self, self->name);
    } else {
        if (mp_channel_join_game_chat_us(*(u8 **)(mp_lobby_context_us + 0x4C), &err0)) {
            *(s32 *)((u8 *)D_L39_00247A74_006B9268 + 0x284) = 0x19;
        }
        return 1;
    }

    if (self->state == 0 && self->mode == 1 && self->f314 == 0 && self->f8204 == 0) {
        slot = -1;
        (*(VII_006BBD80 *)(self->objs[1]->vt + 0x1C))(self->objs[1], self->f2FC != 0, 0);
        (*(VII_006BBD80 *)(self->objs[2]->vt + 0x1C))(self->objs[2], self->f300 != 0, 0);
        if (self->f2FC != 0 && input == 0xB) {
            u8 *a = *(u8 **)(mp_lobby_context_us + 0x4C);
            u8 *b = *(u8 **)(mp_lobby_context_us + 0x70);
            s32 ok = 1;
            s32 start;

            a[0x168] = 0;
            b[0x10] = 0;
            start = func_00130760(func_0012DCB0(), 0x24000);
            while (a[0x199] && b[0x1C] && a[0x15D]) {
                func_00195500();
                if ((s32)func_00130760(func_0012DCB0(), 0x24000) - start >= 15001) {
                    ok = 0;
                    goto end1;
                }
            }
            end1:;
            if (ok) {
                if (mp_channel_auto_pick_us(a, self->f2F4, (s32)&slot, self->f2F8, 0)) {
                    ((void (*)(void *, s32))mp_city_set_channel_us)(self, slot);
                    mp_city_reset_lists(self);
                    *(s32 *)(mp_network_state_us + 0x78) = slot;
                }
            }
            {
                s32 lim = 10000;
                u8 on = 1;
                a[0x168] = on;
                *(s32 *)(a + 0x16C) = lim;
                b[0x10] = on;
                *(s32 *)(b + 0x14) = lim;
            }
            return 1;
        }
        if (self->f300 != 0 && input == 0xC) {
            u8 *a = *(u8 **)(mp_lobby_context_us + 0x4C);
            u8 *b = *(u8 **)(mp_lobby_context_us + 0x70);
            s32 ok = 1;
            s32 start;

            a[0x168] = 0;
            b[0x10] = 0;
            start = func_00130760(func_0012DCB0(), 0x24000);
            while (a[0x199] && b[0x1C] && a[0x15D]) {
                func_00195500();
                if ((s32)func_00130760(func_0012DCB0(), 0x24000) - start >= 15001) {
                    ok = 0;
                    goto end2;
                }
            }
            end2:;
            if (ok) {
                if (mp_channel_auto_pick_us(a, self->f2F4, (s32)&slot, self->f2F8, 1)) {
                    ((void (*)(void *, s32))mp_city_set_channel_us)(self, slot);
                    mp_city_reset_lists(self);
                    *(s32 *)(mp_network_state_us + 0x78) = slot;
                }
            }
            {
                s32 lim = 10000;
                u8 on = 1;
                a[0x168] = on;
                *(s32 *)(a + 0x16C) = lim;
                b[0x10] = on;
                *(s32 *)(b + 0x14) = lim;
            }
            return 1;
        }
    } else {
        (*(VII_006BBD80 *)(self->objs[1]->vt + 0x20))(self->objs[1], 0, 0);
        (*(VII_006BBD80 *)(self->objs[2]->vt + 0x20))(self->objs[2], 0, 0);
    }

    if (input == 3 || input == 4) {
        st = self->state;
        if (st == 7) {
            if (self->mode != 2 && self->mode != 3) {
                mp_menu_select_item_us(self, 0, 0);
            } else {
                mp_menu_select_item_us(self, self->f8764, 0);
            }
        } else if (st == 9) {
            mp_menu_select_item_us(self, self->f8764, 0);
        } else if (st == 0) {
            mp_menu_select_item_us(self, 7, 0);
        } else if (st >= 4 && st <= 6) {
            self->f8764 = st;
            mp_menu_select_item_us(self, 9, 0);
        }
        level_sound_play_now(3, 0, 0);
        return 1;
    }

    if (self->state == 8) {
        if (input == 1 && (*(GET_006BBD80 *)(self->objs[8]->vt + 0x8C))(self->objs[8]) == 0) {
            return 1;
        }
        if (input == 2) {
            s32 sel = (*(GET_006BBD80 *)(self->objs[self->state]->vt + 0x8C))(self->objs[self->state]);
            if (sel == (*(GET_006BBD80 *)(self->objs[self->state]->vt + 0x78))(self->objs[self->state]) - 1) {
                return 1;
            }
        }
    }
    if (self->state == 10) {
        if (input == 1 && (*(GET_006BBD80 *)(self->objs[10]->vt + 0x8C))(self->objs[10]) == 0) {
            return 1;
        }
        if (input == 2) {
            s32 sel = (*(GET_006BBD80 *)(self->objs[self->state]->vt + 0x8C))(self->objs[self->state]);
            if (sel == (*(GET_006BBD80 *)(self->objs[self->state]->vt + 0x78))(self->objs[self->state]) - 1) {
                return 1;
            }
        }
    }

    if (input == 0xF) {
        s32 sel = (*(GET_006BBD80 *)(self->objs[3]->vt + 0x8C))(self->objs[3]);
        s32 cnt = (*(GET_006BBD80 *)(self->objs[3]->vt + 0x78))(self->objs[3]);
        s32 page = (*(GET_006BBD80 *)(self->objs[3]->vt + 0x74))(self->objs[3]);
        s32 last = cnt - 1;
        s32 t = (sel / page + 2) * page - 1;
        (*(VI_006BBD80 *)(self->objs[3]->vt + 0x88))(self->objs[3], last < t ? last : t);
        return 1;
    }
    if (input == 0xE) {
        s32 sel = (*(GET_006BBD80 *)(self->objs[3]->vt + 0x8C))(self->objs[3]);
        s32 page = (*(GET_006BBD80 *)(self->objs[3]->vt + 0x74))(self->objs[3]);
        s32 q = sel / page;
        if (q == 0) {
            return 1;
        }
        (*(VI_006BBD80 *)(self->objs[3]->vt + 0x88))(self->objs[3], (q - 1) * page);
        return 1;
    }
    if (input == 5) {
        st = self->state;
        if (st == 10) {
            level_sound_play_now(0x17, 0, 0);
            (*(VI_006BBD80 *)(self->objs[10]->vt + 0x80))(self->objs[10], 0);
            (*(VII_006BBD80 *)(self->objs[10]->vt + 0x20))(self->objs[10], 2, 0);
            mp_menu_select_item_us(self, 9, 0);
            return 1;
        }
        if (st == 8) {
            level_sound_play_now(0x17, 0, 0);
            (*(VI_006BBD80 *)(self->objs[8]->vt + 0x80))(self->objs[8], 0);
            (*(VII_006BBD80 *)(self->objs[8]->vt + 0x20))(self->objs[8], 2, 0);
            mp_menu_select_item_us(self, 7, 0);
            return 1;
        }
        if (self->mode == 2 || self->mode == 3) {
            if (*(u8 *)(*(u8 **)(mp_lobby_context_us + 0x38) + 0x34)) {
                *(s32 *)((u8 *)D_L39_00247A74_006B9268 + 0x284) = 9;
            } else {
                *(s32 *)((u8 *)D_L39_00247A74_006B9268 + 0x284) = 6;
            }
        } else {
            level_sound_play_now(0x17, 0, 0);
            if (mp_channel_join_game_chat_us(*(u8 **)(mp_lobby_context_us + 0x4C), &err1)) {
                *(s32 *)((u8 *)D_L39_00247A74_006B9268 + 0x284) = 0x19;
            }
            return 1;
        }
    }
    if (input == 7) {
        st = self->state;
        if (st == 9 && self->count > 0) {
            level_sound_play_now(4, 0, 0);
            (*(VI_006BBD80 *)(self->objs[10]->vt + 0x80))(self->objs[10], 1);
            (*(VII_006BBD80 *)(self->objs[10]->vt + 0x20))(self->objs[10], 3, 0);
            mp_menu_select_item_us(self, 10, 0);
            (*(VI_006BBD80 *)(self->objs[10]->vt + 0x84))(self->objs[10], 1);
            (*(VI_006BBD80 *)(self->objs[10]->vt + 0x88))(self->objs[10], 0);
            return 1;
        }
        if (st == 7 && self->f820C > 0) {
            level_sound_play_now(4, 0, 0);
            (*(VI_006BBD80 *)(self->objs[8]->vt + 0x80))(self->objs[8], 1);
            (*(VII_006BBD80 *)(self->objs[8]->vt + 0x20))(self->objs[8], 3, 0);
            (*(VI_006BBD80 *)(self->objs[10]->vt + 0x84))(self->objs[10], 1);
            mp_menu_select_item_us(self, 8, 0);
            (*(VI_006BBD80 *)(self->objs[8]->vt + 0x88))(self->objs[8], 0);
            return 1;
        }
    }
    if (input == 1) {
        st = self->state;
        if (st == 7) {
            level_sound_play_now(3, 0, 0);
            mp_menu_select_item_us(self, 9, 0);
            return 1;
        }
        if (st == 0) {
            level_sound_play_now(3, 0, 0);
            mp_menu_select_item_us(self, 6, 0);
            return 1;
        }
        if (st == 4) {
            level_sound_play_now(3, 0, 0);
            if (self->mode != 2 && self->mode != 3) {
                mp_menu_select_item_us(self, 0, 0);
            } else {
                mp_menu_select_item_us(self, 6, 0);
            }
            return 1;
        }
        if (st == 9) {
            level_sound_play_now(3, 0, 0);
            mp_menu_select_item_us(self, 7, 0);
            return 1;
        }
        if (st == 5) {
            level_sound_play_now(3, 0, 0);
            mp_menu_select_item_us(self, 4, 0);
            return 1;
        }
        if (st == 6) {
            level_sound_play_now(3, 0, 0);
            if (self->mode != 1) {
                mp_menu_select_item_us(self, 4, 0);
            } else {
                mp_menu_select_item_us(self, 5, 0);
            }
            return 1;
        }
    }
    if (input == 2) {
        st = self->state;
        if (st == 7) {
            level_sound_play_now(3, 0, 0);
            mp_menu_select_item_us(self, 9, 0);
            return 1;
        }
        if (st == 9) {
            level_sound_play_now(3, 0, 0);
            mp_menu_select_item_us(self, 7, 0);
            return 1;
        }
        if (st == 6) {
            level_sound_play_now(3, 0, 0);
            if (self->mode != 2 && self->mode != 3) {
                mp_menu_select_item_us(self, 0, 0);
            } else {
                mp_menu_select_item_us(self, 4, 0);
            }
            return 1;
        }
        if (st == 0) {
            level_sound_play_now(3, 0, 0);
            mp_menu_select_item_us(self, 4, 0);
            return 1;
        }
        if (st == 4) {
            level_sound_play_now(3, 0, 0);
            if (self->mode != 1) {
                mp_menu_select_item_us(self, 6, 0);
            } else {
                mp_menu_select_item_us(self, 5, 0);
            }
            return 1;
        }
        if (st == 5) {
            level_sound_play_now(3, 0, 0);
            mp_menu_select_item_us(self, 6, 0);
            return 1;
        }
    }

    if (D_L39_0024D258_006B9268 != 0) {
        s32 ok = 1;
        s32 i;

        for (i = 0; ok && i < D_L39_0024D258_006B9268; i++) {
            switch (D_L39_0024D25C_006B9268[i]) {
            case '/':
            case '\\':
            case '`':
            case '~':
                ok = 0;
                break;
            }
        }
        if (ok) {
            input = 7;
            self->state = 4;
        }
    }

    if (input == 7) {
        st = self->state;
        if (st == 3) {
            (*(VI_006BBD80 *)(self->objs[3]->vt + 0x14))(self->objs[3], 7);
        } else if (st == 10) {
            s32 sel;
            level_sound_play_now(4, 0, 0);
            sel = (*(GET_006BBD80 *)(self->objs[10]->vt + 0x8C))(self->objs[10]);
            if (sel >= 0 && sel < self->count && self->ids[sel] != -1) {
                mp_player_details_select(*(void **)((u8 *)D_L39_00247A74_006B9268 + 0xD0), self->ids[sel], 1);
                *(s32 *)((u8 *)D_L39_00247A74_006B9268 + 0x284) = 0x1B;
            }
            return 1;
        } else if (st == 8) {
            s32 sel;
            level_sound_play_now(4, 0, 0);
            sel = (*(GET_006BBD80 *)(self->objs[8]->vt + 0x8C))(self->objs[8]);
            if (sel >= 0) {
                if (self->f8210[sel] != 0) {
                    s32 id = *(s32 *)(self->f8210[sel] + 0x1C);
                    if (id >= 0) {
                        s32 who = **(s32 **)(mp_lobby_context_us + 0x4C);
                        s32 extra = 0;
                        u8 *r = mp_news_world_security_us(*(void **)(mp_lobby_context_us + 0x54), 0, id);
                        u8 *g;
                        u8 *dst;
                        s32 v;
                        if (r != 0) {
                            extra = *(s32 *)(r + 0x24);
                        }
                        v = *(s32 *)(self->f8210[sel] + 0x48);
                        g = (u8 *)D_L39_00247A74_006B9268;
                        dst = *(u8 **)(g + 0xA4);
                        *(s32 *)(dst + 0x2A8) = id;
                        *(s32 *)(dst + 0x2AC) = extra;
                        *(s32 *)(dst + 0x2B0) = who;
                        *(s32 *)(dst + 0x2B4) = v;
                        *(s32 *)(g + 0x284) = 0x10;
                    }
                }
            }
            return 1;
        } else if (st == 6) {
            void *menu;
            level_sound_play_now(4, 0, 0);
            menu = *(void **)((u8 *)D_L39_00247A74_006B9268 + 0x94);
            if (self->mode == 1) {
                mp_create_prepare_us(menu, 1, -1, -1, -1);
            } else if (self->mode == 2) {
                mp_create_prepare_us(menu, 2, -1, -1, -1);
            } else if (self->mode == 3) {
                mp_create_prepare_us(menu, 3, self->f304, self->f308, self->f30C);
            }
            *(s32 *)((u8 *)D_L39_00247A74_006B9268 + 0x284) = 0xC;
            return 1;
        } else if (st == 5) {
            void *menu;
            level_sound_play_now(4, 0, 0);
            menu = *(void **)((u8 *)D_L39_00247A74_006B9268 + 0xA0);
            if (self->mode == 1) {
                mp_find_game_select_filters(menu, 1, self->f2F4);
            } else if (self->mode == 2 || self->mode == 3) {
                mp_find_game_select_filters(menu, 2, **(s32 **)(mp_lobby_context_us + 0x38));
            }
            *(s32 *)((u8 *)D_L39_00247A74_006B9268 + 0x284) = 0xF;
            return 1;
        } else if (st == 0) {
            s32 mode;
            level_sound_play_now(4, 0, 0);
            mode = self->mode;
            if (mode == 1) {
                s32 room = mp_menu_run_city_select(D_L39_00247A74_006B9268, 1);
                if (room >= 0x28 && room < 0x64) {
                    u8 *g = mp_network_state_us;
                    if (room != *(s32 *)(g + 0x7C)) {
                        s32 ok;
                        slot2 = -1;
                        ok = mp_city_choose_channel_us(arg0, (s32)mp_city_empty_text_us, (s32)&slot2, room);
                        if (ok == 1 && ((s32 (*)(void *, s32))mp_city_reload_channel)(self, slot2) == 1) {
                            *(s32 *)(g + 0x7C) = room;
                            ((void (*)(void *, s32))mp_city_set_channel_us)(self, slot2);
                            mp_city_reset_lists(self);
                        }
                    }
                }
            }
            return 1;
        } else if (st == 4) {
            u8 *g;
            s32 ok;
            level_sound_play_now(4, 0, 0);
            g = mp_network_state_us;
            ok = 1;
            if ((f32)*(s32 *)(g + 0x2E0) > 60.0f) {
                switch (*(s32 *)(g + 0x2DC)) {
                case 2:
                case 13:
                case 35:
                    ok = 0;
                    break;
                }
            }
            if (ok) {
                s32 n = 0;
                s32 i;

                func_0011D534(entry, 0, 0x40);
                for (i = 0; i < D_L39_0024D258_006B9268; i++) {
                    u32 c = D_L39_0024D25C_006B9268[i];
                    if (c != 8 && c != 0x1B && c != 9 && c != 10 && !(c & 0x80000000)
                        && (c >= 0x20 && c <= 0x100)) {
                        entry[n++] = D_L39_0024D25C_006B9268[i];
                    }
                }
                entry[n] = 0;
                mp_menu_text_input(D_L39_00247A74_006B9268, mp_city_empty_text_us, entry, 0, 0x3E, 0, 0);
                if (func_001205B0(entry, mp_city_empty_text_us)) {
                    func_00120048(msg, mp_city_chat_line_format_us, *(u8 **)(mp_lobby_context_us + 0x30) + 4, entry);
                    if (mp_channel_send_chat_us(*(u8 **)(mp_lobby_context_us + 0x4C), entry)) {
                        mp_chat_text_add(0, msg);
                    }
                }
                return 1;
            }
        }
    }

    if (mp_menu_input(self, input) == 1) {
        return 1;
    }

    st = self->state;
    if (st == 8 || st == 10) {
        f32 k;
        s32 sel;
        s32 last;
        s32 arrow;

        (*(VPP_006BBD80 *)(self->objs[st]->vt + 0x9C))(self->objs[st], &x, &y);
        (*(VPP_006BBD80 *)(self->objs[self->state]->vt + 0xA0))(self->objs[self->state], &w, &h);
        if (self->state == 8) {
            k = mp_city_focus8_arrow_offset_us;
            y += -0.005f;
        } else {
            k = mp_city_focus10_arrow_offset_us;
            y += -0.001f;
        }
        mp_menu_highlight_set(self, 0, 3, 3, x + w * 0.5f, y, w * mp_city_row_highlight_width_scale_us, h * 0.75f, k, mp_staging_skill_icon_2_x);
        arrow = 3;
        sel = (*(GET_006BBD80 *)(self->objs[self->state]->vt + 0x8C))(self->objs[self->state]);
        last = (*(GET_006BBD80 *)(self->objs[self->state]->vt + 0x78))(self->objs[self->state]) - 1;
        if (sel == 0) {
            arrow = 2;
            if (last == 0) {
                arrow = 0;
            }
        } else if (sel == (*(GET_006BBD80 *)(self->objs[self->state]->vt + 0x78))(self->objs[self->state]) - 1) {
            arrow = 1;
        }
        mp_menu_highlight_move(self, arrow, 3, 3, x + w * 0.5f + 0.001f, y);
    } else if (st == 7 || st == 9) {
        (*(VPP_006BBD80 *)(self->objs[st]->vt + 0x30))(self->objs[st], &x, &y);
        (*(VPP_006BBD80 *)(self->objs[self->state]->vt + 0x34))(self->objs[self->state], &w, &h);
        mp_menu_highlight_set(self, 0, 3, 3, x, y, w, h, mp_city_focus7_9_arrow_offset_us, mp_staging_arrow_column_x);
        mp_menu_highlight_move(self, 0, 1, 3, x + -0.005f, y);
    } else {
        s32 arrow;
        switch (st) {
        case 4:
            arrow = 2;
            break;
        case 5:
            arrow = 3;
            break;
        case 6:
            arrow = 1;
            break;
        default:
            arrow = 0;
            break;
        }
        (*(VPP_006BBD80 *)(self->objs[st]->vt + 0x30))(self->objs[st], &x, &y);
        (*(VPP_006BBD80 *)(self->objs[self->state]->vt + 0x34))(self->objs[self->state], &w, &h);
        mp_menu_highlight_set(self, 0, 3, 3, x, y, w, h * 1.15f, mp_city_button_arrow_offset_us, D_L39_00249568);
        mp_menu_highlight_move(self, arrow, 3, 3, x, y);
    }
    (*(VFF_006BBD80 *)(self->objs[3]->vt + 0x28))(self->objs[3], 0.31f, 0.44f);
    (*(VFF_006BBD80 *)(self->objs[3]->vt + 0x38))(self->objs[3], 0.4f, 0.44f);
    (*(VF_006BBD80 *)(self->objs[3]->vt + 0x94))(self->objs[3], 1.0f);
    (*(VF_006BBD80 *)(self->objs[3]->vt + 0x90))(self->objs[3], 0.045f);
    (*(VF_006BBD80 *)(self->objs[8]->vt + 0xE4))(self->objs[8], 0.23f);
    return 0;
}
/* localdecomp:end func_L39_006B9268 */
