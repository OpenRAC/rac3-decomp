#include "common.h"

typedef struct { char pad[0xF0]; void (*fn)(void *); } VT;
typedef struct { char pad[0x60]; VT *vt; } Obj;

/* declared by functions of L39_0068B768.c, which this file was cut from */
extern s32 D_001DC3F4_sda;

/* declared by functions of L39_0068B950.c, which this file was cut from */
extern s32 func_00381FF0(s32);

/* localdecomp:start func_L39_0068BAD8 */
/*
 * mp_profiles_screen_input: Handles one menu event for %s, which lists the player's profiles
 * (the highlighted row minus one is the profile, rows from D_001FC6B0 at 0x1F0 bytes each).
 * Returns 1 when it used the event or a long step is running. Event 7 (Cross) on a profile that
 * is not the current one, while signed in, asks (texts 0x1923 and 0x1255) and may delete it
 * (func_L39_0068CBE8), else it makes the profile current (func_L01_0048D930) and asks for
 * screen 29. Event 6 (Circle) signs in with the profile: connects (mp_profiles_connect), logs
 * in (mp_profiles_login), copies the profile name into the player record, loads the lobby data
 * and clears the lobby tables; a profile without a stored account refuses with the text 0x1EBF.
 * Event 5 (Triangle) asks whether to disconnect (text 0xF5F) and starts the disconnect, which
 * later returns to screen 24 (main page). While a sign-in is under way (+0x2BB) it waits for
 * the lobby data and, once there is a city (func_L39_006877B0 asks for one if none is stored),
 * goes on to screen 20 (the licence page) or, if the licence is signed, screen 2
 * (announcements). A running disconnect (+0x2BA) shows its message and ends after 30 s with the
 * request for screen 24.
 */
typedef struct { char pad[0x18]; s32 f18; } I_0068BAD8;
typedef struct { s32 f0; s32 n; I_0068BAD8 **arr; } L_0068BAD8;
typedef struct { u8 f0; char pad[0xC]; u8 fD; char pad2[6]; L_0068BAD8 list; } Q_0068BAD8;
typedef struct { char pad[0x28]; s32 f28; u8 f2C; } C_0068BAD8;
typedef struct { char pad[0x30]; C_0068BAD8 *f30; char pad2[0x44]; Q_0068BAD8 *f78; } G_0068BAD8;
typedef struct { char pad[0x30]; s32 *f30; char pad2[0x10]; s32 f44; char pad3[0x30]; s32 f78; } M_0068BAD8;
typedef struct { char pad[0x280]; u8 idle_disabled; char pad2[3]; s32 request; } W_0068BAD8;
typedef struct { char pad[0x5E]; char name[0x12]; s32 city_id; char pad1[0x100]; s32 f174; char pad2[0x16C]; u8 f2E4; } P_0068BAD8;
typedef struct { char pad[0x1D]; char name[0xCF]; u8 fEC; char pad2[0x103]; } E_0068BAD8;
typedef struct { s32 f0; s32 f4; u8 f8; char pad[0x1F]; } R_0068BAD8;
typedef struct {
    char pad[0x290]; s32 highlighted; char pad2[0x26]; u8 disconnecting; u8 signing_in; char net_status[0x30];
    s32 net_state; char pad3[4]; char status_text[0x40]; s32 profile_count; s32 busy;
} S_0068BAD8;

extern s32 D_001A43E0[];
extern P_0068BAD8 D_001A5CD0;
extern E_0068BAD8 D_001FC6B0[];
extern R_0068BAD8 D_001FD630[];
extern W_0068BAD8 *D_00247914;
__asm__(".extern D_00247914, 16");
extern M_0068BAD8 *D_0024D760;
__asm__(".extern D_0024D760, 16");
extern s32 D_0024D770;
__asm__(".extern D_0024D770, 16");
extern s32 D_0024D7A8;
__asm__(".extern D_0024D7A8, 16");
extern s32 D_001E205C_sda;
extern G_0068BAD8 *D_001E2050_sda;
extern W_0068BAD8 *D_001DC204_sda;
extern u8 D_001DC324_sda;

