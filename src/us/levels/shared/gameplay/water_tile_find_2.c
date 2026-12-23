#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

extern u8 hero_us[];
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec4_004C4AD8;
typedef struct { u8 a; u8 b; u8 pad[238]; } Ent_004C4F88;
typedef struct {
    u8 pad0[4608];
    s32 f4608;
    u8 pad4612[36];
    s32 f4648;
} HeroHeldItemView;
typedef struct {
    u8 pad0[16];
    f32 x;
    f32 y;
    f32 z;
    u8 pad1C[20];
    u8 b30;
    u8 pad31[3];
    u16 h34;
    u8 pad36[98];
    s32 f98;
} DisplayMoby;

/* NTSC-U counterpart of func_L01_004C9500. Initialises the preview timer in 60 Hz frames. */
/* localdecomp:start func_L01_004C5950 */
typedef int Q_004C9500 __attribute__((mode(TI)));
typedef struct { u8 p0[0x24]; s32 f24; u8 p28[0x44]; s32 f6C; u8 p70[0x24]; s32 f94; } S_004C9500;
extern S_004C9500 D_001CCFD0_004C9500;
extern u16 upgrade_fade_frames_us;
__asm__(".extern D_L01_001DB044, 4");
extern s32 D_L01_001DB028;
__asm__(".extern D_L01_001DB028, 4");
extern s32 D_L01_001DB024_004C5950;
__asm__(".extern D_L01_001DB024_004C5950, 4");
extern u8 hero_position_us[];
typedef struct {
    s16 state;
    s16 timer;
    f32 step;
    s16 item;
    s16 item2;
    u8 flag0C;
    u8 flag0D;
    s16 flag0E;
    Q_004C9500 position;
    Q_004C9500 rotation;
    u8 *moby;
    u8 flag34;
    u8 flag35;
    s16 fade;
} WeaponUpgradeState;
extern WeaponUpgradeState D_L01_001E1180_004C9500 __attribute__((section(".sdata")));
extern u8 shield_charger_weapon_row_us[];
extern u8 item_weapon_rows_us[];
extern Ent_004C4F88 weapon_table_l01_us[];
/* Sets up the preview position, rotation, sound and moby for the selected item. */
void weapon_upgrade_setup_us(void) {
    extern void func_0039DAE0(s32, s32);
    extern void func_003BD360(void *);
    extern DisplayMoby *display_moby_spawn(void *, s32);
    extern u8 *display_moby_set_class(s32, s32, u8 *);
    Vec4_004C4AD8 v;
    S_004C9500 *state=&D_001CCFD0_004C9500;
    s32 frames=upgrade_fade_frames_us;
    s32 level;

    D_L01_001E1180_004C9500.position=*(Q_004C9500 *)(hero_us+0x80);
    D_L01_001E1180_004C9500.rotation=*(Q_004C9500 *)(hero_us+0x90);
    D_L01_001E1180_004C9500.timer=frames;
    D_L01_001E1180_004C9500.state=0;
    D_L01_001E1180_004C9500.step=1.0f/(f32)D_L01_001E1180_004C9500.timer;
    if(state->f6C==0 && state->f24==-1 && state->f94==0) {
        func_0039DAE0(0xEB7,0);
        D_L01_001DB028=0;
        D_L01_001DB024_004C5950=1;
    }
    D_L01_001E1180_004C9500.flag0C=0;
    D_L01_001E1180_004C9500.flag0D=0;
    if (D_L01_001E1180_004C9500.item == 22) {
        u8 *row=(u8 *)&weapon_table_l01_us[shield_charger_weapon_row_us[0]];
        D_L01_001E1180_004C9500.moby=(u8 *)display_moby_set_class(*(s32 *)(row+16),-1,0);
        D_L01_001E1180_004C9500.flag35=0;
    } else if (D_L01_001E1180_004C9500.item == 87) {
        DisplayMoby *m;
        u8 *row=(u8 *)&weapon_table_l01_us[item_weapon_rows_us[0x57]];
        DisplayMoby *old=(DisplayMoby *)((HeroHeldItemView *)(hero_us+*(s32 *)(row+8)*80))->f4608;
        if(old!=0 && *(s16 *)((u8 *)old+0xAA)==0x1852) func_003BD360(old);
        *(Q_004C9500 *)&v=0;
        v.x=5.0f;
        v.y=5.0f;
        v.z=5.0f;
        v.w=1.0f;
        D_L01_001E1180_004C9500.moby=(u8 *)display_moby_spawn(&v,0);
        m=(DisplayMoby *)display_moby_set_class(0x1ADA,-1,D_L01_001E1180_004C9500.moby);
        D_L01_001E1180_004C9500.moby=(u8 *)m;
        D_L01_001E1180_004C9500.flag35=0;
        {
            u8 *row=(u8 *)&weapon_table_l01_us[item_weapon_rows_us[0x57]];
            level=row[1];  /* the weapon's level */
        }
        if(level>=4) *(s16 *)((u8 *)m+0x7C)=5;
        if((u32)(level-1)<3) *(s16 *)(D_L01_001E1180_004C9500.moby+0x7C)=9;
        else if(level==0) *(s16 *)(D_L01_001E1180_004C9500.moby+0x7C)=1;
    } else {
        u8 *row=(u8 *)&weapon_table_l01_us[item_weapon_rows_us[D_L01_001E1180_004C9500.item]];
        D_L01_001E1180_004C9500.flag35=1;
        D_L01_001E1180_004C9500.moby=(u8 *)((HeroHeldItemView *)(hero_us+*(s32 *)(row+8)*80))->f4608;
    }
}
/* localdecomp:end func_L01_004C5950 */
