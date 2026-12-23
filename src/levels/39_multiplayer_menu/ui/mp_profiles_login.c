#include "common.h"

/* localdecomp:start func_L39_0068C4E0 */
/*
 * mp_profiles_login: Logs in the profile arg1 to the account service. A profile with a stored
 * name uses it; otherwise the player is asked for a name with the on-screen keyboard (text
 * 0x1183, up to 16 characters) until a non-empty one is entered (an empty one shows text
 * 0x1B9E). While it runs the status text is 0xF76. On success it flags the screen (+0x2B9),
 * refreshes the lobby tables and sets the status 0xF77; on failure the status depends on the
 * service's error: 0x12D5 for -0x3E6, 0x12D0 for -0x3D2 and 0xF78 otherwise. Returns non-zero
 * on success.
 */
typedef struct {
    u8 pad0[0x1D];
    u8 key[0x20];
    u8 name[0x13];
    u8 flags;
    u8 pad51[0x1F0 - 0x51];
} S_0068C4E0;
typedef struct {
    u8 pad0[0x30];
    u8 *p30;
    u8 pad34[0x4];
    u8 *clan;
    u8 pad3C[0x18];
    u8 *p54;
} G_0068C4E0;

extern S_0068C4E0 D_001FC6B0_0068C4E0[];
__asm__(".extern D_L39_0024D760, 16");
extern G_0068C4E0 *D_L39_0024D760;
__asm__(".extern D_001DC204_sda, 4");
extern void *D_001DC204_sda;
extern void func_0011D534(void *, s32, s32);
void func_00120D28(s32, s32, s32);
extern s32 func_00120884(void *);
extern char *func_00381FF0(s32);
extern s32 func_L39_00687450(void *, char *, void *, s32, s32, s32, s32);
extern s32 func_L39_006872E8(void *, s32, char *, s32, s32, f32);
extern void func_L39_00689AC8(void *, char *);
extern s32 func_L39_006CCD08(void *, void *, s32);
extern s32 func_L39_006DE030(void *);
extern s32 func_L39_006CEA18(void *, s32);
extern void func_L39_006D2EF0(void *, s32, s32);
extern void func_L39_0059A660(s32, s32);

s32 func_L39_0068C4E0(u8 *screen, s32 profile)
{
    u8 account_name[0x11];
    u8 *key = D_001FC6B0_0068C4E0[profile].key;
    u8 *clan;
    s32 signed_in;
    void *manager;

    (*(s32 *)(screen + 0x338))++;
    func_0011D534(account_name, 0, 0x11);
    if (D_001FC6B0_0068C4E0[profile].flags & 1) {
        func_00120D28((s32)account_name, (s32)D_001FC6B0_0068C4E0[profile].name, 0x10);
    } else {
        while (!func_00120884(account_name)) {
            manager = D_001DC204_sda;
            func_L39_00687450(manager, func_00381FF0(0x1183), account_name, 3, 0x11, 0, 0);
            if (!func_00120884(account_name)) {
                manager = D_001DC204_sda;
                func_L39_006872E8(manager, 0, func_00381FF0(0x1B9E), 4, 0, 0.6f);
            }
        }
    }
    func_L39_00689AC8(screen, func_00381FF0(0xF76));
    signed_in = func_L39_006CCD08(D_L39_0024D760->p30, key, (s32)account_name);
    do {
        if (signed_in) {
            screen[0x2B9] = 1;
            func_L39_006DE030(D_L39_0024D760->p54);
            func_L39_006CEA18(D_L39_0024D760->clan, 1);
            clan = D_L39_0024D760->clan;
            if (*(s32 *)clan >= 0 && clan[0x34]) {
                func_L39_006D2EF0(clan, -1, -1);
            }
            func_L39_0059A660(profile, 0);
            func_L39_00689AC8(screen, func_00381FF0(0xF77));
        } else {
            switch (*(s32 *)(D_L39_0024D760->p30 + 0x6C)) {
            case -0x3E6:
                func_L39_00689AC8(screen, func_00381FF0(0x12D5));
                break;
            case -0x3D2:
                func_L39_00689AC8(screen, func_00381FF0(0x12D0));
                break;
            default:
                func_L39_00689AC8(screen, func_00381FF0(0xF78));
                break;
            }
        }
    } while (0);
    (*(s32 *)(screen + 0x338))--;
    return signed_in;
}
/* localdecomp:end func_L39_0068C4E0 */

LINKER_REMNANT("asm/levels", func_L39_0068C708);
