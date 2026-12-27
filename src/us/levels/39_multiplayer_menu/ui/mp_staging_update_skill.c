#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/ui_types.h"
#include "structs/mp_match.h"

extern struct MpMatchSettings *D_001D5F30_sda_006C0B58;
extern u8 D_001A5E50_006C0B58[0x16C] __attribute__((section(".data")));

/* localdecomp:start func_L39_006C0B58 */
/* Retail has two padding nops before the division. */
typedef struct {
    u8 name[8][16];
    u8 pad[0x60];
    s16 slot[8];
    u8 pad2[0x20];
    f32 a[8];
    f32 b[8];
} StagingClientsData13;
extern u8 mp_game_options_word_us[];
extern s32 mp_game_settings_extract_option(s32, s32);
extern s32 mp_skill_icon_count_us(f32, f32);
extern void mp_game_settings_insert_option(s32, void *, s32);

/* Averages a score from the player slots that are in use (`mp_skill_icon_count_us` per slot), adds 8 if
 * the slot count test is true, and stores the result with `mp_game_settings_insert_option`; does nothing when no
 * data or the 0x168 byte is clear. */
void mp_staging_update_skill_us(void) {
    struct MpStagingUpdateSkillNetwork *d = &D_001A5E50_006C0B58;
    s32 sum;
    s32 cnt;
    s32 i;
    s32 big;
    s32 v;
    if (d->unk_168 == 0 || D_001D5F30_sda_006C0B58 == 0) {
        return;
    }
    sum = 0;
    cnt = 0;
    big = mp_game_settings_extract_option(3, d->unk_5F4) >= 8;
    for (i = 0; i < 8; i++) {
        StagingClientsData13 *t = (StagingClientsData13 *)D_001D5F30_sda_006C0B58;
        if (t->slot[i] != -1) {
            cnt++;
            sum += mp_skill_icon_count_us(t->a[i], t->b[i]);
        }
    }
    if (cnt > 0) {
        v = (f32)sum / (f32)cnt;
        mp_game_settings_insert_option(3, mp_game_options_word_us, big ? v + 8 : v);
    }
}
/* localdecomp:end func_L39_006C0B58 */
