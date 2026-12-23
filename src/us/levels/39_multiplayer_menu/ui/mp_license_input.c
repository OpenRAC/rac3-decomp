#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_006AF5D8 (src/levels/39_multiplayer_menu/L39_006AF5D8.c) */
typedef struct {
    u8 pad0[0x2C];
    u8 f2C;
} MpLicenseAcceptRecord;
typedef struct {
    u8 pad0[0x30];
    MpLicenseAcceptRecord *f30;
    u8 pad34[0x54 - 0x34];
    void *f54;
} MpLicenseLobby;
extern MpLicenseLobby *mp_lobby_context_us;

/* localdecomp:start func_L39_006ACC88 */
typedef struct {
    u8 pad0[0xD8];
    void (*fD8)(void *, f32, f32);
} LicenseWidgetMethods;
typedef struct {
    u8 pad0[0x60];
    LicenseWidgetMethods *vt;
} LicenseWidget;
extern s32 mp_menu_input(void *, s32);
extern s32 level_sound_play_now(s32, s32, s32);
extern void mp_license_clear_account(void *);
extern void mp_license_end_session(void *);
extern u8 mp_license_accepted_us __attribute__((section(".data")));
typedef struct {
    char _p0[0x284];
    s32 f284;
} LicenseMenuStack;
__asm__(".extern D_L39_00247A74_006ACC88, 16");
extern LicenseMenuStack *D_L39_00247A74_006ACC88;
__asm__(".extern D_001DD4EC_sda, 4");
extern f32 D_001DD4EC_sda;

s32 mp_license_input_us(u8 *self, s32 msg) {
    LicenseWidget *obj;
    f32 lim;

    if (mp_menu_input(self, msg) != 0) {
        return 1;
    }
    if (msg == 8) {
        level_sound_play_now(4, 0, 0);
        mp_lobby_context_us->f30->f2C = 1;
        mp_license_accepted_us = 1;
        D_L39_00247A74_006ACC88->f284 = 2;
        return 1;
    } else if (msg == 6) {
        level_sound_play_now(0x17, 0, 0);
        mp_license_clear_account(self);
        mp_license_end_session(self);
        D_L39_00247A74_006ACC88->f284 = 0x2C;
        return 1;
    } else if (msg == 1 || msg == 14) {
        *(f32 *)(self + 0x2A8) += 0.03f;
        if (*(f32 *)(self + 0x2A8) > 0.0f) {
            *(f32 *)(self + 0x2A8) = 0.0f;
        }
        obj = *(LicenseWidget **)(self + 0x114);
        obj->vt->fD8(obj, 0.0f, *(f32 *)(self + 0x2A8));
        return 1;
    } else if (msg == 2 || msg == 15) {
        if (*(f32 *)(self + 0x2A8) < -50.0f) {
            *(f32 *)(self + 0x2A8) = -50.0f;
        } else {
            lim = D_001DD4EC_sda;
            *(f32 *)(self + 0x2A8) -= 0.03f;
            if (*(f32 *)(self + 0x2A8) < lim) {
                *(f32 *)(self + 0x2A8) = lim;
            }
            obj = *(LicenseWidget **)(self + 0x114);
            obj->vt->fD8(obj, 0.0f, *(f32 *)(self + 0x2A8));
        }
        return 1;
    } else {
        if (msg == 5) {
            return 1;
        }
        return 0;
    }
}
/* localdecomp:end func_L39_006ACC88 */
