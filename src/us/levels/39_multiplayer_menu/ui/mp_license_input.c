#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_ui.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/globals_network.h"
#include "structs/hero.h"

extern struct MpLobbyContext *mp_lobby_context_us;

/* localdecomp:start func_L39_006ACC88 */
typedef struct {
    u8 pad0[0xD8];
    void (*unk_D8)(void *, f32, f32);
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
__asm__(".extern D_L39_00247A74_006ACC88, 16");
extern struct MpMenuManager *D_L39_00247A74_006ACC88;
__asm__(".extern D_001DD4EC_sda, 4");
extern f32 D_001DD4EC_sda;

/* Scroll the agreement, record acceptance and continue to announcements, or decline and end the
   session. Return 1 for a handled event, 0 otherwise. */
s32 mp_license_input_us(struct MpMainMenuInputItem *self, s32 msg) {
    LicenseWidget *obj;
    f32 lim;

    if (mp_menu_input(self, msg) != 0) {
        return 1;
    }
    if (msg == 8) {
        level_sound_play_now(4, 0, 0);
        mp_lobby_context_us->account->unk_2C = 1;
        mp_license_accepted_us = 1;
        D_L39_00247A74_006ACC88->goto_id = 2;
        return 1;
    } else if (msg == 6) {
        level_sound_play_now(0x17, 0, 0);
        mp_license_clear_account(self);
        mp_license_end_session(self);
        D_L39_00247A74_006ACC88->goto_id = 0x2C;
        return 1;
    } else if (msg == 1 || msg == 14) {
        self->unk_2A8 += 0.03f;
        if (self->unk_2A8 > 0.0f) {
            self->unk_2A8 = 0.0f;
        }
        obj = self->widget;
        obj->vt->unk_D8(obj, 0.0f, self->unk_2A8);
        return 1;
    } else if (msg == 2 || msg == 15) {
        if (self->unk_2A8 < -50.0f) {
            self->unk_2A8 = -50.0f;
        } else {
            lim = D_001DD4EC_sda;
            self->unk_2A8 -= 0.03f;
            if (self->unk_2A8 < lim) {
                self->unk_2A8 = lim;
            }
            obj = self->widget;
            obj->vt->unk_D8(obj, 0.0f, self->unk_2A8);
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
