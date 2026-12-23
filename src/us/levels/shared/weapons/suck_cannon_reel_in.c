#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L01_00363690 (src/levels/shared/L01_0035F480.c): both helper calls take the
 * 60 Hz rates (0.014 -> 0.00972222 and 0.024 -> 0.0166667, x25/36; 0.8 -> 0.666667, x5/6) and the
 * per-frame damping is 0.96 where PAL has 0.952. */
typedef int s128 __attribute__((mode(TI)));
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) S_38C110v;

#include "vu0.h"
typedef struct {
    f32 x, y, z;
    u8 pad0C[8];
    s32 timer;      
    f32 scale;      
    s32 timer2;     
    s32 ammo;       
    u8 pad24[4];
    s32 x28;        
    u8 pad2C[8];
    f32 glow;       
    s32 big;        
} Vars_0035F480;
typedef struct Moby_0035F480 {
    u8 pad00[0x10];
    S_38C110v pos;
    u8 state;
    u8 pad21[0x13];
    u16 mode;
    u8 pad36[0x32];
    Vars_0035F480 *vars;
    u8 pad6C[0x3E];
    s16 oclass;
} Moby_0035F480;
typedef struct { u8 pad[0x80]; f32 x, y; u8 pad88[0x25C0 - 0x88]; Moby_0035F480 *moby; } Hero_0035F480;
typedef struct { u8 pad[0x140]; f32 x, y; } Cam_0035F480;
typedef struct { S_38C110v pos; u8 pad10[0x10]; f32 shake; u8 pad24[4]; s32 x28; s32 x2c; } Shake_0035F480;
typedef struct { u8 p0; u8 kind; u8 pad2[0x6A]; f32 damage; u8 pad70[0x80]; } Row_0035F480;
typedef struct {
    S_38C110v vec; u8 *attacker; u8 pad14[4]; u8 b18; u8 b19; s16 source_class; s32 pad1C; s32 flag; u8 pad24[0x0C];
} Info_0035F480;
extern u8 hero_us[];
extern u8 item_weapon_rows_us[];
#include "vu0.h"
typedef struct { f32 x,y,z,w; } __attribute__((aligned(16))) V_0035FEC8;
typedef struct { u8 pad; u8 kind; u8 rest[238]; } Row_0035FEC8;
#include "vu0.h"
typedef struct {
    vu0_v4 p[4];
    s32 color[4];
    f32 uv[8];
    long zero, texture, state, mode;
} Packet_00360398;
typedef struct { u8 first; u8 kind; u8 pad[238]; } Weapon_00360398;
#include "vu0.h"
typedef struct {
    u8 pad00[0x18];
    f32 f18;
    u8 pad1C[0x14];
    f32 f30;
    f32 f34;
} S_00360A48;
typedef struct {
    vu0_v4 p[4];
    s32 c40, c44, c48, c4C;
    f32 uv[4][2];
    long tag0, texture, tag1, tag2;
} Strip_00360A48;
typedef struct { u8 p0; u8 kind; u8 pad[0xEE]; } Gun_00360A48;
#include "vu0.h"
typedef struct { u8 pad0; u8 active; u8 pad2[238]; } Row_00361690;
#include "vu0.h"
typedef struct {
    S_38C110v p[4];
    s32 c40,c44,c48,c4C;
    f32 uv[4][2];
    unsigned long tag0, texture, tag1, tag2;
} Strip_00361AC0;
typedef struct { u8 p0; u8 kind; u8 pad[0xEE]; } Gun_00361AC0;
extern Gun_00361AC0 weapon_table_l01_us[];
typedef struct { u8 pad[0x25C0]; u8 *moby; } Hero_00361AC0;
#include "vu0.h"
typedef struct {
    S_38C110v p[4];
    s32 c40,c44,c48,c4C;
    f32 uv[4][2];
    unsigned long tag0, texture, tag1, tag2;
} Strip_00361D60;
typedef struct { u8 pad[0x25C0]; u8 *moby; } Hero_00361D60;
typedef struct {
    vu0_v4 v0;
    u8 p10[0x20];
    vu0_v4 v30;
    u8 p40[4];
    s32 w44;
    s32 w48;
    s32 w4C;
    s32 w50;
    s32 w54;
    s32 w58;
} S_00361FA8;
typedef struct { u8 pad[0x25C0]; u8 *moby; } Hero_00361FA8;
extern s32 level_current_us;
extern f32 fe_func_0038DAB8(f32, f32);
extern s32 fe_func_003C4B50();
typedef struct {
    s128 velocity;        
    u8 pad_10[0x40 - 0x10];
    s32 ticks;            
    u8 pad_44[4];
    s32 timer;            
    u8 pad_4C[4];
    s32 eruptor;          
    void *target;         
    s32 flag_58;          
} NitroVars_362610;
typedef struct {
    u8 pad_0[0x10];
    s128 position;        
    u8 state;             
    u8 pad_21[0x24 - 0x21];
    u8 *pclass;           
    u8 pad_28[0x2C - 0x28];
    f32 scale;            
    u8 update_dist;       
    u8 drawn;             
    s16 draw_dist;        
    u8 pad_34[0x68 - 0x34];
    NitroVars_362610 *vars; 
    u8 pad_6C[0xF0 - 0x6C];
    f32 rotation[4];      
} NitroMoby_362610;
extern void fe_func_003C7C38(u8 *);
#include "vu0.h"
typedef struct {
    u8 pad00[4];
    s32 w4;
    u8 pad08[8];
    vu0_v4 pos;
    f32 f20;
    u8 pad24[0x10];
    s32 w34;
    f32 f38;
    u8 pad3C[4];
    vu0_v4 v40;
    s32 w50;
    s32 w54;
    f32 f58;
} S_00362758;
typedef struct {
    u8 pad0[0x1210];
    s32 w1210;
    u8 pad1214[0xC];
    s32 w1220;
    u8 pad1224[0x3A8];
    s32 w15cc;
    u8 pad15d0[0x20];
    f32 f15f0;
    u8 pad15f4[0xBC];
    s32 w16b0;
    u8 pad16b4[0x20];
    s32 w16d4;
    s32 w16d8;
    u8 pad16dc[0xEE4];
    u8 *moby;
    s32 st;
    u8 pad25c8[0x20];
    unsigned long fl;
} H_00362758;
typedef struct { u8 p0; u8 b1; u8 pad2[0x6A]; f32 f6c; u8 pad70[0x80]; } Row_00362758;
extern s32 D_L01_001DD7D0;
extern s32 D_L01_001DD7D0;
extern s32 D_L01_001DD7D0;
extern s32 D_L01_0028F140[];
typedef struct {
    u8 pad_0[0x18];
    u8 b18;            
    u8 b19;            
    s16 source_class;  
    u8 pad_1C[0x30 - 0x1C];
} DamageInfo_3631C8;
typedef struct {
    u8 pad_0[0x4];
    s16 health;        
    u8 pad_6[0xF - 0x6];
    u8 takes_hits;     
} DamageRecord_3631C8;
typedef struct Moby_3631C8 {
    u8 pad_0[0x24];
    u8 *pclass;        
    u8 pad_28[0x68 - 0x28];
    u8 *vars;          
    u8 pad_6C[0x98 - 0x6C];
    void *coll_record; 
    u8 pad_9C[0xAA - 0x9C];
    s16 class_id;      
} Moby_3631C8;
typedef struct {
    u8 pad_0[0x18];
    Moby_3631C8 *moby; 
} CollHit_3631C8;
typedef struct {
    u8 pos[0x20];      
} SuckPoint_3631C8;
extern u8 hero_us[];
extern s32 D_L01_001DD7D0;
extern s32 D_L01_0028F140[];
extern s32 fe_func_003C4B50(Moby_3631C8 *moby);
extern DamageRecord_3631C8 *fe_func_00382348(Moby_3631C8 *moby);