extern s32 func_L39_0068B8B0(void);
extern void func_L39_0068C918(S_0068BAD8 *);
extern s32 func_00381FF0(s32);
extern s32 func_L39_006878A0(W_0068BAD8 *, s32, s32, s32);
extern s32 func_L39_00688340(s32, s32, s32);
extern s32 func_L39_006872E8(W_0068BAD8 *, s32, s32, s32, s32, f32);
extern void func_L39_0068CBE8(S_0068BAD8 *, s32);
extern void func_L01_0048D930(s32, s32);
extern s32 func_L39_0068C210(S_0068BAD8 *);
extern s32 func_L39_0068C4E0(S_0068BAD8 *, s32);
extern void func_L39_006DF018(void);
extern void func_L39_006DF118(void);
extern s32 func_001206F4(char *, char *);
extern s32 func_L39_006D7018(s32);
extern s32 func_L39_006D8E30(G_0068BAD8 *);
extern s32 func_00198578(void);
extern char *func_001375B0(char *, char *, s32);
extern s32 func_L39_0067EB98(void);
extern void func_L39_0068B478(char *);
extern void func_L39_00689AC8(S_0068BAD8 *, char *);
extern s32 func_L39_0067EBD0(void);
extern s32 func_L39_006D6E50(s32, s32, s32, s32 *);
extern void func_L39_006D6E30(s32, s32, s32 *);
extern s32 func_L39_006877B0(W_0068BAD8 *, s32);


static __inline__ u8 swap_0068BAD8(W_0068BAD8 *w, u8 city) { u8 o = w->idle_disabled; w->idle_disabled = city; return o; }

