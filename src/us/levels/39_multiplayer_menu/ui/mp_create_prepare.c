#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_0069B960 (src/levels/39_multiplayer_menu/L39_0069B960.c) */
/* localdecomp:start func_L39_00699150 */
extern u8 D_001A5F0E[];
extern u8 D_L39_002483B8[];
extern void mp_game_settings_unpack_words(void *, void *);
extern void func_001206F4(void *, void *);
extern void sceTtyHandler(void *, void *, void *);

typedef struct CreateScreen4 {
    u8 pad0[0x2A8];
    s32 f2A8;
    u8 pad1[0x2B8 - 0x2AC];
    s32 f2B8;
    u8 pad2[0x2EC - 0x2BC];
    s32 f2EC;
    s32 f2F0;
    s32 f2F4;
    u8 pad3[0x2FC - 0x2F8];
    s32 f2FC;
    s32 f300;
    u8 pad4[0x344 - 0x304];
    u8 f344[0x18];
    u8 pad5[0x35E - 0x35C];
    u8 f35E[0x384 - 0x35E];
    u8 f384[1];
} CreateScreen4;

/* Sets the mode field of a record: for mode 3 stores the three arguments, for mode 4 copies a name
 * from a global, formats text with sceTtyHandler and strips a leading # or @ from it. */
void mp_create_prepare_us(CreateScreen4 *self, s32 mode, s32 a, s32 b, s32 c)
{
    s32 i;
    u8 *p;

    self->f2A8 = mode;
    self->f300 = 0;
    self->f2B8 = (mode == 3) ? 1 : self->f2B8;
    if (mode == 3) {
        self->f2EC = a;
        self->f2F0 = b;
        self->f2F4 = c;
    } else if (mode == 4) {
        mp_game_settings_unpack_words(self->f384, &D_001A5F0E[0x3CE]);
        self->f2FC = *(s32 *)&D_001A5F0E[0x3CE + 0x14];
        func_001206F4(self->f344, D_001A5F0E);
        sceTtyHandler(self->f35E, D_L39_002483B8, &self->f300);
        self->f300++;
        if (self->f344[0] == '#' || self->f344[0] == '@') {
            p = &self->f344[1];
            for (i = 15; i >= 0; i--) {
                p[-1] = p[0];
                p++;
            }
            self->f344[0x11] = ' ';
        }
        self->f344[0x12] = 0;
    }
}
/* localdecomp:end func_L39_00699150 */
