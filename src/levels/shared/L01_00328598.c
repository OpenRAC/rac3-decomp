#include "common.h"

typedef struct {
    u8 pad0[0x120];
    s32 x120[16];
    s32 x160[16];
    u8 pad1[0x140];
    u16 x2E0[16];
    u8 x300[16][3];
} S_324F38;
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    u8 pad[12];
    void (*fn)(u8 *);
} Vt003254A8;
typedef void (*Func00325CE8Cb)(void *, s32, s32);
typedef struct {
    u8 pad0[8];
    s32 (*check)(s32);
} VT_00325E48;
typedef struct {
    s32 unk0;
    s32 next;
} Node_00325E48;
typedef struct {
    u8 pad0[352];
    VT_00325E48 *vt[16];
    s32 free[32];
    s32 count[16];
    s32 stamp[16];
    s32 head[16];
} S_00325E48;
typedef struct { u8 p0[0x86]; s16 h86; } P_00325F68;
typedef struct { u8 p0[0x14]; f32 f14; u8 p18[0x50 - 0x18]; P_00325F68 *p50; } S_00325F68;
typedef struct { u8 p0[0x70]; s32 w70; } A_00325F68;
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
} S_001CCFD0;
typedef struct {
    s32 w0;
    u8 pad4[32];
    s32 w36;
} S_002E5F70;
typedef struct {
    u8 pad0[132];
    s32 w132;
    s32 w136;
    s32 w140;
    s32 arr144[16];
    s32 arr208[16];
} Obj_003260C8;
typedef struct { u8 p0[0x20]; u8 b20; u8 p1[3]; s32 w24; u8 p2[0xC]; u16 h34; u8 p3[0x62]; s32 w98; } M_326F30;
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
typedef struct Node_003290D8 {
    u8 pad[104];
    struct Node_003290D8 *link;
    struct Node_003290D8 *next;
} Node_003290D8;
typedef struct {
    s32 pad0;
    Node_003290D8 *head;
    Node_003290D8 *found;
    s32 index;
} List_003290D8;
typedef struct { u8 pad[0x30]; s32 x30; } O_329180;
typedef struct { u8 p0[0x20]; u8 b20; u8 p21[0x13]; u16 h34; } M_329358;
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
} Obj_00329E70;
typedef int s128_329AA8 __attribute__((mode(TI)));

typedef struct {
    u8 pad[0x20];
    s32 (*fn20)(u8 *);
} Vt_00327608;

typedef struct {
    u8 p0[0x14];
    s32 index;
    s32 w18;
} Vars_00327678;
typedef struct {
    u8 p0[0x68];
    Vars_00327678 *vars;
} Obj_00327678;
typedef struct {
    u8 p0[0x28];
    void (*fn)(s32, s32, s32);
} Iface_00327678;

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
} L_00329038;
typedef struct {
    u8 p0[12];
    s32 w12;
    u8 p16[40];
} E_00329038;

/* declared by functions of L01_003241A0.c, which this file was cut from */
extern u8 *func_00382348(void *);
extern u8 D_001A4C60[];
extern f32 D_L01_001DCA34;
extern f32 D_L01_001DCA38;