s32 func_L39_0068BAD8(Obj *menu, s32 *event) {
    S_0068BAD8 *screen = (S_0068BAD8 *)menu;
    s32 stats[100];
    s32 new_stats[100];

    if (D_001A43E0[0x57] >= 3) goto done;
    if (D_001A43E0[0x59] >= 0) goto done;
    if (func_L39_0068B8B0() != 0) goto done;
    func_L39_0068C918(screen);
    if (screen->busy == 0 && screen->signing_in == 0) {
        s32 event_value;
        do { event_value = *event; } while (0);
        /* A profile equal to profile_count is the new-profile row. Of the popup's two choices, 1
           deletes the profile and 0 goes on to the profile editor (screen 29). */
        if (event_value == 7) {
            s32 profile = screen->highlighted - 1;
            event_value = profile == screen->profile_count;
            if (!event_value && D_001A43E0[2] == 2) {
                W_0068BAD8 *manager = D_00247914;
                s32 answer = func_L39_006878A0(manager, func_00381FF0(0x1923), func_00381FF0(0x1255), 1);
                if (answer != 0) {
                    if (answer != 1) goto done;
                    func_L39_00688340(4, 0, 0);
                    manager = D_00247914;
                    answer = func_L39_006872E8(manager, func_00381FF0(0x1255), func_00381FF0(0x1031), 0x43, 0, 0.6f);
                    if (answer == 0x40) goto done;
                    if (answer == 1) func_L39_0068CBE8(screen, profile);
                    goto done;
                }
            }
            func_L39_00688340(4, 0, 0);
            func_L01_0048D930(profile, event_value);
            D_00247914->request = 0x1D;
            goto done;
        }
        if (event_value == 6 && D_001A5CD0.f174 == 0) {
            s32 profile = screen->highlighted - 1;
            s32 offset = profile * 0x1F0;
            if (((E_0068BAD8 *)((char *)D_001FC6B0 + offset))->fEC != 0) {
                s32 i;
                func_L39_00688340(4, 0, 0);
                if (func_L39_0068C210(screen) == 0) goto done;
                if (func_L39_0068C4E0(screen, profile) == 0) goto done;
                screen->busy++;
                func_L39_006DF018();
                func_L39_006DF118();
                func_001206F4(D_001A5CD0.name, D_001FC6B0[profile].name);
                if (func_L39_006D7018(D_0024D760->f78)) screen->signing_in = 1;
                for (i = 0; i < 11; i++) {
                    D_001FD630[i].f0 = -1;
                    D_001FD630[i].f4 = 0;
                    D_001FD630[i].f8 = 0;
                }
                screen->busy--;
                D_0024D770 = 0;
                D_0024D7A8 = 0;
                D_001E205C_sda = 0;
                goto done;
            }
            func_L39_00688340(5, 0, 0);
            {
                W_0068BAD8 *manager = D_00247914;
                func_L39_006872E8(manager, func_00381FF0(0x1EBF), 0, 4, 0, 0.6f);
            }
        } else if (event_value == 5) {
            func_L39_00688340(0x17, 0, 0);
            if (D_001A5CD0.f174 == 0) {
                W_0068BAD8 *manager = D_00247914;
                s32 answer = func_L39_006872E8(manager, func_00381FF0(0xF5F), func_00381FF0(0x1031), 3, 0, 0.6f);
                if (answer == 1) {
                    s32 old_flag = swap_0068BAD8(D_00247914, answer);
                    screen->busy++;
                    if (D_001A5CD0.f2E4 == answer) func_L39_006D8E30(D_001E2050_sda);
                    func_00198578();
                    D_00247914->idle_disabled = old_flag;
                    func_001375B0(screen->net_status, screen->status_text, 0x40);
                    if (screen->net_state != 5) {
                        screen->disconnecting = answer;
                        func_L39_0067EB98();
                    } else {
                        D_001DC204_sda->request = 0x18;
                    }
                }
            } else {
                D_001DC324_sda = 1;
                return 1;
            }
            goto done;
        }
    }
    if (screen->disconnecting) {
        func_001375B0(screen->net_status, screen->status_text, 0x40);
        func_L39_0068B478(screen->status_text);
        func_L39_00689AC8(screen, screen->status_text);
        if (screen->net_state != 5) {
            if (func_L39_0067EBD0() < 30001) goto done;
        }
        screen->disconnecting = 0;
        D_00247914->request = 0x18;
        goto done;
    }
    if (screen->signing_in) {
        Q_0068BAD8 *city_query = D_001E2050_sda->f78;
        if (city_query->f0 == 0) {
            s32 city = 0;
            s32 city_ok;
            screen->signing_in = 0;
            city_ok = func_L39_006D6E50(D_0024D760->f44, *D_0024D760->f30, 0, stats);
            if (city_ok == 1) {
                L_0068BAD8 *list;
                s32 i;
                city = stats[0];
                list = city_query->fD ? &city_query->list : 0;
                city_ok = 0;
                for (i = 0; i < list->n; i++) {
                    s32 city_id = list->arr[i]->f18;
                    if ((u32)(city_id - 0x28) < 0x3C && city == city_id) {
                        city_ok = 1;
                        break;
                    }
                }
            }
            if (city == 0 || !city_ok) {
                s32 ladder;
                goto test;
                do {
                    city = func_L39_006877B0(D_001DC204_sda, 0);
                test:;
                } while ((u32)(city - 0x28) >= 0x3C);
                ladder = D_0024D760->f44;
                if (func_L39_006D6E50(ladder, *D_0024D760->f30, 0, new_stats)) {
                    new_stats[0] = city;
                    func_L39_006D6E30(ladder, 0, new_stats);
                }
            }
            if (city) {
                D_001E2050_sda->f30->f28 = city;
                D_001A5CD0.city_id = city;
                if (D_001E2050_sda->f30->f2C == 0) D_001DC204_sda->request = 0x14;
                else D_001DC204_sda->request = 2;
            }
        }
    }
    if (screen->busy != 0 || screen->signing_in != 0) {
done:
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L39_0068BAD8 */
