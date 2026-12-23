#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L01_003287D8 (src/levels/shared/L01_00328598.c): the panel's y offset and
 * height are scaled by the widescreen factor D_L01_001E1224 and rounded, with the same rounding expression
 * as func_003B98A0 (src/frontbin/3B98A0.c). */
typedef struct {
    u8 pad0[0x120];
    s32 x120[16];
    s32 x160[16];
    u8 pad1[0x140];
    u16 x2E0[16];
    u8 x300[16][3];
} MissionPoolStats;
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    u8 pad[12];
    void (*fn)(u8 *);
} Vt003254A8;
typedef void (*Func00325CE8Cb)(void *, s32, s32);
typedef struct {
    u8 pad0[8];
    s32 (*check)(s32);
} EnemyClassVtable;
typedef struct {
    s32 unk0;
    s32 next;
} EnemyPoolLink;
typedef struct {
    u8 pad0[352];
    EnemyClassVtable *vt[16];
    s32 free[32];
    s32 count[16];
    s32 stamp[16];
    s32 head[16];
} EnemyPools;
typedef struct { u8 p0[0x86]; s16 h86; } P_00325F68;
typedef struct { u8 p0[0x14]; f32 f14; u8 p18[0x50 - 0x18]; P_00325F68 *p50; } MissionFollowCamera;
typedef struct { u8 p0[0x70]; s32 w70; } MissionCameraVars;
typedef struct {
    u8 pad0[36];
    s32 w36;
    u8 pad28[68];
    s32 w108;
    u8 pad70[6];
    s16 h118;
    u8 pad78[28];
    s32 w148;
    s16 h152;
    u8 pad9A[4];
    s16 h158;
} SoundStreamState;
typedef struct {
    s32 w0;
    u8 pad4[32];
    s32 w36;
} HelpState;
typedef struct {
    u8 pad0[132];
    s32 w132;
    s32 w136;
    s32 w140;
    s32 arr144[16];
    s32 arr208[16];
} MissionVoiceQueue;
typedef struct { u8 p0[0x20]; u8 b20; u8 p1[3]; s32 w24; u8 p2[0xC]; u16 h34; u8 p3[0x62]; s32 w98; } MissionHideMoby;
typedef struct {
    char pad0[0x58];
    void (*fn88)(int);
    char pad5C[0x60 - 0x5C];
    void (*fn96)(int);
} Iface;
typedef struct {
    char pad0[0x14];
    int index;
} Vars;
typedef struct {
    char pad0[0x68];
    Vars *vars;
} Obj;
typedef struct MissionListNode {
    u8 pad[104];
    struct MissionListNode *link;
    struct MissionListNode *next;
} MissionListNode;
typedef struct {
    s32 pad0;
    MissionListNode *head;
    MissionListNode *found;
    s32 index;
} MissionList;
typedef struct { u8 pad[0x30]; s32 x30; } MissionActiveData;
typedef struct { u8 p0[0x20]; u8 b20; u8 p21[0x13]; u16 h34; } MissionHiddenTestMoby;
typedef struct {
    int w[4];
    char pad10[0x21 - 0x10];
    unsigned char b33;
    char pad22[0xA0 - 0x22];
    unsigned char b160[4];
    int w164;
} Sub;
typedef struct {
    char pad0[0x20];
    unsigned char b32;
    char pad21[0x30 - 0x21];
    unsigned char b48;
    char pad31[0x34 - 0x31];
    unsigned short h52;
    char pad36[0x68 - 0x36];
    Sub *p104;
} DebrisMoby;
typedef int s128_329AA8 __attribute__((mode(TI)));

typedef struct {
    u8 pad[0x20];
    s32 (*fn20)(u8 *);
} MissionLinkGetVtable;

typedef struct {
    u8 p0[0x14];
    s32 index;
    s32 w18;
} MissionLinkVars;
typedef struct {
    u8 p0[0x68];
    MissionLinkVars *vars;
} MissionLinkMoby;
typedef struct {
    u8 p0[0x28];
    void (*fn)(s32, s32, s32);
} MissionLinkSetVtable;

typedef struct {
    u8 pad0[0x40];
    s32 (*fn40)(u8 *);
} Vt_00327968;

