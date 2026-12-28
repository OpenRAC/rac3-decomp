#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/mp_match.h"

/* localdecomp:start func_L39_006BF598 */
typedef struct StagingWidget StagingWidget;
typedef struct {
    char pad0[0x1C];
    void (*unk_1C)(StagingWidget *, s32, s32);
    s32 (*unk_20)(StagingWidget *, s32, s32);
    void (*unk_24)(StagingWidget *, void *);
    void (*unk_28)(StagingWidget *, f32, f32);
    char pad2C[0x24];
    s32 (*unk_50)(StagingWidget *, s32);
} StagingWidgetMethods;
struct StagingWidget {
    char pad0[0x60];
    StagingWidgetMethods *vt;
};

typedef struct {
    char pad0[8];
    s32 unk_08;
    char padC[0x124];
    s32 unk_130;
    char pad134[4];
    s32 unk_138;
    s32 unk_13C;
    char pad140[0x28];
    u8 unk_168;
} StagingClientIdData;

__asm__(".extern D_L39_002417C0, 16");
extern struct MpMatchSettings *mp_match_settings_ptr_us;
extern StagingClientIdData D_001A5E50_006BF598 __attribute__((section(".data")));
extern u8 mp_staging_player_count_format_us[];
extern u8 mp_staging_empty_text_us[];
extern f32 mp_staging_columns_us[] __attribute__((section(".sdata")));
extern s32 mp_skin_text_ids_us[];
extern s32 D_001E03B4_sda;

extern s32 mp_sprintf_us(u8 *, u8 *, ...);
extern s32 text_get_us(s32);
extern f32 fast_sin_us(f32);
extern s32 colour_lerp_us(f32, u32, s32);
extern s32 voice_client_active_us(s32);
extern s32 mp_skill_icon_count_us(f32, f32);
extern void mp_menu_select_item_us(void *, s32, s32);
extern u32 team_color_rgba(s32);

typedef struct {
    char pad0[0x110];
    StagingWidget *w[0x50];
    char pad250[0x66];
    u8 first_update;
    char pad2B7[0x11];
    u8 highlight_local[2];
    char pad2CA[0x2E];
    s32 max_players;
} StagingScreen;

/* Compact occupied slots into rows with names, voice, skill, team and readiness. Append host
   reservations and hide unused rows. */
