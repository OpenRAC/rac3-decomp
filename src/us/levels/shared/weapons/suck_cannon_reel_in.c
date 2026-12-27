#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/hero.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `suck_cannon_reel_in` in src/levels/shared/weapons/nitro_blast_update.c: both
 * helper calls take the 60 Hz rates (0.014 -> 0.00972222 and 0.024 -> 0.0166667, x25/36; 0.8 ->
 * 0.666667, x5/6) and the per-frame damping is 0.96 where PAL has 0.952.
 */

#include "vu0.h"
extern struct Hero hero_us;
extern u8 item_weapon_rows_us[];
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern struct WeaponRow weapon_table_l01_us[];
#include "vu0.h"
extern s32 level_current_us;
extern f32 angle_add_us(f32, f32);
extern s32 moby_is_class_500_to_540_us();
extern void fe_func_003C7C38(u8 *);
#include "vu0.h"
#include "structs/shared_weapons_records.h"
#include "structs/sound.h"
#include "structs/globals_weapons.h"
#include "structs/weapon.h"
#include "structs/weapons_types.h"
#include "structs/gameplay_types.h"
extern s32 D_L01_001DD7D0;
extern s32 D_L01_0028F140[];
typedef struct {
    u8 pad_0[0x4];
    s16 health;        
    u8 pad_6[0xF - 0x6];
    u8 takes_hits;     
} SuckCannonReelInDamageRecord;
extern s32 moby_is_class_500_to_540_us(struct Moby *moby);
extern SuckCannonReelInDamageRecord *moby_damage_record_us(struct Moby *moby);

/* localdecomp:start func_L01_00362908 */
__asm__(".extern D_L01_001DD7D0, 4");
extern f32 D_L01_0028F190[];
extern struct ItemXp item_xp_us;
extern struct Hero hero_us __attribute__((section(".sdata")));
extern SuckCannonReelInView challenge_current_index_us;
extern s32 xp_bank_us[];
extern NitroBlastUpdateView D_001D545C_00362908;
__asm__(".extern D_001D545C, 4");
extern u8 moby_kill_counts_us[];
extern s32 kill_bolt_pct_table_flagged_us, kill_bolt_pct_table_us;
extern u8 annihilation_alt_scale_flag_us[];
extern f32 challenge_mode_bolt_scale_alt_us;
__asm__(".extern D_L01_001DAA74, 4");
extern f32 challenge_mode_bolt_scale_by_level_us[];


static __inline__ u8 *hero_00363690(void) {
    return ((u8 *)&hero_us);
}

/* Reels in each moby the Suck Cannon has grabbed: pulls it (and any linked children) towards the
   muzzle, shrinking and spinning it. On arrival, pays the kill's XP to the gun where due, resets
   a crate, plays the sparkles and sound and drops the moby from the list; its class stays held.
   */
