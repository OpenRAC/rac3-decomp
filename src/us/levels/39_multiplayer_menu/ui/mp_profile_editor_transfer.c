#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/moby.h"

extern void mp_profile_editor_transfer_us(struct MpProfileEditorScreen *, s32);

/* localdecomp:start func_L39_006B6010 */
typedef struct ProfileEditorSkinData {
    /* 0x000 */ s32 skin;
    /* 0x004 */ u8 pad4[0x19];
    /* 0x01D */ u8 name[0x20];
    /* 0x03D */ u8 password[0x10];
    /* 0x04D */ u8 choice;
    /* 0x04E */ u8 unk_4E;
    /* 0x04F */ u8 disable_option;
    /* 0x050 */ u8 flags;
    /* 0x051 */ u8 pad51[0x11F];
    /* 0x170 */ u8 preview_mode;
    /* 0x171 */ u8 pad171;
    /* 0x172 */ s16 unk_172;
    /* 0x174 */ u8 pad174[0x7C];
} ProfileEditorSkinData;

extern u8 mp_profile_working_copy_us[];
extern s32 D_001DDA04_sda;
extern s32 D_001DDA0C_sda;
extern u8 *mp_strcpy_us(u8 *, u8 *);

/* Moves a menu's widget values to or from a save-table entry selected by D_001DDA04: with save zero
 * it loads the entry into the widgets (two strings, flags, counts), otherwise it reads the widgets
 * back into the entry. */
void mp_profile_editor_transfer_us(struct MpProfileEditorScreen *p, s32 save) {
    ProfileEditorSkinData *e;
    struct Moby *o;
    s32 r;

    if (save == 0) {
        e = &((ProfileEditorSkinData *)mp_profile_working_copy_us)[D_001DDA04_sda];
        o = p->item_110;
        ((void (*)(void *, u8 *))((struct MpProfileEditorTransferRecord *)*(u8 **)&o->anim_flags)->unk_B8)(o, e->name);
        o = p->item_11C;
        ((void (*)(void *, u8 *))((struct MpProfileEditorTransferRecord *)*(u8 **)&o->anim_flags)->unk_B8)(o, e->password);
        o = p->item_118;
        ((void (*)(void *, s32))((struct MpProfileEditorTransferRecord *)*(u8 **)&o->anim_flags)->unk_60)(o, e->flags & 1);
        o = p->item_120;
        ((void (*)(void *, s32))((struct MpProfileEditorTransferRecord *)*(u8 **)&o->anim_flags)->unk_88)(o, e->choice);
        o = p->item_124;
        ((void (*)(void *, s32))((struct MpProfileEditorTransferRecord *)*(u8 **)&o->anim_flags)->unk_60)(o, e->disable_option == 0);
        o = p->selector;
        ((void (*)(void *, s32))((struct MpProfileEditorTransferRecord *)*(u8 **)&o->anim_flags)->unk_88)(o, e->skin);
        o = p->item_134;
        ((void (*)(void *, s32))((struct MpProfileEditorTransferRecord *)*(u8 **)&o->anim_flags)->unk_A8)(o, e->unk_172);
        D_001DDA0C_sda = e->preview_mode;
    } else {
        o = p->item_110;
        mp_strcpy_us(((ProfileEditorSkinData *)mp_profile_working_copy_us)[D_001DDA04_sda].name, ((u8 *(*)(void *))((struct MpProfileEditorTransferRecord *)*(u8 **)&o->anim_flags)->unk_C4)(o));
        o = p->item_11C;
        mp_strcpy_us(((ProfileEditorSkinData *)mp_profile_working_copy_us)[D_001DDA04_sda].password, ((u8 *(*)(void *))((struct MpProfileEditorTransferRecord *)*(u8 **)&o->anim_flags)->unk_C4)(o));
        o = p->item_118;
        if (((s32 (*)(void *))((struct MpProfileEditorTransferRecord *)*(u8 **)&o->anim_flags)->unk_64)(o)) {
            ((ProfileEditorSkinData *)mp_profile_working_copy_us)[D_001DDA04_sda].flags |= 1;
        } else {
            ((ProfileEditorSkinData *)mp_profile_working_copy_us)[D_001DDA04_sda].flags &= ~1;
        }
        o = p->item_120;
        ((ProfileEditorSkinData *)mp_profile_working_copy_us)[D_001DDA04_sda].choice = ((s32 (*)(void *))((struct MpProfileEditorTransferRecord *)*(u8 **)&o->anim_flags)->unk_8C)(o);
        o = p->item_124;
        ((ProfileEditorSkinData *)mp_profile_working_copy_us)[D_001DDA04_sda].disable_option = ((s32 (*)(void *))((struct MpProfileEditorTransferRecord *)*(u8 **)&o->anim_flags)->unk_64)(o) ^ 1;
        o = p->selector;
        r = ((s32 (*)(void *))((struct MpProfileEditorTransferRecord *)*(u8 **)&o->anim_flags)->unk_8C)(o);
        ((ProfileEditorSkinData *)mp_profile_working_copy_us)[D_001DDA04_sda].skin = r;
        ((ProfileEditorSkinData *)mp_profile_working_copy_us)[D_001DDA04_sda].preview_mode = D_001DDA0C_sda;
        o = p->item_134;
        ((ProfileEditorSkinData *)mp_profile_working_copy_us)[D_001DDA04_sda].unk_172 = ((s32 (*)(void *))((struct MpProfileEditorTransferRecord *)*(u8 **)&o->anim_flags)->unk_AC)(o);
    }
}
/* localdecomp:end func_L39_006B6010 */