void mp_staging_fill_rows_us(void *self) {
    StagingScreen *obj = self;
    u8 buf[32];
    s32 i;
    s32 n;
    s32 j;
    s32 k;
    s32 cnt;
    s32 isMe;
    s32 r;
    f32 off;
    f32 y;
    StagingWidget *w;

    if (mp_match_settings_ptr_us == 0) {
        return;
    }
    mp_sprintf_us(buf, mp_staging_player_count_format_us, text_get_us(0x1332), D_001A5E50_006BF598.unk_130, obj->max_players);
    n = 0;
    cnt = -1;
    w = obj->w[7];
    w->vt->unk_24(w, buf);
    w = obj->w[0xD];
    w->vt->unk_1C(w, 0, 0);
    w = obj->w[0xE];
    w->vt->unk_1C(w, 0, 0);
    for (i = 0; i < 8; i++) {
        isMe = D_001A5E50_006BF598.unk_08 == mp_match_settings_ptr_us->clients[i];
        cnt += isMe;
        if (mp_match_settings_ptr_us->clients[i] == -1) {
            continue;
        }
        obj->w[n + 0xF]->vt->unk_24(obj->w[n + 0xF], mp_match_settings_ptr_us->names[i]);
        obj->w[n + 0xF]->vt->unk_20(obj->w[n + 0xF], (D_001A5E50_006BF598.unk_168 || isMe) ? 3 : 1, 0);
        for (j = 0; j < 8; j++) {
            if (mp_match_settings_ptr_us->clients[i] == mp_match_settings_ptr_us->clients[j]) {
                break;
            }
        }
        if (i == j && (mp_match_settings_ptr_us->talking >> mp_match_settings_ptr_us->clients[i]) & 1) {
            obj->w[n + 0x37]->vt->unk_20(obj->w[n + 0x37], 1, 0);
            if (voice_client_active_us(mp_match_settings_ptr_us->clients[i])) {
                obj->w[n + 0x37]->vt->unk_50(obj->w[n + 0x37], 0x706EC8FF);
            } else {
                obj->w[n + 0x37]->vt->unk_50(obj->w[n + 0x37], 0x386EC8FF);
            }
        } else {
            obj->w[n + 0x37]->vt->unk_20(obj->w[n + 0x37], 0, 0);
        }
        obj->w[n + 0x47]->vt->unk_20(obj->w[n + 0x47], 1, 0);
        obj->w[n + 0x3F]->vt->unk_20(obj->w[n + 0x3F], 1, 0);
        obj->w[n + 0x4F]->vt->unk_20(obj->w[n + 0x4F], 1, 0);
        obj->w[n + 0x57]->vt->unk_20(obj->w[n + 0x57], mp_match_settings_ptr_us->slot_states[i] >= 6, 0);
        r = mp_skill_icon_count_us(mp_match_settings_ptr_us->ratings[i], mp_match_settings_ptr_us->deviations[i]);
        if (r & 1) {
            off = (mp_staging_columns_us[2] - mp_staging_columns_us[1]) * 0.5f;
        } else {
            off = 0.0f;
        }
        obj->w[n + 0x17]->vt->unk_20(obj->w[n + 0x17], r > 0, 0);
        obj->w[n + 0x1F]->vt->unk_20(obj->w[n + 0x1F], r >= 2, 0);
        obj->w[n + 0x27]->vt->unk_20(obj->w[n + 0x27], r >= 3, 0);
        obj->w[n + 0x2F]->vt->unk_20(obj->w[n + 0x2F], r >= 4, 0);
        y = ((f32)n + 1.0f - 4.0f) * 0.412f / 9.0f + 0.648f;
        obj->w[n + 0x17]->vt->unk_28(obj->w[n + 0x17], mp_staging_columns_us[1] + off, y);
        obj->w[n + 0x1F]->vt->unk_28(obj->w[n + 0x1F], mp_staging_columns_us[2] + off, y);
        obj->w[n + 0x27]->vt->unk_28(obj->w[n + 0x27], mp_staging_columns_us[3] + off, y);
        obj->w[n + 0x2F]->vt->unk_28(obj->w[n + 0x2F], mp_staging_columns_us[4] + off, y);
        if (isMe) {
            obj->w[n + 0xF]->vt->unk_50(obj->w[n + 0xF], colour_lerp_us(0.4f, 0x8066CCFF, 0x8000FF00));
            if (obj->first_update) {
                mp_menu_select_item_us(obj, n + 0xF, 0);
                obj->first_update = 0;
            }
            if (obj->highlight_local[cnt]) {
#ifdef VERSION_KR
                f32 part = (f32)(D_001E03B4_sda % 45) * 0.022222223f;
                f32 t = fast_sin_us(part * 6.2831855f - 3.1415927f);
#else
                f32 part = (f32)(D_001E03B4_sda % 45) / 45.0f;
                f32 t = fast_sin_us(part * DEG_TO_RAD(360.0f) - 3.1415927f);
#endif
                s32 c = colour_lerp_us(t * 0.5f + 0.5f, 0x706EC8FF, -1);
                obj->w[cnt + 0xD]->vt->unk_50(obj->w[cnt + 0xD], c);
                obj->w[cnt + 0xD]->vt->unk_1C(obj->w[cnt + 0xD], 1, 0);
                obj->w[cnt + 0xD]->vt->unk_28(obj->w[cnt + 0xD], mp_staging_columns_us[9], y);
            }
        } else {
            obj->w[n + 0xF]->vt->unk_50(obj->w[n + 0xF], 0x8066CCFF);
        }
        obj->w[n + 0x47]->vt->unk_50(obj->w[n + 0x47], team_color_rgba(mp_match_settings_ptr_us->teams[i]));
        obj->w[n + 0x3F]->vt->unk_50(obj->w[n + 0x3F], 0x8066CCFF);
        obj->w[n + 0x4F]->vt->unk_24(obj->w[n + 0x4F], (void *)text_get_us(mp_skin_text_ids_us[mp_match_settings_ptr_us->skins[i]]));
        n++;
    }
    if (n >= 8) {
        return;
    }
    if (D_001A5E50_006BF598.unk_168 == 1) {
        for (k = 0; k < D_001A5E50_006BF598.unk_138 && n < 8; k++, n++) {
            obj->w[n + 0xF]->vt->unk_20(obj->w[n + 0xF], 3, 0);
            obj->w[n + 0xF]->vt->unk_24(obj->w[n + 0xF], (void *)text_get_us(0x1668));
            obj->w[n + 0x37]->vt->unk_20(obj->w[n + 0x37], 0, 0);
            obj->w[n + 0x47]->vt->unk_20(obj->w[n + 0x47], 0, 0);
            obj->w[n + 0x3F]->vt->unk_20(obj->w[n + 0x3F], 0, 0);
            obj->w[n + 0x4F]->vt->unk_20(obj->w[n + 0x4F], 0, 0);
            obj->w[n + 0x57]->vt->unk_20(obj->w[n + 0x57], 0, 0);
            obj->w[n + 0x17]->vt->unk_20(obj->w[n + 0x17], 0, 0);
            obj->w[n + 0x1F]->vt->unk_20(obj->w[n + 0x1F], 0, 0);
            obj->w[n + 0x27]->vt->unk_20(obj->w[n + 0x27], 0, 0);
            obj->w[n + 0x2F]->vt->unk_20(obj->w[n + 0x2F], 0, 0);
        }
        for (k = 0; k < D_001A5E50_006BF598.unk_13C && n < 8; k++, n++) {
            obj->w[n + 0xF]->vt->unk_20(obj->w[n + 0xF], 3, 0);
            obj->w[n + 0xF]->vt->unk_24(obj->w[n + 0xF], (void *)text_get_us(0x1667));
            obj->w[n + 0x37]->vt->unk_20(obj->w[n + 0x37], 0, 0);
            obj->w[n + 0x47]->vt->unk_20(obj->w[n + 0x47], 0, 0);
            obj->w[n + 0x3F]->vt->unk_20(obj->w[n + 0x3F], 0, 0);
            obj->w[n + 0x4F]->vt->unk_20(obj->w[n + 0x4F], 0, 0);
            obj->w[n + 0x57]->vt->unk_20(obj->w[n + 0x57], 0, 0);
            obj->w[n + 0x17]->vt->unk_20(obj->w[n + 0x17], 0, 0);
            obj->w[n + 0x1F]->vt->unk_20(obj->w[n + 0x1F], 0, 0);
            obj->w[n + 0x27]->vt->unk_20(obj->w[n + 0x27], 0, 0);
            obj->w[n + 0x2F]->vt->unk_20(obj->w[n + 0x2F], 0, 0);
        }
    }
    for (; n < 8; n++) {
        obj->w[n + 0xF]->vt->unk_24(obj->w[n + 0xF], mp_staging_empty_text_us);
        obj->w[n + 0xF]->vt->unk_20(obj->w[n + 0xF], 0, 0);
        obj->w[n + 0x37]->vt->unk_20(obj->w[n + 0x37], 0, 0);
        obj->w[n + 0x47]->vt->unk_20(obj->w[n + 0x47], 0, 0);
        obj->w[n + 0x3F]->vt->unk_20(obj->w[n + 0x3F], 0, 0);
        obj->w[n + 0x4F]->vt->unk_20(obj->w[n + 0x4F], 0, 0);
        obj->w[n + 0x57]->vt->unk_20(obj->w[n + 0x57], 0, 0);
        obj->w[n + 0x17]->vt->unk_20(obj->w[n + 0x17], 0, 0);
        obj->w[n + 0x1F]->vt->unk_20(obj->w[n + 0x1F], 0, 0);
        obj->w[n + 0x27]->vt->unk_20(obj->w[n + 0x27], 0, 0);
        obj->w[n + 0x2F]->vt->unk_20(obj->w[n + 0x2F], 0, 0);
    }
}
/* localdecomp:end func_L39_006BF598 */
