#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

typedef struct {
    s32 unk00;
    s32 pad04;
    s32 pad08;
    s32 pad0C;
} Entry_0059AA38;
typedef struct {
    s32 active;
    s32 timer;
    s32 unk08;
    s32 unk0C;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 entryIndex;
    s32 pad24[9];
    s32 unk48;
} State_0059AA38;
typedef struct {
    s32 index;
    u8 pad04;
    u8 flag;
    u8 pad06[10];
} Cfg_0059AA38;

/* localdecomp:start func_L39_005996E0 */
extern State_0059AA38 help_box_mp_us;


extern Cfg_0059AA38 mp_player_settings_us;
extern s32 *mp_local_player_count_us;
extern s32 font_current_glyphs_mp_us;
extern s32 D_L39_00240484;
extern Entry_0059AA38 *help_messages_mp_us;
__asm__(".extern D_001D7360_sda, 4");
__asm__(".extern D_001D7364_sda, 4");
__asm__(".extern D_001D7368_sda, 4");
__asm__(".extern D_001D736C_sda, 4");
__asm__(".extern D_001D7370_sda, 4");
__asm__(".extern D_001D7374_sda, 4");
__asm__(".extern D_001D7378_sda, 4");
__asm__(".extern D_001D737C_sda, 4");
__asm__(".extern D_001D7380_sda, 4");
__asm__(".extern D_001D7384_sda, 4");
__asm__(".extern D_001D7388_sda, 4");
__asm__(".extern D_001D738C_sda, 4");
__asm__(".extern D_001D7390_sda, 4");
__asm__(".extern D_001D7394_sda, 4");
__asm__(".extern D_001D7398_sda, 4");
__asm__(".extern D_001D739C_sda, 4");
extern s32 D_001D7360_sda;
extern s32 D_001D7364_sda;
extern s32 D_001D7368_sda;
extern s32 D_001D736C_sda;
extern s32 D_001D7370_sda;
extern s32 D_001D7374_sda;
extern s32 D_001D7378_sda;
extern s32 D_001D737C_sda;
extern s32 D_001D7380_sda;
extern s32 D_001D7384_sda;
extern s32 D_001D7388_sda;
extern s32 D_001D738C_sda;
extern s32 D_001D7390_sda;
extern s32 D_001D7394_sda;
extern s32 D_001D7398_sda;
extern s32 D_001D739C_sda;
__asm__(".extern D_001D73A0_sda, 8");
extern s32 D_001D73A0_sda[2];

extern void level_sound_play_mp(s32, s32, s32);
extern unsigned long texture_tex0_get_us(s32);
extern s32 func_120884(s32);
extern void func_0038C888(u16 *p, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
extern void func_0038C9B8(u16 *p, long a, s32 b, s32 c, unsigned long d, s32 e, f32 f, unsigned long g);
extern void func_00389920(s32);

/* Opens a menu entry's widget: marks it active with a zero timer, picks its layout rectangle values
 * by the player mode (fixed defaults, or the stored sets for modes 2 and 4) and fills a metrics
 * array. */
void help_box_open_mp(void) {
    u16 metrics[16];
    s32 id;
    s32 mode;
    s32 x, y, w, h, e, f, g;
    s32 screenH;

    help_box_mp_us.active = 1;
    help_box_mp_us.timer = 0;
    if (mp_player_settings_us.flag != 0) {
        level_sound_play_mp(0, 1, 0);
    }
    id = help_messages_mp_us[help_box_mp_us.entryIndex].unk00;
    mode = *mp_local_player_count_us;
    x = 0xF0;
    y = 0x1E0;
    w = 0x2C;
    h = D_001D7364_sda + 0x1D4;
    e = D_001D7360_sda + 0x100;
    f = 0x168;
    g = 0x10;
    if (mode == 2) {
        x = D_001D7368_sda;
        y = D_001D736C_sda;
        w = D_001D7370_sda;
        h = D_001D7374_sda;
        e = D_001D7378_sda;
        f = D_001D737C_sda;
        g = D_001D7380_sda;
    } else if (mode == 4) {
        x = D_001D7384_sda;
        y = D_001D7388_sda;
        w = D_001D738C_sda;
        h = D_001D7390_sda;
        e = D_001D7394_sda;
        f = D_001D7398_sda;
        g = D_001D739C_sda;
    }
    func_0038C888(metrics, x, y, w, h, e, f, g, 7);
    metrics[9] |= 0x20;
    metrics[12] = 2;
    metrics[13] = 2;
    func_00389920(1);
    func_0038C9B8(metrics, 0x8066CCFFL, id, -1, texture_tex0_get_us(1), font_current_glyphs_mp_us, 1.0f, 0x80000000UL);
    help_box_mp_us.unk08 = ((s16)metrics[6] >> 1) + 10;
    help_box_mp_us.unk0C = ((s16)metrics[7] >> 1) + 5;
    help_box_mp_us.unk10 = e;
    help_box_mp_us.unk14 = D_001D73A0_sda[mp_player_settings_us.index];
    help_box_mp_us.unk18 = 8;
    help_box_mp_us.unk1C = 8;
    help_box_mp_us.unk48 = 0;
    if (id != 0) {
        help_box_mp_us.unk48 = func_120884(id) * 7;
    }
    screenH = D_L39_00240484;
    help_box_mp_us.unk14 = screenH - 0x3C;
    if (screenH - 0xC < help_box_mp_us.unk14 + help_box_mp_us.unk0C) {
        s32 bottom = help_box_mp_us.unk0C + 0xC;
        help_box_mp_us.unk14 = screenH - bottom;
    }
}
/* localdecomp:end func_L39_005996E0 */
