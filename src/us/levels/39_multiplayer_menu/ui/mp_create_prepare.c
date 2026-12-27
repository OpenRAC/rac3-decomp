#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_00699150 */
extern u8 D_001A5F0E[];
extern u8 D_L39_002483B8[];
extern void mp_game_settings_unpack_words(void *, void *);
extern void mp_strcpy_us(void *, void *);
extern void sceTtyHandler(void *, void *, void *);

typedef struct CreateScreen4 {
    u8 pad0[0x2A8];
    s32 mode;
    u8 pad1[0x2B8 - 0x2AC];
    s32 teams;
    u8 pad2[0x2EC - 0x2BC];
    s32 challenge;
    s32 other_clan_id;
    s32 opponent;
    u8 pad3[0x2FC - 0x2F8];
    s32 previous_value;
    s32 state;
    u8 pad4[0x344 - 0x304];
    u8 previous_name[0x18];
    u8 pad5[0x35E - 0x35C];
    u8 event[0x384 - 0x35E];
    u8 settings[1];
} CreateScreen4;

/* Sets the mode field of a record: for mode 3 stores the three arguments, for mode 4 copies a name
 * from a global, formats text with sceTtyHandler and strips a leading # or @ from it. */
void mp_create_prepare_us(CreateScreen4 *self, s32 mode, s32 a, s32 b, s32 c)
{
    s32 i;
    u8 *p;

    self->mode = mode;
    self->state = 0;
    self->teams = (mode == 3) ? 1 : self->teams;
    if (mode == 3) {
        self->challenge = a;
        self->other_clan_id = b;
        self->opponent = c;
    } else if (mode == 4) {
        mp_game_settings_unpack_words(self->settings, &D_001A5F0E[0x3CE]);
        self->previous_value = *(s32 *)&D_001A5F0E[0x3CE + 0x14];
        mp_strcpy_us(self->previous_name, D_001A5F0E);
        sceTtyHandler(self->event, D_L39_002483B8, &self->state);
        self->state++;
        if (self->previous_name[0] == '#' || self->previous_name[0] == '@') {
            p = &self->previous_name[1];
            for (i = 15; i >= 0; i--) {
                p[-1] = p[0];
                p++;
            }
            self->previous_name[0x11] = ' ';
        }
        self->previous_name[0x12] = 0;
    }
}
/* localdecomp:end func_L39_00699150 */
