#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"
#include "structs/sound.h"

/*
 * NTSC-U version of `arena_weapon_exhausted` in
 * src/levels/07_annihilation_nation/gameplay/arena_wall_turn.c: 60 Hz delays 120/180/165 (PAL
 * 100/150/137), NTSC-U level data addresses.
 */
/* The PAL C with only the NTSC-U names and delays swapped $s2/$s3 (the %hi pseudos of `item_weapon_rows_us` and the
 * item table): gcse numbers them by hash(name) mod S, struct SoundSlot = 93 there; the u8 owned/level helpers add the
 * insns at gcse that give struct SoundSlot = 95, retail's order (dead-set probe: +4..+7 matched). */
/* localdecomp:start func_L07_00332D68 */
extern s32 D_L07_001DF458_00332D68;
extern u8 *D_L07_001DF41C_00332D68;
extern ArenaWeaponClassList arena_forced_weapon_classes_us;
__asm__(".extern D_L07_001DD148, 16");
__asm__(".extern D_L07_001DF458_00332D68, 4");
__asm__(".extern D_L07_001DF41C_00332D68, 16");
extern u8 item_weapon_rows_us[];
extern s32 item_ammo_us[];
extern u8 annihilation_item_table_us[];
extern u16 *annihilation_group_members_us[];
extern s32 count_nonzero_entries(void);
extern s32 arena_any_moby_of_classes(s32 *);
/* the item row of id: owned (h84 != 0) and its level */
static inline u8 has_00332D68(s32 id) {
    return ((ArenaItemLevelView *)annihilation_item_table_us)[item_weapon_rows_us[id]].unk_84 != 0;
}

static inline u8 level_00332D68(s32 id) {
    return ((ArenaItemLevelView *)annihilation_item_table_us)[item_weapon_rows_us[id]].level;
}

/* Returns 1 once a forced weapon has been useless for a while: out of ammo for more than a delay,
   and for some weapons only after what they placed or spawned is gone. The delay and the classes
   checked depend on the item and its level. */
s32 arena_weapon_exhausted_us(struct Moby *obj, s32 id) {
    struct ArenaVars *vars=obj->pvar;
    s32 mode;
    s32 delay;
    ArenaWeaponClassList ids;
    if (!has_00332D68(id) && id!=0x87) return 0;
    if (item_ammo_us[id]>0) {
        vars->timer=0;
        return 0;
    }
    mode=0;
    ids=arena_forced_weapon_classes_us;
    delay=120;
    switch(id) {
    case 0x7F: {
        s32 level=level_00332D68(0x7F);
        delay=180;
        if(level>=3) {
            ids.ids[0]=0x307;
            mode=2;
            if(level>=4) ids.ids[1]=0x1CB8;
        } else mode=1;
        break;
    }
    case 0x47: mode=1; delay=165; break;
    case 0x87: {
        u16 *q;
        u8 *e;
        if(obj->state!=6 || count_nonzero_entries()) {
            vars->timer=0;
            return 0;
        }
        
        for(q=annihilation_group_members_us[vars->unk_34]; (vars->unk_34&255)!=255 && vars->unk_34<=D_L07_001DF458_00332D68 && q && ((s16)q[-1]>=0 || q==annihilation_group_members_us[vars->unk_34]); q++) {
            e=D_L07_001DF41C_00332D68+((*q&0x7FFF)<<8);
            if(!e) break;
            if(e[0x20]!=1) {
                vars->timer=0;
                return 0;
            }
        }
        mode=2;
        if(level_00332D68(0x87)>=4) ids.ids[0]=0x1893;
        else ids.ids[0]=0x1872;
        break;
    }
    case 0x4F: mode=2; ids.ids[0]=0x1867; break;
    case 0x5F: mode=2; ids.ids[0]=0x186B; break;
    case 0x8F: return 0;
    }
    switch(mode) {
    case 0: return 1;
    case 2: if(arena_any_moby_of_classes(ids.ids)) return 0;
    case 1:
        if(++vars->timer>delay) return 1;
        break;
    }
    return 0;
}
/* localdecomp:end func_L07_00332D68 */
