#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_00428098 (src/levels/shared/L01_00427E58.c). */
#include "common.h"

/* localdecomp:start func_L01_004252F0 */
typedef int TI128__428098 __attribute__((mode(TI)));
typedef union { TI128__428098 q; float f[4]; int i[4]; } Vec_428098;


typedef struct {
    char pad00[0xC];
    char *data;                   /* 0x0C: the level data image */
    int i10;
    int i14;
    int i18;
    char pad1C[0x2C];
    char *heap;                   /* 0x48 */
    char *mark4C;
    char *mark50;
    char *mark54;
    char *mark58;
    char *mark5C;
    char *mark60;
    char *mark64;
} LevelLoadContext;

typedef struct { char pad00[0x64C]; int f64C; char pad650[0x18]; int f668; int f66C; char pad670[0x79A4 - 0x670]; int i79A4; char pad79A8[0x18]; int i79C0; int i79C4; } LevelDiscToc;
typedef struct { char pad00[0x25C]; int i23C; int i240; int i244; } Cfg_428098;
typedef struct { void *hero; char pad04[0x3C]; int i40; int i44; int i48; } Sel_428098;
typedef struct { char pad00[8]; int i8; char pad0C[0x84]; } LevelSoundRecord;  /* 0x90 */
typedef struct { char pad00[0xB8]; int count; LevelSoundRecord *table; } SoundSystem;
typedef struct { char pad00[0xC]; int count; int i10; unsigned short *bits; int i18; int i1C; float pos[2][4]; float dir[2][4]; } Tutorial_428098;
typedef struct { char pad00[4]; char *p4; char *p8; int iC; int i10; int i14; } Coll_428098;

typedef struct {
    Vec_428098 bounds;              /* 0x00 */
    unsigned short h10;
    short h12;
    unsigned short h14;
    short h16;
    short h18;
    unsigned short h1A;
    unsigned char b1C;
    unsigned char b1D;            /* class index */
    unsigned char b1E;
    unsigned char b1F;
} TieBounds;                       /* 0x20 */

typedef struct { Vec_428098 row[4]; } InstanceMatrix;   /* 0x40 */

typedef struct {
    char pad00[0x20];
    int first;                    /* 0x20: the class's first tie index */
    char pad24[0xC];
    char *table;                  /* 0x30 */
    char pad34[4];
    short h38;
    char pad3A[4];
    unsigned short h3E;
    float f40;
    char pad44[0xC];
    Vec_428098 sphere;              /* 0x50: centreXYZ and radius */
} TieClass;

typedef struct {
    Vec_428098 bounds;              /* 0x00 */
    float f10;
    char pad14[3];
    unsigned char b17;
    short h18;
    unsigned char b1A;            /* class index */
    unsigned char b1B;
    unsigned short h1C;
    unsigned short h1E;
} ShrubBounds;                     /* 0x20 */

typedef struct {
    char pad00[0xC];
    float fC;
    char pad10[6];
    unsigned short h16;
    ShrubBounds *first;            /* 0x18 */
    float *p1C;
    float f20;
} ShrubClass;

typedef struct {
    char pad00[0x10];
    Vec_428098 pos;                 /* 0x10 */
    unsigned char state;          /* 0x20 */
    unsigned char b21;
    char pad22[2];
    char *pClass;                 /* 0x24 */
    char pad28[4];
    float f2C;
    unsigned char b30;
    char pad31;
    unsigned short h32;
    unsigned short h34;
    unsigned short h36;
    int i38;
    char pad3C[0x27];
    unsigned char b63;
    int i64;
    int i68;
    char pad6C[0x12];
    unsigned char b7E;
    char pad7F[0x2B];
    short oClass;                 /* 0xAA */
    char padAC[4];
    unsigned char bB0;
    unsigned char bB1;
    short hB2;
    short hB4;
    short hB6;
    char padB8[0x38];
    float rot[4];                 /* 0xF0 */
} LoadedMoby;                      /* 0x100 */

typedef struct { char pad00[0xC]; unsigned char b0C; char pad0D[0x17]; float f24; char pad28[0x1C]; unsigned short h44; } MobyClassHeader;

typedef struct {
    short h0, h2, h4, h6, h8;
    char pad0A[2];
    int iC, i10, i14, i18, i1C;
    char pad20[0x10];
} ShapeGroupEntry;                /* 0x30 */

typedef struct ShapeGroupTable {
    int count;                    /* 0x00 */
    char *p4;
    char *p8;
    char *pC;
    char *p10;
    char *p14;
    char pad18[0x18];
    ShapeGroupEntry entries[0];   /* 0x30 */
} ShapeGroupTable;

typedef struct { int offset; int size; } DataBlockEntry;
extern int *D_L01_001D6764_004252F0;
extern int D_L01_001D6768_004252F0;
extern int *D_L01_001D676C_004252F0;
extern int D_L01_001D6770_004252F0;
extern int D_L01_001DFCC8_004252F0;
extern struct ShapeGroupTable *D_L01_001DFCCC_004252F0;
extern char *D_L01_001E019C_004252F0;   /* clip volumes, 0x90 bytes each */
extern int D_L01_001E01A0_004252F0;
extern char *D_L01_001E0180_004252F0;   /* cuboids */
extern int D_L01_001E0184_004252F0;
extern char *D_L01_001E01A4_004252F0;   /* spheres */
extern int D_L01_001E01A8_004252F0;
extern char *D_L01_001E01AC_004252F0;   /* cylinders */
extern int D_L01_001E01B0_004252F0;
extern int D_L01_001E01B4_004252F0;     /* path count */
extern char *D_L01_001E01B8_004252F0;   /* path data */
typedef struct { int i0; int i4; } LevelPathHeader;
typedef struct { Vec_428098 head; char *data; int i14; char pad18[8]; } LevelRail;   /* 0x20 */
extern LevelRail *D_L01_001DFD10_004252F0;
extern int D_L01_001DFD14_004252F0;
extern char *D_L01_001E02F8_004252F0;
extern int D_L01_001E02FC_004252F0;
extern int D_L01_001E0300_004252F0;
extern int D_L01_001E0304_004252F0;