typedef struct { u8 pad0[0x14]; s32 index; s32 w18; } V_003279D8;
typedef struct { u8 pad0[0x68]; V_003279D8 *vars; } O_003279D8;
typedef struct { u8 pad0[0x44]; s32 (*fn44)(s32, s32); } I_003279D8;

typedef struct { u8 p0[0x14]; s32 index; } Vars_00327A78;
typedef struct { u8 p0[0x68]; Vars_00327A78 *vars; } Obj_00327A78;
typedef struct { u8 p0[0x48]; s32 (*fn48)(s32); } Iface_00327A78;

typedef struct {
    u8 p0[8];
    s32 w8;
    u8 p12[0x53 - 12];
    u8 b53;
} MissionVars;
typedef struct {
    u8 p0[12];
    s32 w12;
    u8 p16[40];
} MissionTableEntry;

/* declared by functions of L01_003241A0.c, which this file was cut from */
extern u8 hero_position_us[];
extern f32 D_L01_001DCA74_003282D8;
extern f32 D_L01_001DCA78_003282D8;

#include "vu0.h"
extern u8 hero_position_us[];
extern f32 gui_screen_width_l01_us;
extern f32 gui_screen_height_l01_us;
extern f32 D_L01_001DCA74_003282D8;
extern f32 D_L01_001DCA78_003282D8;
extern f32 radar_max_range_us;
extern f32 D_L01_001DCA88_003282D8;
extern f32 D_L01_001DCA8C_003282D8;
extern f32 radar_blip_scale_y_us;
extern f32 D_L01_001DCA94_003282D8;
extern f32 radar_blip_half_size_default_us;
extern s32 radar_blip_texture_size_us;
extern f32 fe_func_0038CE68(void *, void *);
extern void fe_func_0038CE20(void *, void *, f32);
extern f32 fe_func_0038CEA8(void *);
extern void fe_func_0038D000(void *, void *, void *);
extern void fe_func_0038CF68(void *, void *, f32);
extern void fe_func_0038B4D0(s32, s32, s32, s32, s32, s32, s32, s32, long, long);

