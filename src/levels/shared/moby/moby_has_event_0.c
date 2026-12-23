#include "common.h"

/* localdecomp:start func_L39_0053D7E0 */
/* Returns 1 if moby is a moby of class 0xCBE with a nonzero word at pvars +0x40. */
s32 func_L39_0053D7E0(s32 moby) {
    s32 r = 0;
    if (*(s16 *)(moby + 170) == 3262) {
        r = *(s32 *)(*(s32 *)(moby + 104) + 64) != 0;
    }
    return r;
}
/* localdecomp:end func_L39_0053D7E0 */

/* localdecomp:start func_L39_0053D808 */
/* Returns 1 if moby is a moby of class 0xCBE whose pvars +0xB8 is 3 or more. */
s32 func_L39_0053D808(u8 *moby) {
    s32 r = 0;
    if (*(s16 *)(moby + 170) == 3262) {
        r = *(s32 *)(*(u8 **)(moby + 104) + 184) >= 3;
    }
    return r;
}
/* localdecomp:end func_L39_0053D808 */

LINKER_REMNANT("asm/levels", func_L39_0053D830);

/* localdecomp:start func_L39_0053D838 */
typedef struct {
    u8 pad0[0x40];
    s32 f40[2];
    u8 pad48[0x88 - 0x48];
    s32 f88[2];
} E_0053D838;

typedef struct {
    u8 pad[0x20C];
    E_0053D838 *f20C;
} T_0053D838;

extern T_0053D838 D_L39_00352940;
extern s32 func_L39_0053D7E0(s32 a0);
extern s32 func_L39_0053D808(u8 *a0);
__asm__(".extern D_L39_0024BF5C, 16");
extern u8 *D_L39_0024BF5C;

/* Returns a value for player from their team's moby (one of the two listed in the structure at
   D_L39_00352940 +0x20C): 75, raised to 175 and by 100 more for each of the two upgrade tests
   that pass (375 with both). The caller stores it at player +0x31C. */
s32 func_L39_0053D838(u8 *player) {
    s32 value = 75;
    u8 *team_moby = 0;
    s32 a;
    s32 b;

    if (D_L39_00352940.f20C->f88[0] == *(s32 *)(player + 0x2548)) {
        team_moby = D_L39_0024BF5C + (D_L39_00352940.f20C->f40[0] << 8);
    } else if (D_L39_00352940.f20C->f88[1] == *(s32 *)(player + 0x2548)) {
        team_moby = D_L39_0024BF5C + (D_L39_00352940.f20C->f40[1] << 8);
    }
    if (team_moby != 0) {
        a = func_L39_0053D808(team_moby);
        b = func_L39_0053D7E0((s32)team_moby);
        if (b) {
            value = 175;
        }
        if (a) {
            value += 100;
        }
        if (a && b) {
            value += 100;
        }
    }
    return value;
}
/* localdecomp:end func_L39_0053D838 */

/* localdecomp:start func_L39_0053D8E8 */
extern void *func_L39_0066DD30(s32, s32, s32);
/* Returns 1 if a network event of type 0 is already pending for the moby. */
s32 func_L39_0053D8E8(s32 moby) {
    return func_L39_0066DD30(moby, 0, 0) != 0;
}
/* localdecomp:end func_L39_0053D8E8 */

/* localdecomp:start func_L39_0053D910 */
extern s32 func_L39_0066DCC8(s32, s32, s32, s32);
/* Creates a network event of type 0 for the moby, with 250 as its last argument. */
void func_L39_0053D910(s32 moby) {
    func_L39_0066DCC8(moby, 0, 0, 250);
}
/* localdecomp:end func_L39_0053D910 */

/* localdecomp:start func_L39_0053D938 */
extern void *func_L39_0066DD30(s32, s32, s32);
/* Returns 1 if a network event of type 1 is already pending for the moby. */
s32 func_L39_0053D938(s32 moby) {
    return func_L39_0066DD30(moby, 1, 0) != 0;
}
/* localdecomp:end func_L39_0053D938 */

/* localdecomp:start func_L39_0053D960 */
extern s32 func_L39_0066DCC8(s32, s32, s32, s32);
typedef struct {
    u8 pad[136];
    s32 f88[1];
} S_352C4C;

extern S_352C4C *D_L39_00352B4C[];
extern s32 func_L39_005B4398(s32);
extern void func_L39_00662AA0(void *, void *, s32);

/* Sends event type 1 for moby carrying a team number: the other team from the current owner of
   its slot (pvars +0x1C), or a random one if the owner is neither 0 nor 1. */
void func_L39_0053D960(u8 *moby) {
    void *event;
    s32 owner;
    s32 team;
    s32 buf[2];

    event = ((void * (*)(void *a0, s32 a1, s32 a2, s32 a3))func_L39_0066DCC8)(moby, 1, 0, 2500);
    owner = D_L39_00352B4C[0]->f88[*(s32 *)(*(u8 **)(moby + 104) + 28)];
    if (owner == 0) {
        team = 1;
    } else if (owner == 1) {
        team = 0;
    } else {
        team = func_L39_005B4398(2);
    }
    buf[0] = team;
    func_L39_00662AA0(event, buf, 4);
}
/* localdecomp:end func_L39_0053D960 */

/* localdecomp:start func_L39_0053D9E8 */
extern void *func_L39_0066DD30(s32, s32, s32);
/* Returns 1 if a network event of type 2 is already pending for the moby. */
s32 func_L39_0053D9E8(s32 moby) {
    return func_L39_0066DD30(moby, 2, 0) != 0;
}
/* localdecomp:end func_L39_0053D9E8 */

/* localdecomp:start func_L39_0053DA10 */
extern s32 func_L39_0066DCC8(s32, s32, s32, s32);
/* Creates a network event of type 2 for the moby, with 250 as its last argument. */
void func_L39_0053DA10(s32 moby) {
    func_L39_0066DCC8(moby, 2, 0, 250);
}
/* localdecomp:end func_L39_0053DA10 */
