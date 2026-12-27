#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_27.h"
#include "names/us/levels/shared.h"
#include "structs/sound.h"
#include "structs/globals_gameplay.h"
#include "structs/gameplay_types.h"

/*
 * NTSC-U version of `aquatos_security_update` in
 * src/levels/27_aquatos_base/gameplay/aquatos_controller_update.c. Constants changed from PAL to
 * NTSC-U: 250 -> 300; 226 -> 271.
 */
/* localdecomp:start func_L27_003A1820 */
typedef struct {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ s32 zone;
    /* 0x0C */ u8 unk_0C[4];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 flag2;
    /* 0x1C */ s32 flag;
    /* 0x20 */ s32 sound;
    /* 0x24 */ u8 unk_24[0x48];
    /* 0x6C */ s32 unk_6C;
} S_3098_D;
typedef struct {
    /* 0x00 */ u8 unk_00[0x68];
    /* 0x68 */ S_3098_D *unk_68;
    /* 0x6C */ u8 unk_6C[0x29];
    /* 0x95 */ u8 unk_95;
} S_3098_O;
typedef struct {
    /* 0x00 */ u8 pad[0x34];
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 pad36[0x42];
    /* 0x78 */ u32 unk_78;
} S_3098_T;
extern struct HeroPosition hero_position_us;
extern u8 sound_slots_base_us[];
extern u8 *D_L27_001DED1C_003A1820;
__asm__(".extern D_L27_001DED1C_003A1820, 16");
extern s16 *D_L27_0021B7E0_003A1820[];
extern s32 D_001DED58_sda_003A1820;
__asm__(".extern D_001DED58_sda_003A1820, 4");
extern s32 point_in_shape_group(void *, s32);
extern void text_fit_scale_forward_us(void *);
extern void draw_callback2_add(void *, void *);
extern void sound_stop_us(s32);
extern s32 level_l01_sound_play(s32, s32, void *, s32);
extern void aquatos_security_markers_draw(void);

/* Updates a switch-like moby: works out whether it is active from the hero's position or a
 * countdown, and on a change plays or stops a sound and sets the colour (and draw callback) of the
 * mobys listed for its index. */
void aquatos_security_update_us(S_3098_O *self) {
    S_3098_D *d = self->unk_68;
    s16 *q;
    u32 c;
    s32 flag;
    if (d->unk_6C != 0) {
        d->flag2 = 1;
    } else if (self->unk_95 == 2) {
        d->flag2 = 0;
    } else {
        s32 v = 0;
        if (point_in_shape_group(&hero_position_us, d->zone) == 0) {
            v = ((AquatosSecurityUpdateView *)hero_position_us.moby)->unk_AA != 0x1A4E;
        }
        d->flag2 = v;
    }
    if (d->flag2 != 0 && d->unk_6C == 0) {
        text_fit_scale_forward_us(&d->unk_14);
        if (d->unk_14 <= 0) {
            d->unk_6C = 1;
        } else if (d->unk_14 >= 0x10F) {
            return;
        }
    } else {
        d->unk_14 = 0x12C;
    }
    if (d->flag2 != 0) {
        flag = d->flag == 0;
        c = 0x7F2020FF;
        draw_callback2_add(aquatos_security_markers_draw, self);
    } else {
        flag = d->flag;
        c = 0x7F000040;
    }
    if (flag == 0) return;
    d->flag = d->flag2;
    if (d->flag2 != 0) {
        if (d->sound != -1) {
            struct SoundSlot *e = (struct SoundSlot *)(sound_slots_base_us + (d->sound << 7));
            if (e->owner == (void *)self && e->state != 0) sound_stop_us(d->sound);
        }
        d->sound = -1;
        d->sound = level_l01_sound_play(0x10, 4, self, 0);
    } else {
        if (d->sound != -1) {
            struct SoundSlot *e = (struct SoundSlot *)(sound_slots_base_us + (d->sound << 7));
            if (e->owner == (void *)self && e->state != 0) sound_stop_us(d->sound);
        }
        d->sound = -1;
    }
    q = D_L27_0021B7E0_003A1820[d->unk_10];
    while ((d->unk_10 & 0xFF) != 0xFF && d->unk_10 <= D_001DED58_sda_003A1820 && q != 0 && (q[-1] >= 0 || q == D_L27_0021B7E0_003A1820[d->unk_10])) {
        S_3098_T *t = (S_3098_T *)(D_L27_001DED1C_003A1820 + ((*(u16 *)q & 0x7FFF) << 8));
        if (t == 0) break;
        t->unk_34 |= 0x10;
        t->unk_78 = c;
        q++;
    }
}
/* localdecomp:end func_L27_003A1820 */
