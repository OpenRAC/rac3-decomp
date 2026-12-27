#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/shared_gameplay_records.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/weapon.h"
#include "structs/gameplay_types.h"
#include "structs/stream.h"

extern struct Hero hero_us;
typedef struct {
    u8 pad0[4608];
    s32 f4608;
    u8 pad4612[36];
    s32 f4648;
} HeroHeldItemView;

/*
 * NTSC-U version of `weapon_upgrade_setup` in src/levels/shared/gameplay/water_tile_find.c:
 * initialises the preview timer in 60 Hz frames.
 */
/* localdecomp:start func_L01_004C5950 */
extern StreamState D_001CCFD0_004C9500;
extern u16 upgrade_fade_frames_us;
__asm__(".extern D_L01_001DB044, 4");
extern s32 D_L01_001DB028;
__asm__(".extern D_L01_001DB028, 4");
extern s32 D_L01_001DB024_004C5950;
__asm__(".extern D_L01_001DB024_004C5950, 4");
extern WaterTileFindWeaponUpgradeState D_L01_001E1180_004C9500 __attribute__((section(".sdata")));
extern u8 shield_charger_weapon_row_us[];
extern u8 item_weapon_rows_us[];
extern struct WeaponRow weapon_table_l01_us[];
/* Sets up the preview position, rotation, sound and moby for the selected item. */
void weapon_upgrade_setup_us(void) {
    extern void stream_voice_request_us(s32, s32);
    extern void moby_remove_us(void *);
    extern struct Moby *display_moby_spawn(void *, s32);
    extern u8 *display_moby_set_class(s32, s32, u8 *);
    vu0_v4 v;
    StreamState *state=&D_001CCFD0_004C9500;
    s32 frames=upgrade_fade_frames_us;
    s32 level;

    D_L01_001E1180_004C9500.position=*(vu0_q *)&hero_us.pos;
    D_L01_001E1180_004C9500.rotation=*(vu0_q *)&hero_us.rot;
    D_L01_001E1180_004C9500.timer=frames;
    D_L01_001E1180_004C9500.state=0;
    D_L01_001E1180_004C9500.step=1.0f/(f32)D_L01_001E1180_004C9500.timer;
    if(state->channels[1].handle==0 && state->voice_request==-1 && state->channels[2].handle==0) {
        stream_voice_request_us(0xEB7,0);
        D_L01_001DB028=0;
        D_L01_001DB024_004C5950=1;
    }
    D_L01_001E1180_004C9500.flag0C=0;
    D_L01_001E1180_004C9500.flag0D=0;
    if (D_L01_001E1180_004C9500.item == 22) {
        struct WeaponUpgradeSetupRow *row=(struct WeaponUpgradeSetupRow *)&weapon_table_l01_us[shield_charger_weapon_row_us[0]];
        D_L01_001E1180_004C9500.moby=display_moby_set_class(row->class_id,-1,0);
        D_L01_001E1180_004C9500.flag35=0;
    } else if (D_L01_001E1180_004C9500.item == 87) {
        struct Moby *m;
        struct WeaponUpgradeSetupRow *row=(struct WeaponUpgradeSetupRow *)&weapon_table_l01_us[item_weapon_rows_us[0x57]];
        struct Moby *old=(struct Moby *)((HeroHeldItemView *)(((u8 *)&hero_us)+row->unk_08*80))->f4608;
        if(old!=0 && old->oclass==0x1852) moby_remove_us(old);
        *(vu0_q *)&v=0;
        v.x=5.0f;
        v.y=5.0f;
        v.z=5.0f;
        v.w=1.0f;
        D_L01_001E1180_004C9500.moby=(u8 *)display_moby_spawn(&v,0);
        m=(struct Moby *)display_moby_set_class(0x1ADA,-1,D_L01_001E1180_004C9500.moby);
        D_L01_001E1180_004C9500.moby=(u8 *)m;
        D_L01_001E1180_004C9500.flag35=0;
        {
            struct WeaponUpgradeSetupRow *row=(struct WeaponUpgradeSetupRow *)&weapon_table_l01_us[item_weapon_rows_us[0x57]];
            level=row->level;  /* the weapon's level */
        }
        if(level>=4) m->bangles=5;
        if((u32)(level-1)<3) ((struct Moby *)D_L01_001E1180_004C9500.moby)->bangles=9;
        else if(level==0) ((struct Moby *)D_L01_001E1180_004C9500.moby)->bangles=1;
    } else {
        struct WeaponUpgradeSetupRow *row=(struct WeaponUpgradeSetupRow *)&weapon_table_l01_us[item_weapon_rows_us[D_L01_001E1180_004C9500.item]];
        D_L01_001E1180_004C9500.flag35=1;
        D_L01_001E1180_004C9500.moby=(u8 *)((HeroHeldItemView *)(((u8 *)&hero_us)+row->unk_08*80))->f4608;
    }
}
/* localdecomp:end func_L01_004C5950 */