extern LevelLoadContext D_L01_001EA9C0_004252F0;
extern LevelDiscToc disc_toc_us;
extern char *level_wad_buffer_us;
extern char D_L01_001E2900_004252F0[];
extern char D_L01_001F47C0_004252F0[];
typedef struct { int i0; char pad04[0xB3]; unsigned char lang; } LevelLoadOptions;
extern LevelLoadOptions display_is_50hz_us;
extern float frame_time_scale_us;
extern Coll_428098 D_L01_001EAA80_004252F0;
extern char D_L01_001EAB00_004252F0[];
extern char D_L01_001DFC40_004252F0[];
extern char D_L01_00201DE0_004252F0[];
extern char D_L01_0021DDE0_004252F0[];
extern Cfg_428098 D_L01_001E7600_004252F0;
extern unsigned char D_L01_001DFA64_004252F0;
extern unsigned char D_L01_001DFA65_004252F0;
extern unsigned char D_L01_001DFA66_004252F0;
extern float D_L01_001DFA68_004252F0;
extern float D_L01_001DFA6C_004252F0;
extern float D_L01_001DFA70_004252F0;
extern float D_L01_001DFA74_004252F0;
extern int D_L01_001D673C_004252F0;
extern float D_L01_001DFCB0_004252F0;
extern float D_L01_001DFCD0_004252F0;
extern float D_L01_001DFCD4_004252F0;
extern float D_L01_001DFCD8_004252F0;
extern float D_L01_001DFCDC_004252F0;
extern Sel_428098 D_0016C580;
extern Tutorial_428098 D_L01_001F3FC0_004252F0;
extern int D_L01_001D60EC_004252F0;
extern int D_L01_001E0F94_004252F0;
extern float D_L01_001E0F40_004252F0;
extern float D_L01_001E0E58_004252F0;
extern int D_L01_001E00D0_004252F0;
extern int D_L01_001E0308_004252F0;
extern char mp_scene_vif0_chain_us[];
extern char D_L01_001F1BC0_004252F0[];
extern char D_L01_001F1CC0_004252F0[];
extern char D_L01_001F17C0_004252F0[];
extern int D_L01_001DFEF8_004252F0;
extern char D_L01_001F05C0_004252F0[];
extern char D_L01_001F07C0_004252F0[];
extern int D_L01_001E0F14_004252F0;
typedef struct { char pad00[0x36]; unsigned short h36; char pad38[2]; unsigned short h3A; char pad3C; unsigned char b3D; char pad3E[2]; } Tfrag;   /* 0x40 */
extern char *D_L01_001E0F10_004252F0;
typedef struct { char pad00[0x2C]; int count; } HelpTextHeader;
extern HelpTextHeader D_L01_002E5F70_004252F0;
extern unsigned char D_001A7BB2[]; /* option bytes; [2] is the language */
typedef struct { int offset; int pad4[3]; } HelpTextEntry;
extern HelpTextEntry *D_L01_001DFD40_004252F0;
extern int D_L01_001E0F60_004252F0;
extern TieBounds *D_L01_001E0F54_004252F0;
extern TieBounds *D_L01_001E0F58_004252F0;
extern InstanceMatrix *D_L01_001E0F5C_004252F0;
extern int D_L01_001E0F8C_004252F0;
extern char *D_L01_001E0F88_004252F0;
extern char D_L01_0023E880_004252F0[];
extern int D_L01_001E0F7C_004252F0;
extern int D_L01_001E0F80_004252F0;
extern int D_L01_001E0F84_004252F0;
extern TieClass *D_L01_0023C580_004252F0[];
extern unsigned char D_L01_0023C880_004252F0[];
extern ShrubBounds *D_L01_001E0E48_004252F0;
extern int D_L01_001E0E44_004252F0;
extern InstanceMatrix *D_L01_001E0E50_004252F0;
extern unsigned char *D_L01_001E0E54_004252F0;
extern ShrubBounds *D_L01_001E0E4C_004252F0;
extern int D_L01_001DA550_004252F0[];
extern ShrubClass *D_L01_002384F0_004252F0[];
extern unsigned char D_L01_00238670_004252F0[];
typedef struct { float f0, f4, f8; int iC; float f10, f14, f18; int i1C; } CameraInstance;
extern CameraInstance *D_L01_001DF884_004252F0;
extern int D_L01_001DF888_004252F0;
extern SoundSystem sound_slots_base_us;
extern int D_L01_001EFD00_004252F0[][3];
extern int D_L01_001EFDC0_004252F0[][3];
extern LoadedMoby *D_L01_001E009C_004252F0;
extern LoadedMoby *D_L01_001E00A0_004252F0;
extern LoadedMoby *D_L01_001E00B0_004252F0;
extern LoadedMoby *D_L01_001E00A4_004252F0;
extern int D_L01_001E00B4_004252F0;
extern int func_003BD428(int, char *);
extern short D_L01_001F4BC0_004252F0[];
extern int level_current_us;
extern int D_L01_0021DEA0_004252F0[];
extern int D_L01_001E00D8_004252F0;
extern int D_L01_001E00DC_004252F0;
extern char *D_L01_0021F740_004252F0[];
extern char *D_L01_001DF8C0_004252F0;
extern char *D_L01_001DFEF4_004252F0;
extern int D_L01_001DFEF0_004252F0;
extern char *D_L01_001E0140_004252F0;
extern int D_L01_001E0134_004252F0;
extern char D_L01_002208C0_004252F0[];
extern int D_L01_001DFC00_004252F0;
extern unsigned short *D_L01_001E0F64_004252F0;
extern int D_L01_001DFC14_004252F0;
extern short D_L01_001E01C0_004252F0;
extern short D_L01_0021FF38_004252F0[];
extern short D_L01_001E0200_004252F0;
extern short D_L01_001E0240_004252F0;
typedef struct { short h0; char pad02[0x7E]; } Bank_428098;
extern Bank_428098 D_L01_0021FB38_004252F0[];
extern int D_L01_001DFBC0_004252F0;
extern int D_L01_001DFCB4_004252F0;
extern int D_L01_001D7B88_004252F0;
extern int D_L01_001D7B8C_004252F0;
extern int D_L01_001D7B90_004252F0;
extern int D_L01_001D7B94_004252F0;
extern int D_L01_001D7B80_004252F0;
extern char D_L01_001D6128_004252F0[] __attribute__((section(".sdata")));
extern char D_L01_001D60F8_004252F0[] __attribute__((section(".sdata")));
extern char *D_L01_001DF9C0_004252F0;
extern char *D_L01_001D6158_004252F0;

extern int func_0039D668(void *, int, int);
extern void flush_cache_syscall(int);
extern void func_0039B760(void *, void *);
extern void func_00388440(void *, int, int);
extern void func_003BD868(void);
extern void func_L01_0044AC88(int);
extern void func_00388468(void *, int);
extern void func_003821E8(int);
extern void func_0038DA28(int, int, int);
extern void func_003A3A40(void *);
extern void func_00388550(void *, void *, int);
extern void func_003CAC10(void *);
extern void func_003888C8(void *, void *, void *);
extern float func_00388770(void *);
extern void func_00388718(void *, void *, float);
#include "vu0.h"
extern void func_003885F0(void *, void *, int);
extern void func_003DB5C0(void *);
extern void func_L01_004A7680(void *);
extern void func_003BD0D8(void *, int);
extern float func_003BE7F0(void *, int, int, float);
extern void func_003C26C8(void *);
extern void func_003C1A40(void *, int, int, int, int);
extern void func_00383848(void);
extern void camera_system_init(void);
extern void func_00380AB0(void);
extern void pad_history_clear(int);
extern void shared_state_reset(void);
extern void entity_slots_reset(void);
extern void func_L01_00410098_004252F0(void);
extern void screen_fade_in_start(int, float);
typedef struct { char pad00[0x25C0]; LoadedMoby *body_moby; } HeroMobyView;
extern HeroMobyView hero_us;
extern int D_L01_001D669C_004252F0;
extern unsigned char progress_flags_us[];
extern unsigned char moby_kill_counts_us[];
typedef struct { char pad00[0x464]; unsigned char spent[1]; } Spent_428098;
extern Spent_428098 D_L01_00237880_004252F0;
extern unsigned char D_L01_001DFF00_004252F0[1];
extern LoadedMoby *D_L01_001DF9CC_004252F0;
extern int D_L01_0023ACF0_004252F0[];
extern int D_L01_001E240C_004252F0;
extern void rand_seed_set(int);
extern int nanotech_amount_pick(int);
extern void store_current_level_table_value(void *, int);
extern LoadedMoby *func_003BCFB0(int, int);
extern void ship_update(void *);
extern void hero_reset_us(void);
extern void hero_level_start(void);
extern void func_L01_00454238(void);
extern void func_L01_00454268(void);
extern void death_list_clear(void);


static __inline__ int get_nib_428098(int lvl, int half, unsigned char odd) {
    int v = moby_kill_counts_us[half + (lvl << 10)];

    return (odd ? (v >> 4) : v) & 8;
}

static __inline__ void set_nib_428098(int lvl, int half, unsigned char odd) {
    unsigned char *bp = &moby_kill_counts_us[half + (lvl << 10)];
    {
        int c = *bp;
        int v = c | 8;

        if (odd)
            v = c | 0x80;
        *bp = v;
    }
    {
        int c = *bp;
        int v = c & 0xF8;

        if (odd)
            v = c & 0x8F;
        *bp = v;
    }
}

static __inline__ void ensure_nib_428098(int lvl, int half, int odd) {
    if (!get_nib_428098(lvl, half, odd))
        set_nib_428098(lvl, half, odd);
}

