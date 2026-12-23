#include "common.h"
#include "names/us/levels/level_39.h"

/* NTSC-U counterpart of func_L39_006B8AC8 (src/levels/39_multiplayer_menu/L39_006B8458.c) */
extern void mp_profile_editor_transfer_us(void *, s32);

/* localdecomp:start func_L39_006B6010 */
typedef struct ProfileEditorSkinData {
    /* 0x000 */ s32 f0;
    /* 0x004 */ u8 pad4[0x19];
    /* 0x01D */ u8 f1D[0x20];
    /* 0x03D */ u8 f3D[0x10];
    /* 0x04D */ u8 f4D;
    /* 0x04E */ u8 f4E;
    /* 0x04F */ u8 f4F;
    /* 0x050 */ u8 f50;
    /* 0x051 */ u8 pad51[0x11F];
    /* 0x170 */ u8 f170;
    /* 0x171 */ u8 pad171;
    /* 0x172 */ s16 f172;
    /* 0x174 */ u8 pad174[0x7C];
} ProfileEditorSkinData;

extern u8 mp_profile_working_copy_us[];
extern s32 D_001DDA04_sda;
extern s32 D_001DDA0C_sda;
extern u8 *func_001206F4(u8 *, u8 *);

/* Moves a menu's widget values to or from a save-table entry selected by D_001DDA04: with save zero
 * it loads the entry into the widgets (two strings, flags, counts), otherwise it reads the widgets
 * back into the entry. */
void mp_profile_editor_transfer_us(void *p, s32 save) {
    ProfileEditorSkinData *e;
    void *o;
    s32 r;

    if (save == 0) {
        e = &((ProfileEditorSkinData *)mp_profile_working_copy_us)[D_001DDA04_sda];
        o = *(void **)((u8 *)p + 0x110);
        ((void (*)(void *, u8 *))*(void **)(*(u8 **)((u8 *)o + 0x60) + 0xB8))(o, e->f1D);
        o = *(void **)((u8 *)p + 0x11C);
        ((void (*)(void *, u8 *))*(void **)(*(u8 **)((u8 *)o + 0x60) + 0xB8))(o, e->f3D);
        o = *(void **)((u8 *)p + 0x118);
        ((void (*)(void *, s32))*(void **)(*(u8 **)((u8 *)o + 0x60) + 0x60))(o, e->f50 & 1);
        o = *(void **)((u8 *)p + 0x120);
        ((void (*)(void *, s32))*(void **)(*(u8 **)((u8 *)o + 0x60) + 0x88))(o, e->f4D);
        o = *(void **)((u8 *)p + 0x124);
        ((void (*)(void *, s32))*(void **)(*(u8 **)((u8 *)o + 0x60) + 0x60))(o, e->f4F == 0);
        o = *(void **)((u8 *)p + 0x128);
        ((void (*)(void *, s32))*(void **)(*(u8 **)((u8 *)o + 0x60) + 0x88))(o, e->f0);
        o = *(void **)((u8 *)p + 0x134);
        ((void (*)(void *, s32))*(void **)(*(u8 **)((u8 *)o + 0x60) + 0xA8))(o, e->f172);
        D_001DDA0C_sda = e->f170;
    } else {
        o = *(void **)((u8 *)p + 0x110);
        func_001206F4(((ProfileEditorSkinData *)mp_profile_working_copy_us)[D_001DDA04_sda].f1D, ((u8 *(*)(void *))*(void **)(*(u8 **)((u8 *)o + 0x60) + 0xC4))(o));
        o = *(void **)((u8 *)p + 0x11C);
        func_001206F4(((ProfileEditorSkinData *)mp_profile_working_copy_us)[D_001DDA04_sda].f3D, ((u8 *(*)(void *))*(void **)(*(u8 **)((u8 *)o + 0x60) + 0xC4))(o));
        o = *(void **)((u8 *)p + 0x118);
        if (((s32 (*)(void *))*(void **)(*(u8 **)((u8 *)o + 0x60) + 0x64))(o)) {
            ((ProfileEditorSkinData *)mp_profile_working_copy_us)[D_001DDA04_sda].f50 |= 1;
        } else {
            ((ProfileEditorSkinData *)mp_profile_working_copy_us)[D_001DDA04_sda].f50 &= ~1;
        }
        o = *(void **)((u8 *)p + 0x120);
        ((ProfileEditorSkinData *)mp_profile_working_copy_us)[D_001DDA04_sda].f4D = ((s32 (*)(void *))*(void **)(*(u8 **)((u8 *)o + 0x60) + 0x8C))(o);
        o = *(void **)((u8 *)p + 0x124);
        ((ProfileEditorSkinData *)mp_profile_working_copy_us)[D_001DDA04_sda].f4F = ((s32 (*)(void *))*(void **)(*(u8 **)((u8 *)o + 0x60) + 0x64))(o) ^ 1;
        o = *(void **)((u8 *)p + 0x128);
        r = ((s32 (*)(void *))*(void **)(*(u8 **)((u8 *)o + 0x60) + 0x8C))(o);
        ((ProfileEditorSkinData *)mp_profile_working_copy_us)[D_001DDA04_sda].f0 = r;
        ((ProfileEditorSkinData *)mp_profile_working_copy_us)[D_001DDA04_sda].f170 = D_001DDA0C_sda;
        o = *(void **)((u8 *)p + 0x134);
        ((ProfileEditorSkinData *)mp_profile_working_copy_us)[D_001DDA04_sda].f172 = ((s32 (*)(void *))*(void **)(*(u8 **)((u8 *)o + 0x60) + 0xAC))(o);
    }
}
/* localdecomp:end func_L39_006B6010 */