/* localdecomp:start func_L01_003282D8 */
typedef union {
    vu0_v4 v;
    s32 w[4];
} RadarColorQuad;
typedef struct {
    u8 p0[8];
    s32 (*fn8)(void *);
    u8 pC[4];
    s32 (*fn10)(void *);
} RadarClassVtable;
typedef struct {
    u8 p0[0x30];
    unsigned long fl30;
    u8 p38[0x60];
    s32 w98;
} RadarBlipMoby;
typedef struct {
    u8 p0[0x60];
    RadarBlipMoby *w60;
    u8 p64[0x160 - 0x64];
    RadarClassVtable *vt[16];
    u8 p1A0[0x2A0 - 0x1A0];
    RadarBlipMoby *head[16];
} RadarEnemyPools;
extern void fe_func_0038CB78(void *, s32, s32);
extern void fe_func_0038D308(void *, void *);
extern void fe_func_0038CE90(void *, void *, void *);
extern void fe_func_0038D5F0(void *, void *, void *);
extern void matrix_invert_rotation(void *, void *);
extern long fe_func_00389598(s32);
extern s32 fe_func_00396968(s32, s32);
extern void fe_func_003972A0(s32, s32 *, f32, f32, f32, f32, f32);
extern s32 moby_pool_link(void *);
extern s32 mission_controller_get(void);
extern void *func_U_L01_00326898(void);
extern u8 *func_U_L01_003B1D10(void);
extern u8 *hero_moby[];
extern s32 screen_width_us;
extern s32 screen_height_us_l01;
extern f32 D_L01_001E1224;
__asm__(".extern D_L01_001E1220, 16");
__asm__(".extern D_L01_001E1224, 16");
extern s32 screen_height_us;
__asm__(".extern D_001D4BC0, 16");
__asm__(".extern D_001D4BC4, 16");
extern vu0_q radar_reference_axis_us;
__asm__(".extern D_L01_001E2E50, 16");
extern f32 radar_dial_half_width_us;
extern f32 radar_dial_half_height_us;
extern f32 radar_dial_center_x_us;
extern f32 radar_dial_center_y_us;
extern s32 radar_blip_texture_index_us;
extern f32 radar_blip_half_size_default_us;
extern s32 radar_dial_color_us;
__asm__(".extern D_L01_001DCACC, 16");
extern s32 radar_target_blip_color_us;
__asm__(".extern D_L01_001DCAD4, 16");
extern s32 radar_blip_kind_order_us[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DCAD8, 8");
__asm__(".extern D_L01_001DCAAC, 4");
__asm__(".extern D_L01_001DCAB0, 4");
__asm__(".extern D_L01_001DCAB4, 4");
__asm__(".extern D_L01_001DCAB8, 4");
__asm__(".extern D_L01_001DCABC, 4");
__asm__(".extern D_L01_001DC128, 16");
__asm__(".extern D_L01_001DC12C, 16");
__asm__(".extern D_L01_001DCA74_003282D8, 4");
__asm__(".extern D_L01_001DCA78_003282D8, 4");
__asm__(".extern D_L01_001DCA84, 4");
__asm__(".extern D_L01_001DCA88_003282D8, 4");
__asm__(".extern D_L01_001DCA8C_003282D8, 4");
__asm__(".extern D_L01_001DCA90, 4");
__asm__(".extern D_L01_001DCA94_003282D8, 4");
__asm__(".extern D_L01_001DCA9C, 4");
__asm__(".extern D_L01_001DCAC0, 4");

void radar_draw(void) {
    s32 usedA[4];
    s32 usedB[16][4];
    s32 usedC[4];
    vu0_v4 cam;
    vu0_v4 ang;
    vu0_v4 mat[3];
    vu0_v4 v180;
    vu0_v4 v190;
    vu0_v4 v1A0;
    RadarColorQuad d;
    vu0_v4 e;
    vu0_v4 g;
    long tex;
    RadarEnemyPools *vars;
    s32 i;
    s32 j;
    s32 k;
    s32 kind;
    RadarBlipMoby *o;
    RadarBlipMoby *q;
    RadarClassVtable *vt;
    u8 *node;
    u8 *p;

    fe_func_0038CB78(usedA, 0, sizeof(usedA));
    fe_func_0038CB78(usedB, 0, sizeof(usedB));
    fe_func_0038CB78(usedC, 0, sizeof(usedC));
    vars = *(RadarEnemyPools **)(mission_controller_get() + 0x68);
    tex = fe_func_00389598(radar_blip_texture_index_us);
    qzero(&ang);
    ang.z = -1.5707964f;
    fe_func_0038D308(mat, &ang);
    *(vu0_q *)&cam = *(vu0_q *)(hero_moby[0] + 0xE0);
    *(vu0_q *)&v190 = radar_reference_axis_us;
    *(vu0_q *)&v1A0 = *(vu0_q *)&cam;
    fe_func_0038CE90(&v180, &v190, &v1A0);
    fe_func_0038CF68(&v180, &v180, 1.0f);
    fe_func_0038D5F0(&v180, &v180, mat);
    matrix_invert_rotation(&v180, &v180);
    {
        f32 w;
        f32 h;
        s32 iy;
        s32 ih;
        e.x = (radar_dial_center_x_us - radar_dial_half_width_us) * (f32)screen_width_us;
        { f32 z0 = 0.0f, z1 = 0.0f; iy = (s32)((radar_dial_center_y_us - radar_dial_half_height_us) * (f32)screen_height_us * D_L01_001E1224 + 0.5f + (screen_height_us_l01 == 1 ? z0 : z1)); }
        e.y = iy;
        w = (radar_dial_half_width_us + radar_dial_half_width_us) * (f32)screen_width_us;
        { f32 z0 = 0.0f, z1 = 0.0f; ih = (s32)((radar_dial_half_height_us + radar_dial_half_height_us) * (f32)screen_height_us * D_L01_001E1224 + 0.5f + (screen_height_us_l01 == 1 ? z0 : z1)); }
        h = ih;
        d.w[3] = radar_dial_color_us;
        d.w[2] = radar_dial_color_us;
        d.w[1] = radar_dial_color_us;
        d.w[0] = radar_dial_color_us;
        fe_func_003972A0(fe_func_00396968(0xE99A, 3), d.w, e.x, e.y, w, h, 0.0f);
    }
    k = radar_blip_kind_order_us[0];
    for (i = 0; i < 16; i++) {
        q = vars->head[i];
        if (q != 0) {
            vt = vars->vt[i];
            if (vt->fn10 != 0) {
                o = q;
                do {
                    node = (u8 *)moby_pool_link(o);
                    kind = vt->fn10(o);
                    if (kind != 0) {
                        if (vt->fn8(o) == 0) {
                            if ((o->fl30 & (0x8208UL << 29)) != (0x8200UL << 23) || o->w98 != 0) {
                                if (kind == k) {
                                    radar_draw_blip((u8 *)o, kind, &cam, &v180, tex);
                                } else {
                                    usedA[kind] = 1;
                                    usedB[i][kind] = 1;
                                }
                            }
                        }
                    }
                    o = *(RadarBlipMoby **)(node + 4);
                } while (o != 0);
            }
        }
    }
    if (vars->w60 != 0) {
        vt = func_U_L01_00326898();
        o = vars->w60;
        if (o != 0) {
            do {
                node = (u8 *)moby_pool_link(o);
                kind = vt->fn10(o);
                if (kind != 0) {
                    if (vt->fn8(o) == 0) {
                        if (kind == k) {
                            radar_draw_blip((u8 *)o, kind, &cam, &v180, tex);
                        } else {
                            usedC[kind] = 1;
                        }
                    }
                }
                o = *(RadarBlipMoby **)(node + 4);
            } while (o != 0);
        }
    }
    for (j = 1; j < 4; j++) {
        k = radar_blip_kind_order_us[j];
        if (usedA[k] != 0) {
            for (i = 0; i < 16; i++) {
                if (usedB[i][k] != 0) {
                    o = vars->head[i];
                    vt = vars->vt[i];
                    if (o != 0) {
                        do {
                            node = (u8 *)moby_pool_link(o);
                            kind = vt->fn10(o);
                            if (kind == k) {
                                if (vt->fn8(o) == 0) {
                                    if ((o->fl30 & (0x8208UL << 29)) != (0x8200UL << 23) || o->w98 != 0) {
                                        radar_draw_blip((u8 *)o, kind, &cam, &v180, tex);
                                    }
                                }
                            }
                            o = *(RadarBlipMoby **)(node + 4);
                        } while (o != 0);
                    }
                }
            }
        }
    }
    if (vars->w60 != 0) {
        vt = func_U_L01_00326898();
        for (j = 1; j < 4; j++) {
            k = radar_blip_kind_order_us[j];
            if (usedC[k] != 0) {
                o = vars->w60;
                if (o != 0) {
                    do {
                        node = (u8 *)moby_pool_link(o);
                        kind = vt->fn10(o);
                        if (kind != 0) {
                            if (vt->fn8(o) == 0) {
                                if (kind == k) {
                                    radar_draw_blip((u8 *)o, kind, &cam, &v180, tex);
                                } else {
                                    usedC[kind] = 1;
                                }
                            }
                        }
                        o = *(RadarBlipMoby **)(node + 4);
                    } while (o != 0);
                }
            }
        }
    }
    p = func_U_L01_003B1D10();
    if (p != 0) {
        f32 len;
        f32 s;
        f32 kk;
        s32 sz;
        vec_sub_ab(&d.v, p, hero_position_us);
        s = fe_func_0038CE68(&d.v, &cam);
        fe_func_0038CE20(&e, &cam, s);
        vec_sub_ab(&d.v, &d.v, &e);
        len = fe_func_0038CEA8(&d.v);
        if (len > radar_max_range_us) {
            len = radar_max_range_us;
        } else if (len < D_L01_001DCA88_003282D8) {
            len = D_L01_001DCA88_003282D8;
        }
        s = len * (1.0f / radar_max_range_us);
        fe_func_0038D000(&d.v, &d.v, &v180);
        fe_func_0038CF68(&g, &d.v, s * D_L01_001DCA94_003282D8);
        sz = radar_blip_texture_size_us;
        g.x = g.x * D_L01_001DCA8C_003282D8 + D_L01_001DCA74_003282D8 - radar_blip_half_size_default_us;
        g.y = g.y * radar_blip_scale_y_us + D_L01_001DCA78_003282D8 - radar_blip_half_size_default_us;
        kk = radar_blip_half_size_default_us;
        fe_func_0038B4D0((s32)(g.x * gui_screen_width_l01_us), (s32)(g.y * gui_screen_height_l01_us), (s32)((kk + kk) * gui_screen_width_l01_us),
                      (s32)((kk + kk) * gui_screen_height_l01_us), 0, 0, sz, sz, radar_target_blip_color_us, tex);
    }
}
/* localdecomp:end func_L01_003282D8 */