/* localdecomp:start func_L01_00328598 */
/* from func_L09_00317890 (src/levels/09_tyhrranosis/L09_00317890.c) */
#include "vu0.h"
extern u8 D_001A4C60[];
extern u8 D_001D5477;
extern f32 D_L01_001DC0E8;
extern f32 D_L01_001DC0EC;
__asm__(".extern D_L01_001DC0E8, 16");
__asm__(".extern D_L01_001DC0EC, 16");
extern f32 D_L01_001DCA34;
__asm__(".extern D_L01_001DCA34, 4");
extern f32 D_L01_001DCA38;
__asm__(".extern D_L01_001DCA38, 4");
extern f32 D_L01_001DCA44;
__asm__(".extern D_L01_001DCA44, 4");
extern f32 D_L01_001DCA48;
__asm__(".extern D_L01_001DCA48, 4");
extern f32 D_L01_001DCA4C;
__asm__(".extern D_L01_001DCA4C, 4");
extern f32 D_L01_001DCA50;
__asm__(".extern D_L01_001DCA50, 4");
extern f32 D_L01_001DCA54;
__asm__(".extern D_L01_001DCA54, 4");
extern f32 D_L01_001DCA58;
__asm__(".extern D_L01_001DCA58, 4");
extern f32 D_L01_001DCA5C;
__asm__(".extern D_L01_001DCA5C, 4");
extern f32 D_L01_001DCA60;
__asm__(".extern D_L01_001DCA60, 4");
extern f32 D_L01_001DCA64;
__asm__(".extern D_L01_001DCA64, 4");
extern f32 D_L01_001DCA68;
__asm__(".extern D_L01_001DCA68, 4");
extern s32 D_L01_001DCA80;
__asm__(".extern D_L01_001DCA80, 4");
__asm__(".extern D_L01_001DCA88, 8");
extern s32 D_L01_001DCA88[] __attribute__((section(".sdata")));
extern f32 func_0038CE68(void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038CEA8(void *);
extern void func_0038D000(void *, void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038B4D0(s32, s32, s32, s32, s32, s32, s32, s32, long, long);

/* Draws one radar marker for a moby: its offset from the hero, flattened to the camera plane,
   clamped in range and drawn as a textured square. The marker kind picks the color; the class in
   its damage record picks the size. */
void func_L01_00328598(u8 *moby, s32 kind, void *view_dir, void *view_matrix, long texture) {
    vu0_v4 offset;
    vu0_v4 along_view;
    vu0_v4 screen_pos;
    f32 half_size;
    f32 distance;
    f32 scale;
    u8 *damage;

    half_size = D_L01_001DCA5C;
    damage = func_00382348(moby);
    if (damage != 0) {
        switch (damage[8]) {
        case 0:
            half_size = D_L01_001DCA58;
            break;
        case 2:
            half_size = D_L01_001DCA60;
            break;
        case 3:
            half_size = D_L01_001DCA64;
            break;
        }
    }
    if (kind == 3) {
        half_size += D_L01_001DCA68;
    }
    vec_sub_ab(&offset, moby + 0x10, D_001A4C60);
    scale = func_0038CE68(&offset, view_dir);
    func_0038CE20(&along_view, view_dir, scale);
    vec_sub_ab(&offset, &offset, &along_view);
    distance = func_0038CEA8(&offset);
    if (distance > D_L01_001DCA44) {
        distance = D_L01_001DCA44;
    } else if (distance < D_L01_001DCA48) {
        distance = D_L01_001DCA48;
    }
    scale = distance * (1.0f / D_L01_001DCA44);
    func_0038D000(&offset, &offset, view_matrix);
    func_0038CF68(&screen_pos, &offset, scale * D_L01_001DCA54);
    if (D_001D5477) {
        screen_pos.x = -screen_pos.x;
    }
    screen_pos.x = screen_pos.x * D_L01_001DCA4C + D_L01_001DCA34 - half_size;
    screen_pos.y = screen_pos.y * D_L01_001DCA50 + D_L01_001DCA38 - half_size;
    func_0038B4D0((s32)(screen_pos.x * D_L01_001DC0E8), (s32)(screen_pos.y * D_L01_001DC0EC), (s32)((half_size + half_size) * D_L01_001DC0E8),
                  (s32)((half_size + half_size) * D_L01_001DC0EC), 0, 0, D_L01_001DCA80, D_L01_001DCA80, D_L01_001DCA88[kind], texture);
}
/* localdecomp:end func_L01_00328598 */

/* localdecomp:start func_L01_003287D8 */
typedef union {
    vu0_v4 v;
    s32 w[4];
} Col_003287D8;
typedef struct {
    u8 p0[8];
    s32 (*fn8)(void *);
    u8 pC[4];
    s32 (*fn10)(void *);
} Vt_003287D8;
typedef struct {
    u8 p0[0x30];
    unsigned long fl30;
    u8 p38[0x60];
    s32 w98;
} Mo_003287D8;
typedef struct {
    u8 p0[0x60];
    Mo_003287D8 *w60;
    u8 p64[0x160 - 0x64];
    Vt_003287D8 *vt[16];
    u8 p1A0[0x2A0 - 0x1A0];
    Mo_003287D8 *head[16];
} St_003287D8;
extern void func_0038CB78(void *, s32, s32);
extern void func_0038D308(void *, void *);
extern void func_0038CE90(void *, void *, void *);
extern void func_0038D5F0(void *, void *, void *);
extern void func_L01_0040EE50(void *, void *);
extern long func_00389598(s32);
extern s32 func_00396968(s32, s32);
extern void func_003972A0(s32, s32 *, f32, f32, f32, f32, f32);
extern s32 func_L01_00449050(void *);
extern s32 func_L01_003257E8(void);
extern void *func_L01_00326D98(void);
extern u8 *func_L01_003B3508(void);
extern u8 *D_001A71A0[];
extern s32 D_001D4BC0;
extern s32 D_001D4BC4;
__asm__(".extern D_001D4BC0, 16");
__asm__(".extern D_001D4BC4, 16");
extern vu0_q D_L01_001E2DD0;
__asm__(".extern D_L01_001E2DD0, 16");
extern f32 D_L01_001DCA6C;
extern f32 D_L01_001DCA70;
extern f32 D_L01_001DCA74;
extern f32 D_L01_001DCA78;
extern s32 D_L01_001DCA7C;
extern f32 D_L01_001DCA5C;
extern s32 D_L01_001DCA8C;
__asm__(".extern D_L01_001DCA8C, 16");
extern s32 D_L01_001DCA94;
__asm__(".extern D_L01_001DCA94, 16");
extern s32 D_L01_001DCA98[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DCA98, 8");
__asm__(".extern D_L01_001DCA6C, 4");
__asm__(".extern D_L01_001DCA70, 4");
__asm__(".extern D_L01_001DCA74, 4");
__asm__(".extern D_L01_001DCA78, 4");
__asm__(".extern D_L01_001DCA7C, 4");

/* Draws the radar: the background rectangle, then a marker for every live pooled moby (and those
   on the list at data +0x60) whose class reports a kind, in the kind order of D_L01_001DCA98,
   and finally one for the position func_L01_003B3508 returns. */
void func_L01_003287D8(void) {
    s32 pending_kinds[4];
    s32 pending_by_slot[16][4];
    s32 pending_extra[4];
    vu0_v4 view_dir;
    vu0_v4 angles;
    vu0_v4 basis[3];
    vu0_v4 view_matrix;
    vu0_v4 v190;
    vu0_v4 v1A0;
    Col_003287D8 tint;
    vu0_v4 size;
    vu0_v4 screen_pos;
    long texture;
    St_003287D8 *data;
    s32 i;
    s32 j;
    s32 k;
    s32 kind;
    Mo_003287D8 *moby;
    Mo_003287D8 *head;
    Vt_003287D8 *iface;
    u8 *link;
    u8 *p;

    func_0038CB78(pending_kinds, 0, sizeof(pending_kinds));
    func_0038CB78(pending_by_slot, 0, sizeof(pending_by_slot));
    func_0038CB78(pending_extra, 0, sizeof(pending_extra));
    data = *(St_003287D8 **)(func_L01_003257E8() + 0x68);
    texture = func_00389598(D_L01_001DCA7C);
    qzero(&angles);
    angles.z = -1.5707964f;
    func_0038D308(basis, &angles);
    *(vu0_q *)&view_dir = *(vu0_q *)(D_001A71A0[0] + 0xE0);
    *(vu0_q *)&v190 = D_L01_001E2DD0;
    *(vu0_q *)&v1A0 = *(vu0_q *)&view_dir;
    func_0038CE90(&view_matrix, &v190, &v1A0);
    func_0038CF68(&view_matrix, &view_matrix, 1.0f);
    func_0038D5F0(&view_matrix, &view_matrix, basis);
    func_L01_0040EE50(&view_matrix, &view_matrix);
    {
        f32 w;
        f32 h;
        w = (D_L01_001DCA6C + D_L01_001DCA6C) * (f32)D_001D4BC0;
        h = (D_L01_001DCA70 + D_L01_001DCA70) * (f32)D_001D4BC4;
        size.x = (D_L01_001DCA74 - D_L01_001DCA6C) * (f32)D_001D4BC0;
        size.y = (D_L01_001DCA78 - D_L01_001DCA70) * (f32)D_001D4BC4;
        tint.w[3] = D_L01_001DCA8C;
        tint.w[2] = D_L01_001DCA8C;
        tint.w[1] = D_L01_001DCA8C;
        tint.w[0] = D_L01_001DCA8C;
        func_003972A0(func_00396968(0xE99A, 3), tint.w, size.x, size.y, w, h, 0.0f);
    }
    k = D_L01_001DCA98[0];
    for (i = 0; i < 16; i++) {
        head = data->head[i];
        if (head != 0) {
            iface = data->vt[i];
            if (iface->fn10 != 0) {
                moby = head;
                do {
                    link = (u8 *)func_L01_00449050(moby);
                    kind = iface->fn10(moby);
                    if (kind != 0) {
                        if (iface->fn8(moby) == 0) {
                            if ((moby->fl30 & (0x8208UL << 29)) != (0x8200UL << 23) || moby->w98 != 0) {
                                if (kind == k) {
                                    func_L01_00328598((u8 *)moby, kind, &view_dir, &view_matrix, texture);
                                } else {
                                    pending_kinds[kind] = 1;
                                    pending_by_slot[i][kind] = 1;
                                }
                            }
                        }
                    }
                    moby = *(Mo_003287D8 **)(link + 4);
                } while (moby != 0);
            }
        }
    }
    if (data->w60 != 0) {
        iface = func_L01_00326D98();
        moby = data->w60;
        if (moby != 0) {
            do {
                link = (u8 *)func_L01_00449050(moby);
                kind = iface->fn10(moby);
                if (kind != 0) {
                    if (iface->fn8(moby) == 0) {
                        if (kind == k) {
                            func_L01_00328598((u8 *)moby, kind, &view_dir, &view_matrix, texture);
                        } else {
                            pending_extra[kind] = 1;
                        }
                    }
                }
                moby = *(Mo_003287D8 **)(link + 4);
            } while (moby != 0);
        }
    }
    for (j = 1; j < 4; j++) {
        k = D_L01_001DCA98[j];
        if (pending_kinds[k] != 0) {
            for (i = 0; i < 16; i++) {
                if (pending_by_slot[i][k] != 0) {
                    moby = data->head[i];
                    iface = data->vt[i];
                    if (moby != 0) {
                        do {
                            link = (u8 *)func_L01_00449050(moby);
                            kind = iface->fn10(moby);
                            if (kind == k) {
                                if (iface->fn8(moby) == 0) {
                                    if ((moby->fl30 & (0x8208UL << 29)) != (0x8200UL << 23) || moby->w98 != 0) {
                                        func_L01_00328598((u8 *)moby, kind, &view_dir, &view_matrix, texture);
                                    }
                                }
                            }
                            moby = *(Mo_003287D8 **)(link + 4);
                        } while (moby != 0);
                    }
                }
            }
        }
    }
    if (data->w60 != 0) {
        iface = func_L01_00326D98();
        for (j = 1; j < 4; j++) {
            k = D_L01_001DCA98[j];
            if (pending_extra[k] != 0) {
                moby = data->w60;
                if (moby != 0) {
                    do {
                        link = (u8 *)func_L01_00449050(moby);
                        kind = iface->fn10(moby);
                        if (kind != 0) {
                            if (iface->fn8(moby) == 0) {
                                if (kind == k) {
                                    func_L01_00328598((u8 *)moby, kind, &view_dir, &view_matrix, texture);
                                } else {
                                    pending_extra[kind] = 1;
                                }
                            }
                        }
                        moby = *(Mo_003287D8 **)(link + 4);
                    } while (moby != 0);
                }
            }
        }
    }
    p = func_L01_003B3508();
    if (p != 0) {
        f32 len;
        f32 s;
        f32 kk;
        s32 sz;
        vec_sub_ab(&tint.v, p, D_001A4C60);
        s = func_0038CE68(&tint.v, &view_dir);
        func_0038CE20(&size, &view_dir, s);
        vec_sub_ab(&tint.v, &tint.v, &size);
        len = func_0038CEA8(&tint.v);
        if (len > D_L01_001DCA44) {
            len = D_L01_001DCA44;
        } else if (len < D_L01_001DCA48) {
            len = D_L01_001DCA48;
        }
        s = len * (1.0f / D_L01_001DCA44);
        func_0038D000(&tint.v, &tint.v, &view_matrix);
        func_0038CF68(&screen_pos, &tint.v, s * D_L01_001DCA54);
        sz = D_L01_001DCA80;
        screen_pos.x = screen_pos.x * D_L01_001DCA4C + D_L01_001DCA34 - D_L01_001DCA5C;
        screen_pos.y = screen_pos.y * D_L01_001DCA50 + D_L01_001DCA38 - D_L01_001DCA5C;
        kk = D_L01_001DCA5C;
        func_0038B4D0((s32)(screen_pos.x * D_L01_001DC0E8), (s32)(screen_pos.y * D_L01_001DC0EC), (s32)((kk + kk) * D_L01_001DC0E8),
                      (s32)((kk + kk) * D_L01_001DC0EC), 0, 0, sz, sz, D_L01_001DCA94, texture);
    }
}
/* localdecomp:end func_L01_003287D8 */
