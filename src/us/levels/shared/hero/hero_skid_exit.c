#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_00507268 (src/levels/shared/L01_005063E8.c). */
#include "common.h"
extern u8 hero_us[];
extern void hero_anim_set(s32, s32, f32);
extern u8 hero_us[];
extern u8 hero_us[];
extern s32 hero_item_in_slot(s32 slot);
extern void hero_anim_set(s32, s32, f32);
extern void func_L01_004FC518_00503310(s32, s32);
extern u8 hero_us[];
extern s32 hero_item_in_slot(s32);
extern void func_L01_004FC518_00503310(s32, s32);
extern u8 hero_us[];

/* localdecomp:start func_L01_00503310 */
typedef struct {
    u8 p0[0x160]; f32 f160; u8 p164[0x1B4-0x164]; f32 f1B4;
    u8 p1B8[0xE78-0x1B8]; s32 fE78; u8 pE7C[8]; s32 fE84;
    u8 pE88[0x25E9-0xE88]; u8 b25E9; u8 p25EA; u8 b25EB;
    u8 p25EC[0x2830-0x25EC]; s32 f2830, f2834; u8 p2838[0x2874-0x2838]; s16 h2874;
} HeroSkidFire;
/* 0xF0 bytes per row; the handle is the row's one field this function reads. */
typedef struct {u8 pad[0x24]; s32 handle; u8 tail[0xF0-0x28];} Row_00507268;
extern Row_00507268 weapon_table_l01_us[];
extern u8 item_weapon_rows_us[];
extern u8 hero_us[];
s32 func_L01_00503310(void) {
    extern s32 hero_item_in_slot(s32);
    extern void hero_fire_stop(s32);
    extern void func_L01_004FC518_00503310(s32,s32);
    extern void func_003BF640(void *,f32);
    extern void hero_anim_set(s32,s32,f32);
    HeroSkidFire *hero=(HeroSkidFire *)hero_us;
    s32 item, handle;
    if(!hero->b25E9) return 0;
    if(!hero->b25EB) return 0;
    if(hero->h2874) return 0;
    item=hero_item_in_slot(0);
    if(item!=hero->f2834) {hero_fire_stop(item);return 0;}
    handle=((Row_00507268 *)weapon_table_l01_us)[item_weapon_rows_us[item]].handle;
    /* The file declares this void; retail tests its result, so call it through a
       returning pointer the way func_L01_00506E30 does. */
    if(((s32 (*)(s32,s32))func_L01_004FC518_00503310)(0,0)) {
        func_003BF640(&hero->f160,0.0250000022f);
        if(0.0250000022f<hero->f1B4) hero->f1B4=0.0250000022f;
        hero_anim_set(handle,0,11.0f);
        if(hero->fE78) hero->fE84=1;
        hero->f2830=handle;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_00503310 */