void suck_cannon_reel_in_us(struct Moby *self_arg)
{
    struct Moby *self = self_arg;
    extern void moby_point_position_us(void *, s32, void *);
    extern void func_U_L01_00445208(void *, void *, void *, f32, f32, f32);
    extern u8 **moby_linked_moby_ref(u8 *);
    extern f32 angle_add_us(f32, f32);
    extern void mat3_from_euler_vu0_us(void *, void *);
    extern void fe_func_003C7C38(u8 *);
    extern f32 vec_distance_us(void *, void *);
    extern SuckCannonReelInDamageRecord *moby_damage_record_us(struct Moby *);
    extern s32 challenge_kill_bolts(void);
    extern s32 moby_bolt_pct(void *, u16, s16);
    extern s32 challenge_mode_active(void);
    extern s32 moby_is_class_500_to_540_us(struct Moby *);
    extern void crate_deactivate(struct Moby *);
    extern void suck_take_in_sparkles_us(struct Moby *);
    extern s32 fe_func_003A52A0_00363690(s32, s32, void *);
    extern void hud_message_count(s32, s32, s32, s32);
    struct SuckCannonReelVars *vars = self->pvar;
    s32 i;
    for (i = 0; i < D_L01_001DD7D0;) {
        s32 next = i + 1;
        u8 **slot = (u8 **)&D_L01_0028F140[i];

        if (*slot) {
            u8 **group;
            ((struct SuckCannonReelInSlot *)*slot)->unk_34 |= 2;
            moby_point_position_us(self, 0, (&vars->muzzle));
            func_U_L01_00445208(*slot + 0x10, (&vars->muzzle), &D_L01_0028F190[i],
                0.00972222257f, 0.0166666675f, 0.666666687f);
            ((struct SuckCannonReelInSlot *)*slot)->unk_2C *= 0.97f;
            group = moby_linked_moby_ref(*slot);
            if (group) {
                u8 **children = group;
                s32 j;
                for (j = 0; j < 4; j++, children++) {
                    if (*children) {
                        func_U_L01_00445208(*children + 0x10, (&vars->muzzle), &D_L01_0028F190[i],
                            0.00972222257f, 0.0166666675f, 0.666666687f);
                        ((struct SuckCannonReelInChildren *)*children)->angle3 = angle_add_us(((struct SuckCannonReelInChildren *)*children)->angle3, 0.3f);
                        ((struct SuckCannonReelInChildren *)*children)->angle = angle_add_us(((struct SuckCannonReelInChildren *)*children)->angle, 0.1f);
                        ((struct SuckCannonReelInChildren *)*children)->angle2 = angle_add_us(((struct SuckCannonReelInChildren *)*children)->angle2, -0.2f);
                        ((struct SuckCannonReelInChildren *)*children)->unk_2C *= 0.959999979f;
                        mat3_from_euler_vu0_us(*children + 0xC0, *children + 0xF0);
                    }
                }
            }
            ((struct SuckCannonReelInDL01 *)D_L01_0028F140[i])->angle3 = angle_add_us(((struct SuckCannonReelInDL01 *)D_L01_0028F140[i])->angle3, 0.3f);
            ((struct SuckCannonReelInDL01 *)D_L01_0028F140[i])->angle = angle_add_us(((struct SuckCannonReelInDL01 *)D_L01_0028F140[i])->angle, 0.1f);
            ((struct SuckCannonReelInDL01 *)D_L01_0028F140[i])->angle2 = angle_add_us(((struct SuckCannonReelInDL01 *)D_L01_0028F140[i])->angle2, -0.2f);
            mat3_from_euler_vu0_us(((u8 *)D_L01_0028F140[i]) + 0xC0, ((u8 *)D_L01_0028F140[i]) + 0xF0);
            fe_func_003C7C38(((u8 *)D_L01_0028F140[i]));
            if (((u8 *)D_L01_0028F140[i]) && (vec_distance_us(((u8 *)D_L01_0028F140[i]) + 0x10, (&vars->muzzle)) < 0.1f ||
                ((struct Hero *)hero_00363690())->state == 0x35 || ((struct Hero *)hero_00363690())->state == 0x36)) {
                u8 *record;
                ((struct SuckCannonReelInDL01 *)D_L01_0028F140[i])->unk_34 &= 0xFFFD;
                record = (u8 *)moby_damage_record_us((struct Moby *)(D_L01_0028F140[i]));
                if (record) {
                    record[0x2E] = 1;
                    record[0x30] = 1;
                    if ((u32)challenge_current_index_us.val < 41) {
                        if (challenge_current_index_us.val != 9) item_xp_us.total += challenge_kill_bolts();
                    } else if (challenge_current_index_us.val != 9) {
                        u32 id = ((DataView *)D_L01_0028F140[i])->unk_B2;
                        s32 packed = moby_kill_counts_us[((s16)id >> 1) + (D_001D545C_00362908.val << 10)];
                        s32 bonus = (xp_bank_us[0] + 49) / 50;
                        s32 reward;
                        if (((id & 1) && ((packed >> 4) & 8)) || (!(id & 1) && (packed & 8)))
                            reward = moby_bolt_pct(&kill_bolt_pct_table_flagged_us, ((struct SuckCannonReelInDL01 *)D_L01_0028F140[i])->unk_B6, ((struct SuckCannonReelInDL01 *)D_L01_0028F140[i])->uid);
                        else
                            reward = moby_bolt_pct(&kill_bolt_pct_table_us, ((struct SuckCannonReelInDL01 *)D_L01_0028F140[i])->unk_B6, ((struct SuckCannonReelInDL01 *)D_L01_0028F140[i])->uid);
                        reward <<= hero_00363690()[0x28C8];
                        if (challenge_mode_active()) {
                            f32 value = reward;
                            s32 r = (level_current_us != 7 || !annihilation_alt_scale_flag_us[0]) ? (s32)(value * challenge_mode_bolt_scale_by_level_us[level_current_us]) : (s32)(value * challenge_mode_bolt_scale_alt_us);
                            reward = r;
                        }
                        item_xp_us.total += reward + bonus;
                    }
                }
                if (moby_is_class_500_to_540_us((struct Moby *)((u8 *)D_L01_0028F140[i]))) {
                    struct Moby *m = ((u8 *)D_L01_0028F140[i]);
                    struct SuckCannonReel2Vars *p;
                    qzero(&m->rotation);
                    m->hit = 255;
                    m->scale = m->pclass->scale;
                    p = m->pvar;
                    p->unk_12C = 0;
                    if ((u8 *)&p->unk_D0->bsphere) {
                        struct SoundSlot *child = (struct SoundSlot *)p->unk_D0->pvar;
                        *(u32 *)&child->owner |= 0x14;
                    }
                    crate_deactivate(m);
                }
                suck_take_in_sparkles_us(self);
                fe_func_003A52A0_00363690(1, 0, self);
                { struct WeaponRow *g = &weapon_table_l01_us[item_weapon_rows_us[0x87]]; if (g->level >= 4) hud_message_count(0x11F4, 1, -1, 0); else hud_message_count(0x11F3, 1, -1, 0); }
                D_L01_0028F140[i] = 0;
            }
        }
        i = next;
    }
}
/* localdecomp:end func_L01_00362908 */