/* localdecomp:start func_L01_00362908 */
extern s32 D_L01_001DD7D0;
__asm__(".extern D_L01_001DD7D0, 4");
extern s32 D_L01_0028F140[];
extern f32 D_L01_0028F190[];
typedef struct { u8 pad[0x21C]; s32 total; } Stats_00363690;
extern Stats_00363690 item_xp_us;
extern u8 hero_us[] __attribute__((section(".sdata")));
typedef struct { s32 val; } S_7BE0; extern S_7BE0 challenge_current_index_us;
extern s32 xp_bank_us[];
typedef struct { s32 val; } S_545C; extern S_545C D_001D545C_00362908;
extern s32 level_current_us;
__asm__(".extern D_001D545C, 4");
extern u8 moby_kill_counts_us[];
extern s32 kill_bolt_pct_table_flagged_us, kill_bolt_pct_table_us;
extern u8 annihilation_alt_scale_flag_us[];
extern f32 challenge_mode_bolt_scale_alt_us;
__asm__(".extern D_L01_001DAA74, 4");
extern f32 challenge_mode_bolt_scale_by_level_us[];
static __inline__ u8 *hero_00363690(void) {
    return hero_us;
}

void suck_cannon_reel_in_us(void *self_arg)
{
    u8 *self = (u8 *)self_arg;
    extern void fe_func_003C2F58(void *, s32, void *);
    extern void func_U_L01_00445208(void *, void *, void *, f32, f32, f32);
    extern u8 **moby_linked_moby_ref(u8 *);
    extern f32 fe_func_0038DAB8(f32, f32);
    extern void fe_func_0038D308(void *, void *);
    extern void fe_func_003C7C38(u8 *);
    extern f32 fe_func_0038CF00(void *, void *);
    extern DamageRecord_3631C8 *fe_func_00382348(Moby_3631C8 *);
    extern s32 challenge_kill_bolts(void);
    extern s32 moby_bolt_pct(void *, u16, s16);
    extern s32 challenge_mode_active(void);
    extern s32 fe_func_003C4B50(Moby_3631C8 *);
    extern void crate_deactivate(u8 *);
    extern void suck_take_in_sparkles_us(u8 *);
    extern s32 fe_func_003A52A0_00363690(s32, s32, void *);
    extern void func_L01_0044ED38(s32, s32, s32, s32);
    u8 *vars = *(u8 **)(self + 0x68);
    s32 i;
    for (i = 0; i < D_L01_001DD7D0;) {
        s32 next = i + 1;
        u8 **slot = (u8 **)&D_L01_0028F140[i];

        if (*slot) {
            u8 **group;
            *(u16 *)(*slot + 0x34) |= 2;
            fe_func_003C2F58(self, 0, (vars + 0x10));
            func_U_L01_00445208(*slot + 0x10, (vars + 0x10), &D_L01_0028F190[i],
                0.00972222257f, 0.0166666675f, 0.666666687f);
            *(f32 *)(*slot + 0x2C) *= 0.97f;
            group = moby_linked_moby_ref(*slot);
            if (group) {
                u8 **children = group;
                s32 j;
                for (j = 0; j < 4; j++, children++) {
                    if (*children) {
                        func_U_L01_00445208(*children + 0x10, (vars + 0x10), &D_L01_0028F190[i],
                            0.00972222257f, 0.0166666675f, 0.666666687f);
                        *(f32 *)(*children + 0xF8) = fe_func_0038DAB8(*(f32 *)(*children + 0xF8), 0.3f);
                        *(f32 *)(*children + 0xF0) = fe_func_0038DAB8(*(f32 *)(*children + 0xF0), 0.1f);
                        *(f32 *)(*children + 0xF4) = fe_func_0038DAB8(*(f32 *)(*children + 0xF4), -0.2f);
                        *(f32 *)(*children + 0x2C) *= 0.959999979f;
                        fe_func_0038D308(*children + 0xC0, *children + 0xF0);
                    }
                }
            }
            *(f32 *)(((u8 *)D_L01_0028F140[i]) + 0xF8) = fe_func_0038DAB8(*(f32 *)(((u8 *)D_L01_0028F140[i]) + 0xF8), 0.3f);
            *(f32 *)(((u8 *)D_L01_0028F140[i]) + 0xF0) = fe_func_0038DAB8(*(f32 *)(((u8 *)D_L01_0028F140[i]) + 0xF0), 0.1f);
            *(f32 *)(((u8 *)D_L01_0028F140[i]) + 0xF4) = fe_func_0038DAB8(*(f32 *)(((u8 *)D_L01_0028F140[i]) + 0xF4), -0.2f);
            fe_func_0038D308(((u8 *)D_L01_0028F140[i]) + 0xC0, ((u8 *)D_L01_0028F140[i]) + 0xF0);
            fe_func_003C7C38(((u8 *)D_L01_0028F140[i]));
            if (((u8 *)D_L01_0028F140[i]) && (fe_func_0038CF00(((u8 *)D_L01_0028F140[i]) + 0x10, (vars + 0x10)) < 0.1f ||
                *(s32 *)(hero_00363690() + 0x25C4) == 0x35 || *(s32 *)(hero_00363690() + 0x25C4) == 0x36)) {
                u8 *record;
                *(u16 *)(((u8 *)D_L01_0028F140[i]) + 0x34) &= 0xFFFD;
                record = (u8 *)fe_func_00382348((Moby_3631C8 *)((u8 *)D_L01_0028F140[i]));
                if (record) {
                    record[0x2E] = 1;
                    record[0x30] = 1;
                    if ((u32)challenge_current_index_us.val < 41) {
                        if (challenge_current_index_us.val != 9) item_xp_us.total += challenge_kill_bolts();
                    } else if (challenge_current_index_us.val != 9) {
                        u32 id = *(u16 *)(((u8 *)D_L01_0028F140[i]) + 0xB2);
                        s32 packed = moby_kill_counts_us[((s16)id >> 1) + (D_001D545C_00362908.val << 10)];
                        s32 bonus = (xp_bank_us[0] + 49) / 50;
                        s32 reward;
                        if (((id & 1) && ((packed >> 4) & 8)) || (!(id & 1) && (packed & 8)))
                            reward = moby_bolt_pct(&kill_bolt_pct_table_flagged_us, *(u16 *)(((u8 *)D_L01_0028F140[i]) + 0xB6), *(s16 *)(((u8 *)D_L01_0028F140[i]) + 0xB2));
                        else
                            reward = moby_bolt_pct(&kill_bolt_pct_table_us, *(u16 *)(((u8 *)D_L01_0028F140[i]) + 0xB6), *(s16 *)(((u8 *)D_L01_0028F140[i]) + 0xB2));
                        reward <<= hero_00363690()[0x28C8];
                        if (challenge_mode_active()) {
                            f32 value = reward;
                            s32 r = (level_current_us != 7 || !annihilation_alt_scale_flag_us[0]) ? (s32)(value * challenge_mode_bolt_scale_by_level_us[level_current_us]) : (s32)(value * challenge_mode_bolt_scale_alt_us);
                            reward = r;
                        }
                        item_xp_us.total += reward + bonus;
                    }
                }
                if (fe_func_003C4B50((Moby_3631C8 *)((u8 *)D_L01_0028F140[i]))) {
                    u8 *m = ((u8 *)D_L01_0028F140[i]);
                    u8 *p;
                    qzero(m + 0xF0);
                    m[0xA8] = 255;
                    *(f32 *)(m + 0x2C) = *(f32 *)(*(u8 **)(m + 0x24) + 0x24);
                    p = *(u8 **)(m + 0x68);
                    *(s32 *)(p + 0x12C) = 0;
                    if (*(u8 **)(p + 0xD0)) {
                        u8 *child = *(u8 **)(*(u8 **)(p + 0xD0) + 0x68);
                        *(u32 *)(child + 0xDC) |= 0x14;
                    }
                    crate_deactivate(m);
                }
                suck_take_in_sparkles_us(self);
                fe_func_003A52A0_00363690(1, 0, self);
                { Gun_00361AC0 *g = &weapon_table_l01_us[item_weapon_rows_us[0x87]]; if (g->kind >= 4) func_L01_0044ED38(0x11F4, 1, -1, 0); else func_L01_0044ED38(0x11F3, 1, -1, 0); }
                D_L01_0028F140[i] = 0;
            }
        }
        i = next;
    }
}
/* localdecomp:end func_L01_00362908 */