char *level_load_gameplay_us(int reload)
{
    char *hdr = D_L01_001EA9C0_004252F0.data;
    char *heap = D_L01_001EA9C0_004252F0.heap;
    short *idx; /* moby index by file order */
    int tmp; /* scratch int: section 0x44's data base, a group's offset and end flag in the group loop */
    char *p;
    float *ship_pos;

    if (!reload) {
        func_0039D668(heap, disc_toc_us.i79C0 + disc_toc_us.i79A4, disc_toc_us.i79C4);
        level_wad_buffer_us = heap;
    }
    flush_cache_syscall(0);
    func_0039B760(level_wad_buffer_us, hdr);
    flush_cache_syscall(0);
    func_00388440(&hero_us, 0, 0x28E0);
    func_00388440(D_L01_001E2900_004252F0, 0, 0x190);
    func_00388440(D_L01_001F47C0_004252F0, 0, 0x400);
    func_003BD868();
    rand_seed_set(0x4D2);
    if (display_is_50hz_us.i0) {
        if (frame_time_scale_us == 1.0f)
            func_L01_0044AC88(1);
    } else {
        if (frame_time_scale_us != 1.0f)
            func_L01_0044AC88(0);
    }
    D_L01_001EAA80_004252F0.p4 = D_L01_001EAB00_004252F0;
    D_L01_001EAA80_004252F0.p8 = D_L01_001DFC40_004252F0;
    D_L01_001EAA80_004252F0.iC = 0;
    D_L01_001EAA80_004252F0.i10 = 0;
    D_L01_001EAA80_004252F0.i14 = 0;
    func_00388468(D_L01_00201DE0_004252F0, 0x1C000);
    func_00388468(D_L01_0021DDE0_004252F0, 0xC0);

    /* section 0: the level header */
    p = (hdr + ((int *)hdr)[(0) / 4]);
    D_L01_001E7600_004252F0.i23C = *(int *)p;
    p += 4;
    D_L01_001E7600_004252F0.i240 = *(int *)p;
    p += 4;
    D_L01_001E7600_004252F0.i244 = *(int *)p;
    p += 4;
    D_L01_001DFA64_004252F0 = *(unsigned char *)p;
    p += 4;
    D_L01_001DFA65_004252F0 = *(unsigned char *)p;
    p += 4;
    D_L01_001DFA66_004252F0 = *(unsigned char *)p;
    p += 4;
    D_L01_001DFA68_004252F0 = *(float *)p;
    D_L01_001DFA6C_004252F0 = *(float *)(p + 4);
    D_L01_001DFA70_004252F0 = *(float *)(p + 8);
    D_L01_001DFA74_004252F0 = *(float *)(p + 0xC);
    D_L01_001DFCB0_004252F0 = *(float *)(p + 0x10);
    D_L01_001D673C_004252F0 = 0;
    p += 0x14;
    if (*(int *)p) {
        D_L01_001D673C_004252F0 = 1;
        D_L01_001DFCD0_004252F0 = *(float *)(p + 4);
        D_L01_001DFCD4_004252F0 = *(float *)(p + 8);
        D_L01_001DFCD8_004252F0 = *(float *)(p + 0xC);
        D_L01_001DFCDC_004252F0 = 1.0f;
    }
    ship_pos = (float *)(p + 0x10);
    p += 0x20;
    D_0016C580.i40 = *(int *)p;
    D_0016C580.i44 = *(int *)(p + 4);
    D_0016C580.i48 = *(int *)(p + 8);
    D_L01_001F3FC0_004252F0.count = 0;
    p += 0x10;
    if (*(int *)(p + 0xC)) {
        int i;

        D_L01_001F3FC0_004252F0.count = *(int *)(p + 0xC);
        for (i = 0; i < D_L01_001F3FC0_004252F0.count; i++) {
            float *e = (float *)((char *)&D_L01_001F3FC0_004252F0 + (i << 4));

            e[8] = *(float *)p;
            e[9] = *(float *)(p + 4);
            e[10] = *(float *)(p + 8);
            e[16] = *(float *)(p + 0x10);
            e[17] = *(float *)(p + 0x14);
            e[18] = *(float *)(p + 0x18);
            p += 0x20;
        }
    } else {
        p += 0x20;
    }
    D_L01_001D669C_004252F0 = *(int *)p;
    D_L01_001D60EC_004252F0 = *(int *)(p + 4);
    func_003821E8(0);
    D_L01_001E0F40_004252F0 = 983040.0f;
    D_L01_001E0E58_004252F0 = 500.0f;
    D_L01_001E0F94_004252F0 = 0x3C0;
    D_L01_001E00D0_004252F0 = 0x3C0;
    D_L01_001E0308_004252F0 = 0x7D0000;
    func_0038DA28(D_L01_001E7600_004252F0.i23C, D_L01_001E7600_004252F0.i240, D_L01_001E7600_004252F0.i244);
    func_003A3A40(mp_scene_vif0_chain_us);
    func_00388468(D_L01_001F1BC0_004252F0, 0x100);
    func_00388468(D_L01_001F1CC0_004252F0, 0x180);
    func_00388468(D_L01_001F17C0_004252F0, 0x400);

    /* section 4: up to twelve 64-byte records */
    {
        char *s = (hdr + ((int *)hdr)[(4) / 4]);
        int n = *(int *)s;

        s += 0x10;
        if (n >= 12)
            n = 12;
        if (n)
            func_00388550(D_L01_001F17C0_004252F0, s, n << 6);
    }

    /* section 0x84 */
    if (((int *)hdr)[0x84 / 4]) {
        char *s = (hdr + ((int *)hdr)[(0x84) / 4]);
        int n = *(int *)s;

        s += 0x10;
        D_L01_001DFEF8_004252F0 = n;
        if (n) {
            char *entries;
            int i;

            func_00388550(D_L01_001F05C0_004252F0, s, n << 4);
            entries = D_L01_001F07C0_004252F0;
            func_00388550(entries, s + (D_L01_001DFEF8_004252F0 << 4), D_L01_001DFEF8_004252F0 << 7);
            for (i = 0; i < D_L01_001DFEF8_004252F0; i++) {
                char *e = entries + (i << 7);

                if (*(int *)(e + 0x48) < 0)
                    *(int *)(e + 0x48) = 11;
                if (*(int *)(e + 0x4C) < 0)
                    *(int *)(e + 0x4C) = 11;
            }
        }
    } else {
        D_L01_001DFEF8_004252F0 = 0;
    }
    {
        int i;

        for (i = 0; i < D_L01_001E0F14_004252F0; i++)
            ((Tfrag *)D_L01_001E0F10_004252F0)[i].h36 = 0xFFFF;
    }
    {
        int i = 0;

        while (i < D_L01_001E0F14_004252F0) {
            unsigned short *q = (unsigned short *)0x70003000;
            int k = 0;

            while (k < 0x3FF && i < D_L01_001E0F14_004252F0) {
                *q++ = i;
                k++;
                i++;
            }
            *q = 0xFFFF;
            func_003CAC10((void *)0x70003000);
        }
    }
    D_L01_001EA9C0_004252F0.mark4C = heap;

    {
        int c;
    /* section 0x10: the help text of the current language (D_001A7BB2[2]) */
    if (((int *)hdr)[0x10 / 4]) {
        int lang = display_is_50hz_us.lang * 4;
        char *s = hdr + *(int *)(hdr + lang + 0x10);
        int size;
        int i;

        D_L01_002E5F70_004252F0.count = *(int *)s;
        s += 4;
        size = *(int *)s;
        s += 4;
        D_L01_001DFD40_004252F0 = (HelpTextEntry *)heap;
        size += 3;
        size &= ~3;
        func_00388550(heap, s, size);
        for (i = 0; i < D_L01_002E5F70_004252F0.count; i++) {
            int delta = (int)D_L01_001DFD40_004252F0;

            D_L01_001DFD40_004252F0[i].offset += delta;
        }
        heap = (char *)(((int)(heap + size) + 0x3F) & 0xFFFFFFC0u);
    }
    D_L01_001EA9C0_004252F0.mark50 = heap;

    /* section 0x34: the ties */
    {
        char *s = (hdr + ((int *)hdr)[(0x34) / 4]);
        int n = *(int *)s;
        char *mark;
        int last;
        int i;

        s += 0x10;
        D_L01_001E0F60_004252F0 = n;
        if (n >= 0x1000)
            D_L01_001E0F60_004252F0 = 0xFFF;
        D_L01_001E0F54_004252F0 = (TieBounds *)heap;
        D_L01_001E0F64_004252F0 = (unsigned short *)D_L01_001EA9C0_004252F0.i14;
        heap += D_L01_001E0F60_004252F0 << 5;
        D_L01_001E0F8C_004252F0 = 0x10000;
        D_L01_001E0F88_004252F0 = D_L01_0023E880_004252F0;
        D_L01_001E0F7C_004252F0 = 0;
        D_L01_001E0F80_004252F0 = 0;
        D_L01_001E0F84_004252F0 = 0;
        if (D_L01_001E0F60_004252F0)
            func_00388440(D_L01_001E0F54_004252F0, 0, D_L01_001E0F60_004252F0 << 5);
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        D_L01_001E0F5C_004252F0 = (InstanceMatrix *)heap;
        heap += D_L01_001E0F60_004252F0 << 6;
        if (D_L01_001E0F60_004252F0)
            func_00388440(D_L01_001E0F5C_004252F0, 0, D_L01_001E0F60_004252F0 << 6);
        mark = heap;
        last = -1;
        D_L01_001E0F58_004252F0 = D_L01_001E0F54_004252F0 + D_L01_001E0F60_004252F0;
        for (i = 0; i < D_L01_001E0F60_004252F0; i++) {
            TieBounds *tie = D_L01_001E0F54_004252F0 + i;
            InstanceMatrix *m = D_L01_001E0F5C_004252F0 + i;
            int draw;
            int occl;
            float scale;
            float t;
            Vec_428098 *r1;
            Vec_428098 *r2;

            tie->b1D = D_L01_0023C880_004252F0[*(int *)s];
            if (tie->b1D != last) {
                D_L01_0023C580_004252F0[tie->b1D]->first = i;
                D_L01_0023C580_004252F0[tie->b1D]->h3E = 0;
                D_L01_0023C580_004252F0[tie->b1D]->table = mark;
                last = tie->b1D;
            }
            r1 = &m->row[1];
            r2 = &m->row[2];
            D_L01_0023C580_004252F0[tie->b1D]->h3E++;
            draw = *(int *)(s + 4) >> 4;
            if (draw >= 0x100)
                draw = 0xFF;
            mark += ((D_L01_0023C580_004252F0[tie->b1D]->h38 + 3) >> 1) << 2;
            tie->b1C = draw;
            tie->h18 = 0;
            tie->h1A = 0xFFFF;
            tie->h16 = 0;
            tie->h14 = 0xFFFF;
            tie->b1F = 0xFF;
            occl = *(int *)(s + 0xC);
            m->row[0].q = *(TI128__428098 *)(s + 0x10);
            m->row[1].q = *(TI128__428098 *)(s + 0x20);
            m->row[2].q = *(TI128__428098 *)(s + 0x30);
            m->row[3].q = *(TI128__428098 *)(s + 0x40);
            s += 0x50;
            if (m->row[0].f[0] * (m->row[1].f[1] * m->row[2].f[2] - m->row[1].f[2] * m->row[2].f[1])
                + m->row[1].f[0] * (m->row[0].f[2] * m->row[2].f[1] - m->row[0].f[1] * m->row[2].f[2])
                + m->row[2].f[0] * (m->row[0].f[1] * m->row[1].f[2] - m->row[0].f[2] * m->row[1].f[1]) < 0.0f)
                tie->b1E |= 8;
            tie->h10 = occl;
            tie->h12 = i;
            m->row[3].f[3] = D_L01_0023C580_004252F0[tie->b1D]->f40;
            func_003888C8(tie, &D_L01_0023C580_004252F0[tie->b1D]->sphere, m);
            scale = func_00388770(&m->row[0]);
            scale = fmax_asm(scale, func_00388770(r1));
            scale = fmax_asm(scale, func_00388770(r2));
            tie->bounds.f[3] = D_L01_0023C580_004252F0[tie->b1D]->sphere.f[3] * scale;
            func_00388718(tie, tie, m->row[3].f[3]);
            vec_add_ba(tie, tie, &m->row[3]);
            (D_L01_001E0F5C_004252F0 + i)->row[0].f[3] = 1.0f / func_00388770(&(D_L01_001E0F5C_004252F0 + i)->row[0]);
            (D_L01_001E0F5C_004252F0 + i)->row[1].f[3] = 1.0f / func_00388770(&(D_L01_001E0F5C_004252F0 + i)->row[1]);
            (D_L01_001E0F5C_004252F0 + i)->row[2].f[3] = 1.0f / func_00388770(&(D_L01_001E0F5C_004252F0 + i)->row[2]);
            tie->h18 = *(unsigned short *)s;
            s += 0x10;
        }
        func_00388440(heap, 0, mark - heap);
        heap = (char *)(((int)(mark) + 0x3F) & 0xFFFFFFC0u);
    }

    /* section 0x94: tie groups */
    if (((int *)hdr)[0x94 / 4]) {
        short *s = (short *)(hdr + ((int *)hdr)[(0x94) / 4]);
        int idx = *s++;

        while (idx != -1) {
            if (idx < D_L01_001E0F60_004252F0) {
                TieBounds *tie = D_L01_001E0F54_004252F0 + idx;
                TieClass *cls = D_L01_0023C580_004252F0[tie->b1D];
                int n = *s;
                int w = cls->h38 + 3;
                char *dst = cls->table + (((w >> 1) * (idx - cls->first)) << 2);

                if (n == (w & 0xFFFE) || ((w & 0xFFFE) == 0x202 && n == 0x200))
                    func_00388550(dst, s + 1, n << 1);
            }
            s += *s + 1;
            idx = *s++;
        }
    }

    /* section 0x38: a relocated pointer table */
    {
        int *s = (int *)(hdr + ((int *)hdr)[(0x38) / 4]);
        int n = *s++;
        int size = *s++;
        int *offs;
        char *base;

        s += 2;
        offs = s;
        D_L01_001D6764_004252F0 = (int *)heap;
        heap += n << 2;
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        s += (n + 3) & ~3;
        base = heap;
        heap += size;
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        if (n) {
            int i;

            for (i = 0; i < n; i++) {
                if (offs[i] != -1) {
                    D_L01_001D6768_004252F0 = i + 1;
                    D_L01_001D6764_004252F0[i] = (int)(base + offs[i]);
                } else {
                    D_L01_001D6764_004252F0[i] = 0;
                }
            }
        }
        if (size)
            func_003885F0(base, (char *)(((int)s + 0xF) & ~0xF), size);
    }
    D_L01_001EA9C0_004252F0.mark54 = heap;

    /* section 0x40: the shrubs */
    {
        char *s = (hdr + ((int *)hdr)[(0x40) / 4]);
        int n = *(int *)s;
        int last;
        int i;
        int j;

        D_L01_001E0E48_004252F0 = (ShrubBounds *)heap;
        s += 0x10;
        D_L01_001E0E44_004252F0 = n;
        heap += n << 5;
        if (n)
            func_00388440(D_L01_001E0E48_004252F0, 0, n << 5);
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        D_L01_001E0E50_004252F0 = (InstanceMatrix *)heap;
        heap += D_L01_001E0E44_004252F0 << 6;
        if (D_L01_001E0E44_004252F0)
            func_00388440(D_L01_001E0E50_004252F0, 0, D_L01_001E0E44_004252F0 << 6);
        D_L01_001E0E54_004252F0 = (unsigned char *)heap;
        heap += D_L01_001E0E44_004252F0 * 0x60;
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        if (D_L01_001E0E44_004252F0)
            func_00388440(D_L01_001E0E54_004252F0, 0, D_L01_001E0E44_004252F0 * 0x60);
        last = -1;
        D_L01_001DA550_004252F0[1] = (int)D_L01_001E0E54_004252F0;
        D_L01_001E0E4C_004252F0 = D_L01_001E0E48_004252F0 + D_L01_001E0E44_004252F0;
        for (i = 0; i < D_L01_001E0E44_004252F0; i++) {
            int cls = D_L01_00238670_004252F0[*(int *)s];
            ShrubBounds *shrub = D_L01_001E0E48_004252F0 + i;
            InstanceMatrix *m = D_L01_001E0E50_004252F0 + i;
            Vec_428098 *r1;
            Vec_428098 *r2;
            float a, b, scale, t;
            int w, h, r, g, bl;

            shrub->b1A = cls;
            if (cls != last) {
                last = cls;
                D_L01_002384F0_004252F0[cls]->first = shrub;
                D_L01_002384F0_004252F0[cls]->h16 = 0;
            }
            D_L01_002384F0_004252F0[cls]->h16++;
            shrub->h18 = i;
            shrub->f10 = *(float *)(s + 4);
            if (shrub->f10 < 16.0f)
                shrub->f10 = 16.0f;
            shrub->b1B = 0;
            shrub->h1E = 0xFFFF;
            if (D_L01_002384F0_004252F0[cls]->p1C) {
                shrub->b17 = *D_L01_002384F0_004252F0[cls]->p1C;
                t = shrub->b17 + 24.0f;
                if (shrub->f10 < t)
                    shrub->f10 = t;
            }
            r1 = &m->row[1];
            r2 = &m->row[2];
            m->row[0].q = *(TI128__428098 *)(s + 0x10);
            m->row[1].q = *(TI128__428098 *)(s + 0x20);
            m->row[2].q = *(TI128__428098 *)(s + 0x30);
            m->row[3].q = *(TI128__428098 *)(s + 0x40);
            m->row[3].f[3] = D_L01_002384F0_004252F0[cls]->f20;
            m->row[2].i[3] = 0;
            s += 0x50;
            if (D_L01_002384F0_004252F0[cls]->p1C && !((int *)D_L01_002384F0_004252F0[cls]->p1C)[7]) {
                a = (func_00388770(&m->row[0]) + func_00388770(r1)) * 0.5f;
                b = func_00388770(r2);
                h = b * 4096.0f;
                w = a * 4096.0f;
                if (h > 0x10000)
                    h = 0x10000;
                if (w > 0x10000)
                    w = 0x10000;
                m->row[2].i[3] = w | (h << 16);
            }
            r = *(int *)s;
            s += 4;
            g = *(int *)s;
            s += 4;
            bl = *(int *)s;
            s += 8;
            g = (g << 8) | 0x80000000;
            m->row[0].i[3] = (bl << 16) | g | r;
            shrub->h1C = *(unsigned short *)s;
            s += 0x10;
            func_003888C8(shrub, D_L01_002384F0_004252F0[cls], m);
            scale = func_00388770(&m->row[0]);
            scale = fmax_asm(scale, func_00388770(r1));
            scale = fmax_asm(scale, func_00388770(r2));
            shrub->bounds.f[3] = D_L01_002384F0_004252F0[cls]->fC * scale;
            func_00388718(shrub, shrub, m->row[3].f[3]);
            vec_add_ba(shrub, shrub, &m->row[3]);
        }
        j = 0;
        while (j < D_L01_001E0E44_004252F0) {
            unsigned short *q = (unsigned short *)0x70000000;
            int k = 0;

            while (j < D_L01_001E0E44_004252F0 && k < 0xFA0) {
                *q++ = j;
                k++;
                j++;
            }
            *q = 0xFFFF;
            func_003DB5C0((void *)0x70000000);
        }

        for (c = 0; c < D_L01_001E0E44_004252F0; c++) {
            unsigned char *q = D_L01_001E0E54_004252F0 + c * 0x60;
            int r = 0;
            int g = 0;
            int b = 0;
            int texels = 24;
            int k;

            for (k = 0; k < texels; k++) {
                r += q[0];
                g += q[1];
                b += q[2];
                q += 4;
            }
            g /= texels;
            b /= texels;
            r /= texels;
            *(int *)((char *)D_L01_001E0E50_004252F0 + c * 0x40 + 0x1C) = (b << 16) | (g << 8) | r;
        }
    }

    }
    /* section 0x44: another relocated pointer table */
    {
        int *s = (int *)(hdr + ((int *)hdr)[(0x44) / 4]);
        int n = *s++;
        int size = *s++;
        int *offs;

        s += 2;
        offs = s;
        D_L01_001D676C_004252F0 = (int *)heap;
        heap += n << 2;
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        s += n;
        tmp = (int)heap;
        heap += size;
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        if (n) {
            int i;

            for (i = 0; i < n; i++) {
                if (offs[i] != -1) {
                    D_L01_001D6770_004252F0 = i + 1;
                    D_L01_001D676C_004252F0[i] = tmp + offs[i];
                } else {
                    D_L01_001D676C_004252F0[i] = 0;
                }
            }
        }
        if (size)
            func_003885F0((char *)tmp, (char *)(((int)s + 0xF) & ~0xF), size);
    }

    /* section 8: 32-byte records */
    if (((int *)hdr)[8 / 4]) {
        char *s = (hdr + ((int *)hdr)[(8) / 4]);
        int n = *(int *)s;

        D_L01_001DF884_004252F0 = (CameraInstance *)heap;
        s += 0x10;
        D_L01_001DF888_004252F0 = n;
        heap += n << 5;
        if (n)
            func_00388440(D_L01_001DF884_004252F0, 0, n << 5);
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        {
            int i;

            for (i = 0; i < D_L01_001DF888_004252F0; i++) {
                CameraInstance *e = &D_L01_001DF884_004252F0[i];

                e->iC = *(int *)s;
                s += 4;
                e->f0 = ((float *)s)[0];
                e->f4 = ((float *)s)[1];
                e->f8 = ((float *)s)[2];
                s += 0xC;
                e->f10 = ((float *)s)[0];
                e->f14 = ((float *)s)[1];
                e->f18 = ((float *)s)[2];
                s += 0xC;
                e->i1C = *(int *)s;
                s += 4;
            }
        }
    }

    /* section 0xC: 0x90-byte records */
    if (((int *)hdr)[0xC / 4]) {
        char *s = (hdr + ((int *)hdr)[(0xC) / 4]);
        int n = *(int *)s;

        s += 0x10;
        sound_slots_base_us.count = n;
        if (n) {
            int size = n * 0x90;
            int i;

            sound_slots_base_us.table = (LevelSoundRecord *)heap;
            heap += size;
            heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
            func_00388440(sound_slots_base_us.table, 0, size);
            for (i = 0; i < sound_slots_base_us.count; i++) {
                LevelSoundRecord *e = sound_slots_base_us.table + i;

                func_00388550(e, s, 0x90);
                s += 0x90;
                func_L01_004A7680(e);
            }
        } else {
            sound_slots_base_us.table = 0;
        }
    }

    /* section 0x4C: the mobys */
    D_L01_001EA9C0_004252F0.mark58 = heap;
    idx = D_L01_001F4BC0_004252F0;
    {
        char *p = (hdr + ((int *)hdr)[(0x4C) / 4]);
        int n2;
        int count = 0;
        int n;
        char *next;
        int i;

        n = *(int *)p;
        p += 4;
        n2 = *(int *)p;
        p += 0xC;
        D_L01_001E009C_004252F0 = (LoadedMoby *)heap;
        func_00388440(heap, 0, (n + n2) << 8);
        func_00388440(D_L01_001EFD00_004252F0, 0, 0xC0);
        func_00388440(D_L01_001EFDC0_004252F0, 0, 0xC0);
        for (i = 0; i < n; i++) {
            int cls;
            int bolts;
            int w2;
            int flags;
            int uid;
            int bolts2;
            int xp;
            int xp2;
            int w9;
            char skip = 0;

            next = p + ((*(int *)p >> 2) << 2);
            p += 4;
            cls = *(int *)p;
            p += 4;
            w2 = *(int *)p;
            p += 4;
            flags = *(int *)p;
            p += 4;
            uid = *(int *)p;
            p += 4;
            {
                int b1 = *(int *)p;
                p += 4;
                bolts2 = *(int *)p;
                bolts = b1;
                p += 4;
            }
            {
                int x1 = *(int *)p;
                p += 4;
                xp2 = *(int *)p;
                xp = x1;
                p += 4;
            }
            w9 = *(int *)p;
            p += 4;
            if (cls >= 0 && w9 > 0) {
                int st = (progress_flags_us[cls + (level_current_us << 4)] >> (w2 << 1)) & 3;

                if (st == 0)
                    st = nanotech_amount_pick(cls);
                if (*(int *)p == 0x1F5 || *(int *)p == 0x200) {
                    if (w9 < st)
                        skip = 1;
                    else
                        skip = 0;
                } else if (st < w9) {
                    D_L01_001EFD00_004252F0[cls][w2] += xp;
                    D_L01_001EFDC0_004252F0[cls][w2] += bolts;
                    skip = 1;
                }
            }
            if (!skip && flags) {
                if (D_L01_00237880_004252F0.spent[uid]) {
                    skip = 1;
                } else if (flags & 3) {
                    if (D_L01_001DFF00_004252F0[cls] & 0x80) {
                        if (flags & 2) {
                            if (!get_nib_428098(level_current_us, uid >> 1, uid & 1)) set_nib_428098(level_current_us, uid >> 1, uid & 1);
                            bolts = bolts2;
                            xp = xp2;
                        } else {
                            skip = 1;
                        }
                    } else {
                        int t = (flags & 1) == 0;

                        if (t)
                            skip = 1;
                        else
                            skip = 0;
                    }
                } else if (flags & 8) {
                    if (reload) {
                        unsigned char *bp = &moby_kill_counts_us[(uid >> 1) + (level_current_us << 10)];
                        unsigned char v = *bp;
                        unsigned char lo = v & 0xF8;

                        v &= 0x8F;
                        if (!(uid & 1))
                            v = lo;
                        *bp = v;
                    } else {
                        int v = moby_kill_counts_us[(uid >> 1) + (level_current_us << 10)];

                        if (((uid & 1) ? (v >> 4) : v) & 7)
                            skip = 1;
                    }
                } else if ((flags & 0xC) == 4) {
                    int v = moby_kill_counts_us[(uid >> 1) + (level_current_us << 10)];

                    if (((uid & 1) ? (v >> 4) : v) & 7)
                        skip = 1;
                }
            }
            if (*(int *)p == 0x7D0)
                skip = 1;
            if (skip) {
                idx[i] = -1;
            } else {
                LoadedMoby *m;
                int snap;
                float lift;
                int pv;
                int r;
                int g;
                int b;
                int upd;

                idx[i] = count;
                m = D_L01_001E009C_004252F0 + count;
                func_003BD0D8(m, *(int *)p);
                p += 4;
                m->hB2 = uid;
                m->bB0 = cls;
                m->bB1 = w2 & 0xF;
                if (flags == 0)
                    m->bB1 |= 0x80;
                m->hB4 = bolts;
                m->hB6 = xp;
                if (m->pClass)
                    m->f2C = ((MobyClassHeader *)m->pClass)->f24 * *(float *)p;
                p += 4;
                m->h32 = *(unsigned short *)p;
                p += 4;
                m->b30 = *(unsigned char *)p;
                p += 0xC;
                m->pos.f[0] = ((float *)p)[0];
                m->pos.f[1] = ((float *)p)[1];
                m->pos.f[2] = ((float *)p)[2];
                p += 0xC;
                m->rot[0] = ((float *)p)[0];
                m->rot[1] = ((float *)p)[1];
                m->rot[2] = ((float *)p)[2];
                p += 0xC;
                m->b21 = *(unsigned char *)p;
                p += 4;
                snap = *(int *)p;
                p += 4;
                lift = *(float *)p;
                p += 4;
                if (snap) {
                    float h = func_003BE7F0(&m->pos, 0, 0, 0.5f);

                    if (0.0f < h)
                        m->pos.f[2] = h + lift;
                }
                p += 4;
                pv = *(int *)p;
                m->h36 = 0x7F80;
                p += 4;
                m->i68 = pv;
                if (*(int *)p == 0)
                    m->h36 = 0;
                p += 4;
                if (m->pClass)
                    ((MobyClassHeader *)m->pClass)->h44 |= *(unsigned short *)p;
                m->h34 |= *(unsigned short *)p;
                p += 4;
                if (m->pClass)
                    func_003C26C8(m);
                r = *(int *)p;
                p += 4;
                g = *(int *)p;
                p += 4;
                b = *(int *)p;
                p += 4;
                upd = *(int *)p;
                p += 4;
                func_003C1A40(m, (b << 16) + (g << 8) + r, 0, 0, 0);
                m->i38 = upd;
                m->b7E &= 0xFE;
                if (level_current_us >= 0) {
                    if (*(int *)p != -1)
                        store_current_level_table_value(m, *(int *)p);
                }
                count++;
            }
            p = next;
        }
        {
            int total = (count + n2) << 8;
            LoadedMoby *dummy = D_L01_001E009C_004252F0 + count;

            D_L01_001DF9CC_004252F0 = dummy;
            func_003BD0D8(dummy, 0);
            dummy->state = 0xFD;
            heap += total;
            D_L01_001E00A0_004252F0 = D_L01_001DF9CC_004252F0 + 1;
            D_L01_001E00A0_004252F0->state = 0xFF;
            D_L01_001E00B0_004252F0 = (LoadedMoby *)heap;
            heap += n2 << 8;
            D_L01_001E00B4_004252F0 = n2 << 2;
            D_L01_001E00A4_004252F0 = (LoadedMoby *)((char *)D_L01_001E009C_004252F0 + total - 0x100);
            heap = (char *)func_003BD428(n2, (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u));
            D_L01_001EA9C0_004252F0.mark5C = heap;
        }
    }

    /* sections 0x60 / 0x5C: pointed-to blobs copied into the heap */
    if (((int *)hdr)[0x60 / 4]) {
        char *pv = (hdr + ((int *)hdr)[(0x60) / 4]);
        DataBlockEntry *tbl = (DataBlockEntry *)(hdr + ((int *)hdr)[(0x5C) / 4]);
        int i;
        LoadedMoby *m;

        for (i = 0; i < D_L01_001DF888_004252F0; i++) {
            int k = D_L01_001DF884_004252F0[i].i1C;

            if (k < 0) {
                D_L01_001DF884_004252F0[i].i1C = 0;
            } else {
                int size = tbl[k].size;
                char *src = pv + tbl[k].offset;

                D_L01_001DF884_004252F0[i].i1C = (int)heap;
                func_003885F0(heap, src, size);
                tbl[k].offset = (int)heap;
                heap += size;
            }
        }
        for (i = 0; i < sound_slots_base_us.count; i++) {
            int k = sound_slots_base_us.table[i].i8;

            if (k < 0) {
                sound_slots_base_us.table[i].i8 = 0;
            } else {
                int size = tbl[k].size;
                char *src = pv + tbl[k].offset;

                sound_slots_base_us.table[i].i8 = (int)heap;
                func_003885F0(heap, src, size);
                tbl[k].offset = (int)heap;
                heap += size;
            }
        }
        for (m = D_L01_001E009C_004252F0; m != D_L01_001E00A0_004252F0; m++) {
            if (m->oClass == 0) {
                m->i68 = 0;
            } else {
                int k = m->i68;

                if (k < 0) {
                    m->i68 = 0;
                } else {
                    int size = tbl[k].size;
                    char *src = pv + tbl[k].offset;

                    m->i68 = (int)heap;
                    func_003885F0(heap, src, size);
                    tbl[k].offset = (int)heap;
                    heap += size;
                }
            }
        }
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
    }
    D_L01_001EA9C0_004252F0.mark60 = heap;

    /* section 0x58: moby references through the blob directory */
    if (((int *)hdr)[0x58 / 4]) {
        int *q = (int *)(hdr + ((int *)hdr)[(0x58) / 4]);
        DataBlockEntry *tbl = (DataBlockEntry *)(hdr + ((int *)hdr)[(0x5C) / 4]);

        while (q[0] >= 0) {
            int x = tbl[q[0]].offset;
            int off = q[1];

            if (x >= D_L01_001EA9C0_004252F0.i18) {
                int *r = (int *)(x + off);

                if (*r >= 0)
                    *r = idx[*r];
            }
            q += 2;
        }
    }

    /* section 0x64: pointer relocations through the blob directory */
    if (((int *)hdr)[0x64 / 4]) {
        int *q = (int *)(hdr + ((int *)hdr)[(0x64) / 4]);
        DataBlockEntry *tbl = (DataBlockEntry *)(hdr + ((int *)hdr)[(0x5C) / 4]);

        while (q[0] >= 0) {
            int x = tbl[q[0]].offset;
            int off = q[1];

            if (x >= D_L01_001EA9C0_004252F0.i18) {
                int *r = (int *)(x + off);

                *r += x;
            }
            q += 2;
        }
    }

    /* section 0x50: moby groups */
    func_00388440(D_L01_0021DEA0_004252F0, 0, 0x440);
    {
    int off = ((int *)hdr)[0x50 / 4];

    D_L01_001E00D8_004252F0 = 0;
    if (off) {
        char *q = hdr + off;
        char *base = heap;
        int *offs;
        int n;
        int size;
        int i;

        n = *(int *)q;
        q += 4;
        size = *(int *)q;
        offs = (int *)(q + 0xC);
        heap += size;
        q = (char *)offs + (n << 2);
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        if (size)
            func_003885F0(base, q, size);
        for (i = 0; i < n; i++, offs++) {
            tmp = *offs;
            if (tmp >= 0) {
                int g = (int)(base + tmp);
                unsigned short *src;
                short *dst;

                D_L01_0021DEA0_004252F0[i] = g;
                src = (unsigned short *)g;
                dst = (short *)src;
                D_L01_001E00D8_004252F0 = i + 1;
                do {
                    int id = *src;
                    short t;

                    tmp = *(short *)src;
                    g = (id & 0x7FFF) << 1; /* the entry's slot in the moby index, in two steps */
                    g += (int)idx;
                    tmp &= 0x8000;
                    t = *(short *)g;
                    if (t >= 0)
                        *dst++ = t;
                    if (tmp) {
                        if (D_L01_0021DEA0_004252F0[i] < (int)dst)
                            dst[-1] |= 0x8000;
                        else
                            D_L01_0021DEA0_004252F0[i] = 0;
                        break;
                    }
                    src++;
                } while (!tmp);
            }
        }
    }

    }

    /* section 0x54: blob pointers into a copied pool */
    {
    int off = ((int *)hdr)[0x54 / 4];

    D_L01_001E00DC_004252F0 = D_L01_001E00D8_004252F0;
    D_L01_001E00D8_004252F0 += 0x20;
    if (off) {
        char *q = hdr + off;
        char *base = heap;
        DataBlockEntry *tbl;
        int size;
        int n;
        int i;

        size = *(int *)q;
        q += 4;
        n = *(int *)q;
        q += 0xC;
        heap += size;
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        if (size)
            func_003885F0(base, q, size);
        q += size;
        tbl = (DataBlockEntry *)(hdr + ((int *)hdr)[(0x5C) / 4]);
        for (i = 0; i < n; i++) {
            int w = *(int *)q;
            int hi = w >> 16;
            int x = tbl[w & 0xFFFF].offset;

            if (x >= D_L01_001EA9C0_004252F0.i18)
                *(int *)(x + hi) = (int)(base + *(int *)(q + 4));
            q += 8;
        }
    }

    }

    /* section 0x78: paths */
    if (((int *)hdr)[0x78 / 4]) {
        char *q = (hdr + ((int *)hdr)[(0x78) / 4]);
        char *src;
        int size;
        int i;

        D_L01_001E01B4_004252F0 = *(int *)q;
        src = q + *(int *)(q + 4);
        size = *(int *)(q + 8);
        D_L01_001E01B8_004252F0 = heap;
        heap += size;
        q += 0x10;
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        if (size)
            func_003885F0(D_L01_001E01B8_004252F0, src, size);
        for (i = 0; i < D_L01_001E01B4_004252F0; i++) {
            LevelPathHeader *e = (LevelPathHeader *)(D_L01_001E01B8_004252F0 + *(int *)q);

            D_L01_0021F740_004252F0[i] = (char *)e;
            e->i4 = 0;
            q += 4;
        }
    }

    /* section 0x7C: rails */
    if (((int *)hdr)[0x7C / 4]) {
        char *q = (hdr + ((int *)hdr)[(0x7C) / 4]);
        char *src;
        char *copy;
        int n;
        int size;
        int i;

        n = *(int *)q;
        D_L01_001DFD14_004252F0 = n;
        src = q + *(int *)(q + 4);
        size = *(int *)(q + 8);
        D_L01_001DFD10_004252F0 = (LevelRail *)heap;
        heap += n << 5;
        q += 0x10;
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        for (i = 0; i < D_L01_001DFD14_004252F0; i++) {
            *(TI128__428098 *)&D_L01_001DFD10_004252F0[i] = *(TI128__428098 *)q;
            q += 0x10;
            D_L01_001DFD10_004252F0[i].i14 = *(int *)q;
            q += 0x10;
        }
        copy = heap;
        heap += size;
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        if (size)
            func_003885F0(copy, src, size);
        for (i = 0; i < D_L01_001DFD14_004252F0; i++) {
            D_L01_001DFD10_004252F0[i].data = copy + *(int *)q;
            q += 4;
        }
    }

    /* section 0x74: clip volumes, 0x90-byte records from 0x80-byte sources */
    if (((int *)hdr)[0x74 / 4]) {
        char *q = (hdr + ((int *)hdr)[(0x74) / 4]);
        int n = *(int *)q;
        int i;

        D_L01_001E019C_004252F0 = heap;
        D_L01_001E01A0_004252F0 = n;
        q += 0x10;
        heap += n * 0x90;
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        if (n)
            func_00388440(D_L01_001E019C_004252F0, 0, n * 0x90);
        for (i = 0; i < D_L01_001E01A0_004252F0; i++) {
            func_00388550(D_L01_001E019C_004252F0 + i * 0x90, q, 0x90);
            q += 0x80;
        }
    }

    /* sections 0x68, 0x6C, 0x70: cuboids, spheres and cylinders */
    if (((int *)hdr)[0x68 / 4]) {
        char *q = (hdr + ((int *)hdr)[(0x68) / 4]);
        int n = *(int *)q;
        int i;

        D_L01_001E0180_004252F0 = heap;
        q += 0x10;
        D_L01_001E0184_004252F0 = n;
        heap += n << 7;
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        if (n)
            func_00388440(D_L01_001E0180_004252F0, 0, n << 7);
        for (i = 0; i < D_L01_001E0184_004252F0; i++) {
            func_00388550(D_L01_001E0180_004252F0 + (i << 7), q, 0x80);
            q += 0x80;
        }
    }
    if (((int *)hdr)[0x6C / 4]) {
        char *q = (hdr + ((int *)hdr)[(0x6C) / 4]);
        int n = *(int *)q;
        int i;

        D_L01_001E01A4_004252F0 = heap;
        q += 0x10;
        D_L01_001E01A8_004252F0 = n;
        heap += n << 7;
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        if (n)
            func_00388440(D_L01_001E01A4_004252F0, 0, n << 7);
        for (i = 0; i < D_L01_001E01A8_004252F0; i++) {
            func_00388550(D_L01_001E01A4_004252F0 + (i << 7), q, 0x80);
            q += 0x80;
        }
    }
    if (((int *)hdr)[0x70 / 4]) {
        char *q = (hdr + ((int *)hdr)[(0x70) / 4]);
        int n = *(int *)q;
        int i;

        D_L01_001E01AC_004252F0 = heap;
        q += 0x10;
        D_L01_001E01B0_004252F0 = n;
        heap += n << 7;
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        if (n)
            func_00388440(D_L01_001E01AC_004252F0, 0, n << 7);
        for (i = 0; i < D_L01_001E01B0_004252F0; i++) {
            func_00388550(D_L01_001E01AC_004252F0 + (i << 7), q, 0x80);
            q += 0x80;
        }
    }

    /* section 0x88 */
    if (((int *)hdr)[0x88 / 4]) {
        char *s = (hdr + ((int *)hdr)[(0x88) / 4]);
        int size = *(int *)s;

        D_L01_001DF8C0_004252F0 = heap;
        s += 0x10;
        size += 0x4000;
        heap += size;
        func_00388550(D_L01_001DF8C0_004252F0, s, size);
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
    }

    /* section 0x80 */
    if (((int *)hdr)[0x80 / 4]) {
        char *s = (hdr + ((int *)hdr)[(0x80) / 4]);
        int n = *(int *)s;

        D_L01_001DFEF4_004252F0 = heap;
        s += 0x10;
        D_L01_001DFEF0_004252F0 = n;
        heap = (char *)(((int)heap + (n << 4) + 0x83F) & 0xFFFFFFC0u);
        if (n)
            func_00388550(D_L01_001DFEF4_004252F0, s, (n << 4) + 0x800);
        else
            func_00388550(D_L01_001DFEF4_004252F0, s, 0x800);
    }

    /* section 0x8C */
    if (((int *)hdr)[0x8C / 4]) {
        char *s = (hdr + ((int *)hdr)[(0x8C) / 4]);
        int n = *(int *)s;

        D_L01_001E0140_004252F0 = heap;
        s += 0x10;
        D_L01_001E0134_004252F0 = n;
        heap += n << 5;
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        if (n)
            func_00388550(D_L01_001E0140_004252F0, s, n << 5);
    }
    D_L01_001E02F8_004252F0 = heap;
    D_L01_001EA9C0_004252F0.mark64 = heap;
    heap += 0x20000;
    D_L01_001E0300_004252F0 = -1;
    D_L01_001E02FC_004252F0 = 0;
    D_L01_001E0304_004252F0 = 0;
    func_00388468(D_L01_002208C0_004252F0, 0x200);
    if (level_current_us >= 0) {
        D_0016C580.hero = 0;
        if (ship_pos[0] > 0.0f) {
            int i;
            LoadedMoby *ship;

            for (i = 19; i >= 0; i--)
                D_L01_0023ACF0_004252F0[i] = 0;
            ship = func_003BCFB0(0xD54, 0x80);
            ship->pos.f[0] = ship_pos[0];
            ship->pos.f[1] = ship_pos[1];
            ship->pos.f[2] = ship_pos[2];
            ship->rot[2] = ship_pos[3];
            ship->h32 = 0xFF;
            ship->b30 = 0x10;
            ship->i64 = (int)ship_update;
            ship->h34 &= ~2;
            if (ship->b63)
                ship->b63 = 8;
            func_003C26C8(ship);
            D_0016C580.hero = ship;
            store_current_level_table_value(ship, 0);
            ((MobyClassHeader *)((LoadedMoby *)D_0016C580.hero)->pClass)->b0C = 1;
            if (level_current_us != 11)
                ship_update(D_0016C580.hero);
        }
    }

    heap = (char *)(((int)heap + 0xF) & ~0xF);

    /* section 0x98: the group record and its five tables */
    {
        char *s;
        int size;
        int i;

        s = (hdr + ((int *)hdr)[(0x98) / 4]);
        D_L01_001DFCCC_004252F0 = (ShapeGroupTable *)heap;
        size = *(int *)s;
        heap += size;
        func_00388550(D_L01_001DFCCC_004252F0, s + 4, size);
        if (D_L01_001DFCCC_004252F0->p4)
            D_L01_001DFCCC_004252F0->p4 += (int)D_L01_001DFCCC_004252F0;
        else
            D_L01_001DFCCC_004252F0->p4 = 0;
        if (D_L01_001DFCCC_004252F0->p8)
            D_L01_001DFCCC_004252F0->p8 += (int)D_L01_001DFCCC_004252F0;
        else
            D_L01_001DFCCC_004252F0->p8 = 0;
        if (D_L01_001DFCCC_004252F0->pC)
            D_L01_001DFCCC_004252F0->pC += (int)D_L01_001DFCCC_004252F0;
        else
            D_L01_001DFCCC_004252F0->pC = 0;
        if (D_L01_001DFCCC_004252F0->p10)
            D_L01_001DFCCC_004252F0->p10 += (int)D_L01_001DFCCC_004252F0;
        else
            D_L01_001DFCCC_004252F0->p10 = 0;
        if (D_L01_001DFCCC_004252F0->p14)
            D_L01_001DFCCC_004252F0->p14 += (int)D_L01_001DFCCC_004252F0;
        else
            D_L01_001DFCCC_004252F0->p14 = 0;
        for (i = 0; i < D_L01_001DFCCC_004252F0->count; i++) {
            ShapeGroupEntry *e;

            e = (ShapeGroupEntry *)D_L01_001DFCCC_004252F0 + i;
            if (e[1].h0)
                e[1].iC += (int)D_L01_001DFCCC_004252F0->p4;
            else
                e[1].iC = 0;
            e = (ShapeGroupEntry *)D_L01_001DFCCC_004252F0 + i;
            if (e[1].h2)
                e[1].i10 += (int)D_L01_001DFCCC_004252F0->p8;
            else
                e[1].i10 = 0;
            e = (ShapeGroupEntry *)D_L01_001DFCCC_004252F0 + i;
            if (e[1].h4)
                e[1].i14 += (int)D_L01_001DFCCC_004252F0->pC;
            else
                e[1].i14 = 0;
            e = (ShapeGroupEntry *)D_L01_001DFCCC_004252F0 + i;
            if (e[1].h6)
                e[1].i18 += (int)D_L01_001DFCCC_004252F0->p10;
            else
                e[1].i18 = 0;
            e = (ShapeGroupEntry *)D_L01_001DFCCC_004252F0 + i;
            if (e[1].h8)
                e[1].i1C += (int)D_L01_001DFCCC_004252F0->p14;
            else
                e[1].i1C = 0;
        }
        {
            int bytes;

            D_L01_001DFCC8_004252F0 = (int)heap;
            bytes = D_L01_001DFCCC_004252F0->count * 0xE0;
            heap += bytes;
            func_00388440((void *)D_L01_001DFCC8_004252F0, 0, bytes);
        }
    }

    if (D_L01_001DFC00_004252F0 && ((int *)hdr)[0x90 / 4]) {
        int *q = (int *)(hdr + ((int *)hdr)[(0x90) / 4]);
        int *q0;
        int n1;
        int n2;
        int n3;
        int bad1 = 1;
        int bad2;

        q0 = q;
        n1 = q[0];
        n2 = q[1];
        n3 = q[2];
        q += 4;
        if (D_L01_001F3FC0_004252F0.count) {
            q += n1 * 2;
            if (D_L01_001F3FC0_004252F0.i18 == n1)
                bad1 = 0;
            D_L01_001F3FC0_004252F0.i1C = bad1 == 0;
        } else if (D_L01_001E0F14_004252F0 == n1) {
            int i;

            bad1 = 0;
            for (i = 0; i < n1; i++) {
                if (((Tfrag *)D_L01_001E0F10_004252F0)[i].b3D != q[1])
                    bad1 = 1;
                q += 2;
            }
        } else {
            q += n1 * 2;
        }
        bad2 = 1;
        if (D_L01_001E0F58_004252F0 - D_L01_001E0F54_004252F0 == n2) {
            int i;

            bad2 = 0;
            for (i = 0; i < n2; i++) {
                int id = (unsigned short)q[1];

                if (D_L01_001E0F54_004252F0[i].h10 != id)
                    bad2 = 1;
                q += 2;
            }
        } else {
            q += n2 * 2;
        }
        {
            LoadedMoby *m;
            unsigned short *table;
            int i;

            table = D_L01_001E0F64_004252F0 + 0x78000;
            func_00388440(table, -1, 0x10000);
            for (i = 0; i < n3; i++) {
                if ((unsigned)(q[i * 2 + 1] + 0x4000) < 0x8000)
                    table[q[i * 2 + 1] + 0x4000] = q[i * 2];
            }
            for (m = D_L01_001E009C_004252F0; m->state != 0xFF; m++) {
                if (m->h36 != 0x7F80) {
                    if ((unsigned)(m->hB2 + 0x4000) < 0x8000) {
                        short v = table[m->hB2 + 0x4000];

                        if (v < 0)
                            m->h36 = 0x7F80;
                        else
                            m->h36 = ((v >> 3) << 8) | (1 << (v & 7));
                    } else {
                        m->h36 = 0x7F80;
                    }
                }
            }
        }
        if (bad1) {
            if (D_L01_001E0F14_004252F0 > 0) {
                unsigned short *e = (unsigned short *)(D_L01_001E0F10_004252F0 + 0x3A);
                int left = D_L01_001E0F14_004252F0;

                do {
                    *e = 0x7F80;
                    e = (unsigned short *)((char *)e + 0x40);
                } while (--left);
            }
        } else if (D_L01_001F3FC0_004252F0.count) {
            int i;

            q = q0 + 4;
            for (i = 0; i < n1; i++) {
                int w = q[0];

                D_L01_001F3FC0_004252F0.bits[i] = ((w >> 3) << 8) | (1 << (w & 7));
                q += 2;
            }
        } else {
            int i;

            q = q0 + 4;
            for (i = 0; i < n1; i++) {
                int w = q[0];

                ((Tfrag *)D_L01_001E0F10_004252F0)[i].h3A = ((w >> 3) << 8) | (1 << (w & 7));
                q += 2;
            }
        }
        if (bad2) {
            TieBounds *t;
            unsigned short *table;
            int i;

            table = D_L01_001E0F64_004252F0 + 0x78000;
            q = &q0[n1 * 2 + 4];
            func_00388440(table, 0xFFFEFFFE, 0x8000);
            for (i = 0; i < n2; i++) {
                if ((unsigned)q[i * 2 + 1] < 0x4000)
                    table[q[i * 2 + 1]] = q[i * 2];
            }
            for (t = D_L01_001E0F54_004252F0; t != D_L01_001E0F58_004252F0; t++) {
                int id = t->h10;

                if ((unsigned)id < 0x4000) {
                    short v = table[id];

                    if (v < 0)
                        t->h10 = 0x7F80;
                    else
                        t->h10 = ((v >> 3) << 8) | (1 << (v & 7));
                } else {
                    t->h10 = 0x7F80;
                }
            }
        } else {
            int i;

            q = &q0[n1 * 2 + 4];
            for (i = 0; i < n2; i++) {
                int w = q[0];

                D_L01_001E0F54_004252F0[i].h10 = ((w >> 3) << 8) | (1 << (w & 7));
                q += 2;
            }
        }
        D_L01_001DFC14_004252F0 = 2;
    } else {
        LoadedMoby *moby;
        TieBounds *tie;

        for (moby = D_L01_001E009C_004252F0; moby != D_L01_001E00A4_004252F0; moby++)
            moby->h36 = 0x7F80;
        for (tie = D_L01_001E0F54_004252F0; tie != D_L01_001E0F58_004252F0; tie++)
            tie->h10 = 0x7F80;
        if (D_L01_001E0F14_004252F0 > 0) {
            unsigned short *e = (unsigned short *)(D_L01_001E0F10_004252F0 + 0x3A);
            int left = D_L01_001E0F14_004252F0;

            do {
                *e = 0x7F80;
                e = (unsigned short *)((char *)e + 0x40);
            } while (--left);
        }
        D_L01_001DFC14_004252F0 = 0;
        D_L01_001F3FC0_004252F0.i1C = 0;
    }
    func_00383848();
    hero_reset_us();
    hero_level_start();
    camera_system_init();
    func_00380AB0();
    pad_history_clear(0);
    shared_state_reset();
    entity_slots_reset();
    func_L01_00454238();
    func_L01_00454268();
    death_list_clear();
    func_L01_00410098_004252F0();
    D_L01_001E01C0_004252F0 = 0;
    {
        int i;

        for (i = 7; i >= 0; i--)
            D_L01_0021FB38_004252F0[i].h0 = 0;
        for (i = 11; i >= 0; i--)
            (&D_L01_001E240C_004252F0)[i - 11] = 0;
    }
    D_L01_0021FF38_004252F0[0] = 0;
    D_L01_001E0200_004252F0 = 0;
    D_L01_001E0240_004252F0 = 0;
    D_L01_001D7B80_004252F0 = 0xE0;
    D_L01_001D7B88_004252F0 = 0xE0;
    D_L01_001D7B8C_004252F0 = 0xE0;
    D_L01_001D7B90_004252F0 = 0xE0;
    D_L01_001D7B94_004252F0 = 0xE0;
    D_L01_001DFBC0_004252F0 = 0;
    D_L01_001DFCB4_004252F0 = 0;
    if (D_0016C580.hero)
        *(long *)((char *)D_0016C580.hero + 0x38) = *(long *)((char *)hero_us.body_moby + 0x38);
    screen_fade_in_start(0, 8.0f);
    switch (level_current_us) {
    case 2:
    case 5:
    case 6:
    case 7:
    case 8:
    case 10:
        D_L01_001DF9C0_004252F0 = D_L01_001D6128_004252F0;
        break;
    default:
        D_L01_001DF9C0_004252F0 = D_L01_001D60F8_004252F0;
        break;
    }
    D_L01_001D6158_004252F0 = D_L01_001DF9C0_004252F0;
    return heap;
}
/* localdecomp:end func_L01_004252F0 */
