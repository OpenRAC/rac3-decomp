#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/save/mp_profile_editor_save.h"
#include "structs/multiplayer_menu_records.h"

/* localdecomp:start func_L39_006B7CD8 */
typedef struct ProfileEditorWidgetMethods {
    /* 0x00 */ u8 pad[0xF0];
    /* 0xF0 */ void (*close)(void *);
} ProfileEditorWidgetMethods;
typedef struct ProfileEditorWidget {
    /* 0x00 */ u8 pad[0x60];
    /* 0x60 */ ProfileEditorWidgetMethods *methods;
} ProfileEditorWidget;
extern s32 mp_edited_profile_index;
extern s32 mp_profile_editor_state;
extern u8 D_001D82EC_sda;
extern s32 D_00241440;
__asm__(".extern D_00241440, 16");
extern u8 mp_profile_working_copy[];
extern void mp_profile_editor_commit(void);
extern void mp_profile_editor_save_complete(void);
extern void hud_bolts_set_value_pointer(void (*)(void));
extern s32 game_mode_push_mp(int, int, int, int, int);
extern void mp_menu_elements_free(void);

/*
 * Mark the record in use, clear an unused password and request a save with a completion callback.
 */
void mp_profile_editor_save(ProfileEditorWidget *screen) {
    ProfileEditorWidgetMethods *methods;
    struct MpProfileEditorRecord *record = mp_profile_working_copy + mp_edited_profile_index * 0x1F0;

    record->unk_EC = 1;
    if (!(record->unk_50 & 1)) {
        record->unk_3D = 0;
    }
    mp_profile_editor_commit();
    hud_bolts_set_value_pointer(mp_profile_editor_save_complete);
    D_001D82EC_sda = 0;
    /* Mode 0x12 handles storage. Operation 1 saves the profiles. */
    game_mode_push_mp(0x12, 1, 1, 0, 0);
    methods = screen->methods;
    D_00241440 = 1;
    methods->close(screen);
    mp_menu_elements_free();
    mp_profile_editor_state = 0;
}
/* localdecomp:end func_L39_006B7CD8 */
