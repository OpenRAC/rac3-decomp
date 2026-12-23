#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

/* NTSC-U counterpart of func_L39_005A12B8. The level loader passes 8.0f to the
 * final setup call where PAL passes 7.0f. The two short caller suffixes
 * preserve the compiler's register order for the buffer and matrix bases. */
/* localdecomp:start func_L39_0059F650 */
typedef int TI128__59F650 __attribute__((mode(TI)));
typedef union { TI128__59F650 q; float f[4]; int i[4]; } Vec_59F650;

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
} LoadCtx_59F650;

typedef struct { char pad00[0x64C]; int f64C; char pad650[0x18]; int f668; int f66C; char pad670[0x79A4 - 0x670]; int i79A4; char pad79A8[0x18]; int i79C0; int i79C4; } Boot_59F650;
typedef struct { char pad00[0x25C]; int i23C; int i240; int i244; } Cfg_59F650;
typedef struct { void *hero; char pad04[0x3C]; int i40; int i44; int i48; } Sel_59F650;
typedef struct { char pad00[8]; int i8; char pad0C[0x84]; } Sound_59F650;  /* 0x90 */
typedef struct { char pad00[0xB8]; int count; Sound_59F650 *table; } Slots_59F650;
typedef struct { char pad00[0xC]; int count; int i10; unsigned short *bits; int i18; int i1C; float pos[2][4]; float dir[2][4]; } Tutorial_59F650;
typedef struct { char pad00[4]; char *p4; char *p8; int iC; int i10; int i14; } Coll_59F650;

typedef struct {
    Vec_59F650 bounds;              /* 0x00 */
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
} Tie_59F650;                       /* 0x20 */

typedef struct { Vec_59F650 row[4]; } Matrix_59F650;   /* 0x40 */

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
    Vec_59F650 sphere;              /* 0x50: centreXYZ and radius */
} TieClass_59F650;

typedef struct {
    Vec_59F650 bounds;              /* 0x00 */
    float f10;
    char pad14[3];
    unsigned char b17;
    short h18;
    unsigned char b1A;            /* class index */
    unsigned char b1B;
    unsigned short h1C;
    unsigned short h1E;
} Shrub_59F650;                     /* 0x20 */

typedef struct {
    char pad00[0xC];
    float fC;
    char pad10[6];
    unsigned short h16;
    Shrub_59F650 *first;            /* 0x18 */
    float *p1C;
    float f20;
} ShrubClass_59F650;

typedef struct {
    char pad00[0x10];
    Vec_59F650 pos;                 /* 0x10 */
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
} Moby_59F650;                      /* 0x100 */

typedef struct { char pad00[0x24]; float f24; char pad28[0x1C]; unsigned short h44; } MobyClass_59F650;

typedef struct {
    short h0, h2, h4, h6, h8;
    char pad0A[2];
    int iC, i10, i14, i18, i1C;
    char pad20[0x10];
} GroupEntry_59F650;                /* 0x30 */

typedef struct Groups_59F650 {
    int count;                    /* 0x00 */
    char *p4;
    char *p8;
    char *pC;
    char *p10;
    char *p14;
    char pad18[0x18];
    GroupEntry_59F650 entries[0];   /* 0x30 */
} Groups_59F650;

typedef struct { int offset; int size; } Blob_59F650;
extern int *D_L39_00242B64;
extern int D_L39_00242B68;
extern int *D_L39_00242B6C;
extern int D_L39_00242B70;
extern int D_L39_0024BD48_0059F650;
extern struct Groups_59F650 *mp_level_paths_us;
extern char *D_L39_0024C11C;   /* clip volumes, 0x90 bytes each */
extern int D_L39_0024C120;
extern char *level_cuboids_mp_us;   /* cuboids */
extern int D_L39_0024C104;
extern char *D_L39_0024C124;   /* spheres */
extern int D_L39_0024C128;
extern char *D_L39_0024C12C;   /* cylinders */
extern int D_L39_0024C130_0059F650;
extern int D_L39_0024C134;     /* path count */
extern char *D_001E08A8_sda;   /* path data */
typedef struct { int i0; int i4; } Path_59F650;
typedef struct { Vec_59F650 head; char *data; int i14; char pad18[8]; } Rail_59F650;   /* 0x20 */
extern Rail_59F650 *D_001E0500_sda;
extern int mp_entry_arg_buffer;
extern char *D_L39_0024C288_0059F650;
extern int D_L39_0024C28C;
extern int D_L39_0024C290;
extern int D_001E0A04_sda;

extern LoadCtx_59F650 D_L39_0025F780_0059F650;
extern Boot_59F650 D_L39_001F0B80_0059F650;
extern char *D_L39_00240414;
extern char game_camera_mp_us[];
extern char D_L39_00269000[];
typedef struct { int i0; char pad04[0xB3]; unsigned char lang; } Opt_0059F650;
extern Opt_0059F650 mp_player_settings_us;
extern float frame_time_scale_mp_us;
extern Coll_59F650 coll_result_mp_us;
extern char D_L39_0025F8C0[];
extern char D_L39_0024BCC0[];
extern char D_L39_00276820[];
extern char D_L39_00292820[];
extern Cfg_59F650 mp_view_context_us;
extern unsigned char fog_red_mp_us;
extern unsigned char fog_green_mp_us;
extern unsigned char fog_blue_mp_us;
extern float D_L39_0024BB68_0059F650;
extern float D_L39_0024BB6C_0059F650;
extern float D_L39_0024BB70_0059F650;
extern float fog_far_intensity_mp_us;
extern int non_flat_gravity_mp_us;
extern float level_death_height_l39_us;
extern float overlay_camera_focus_mp_us;
extern float D_L39_0024BD54;
extern float D_L39_0024BD58;
extern float D_L39_0024BD5C;
extern Sel_59F650 mp_transition_state_us;
extern Tutorial_59F650 level_chunk_current_mp_us;
extern int D_001D7208_sda;
extern int D_L39_0024CB34;
extern float D_L39_0024CAD0_0059F650;
extern float D_L39_0024CA08;
extern int D_L39_0024C090;
extern int D_001E0A08_sda;
extern char mp_scene_vif0_chain_us[];
extern char D_L39_002668C0_59F650[];
extern char D_L39_002669C0[];
extern char D_L39_002664C0[];
extern int D_001E0648_sda;
extern char D_L39_002652C0[];
extern char D_L39_002654C0[];
extern int D_001E1214_sda;
typedef struct { char pad00[0x36]; unsigned short h36; char pad38[2]; unsigned short h3A; char pad3C; unsigned char b3D; char pad3E[2]; } Tfrag_59F650;   /* 0x40 */
extern char *D_001E1210_sda;
typedef struct { char pad00[0x2C]; int count; } TextHdr_59F650;
extern TextHdr_59F650 help_box_mp_us;
typedef struct { int offset; int pad4[3]; } Text_59F650;
extern Text_59F650 *help_messages_mp_us;
extern int D_001E1260_sda;
extern Tie_59F650 *D_001E1254_sda;
extern Tie_59F650 *D_001E1258_sda;
extern Matrix_59F650 *D_L39_0024CAEC_0059F650;
extern int D_L39_0024CB20;
extern const int D_L39_00242E20;
extern char *D_L39_0024CB58[];
extern Tie_59F650 *tie_instances_by_view_mp_us[];
extern Tie_59F650 *tie_instances_end_by_view_mp_us[];
extern char *D_L39_0024CB98[];
extern int D_L39_0024CB68[];
extern int D_L39_0024CB78_0059F650[];
extern int D_L39_0024CB88[];
extern char *D_L39_0024CB1C;
extern char D_L39_002BC840[];
extern int D_L39_0024CB10;
extern int D_L39_0024CB14;
extern int D_001E1288_sda;
extern TieClass_59F650 *tie_classes_mp_us[];
extern unsigned char D_L39_002BA840[];
extern Shrub_59F650 *D_L39_0024C9F8;
extern int D_L39_0024C9F4_0059F650;
extern Matrix_59F650 *D_L39_0024CA00_59F650;
extern unsigned char *D_L39_0024CA04;
extern Shrub_59F650 *D_001E116C_sda;
extern int D_L39_00244990[];
extern ShrubClass_59F650 *D_L39_002B6B20_0059F650[];
extern unsigned char D_L39_002B6CA0[];
typedef struct { float f0, f4, f8; int iC; float f10, f14, f18; int i1C; } Cam_59F650;
extern Cam_59F650 *D_001E00C0_sda;
extern int D_001E00C4_sda;
extern Slots_59F650 mp_sound_state_us;
extern int D_L39_00264AC0[][3];
extern int D_L39_00264B80[][3];
extern Moby_59F650 *D_001E07CC_sda;
extern Moby_59F650 *mp_level_moby_end_us;
extern Moby_59F650 *D_L39_0024C070;
extern Moby_59F650 *mp_moby_instances_last_us;
extern int D_001E07E4_sda;
extern int func_003BD428(int, char *);
extern short level_toc_buffer_mp_us[];
extern int current_level_mp_us;
extern int moby_group_table_l39_us[];
extern int D_001E0808_sda;
extern int D_L39_0024C09C;
extern char *D_L39_00293C40[];
extern char *D_L39_0024B9C0;
extern char *D_L39_0024BED4;
extern int D_L39_0024BED0;
extern char *D_001E0830_sda;
extern int D_L39_0024C0AC;
extern char D_L39_002960C0[];
extern int level_occlusion_data_mp_us;
extern unsigned short *D_001E1264_sda;
extern int D_001E0404_sda;
extern short rocket_moby_list_mp_us;
extern short D_L39_00294438[];
extern short mp_stream_reset_wait_frames;
extern short D_L39_0024C1C0;
typedef struct { short h0; char pad02[0x7E]; } Bank_59F650;
extern Bank_59F650 player_mine_lists_mp_us[];
extern int frame_count_mp_us;
extern int D_001E04A4_sda;
extern int D_L39_00243338;
extern int D_L39_00243340;
extern int D_L39_00243344;
extern int D_L39_00243348;
extern int D_L39_0024334C;
extern char D_L39_00242658[] __attribute__((section(".sdata")));
extern char D_L39_00242628[] __attribute__((section(".sdata")));
extern char *D_001E0230_sda;
extern char *D_L39_00242688;

extern int func_0039D668(void *, int, int);
extern void func_001264E0(int);
extern void func_0039B760(void *, void *);
extern void func_00388440(void *, int, int);
extern void func_003BD868(void);
extern void func_L39_005B8140(int);
extern void func_00388468(void *, int);
extern void func_003821E8(int);
extern void func_0038DA28(int, int, int);
extern void func_003A3A40(void *);
extern void func_00388550(void *, void *, int);
extern void func_003CAC10(void *);
extern void func_003888C8(void *, void *, void *);
extern float func_00388770(void *);
extern void func_00388718(void *, void *, float);
extern void func_003885F0(void *, void *, int);
extern void func_003DB5C0(void *);
extern void func_L01_004A7680(void *);
extern void func_003BD0D8(void *, int);
extern float func_003BE7F0(void *, int, int, float);
extern void func_003C26C8(void *);
extern void func_003C1A40(void *, int, int, int, int);
extern void func_00383848(void);
extern void cameras_level_init_mp(void);
extern void camera_update_all_mp(void);
extern void pad_history_clear(int);
extern void projectile_fx_init_mp(void);
extern void entity_slots_reset(void);
extern void font_color_codes_on_level(void);
extern void screen_fade_in_start(int, float);

char *func_L39_0059F650(int reload)
{
    char *hdr = D_L39_0025F780_0059F650.data;
    char *heap = D_L39_0025F780_0059F650.heap;
    short *idx; /* moby index by file order */
    int tmp; /* scratch int: section 0x44's data base, a group's offset and end flag in the group loop */
    char *p;

    if (!reload) {
        func_0039D668(heap, D_L39_001F0B80_0059F650.i79C0 + D_L39_001F0B80_0059F650.i79A4, D_L39_001F0B80_0059F650.i79C4);
        D_L39_00240414 = heap;
    }
    func_001264E0(0);
    func_0039B760(D_L39_00240414, hdr);
    func_001264E0(0);
    func_00388440(game_camera_mp_us, 0, 0x190);
    func_00388440(D_L39_00269000, 0, 0x600);
    func_003BD868();
    if (mp_player_settings_us.i0) {
        if (frame_time_scale_mp_us == 1.0f)
            func_L39_005B8140(1);
    } else {
        if (frame_time_scale_mp_us != 1.0f)
            func_L39_005B8140(0);
    }
    coll_result_mp_us.p4 = D_L39_0025F8C0;
    coll_result_mp_us.p8 = D_L39_0024BCC0;
    coll_result_mp_us.iC = 0;
    coll_result_mp_us.i10 = 0;
    coll_result_mp_us.i14 = 0;
    func_00388468(D_L39_00276820, 0x1C000);
    func_00388468(D_L39_00292820, 0xC0);

    /* section 0: the level header */
    p = (hdr + ((int *)hdr)[(0) / 4]);
    mp_view_context_us.i23C = *(int *)p;
    p += 4;
    mp_view_context_us.i240 = *(int *)p;
    p += 4;
    mp_view_context_us.i244 = *(int *)p;
    p += 4;
    fog_red_mp_us = *(unsigned char *)p;
    p += 4;
    fog_green_mp_us = *(unsigned char *)p;
    p += 4;
    fog_blue_mp_us = *(unsigned char *)p;
    p += 4;
    D_L39_0024BB68_0059F650 = *(float *)p;
    D_L39_0024BB6C_0059F650 = *(float *)(p + 4);
    D_L39_0024BB70_0059F650 = *(float *)(p + 8);
    fog_far_intensity_mp_us = *(float *)(p + 0xC);
    level_death_height_l39_us = *(float *)(p + 0x10);
    non_flat_gravity_mp_us = 0;
    p += 0x14;
    if (*(int *)p) {
        non_flat_gravity_mp_us = 1;
        overlay_camera_focus_mp_us = *(float *)(p + 4);
        D_L39_0024BD54 = *(float *)(p + 8);
        D_L39_0024BD58 = *(float *)(p + 0xC);
        D_L39_0024BD5C = 1.0f;
    }
    p += 0x20;
    mp_transition_state_us.i40 = *(int *)p;
    mp_transition_state_us.i44 = *(int *)(p + 4);
    mp_transition_state_us.i48 = *(int *)(p + 8);
    level_chunk_current_mp_us.count = 0;
    p += 0x10;
    if (*(int *)(p + 0xC)) {
        int i;

        level_chunk_current_mp_us.count = *(int *)(p + 0xC);
        for (i = 0; i < level_chunk_current_mp_us.count; i++) {
            float *e = (float *)((char *)&level_chunk_current_mp_us + (i << 4));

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
    D_001D7208_sda = *(int *)p;
    func_003821E8(0);
    D_L39_0024CAD0_0059F650 = 983040.0f;
    D_L39_0024CA08 = 500.0f;
    D_L39_0024CB34 = 0x3C0;
    D_L39_0024C090 = 0x3C0;
    D_001E0A08_sda = 0x7D0000;
    func_0038DA28(mp_view_context_us.i23C, mp_view_context_us.i240, mp_view_context_us.i244);
    func_003A3A40(mp_scene_vif0_chain_us);
    func_00388468(D_L39_002668C0_59F650, 0x100);
    func_00388468(D_L39_002669C0, 0x180);
    func_00388468(D_L39_002664C0, 0x400);

    /* section 4: up to twelve 64-byte records */
    {
        char *s = (hdr + ((int *)hdr)[(4) / 4]);
        int n = *(int *)s;

        s += 0x10;
        if (n >= 12)
            n = 12;
        if (n)
            func_00388550(D_L39_002664C0, s, n << 6);
    }

    /* section 0x84 */
    if (((int *)hdr)[0x84 / 4]) {
        char *s = (hdr + ((int *)hdr)[(0x84) / 4]);
        int n = *(int *)s;

        s += 0x10;
        D_001E0648_sda = n;
        if (n) {
            char *entries;
            int i;

            func_00388550(D_L39_002652C0, s, n << 4);
            entries = D_L39_002654C0;
            func_00388550(entries, s + (D_001E0648_sda << 4), D_001E0648_sda << 7);
            for (i = 0; i < D_001E0648_sda; i++) {
                char *e = entries + (i << 7);

                if (*(int *)(e + 0x48) < 0)
                    *(int *)(e + 0x48) = 11;
                if (*(int *)(e + 0x4C) < 0)
                    *(int *)(e + 0x4C) = 11;
            }
        }
    } else {
        D_001E0648_sda = 0;
    }
    {
        int i;

        for (i = 0; i < D_001E1214_sda; i++)
            ((Tfrag_59F650 *)D_001E1210_sda)[i].h36 = 0xFFFF;
    }
    {
        int i = 0;

        while (i < D_001E1214_sda) {
            unsigned short *q = (unsigned short *)0x70003000;
            int k = 0;

            while (k < 0x3FF && i < D_001E1214_sda) {
                *q++ = i;
                k++;
                i++;
            }
            *q = 0xFFFF;
            func_003CAC10((void *)0x70003000);
        }
    }
    D_L39_0025F780_0059F650.mark4C = heap;

    /* section 0x10: the help text of the current language */
    if (((int *)hdr)[0x10 / 4]) {
        int lang = mp_player_settings_us.lang * 4;
        char *s = hdr + *(int *)(hdr + lang + 0x10);
        int size;
        int i;

        help_box_mp_us.count = *(int *)s;
        s += 4;
        size = *(int *)s;
        s += 4;
        help_messages_mp_us = (Text_59F650 *)heap;
        size += 3;
        size &= ~3;
        func_00388550(heap, s, size);
        for (i = 0; i < help_box_mp_us.count; i++) {
            int delta = (int)help_messages_mp_us;

            help_messages_mp_us[i].offset += delta;
        }
        heap = (char *)(((int)(heap + size) + 0x3F) & 0xFFFFFFC0u);
    }
    D_L39_0025F780_0059F650.mark50 = heap;

    /* section 0x34: the ties */
    {
        char *s = (hdr + ((int *)hdr)[(0x34) / 4]);
        int n = *(int *)s;
        char *mark;
        int last;
        int i;

        s += 0x10;
        D_001E1260_sda = n;
        if (n >= 0x1000)
            D_001E1260_sda = 0xFFF;
        D_001E1254_sda = (Tie_59F650 *)heap;
        D_001E1264_sda = (unsigned short *)D_L39_0025F780_0059F650.i14;
        heap += D_001E1260_sda << 5;
        D_L39_0024CB20 = 0x10000;
        D_L39_0024CB1C = D_L39_002BC840;
        D_L39_0024CB10 = 0;
        D_L39_0024CB14 = 0;
        D_001E1288_sda = 0;
        if (D_001E1260_sda)
            func_00388440(D_001E1254_sda, 0, D_001E1260_sda << 5);
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        D_L39_0024CAEC_0059F650 = (Matrix_59F650 *)heap;
        heap += D_001E1260_sda << 6;
        if (D_001E1260_sda)
            func_00388440(D_L39_0024CAEC_0059F650, 0, D_001E1260_sda << 6);
        mark = heap;
        last = -1;
        D_001E1258_sda = D_001E1254_sda + D_001E1260_sda;
        for (i = 0; i < D_001E1260_sda; i++) {
            Tie_59F650 *tie = D_001E1254_sda + i;
            Matrix_59F650 *m = D_L39_0024CAEC_0059F650 + i;
            int draw;
            int occl;
            float scale;
            float t;
            Vec_59F650 *r1;
            Vec_59F650 *r2;

            tie->b1D = D_L39_002BA840[*(int *)s];
            if (tie->b1D != last) {
                tie_classes_mp_us[tie->b1D]->first = i;
                tie_classes_mp_us[tie->b1D]->h3E = 0;
                tie_classes_mp_us[tie->b1D]->table = mark;
                last = tie->b1D;
            }
            r1 = &m->row[1];
            r2 = &m->row[2];
            tie_classes_mp_us[tie->b1D]->h3E++;
            draw = *(int *)(s + 4) >> 4;
            if (draw >= 0x100)
                draw = 0xFF;
            mark += ((tie_classes_mp_us[tie->b1D]->h38 + 3) >> 1) << 2;
            tie->b1C = draw;
            tie->h18 = 0;
            tie->h1A = 0xFFFF;
            tie->h16 = 0;
            tie->h14 = 0xFFFF;
            tie->b1F = 0xFF;
            occl = *(int *)(s + 0xC);
            m->row[0].q = *(TI128__59F650 *)(s + 0x10);
            m->row[1].q = *(TI128__59F650 *)(s + 0x20);
            m->row[2].q = *(TI128__59F650 *)(s + 0x30);
            m->row[3].q = *(TI128__59F650 *)(s + 0x40);
            s += 0x50;
            if (m->row[0].f[0] * (m->row[1].f[1] * m->row[2].f[2] - m->row[1].f[2] * m->row[2].f[1])
                + m->row[1].f[0] * (m->row[0].f[2] * m->row[2].f[1] - m->row[0].f[1] * m->row[2].f[2])
                + m->row[2].f[0] * (m->row[0].f[1] * m->row[1].f[2] - m->row[0].f[2] * m->row[1].f[1]) < 0.0f)
                tie->b1E |= 8;
            tie->h10 = occl;
            tie->h12 = i;
            m->row[3].f[3] = tie_classes_mp_us[tie->b1D]->f40;
            func_003888C8(tie, &tie_classes_mp_us[tie->b1D]->sphere, m);
            scale = func_00388770(&m->row[0]);
            scale = fmax_asm(scale, func_00388770(r1));
            scale = fmax_asm(scale, func_00388770(r2));
            tie->bounds.f[3] = tie_classes_mp_us[tie->b1D]->sphere.f[3] * scale;
            func_00388718(tie, tie, m->row[3].f[3]);
            vec_add_ba(tie, tie, &m->row[3]);
            (D_L39_0024CAEC_0059F650 + i)->row[0].f[3] = 1.0f / func_00388770(&(D_L39_0024CAEC_0059F650 + i)->row[0]);
            (D_L39_0024CAEC_0059F650 + i)->row[1].f[3] = 1.0f / func_00388770(&(D_L39_0024CAEC_0059F650 + i)->row[1]);
            (D_L39_0024CAEC_0059F650 + i)->row[2].f[3] = 1.0f / func_00388770(&(D_L39_0024CAEC_0059F650 + i)->row[2]);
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
            if (idx < D_001E1260_sda) {
                Tie_59F650 *tie = D_001E1254_sda + idx;
                TieClass_59F650 *cls = tie_classes_mp_us[tie->b1D];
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
        D_L39_00242B64 = (int *)heap;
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
                    D_L39_00242B68 = i + 1;
                    D_L39_00242B64[i] = (int)(base + offs[i]);
                } else {
                    D_L39_00242B64[i] = 0;
                }
            }
        }
        if (size)
            func_003885F0(base, (char *)(((int)s + 0xF) & ~0xF), size);
    }
    if (D_L39_00242E20 >= 2) {
        int i;

        D_L39_0024CB58[2] = heap;
        heap += 0x80000;
        D_L39_0024CB58[3] = heap;
        heap += 0x80000;
        for (i = 0; i < D_L39_00242E20; i++) {
            if (i == 0) {
                tie_instances_by_view_mp_us[0] = D_001E1254_sda;
                tie_instances_end_by_view_mp_us[0] = D_001E1258_sda;
                D_L39_0024CB98[0] = D_L39_0024CB1C;
            } else {
                tie_instances_by_view_mp_us[i] = (Tie_59F650 *)heap;
                heap += D_001E1260_sda << 5;
                heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
                if (D_001E1260_sda)
                    func_00388550(tie_instances_by_view_mp_us[i], D_001E1254_sda, D_001E1260_sda << 5);
                tie_instances_end_by_view_mp_us[i] = tie_instances_by_view_mp_us[i] + D_001E1260_sda;
                D_L39_0024CB98[i] = heap;
                heap += 0x2000;
            }
            D_L39_0024CB68[i] = D_L39_0024CB10;
            D_L39_0024CB78_0059F650[i] = D_L39_0024CB14;
            D_L39_0024CB88[i] = D_001E1288_sda;
        }
    }
    D_L39_0025F780_0059F650.mark54 = heap;

    /* section 0x40: the shrubs */
    {
        char *s = (hdr + ((int *)hdr)[(0x40) / 4]);
        int n = *(int *)s;
        int last;
        int i;
        int j;
        int c;

        D_L39_0024C9F8 = (Shrub_59F650 *)heap;
        s += 0x10;
        D_L39_0024C9F4_0059F650 = n;
        heap += n << 5;
        if (n)
            func_00388440(D_L39_0024C9F8, 0, n << 5);
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        D_L39_0024CA00_59F650 = (Matrix_59F650 *)heap;
        heap += D_L39_0024C9F4_0059F650 << 6;
        if (D_L39_0024C9F4_0059F650)
            func_00388440(D_L39_0024CA00_59F650, 0, D_L39_0024C9F4_0059F650 << 6);
        D_L39_0024CA04 = (unsigned char *)heap;
        heap += D_L39_0024C9F4_0059F650 * 0x60;
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        if (D_L39_0024C9F4_0059F650)
            func_00388440(D_L39_0024CA04, 0, D_L39_0024C9F4_0059F650 * 0x60);
        last = -1;
        D_L39_00244990[1] = (int)D_L39_0024CA04;
        D_001E116C_sda = D_L39_0024C9F8 + D_L39_0024C9F4_0059F650;
        for (i = 0; i < D_L39_0024C9F4_0059F650; i++) {
            int cls = D_L39_002B6CA0[*(int *)s];
            Shrub_59F650 *shrub = D_L39_0024C9F8 + i;
            Matrix_59F650 *m = D_L39_0024CA00_59F650 + i;
            Vec_59F650 *r1;
            Vec_59F650 *r2;
            float a, b, scale, t;
            int w, h, r, g, bl;

            shrub->b1A = cls;
            if (cls != last) {
                last = cls;
                D_L39_002B6B20_0059F650[cls]->first = shrub;
                D_L39_002B6B20_0059F650[cls]->h16 = 0;
            }
            D_L39_002B6B20_0059F650[cls]->h16++;
            shrub->h18 = i;
            shrub->f10 = *(float *)(s + 4);
            if (shrub->f10 < 16.0f)
                shrub->f10 = 16.0f;
            shrub->b1B = 0;
            shrub->h1E = 0xFFFF;
            if (D_L39_002B6B20_0059F650[cls]->p1C) {
                shrub->b17 = *D_L39_002B6B20_0059F650[cls]->p1C;
                t = shrub->b17 + 24.0f;
                if (shrub->f10 < t)
                    shrub->f10 = t;
            }
            r1 = &m->row[1];
            r2 = &m->row[2];
            m->row[0].q = *(TI128__59F650 *)(s + 0x10);
            m->row[1].q = *(TI128__59F650 *)(s + 0x20);
            m->row[2].q = *(TI128__59F650 *)(s + 0x30);
            m->row[3].q = *(TI128__59F650 *)(s + 0x40);
            m->row[3].f[3] = D_L39_002B6B20_0059F650[cls]->f20;
            m->row[2].i[3] = 0;
            s += 0x50;
            if (D_L39_002B6B20_0059F650[cls]->p1C && !((int *)D_L39_002B6B20_0059F650[cls]->p1C)[7]) {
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
            func_003888C8(shrub, D_L39_002B6B20_0059F650[cls], m);
            scale = func_00388770(&m->row[0]);
            scale = fmax_asm(scale, func_00388770(r1));
            scale = fmax_asm(scale, func_00388770(r2));
            shrub->bounds.f[3] = D_L39_002B6B20_0059F650[cls]->fC * scale;
            func_00388718(shrub, shrub, m->row[3].f[3]);
            vec_add_ba(shrub, shrub, &m->row[3]);
        }
        j = 0;
        while (j < D_L39_0024C9F4_0059F650) {
            unsigned short *q = (unsigned short *)0x70000000;
            int k = 0;

            while (j < D_L39_0024C9F4_0059F650 && k < 0xFA0) {
                *q++ = j;
                k++;
                j++;
            }
            *q = 0xFFFF;
            func_003DB5C0((void *)0x70000000);
        }

        for (c = 0; c < D_L39_0024C9F4_0059F650; c++) {
            unsigned char *q = D_L39_0024CA04 + c * 0x60;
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
            *(int *)((char *)D_L39_0024CA00_59F650 + c * 0x40 + 0x1C) = (b << 16) | (g << 8) | r;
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
        D_L39_00242B6C = (int *)heap;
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
                    D_L39_00242B70 = i + 1;
                    D_L39_00242B6C[i] = tmp + offs[i];
                } else {
                    D_L39_00242B6C[i] = 0;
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

        D_001E00C0_sda = (Cam_59F650 *)heap;
        s += 0x10;
        D_001E00C4_sda = n;
        heap += n << 5;
        if (n)
            func_00388440(D_001E00C0_sda, 0, n << 5);
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        {
            int i;

            for (i = 0; i < D_001E00C4_sda; i++) {
                Cam_59F650 *e = &D_001E00C0_sda[i];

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
        mp_sound_state_us.count = n;
        if (n) {
            int size = n * 0x90;
            int i;

            mp_sound_state_us.table = (Sound_59F650 *)heap;
            heap += size;
            heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
            func_00388440(mp_sound_state_us.table, 0, size);
            for (i = 0; i < mp_sound_state_us.count; i++) {
                Sound_59F650 *e = mp_sound_state_us.table + i;

                func_00388550(e, s, 0x90);
                s += 0x90;
                func_L01_004A7680(e);
            }
        } else {
            mp_sound_state_us.table = 0;
        }
    }

    /* section 0x4C: the mobys */
    D_L39_0025F780_0059F650.mark58 = heap;
    idx = level_toc_buffer_mp_us;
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
        D_001E07CC_sda = (Moby_59F650 *)heap;
        func_00388440(heap, 0, (n + n2) << 8);
        func_00388440(D_L39_00264AC0, 0, 0xC0);
        func_00388440(D_L39_00264B80, 0, 0xC0);
        for (i = 0; i < n; i++) {
            int cls;
            int w2;
            int flags;
            int uid;
            int bolts;
            int xp;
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
            bolts = *(int *)p;
            p += 8;
            xp = *(int *)p;
            p += 8;
            w9 = *(int *)p;
            p += 4;
            if (cls >= 0 && w9 > 0 && *(int *)p != 0x1F5 && *(int *)p != 0x200) {
                D_L39_00264AC0[cls][w2] += xp;
                D_L39_00264B80[cls][w2] += bolts;
                skip = 1;
            }
            if (!skip && flags && (flags & 3)) {
                int t = (flags & 1) == 0;

                if (t)
                    skip = 1;
                else
                    skip = 0;
            }
            if (*(int *)p == 0x7D0)
                skip = 1;
            if (skip) {
                idx[i] = -1;
            } else {
                Moby_59F650 *m;
                int snap;
                float lift;
                int pv;
                int r;
                int g;
                int b;
                int upd;

                idx[i] = count;
                m = D_001E07CC_sda + count;
                func_003BD0D8(m, *(int *)p);
                p += 4;
                if (m->oClass == 0) {
                    m->h32 = 0;
                    m->b30 = 0;
                    m->h34 |= 0x41;
                }
                m->hB2 = uid;
                m->bB0 = cls;
                m->bB1 = w2 & 0xF;
                if (flags == 0)
                    m->bB1 |= 0x80;
                m->hB4 = bolts;
                m->hB6 = xp;
                if (m->pClass)
                    m->f2C = ((MobyClass_59F650 *)m->pClass)->f24 * *(float *)p;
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
                    ((MobyClass_59F650 *)m->pClass)->h44 |= *(unsigned short *)p;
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
                count++;
                func_003C1A40(m, (b << 16) + (g << 8) + r, 0, 0, 0);
                m->i38 = upd;
                m->b7E &= 0xFE;
            }
            p = next;
        }
        {
            int total = (count + n2) << 8;

            mp_level_moby_end_us = D_001E07CC_sda + count;
            mp_level_moby_end_us->state = 0xFF;
            heap += total;
            D_L39_0024C070 = (Moby_59F650 *)heap;
            heap += n2 << 8;
            mp_moby_instances_last_us = (Moby_59F650 *)((char *)D_001E07CC_sda + total - 0x100);
            D_001E07E4_sda = n2 << 2;
            heap = (char *)func_003BD428(n2, (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u));
            D_L39_0025F780_0059F650.mark5C = heap;
        }
    }

    /* sections 0x60 / 0x5C: pointed-to blobs copied into the heap */
    if (((int *)hdr)[0x60 / 4]) {
        char *pv = (hdr + ((int *)hdr)[(0x60) / 4]);
        Blob_59F650 *tbl = (Blob_59F650 *)(hdr + ((int *)hdr)[(0x5C) / 4]);
        int i;
        Moby_59F650 *m;

        for (i = 0; i < D_001E00C4_sda; i++) {
            int k = D_001E00C0_sda[i].i1C;

            if (k < 0) {
                D_001E00C0_sda[i].i1C = 0;
            } else {
                int size = tbl[k].size;
                char *src = pv + tbl[k].offset;

                D_001E00C0_sda[i].i1C = (int)heap;
                func_003885F0(heap, src, size);
                tbl[k].offset = (int)heap;
                heap += size;
            }
        }
        for (i = 0; i < mp_sound_state_us.count; i++) {
            int k = mp_sound_state_us.table[i].i8;

            if (k < 0) {
                mp_sound_state_us.table[i].i8 = 0;
            } else {
                int size = tbl[k].size;
                char *src = pv + tbl[k].offset;

                mp_sound_state_us.table[i].i8 = (int)heap;
                func_003885F0(heap, src, size);
                tbl[k].offset = (int)heap;
                heap += size;
            }
        }
        for (m = D_001E07CC_sda; m != mp_level_moby_end_us; m++) {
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
    D_L39_0025F780_0059F650.mark60 = heap;

    /* section 0x58: moby references through the blob directory */
    if (((int *)hdr)[0x58 / 4]) {
        int *q = (int *)(hdr + ((int *)hdr)[(0x58) / 4]);
        Blob_59F650 *tbl = (Blob_59F650 *)(hdr + ((int *)hdr)[(0x5C) / 4]);

        while (q[0] >= 0) {
            int x = tbl[q[0]].offset;
            int off = q[1];

            if (x >= D_L39_0025F780_0059F650.i18) {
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
        Blob_59F650 *tbl = (Blob_59F650 *)(hdr + ((int *)hdr)[(0x5C) / 4]);

        while (q[0] >= 0) {
            int x = tbl[q[0]].offset;
            int off = q[1];

            if (x >= D_L39_0025F780_0059F650.i18) {
                int *r = (int *)(x + off);

                *r += x;
            }
            q += 2;
        }
    }

    /* section 0x50: moby groups */
    func_00388440(moby_group_table_l39_us, 0, 0x440);
    {
    int off = ((int *)hdr)[0x50 / 4];

    D_001E0808_sda = 0;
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

                moby_group_table_l39_us[i] = g;
                src = (unsigned short *)g;
                dst = (short *)src;
                D_001E0808_sda = i + 1;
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
                        if (moby_group_table_l39_us[i] < (int)dst)
                            dst[-1] |= 0x8000;
                        else
                            moby_group_table_l39_us[i] = 0;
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

    D_L39_0024C09C = D_001E0808_sda;
    D_001E0808_sda += 0x20;
    if (off) {
        char *q = hdr + off;
        char *base = heap;
        Blob_59F650 *tbl;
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
        tbl = (Blob_59F650 *)(hdr + ((int *)hdr)[(0x5C) / 4]);
        for (i = 0; i < n; i++) {
            int w = *(int *)q;
            int hi = w >> 16;
            int x = tbl[w & 0xFFFF].offset;

            if (x >= D_L39_0025F780_0059F650.i18)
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

        D_L39_0024C134 = *(int *)q;
        src = q + *(int *)(q + 4);
        size = *(int *)(q + 8);
        D_001E08A8_sda = heap;
        heap += size;
        q += 0x10;
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        if (size)
            func_003885F0(D_001E08A8_sda, src, size);
        for (i = 0; i < D_L39_0024C134; i++) {
            Path_59F650 *e = (Path_59F650 *)(D_001E08A8_sda + *(int *)q);

            D_L39_00293C40[i] = (char *)e;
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
        mp_entry_arg_buffer = n;
        src = q + *(int *)(q + 4);
        size = *(int *)(q + 8);
        D_001E0500_sda = (Rail_59F650 *)heap;
        heap += n << 5;
        q += 0x10;
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        for (i = 0; i < mp_entry_arg_buffer; i++) {
            *(TI128__59F650 *)&D_001E0500_sda[i] = *(TI128__59F650 *)q;
            q += 0x10;
            D_001E0500_sda[i].i14 = *(int *)q;
            q += 0x10;
        }
        copy = heap;
        heap += size;
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        if (size)
            func_003885F0(copy, src, size);
        for (i = 0; i < mp_entry_arg_buffer; i++) {
            D_001E0500_sda[i].data = copy + *(int *)q;
            q += 4;
        }
    }

    /* section 0x74: clip volumes, 0x90-byte records from 0x80-byte sources */
    if (((int *)hdr)[0x74 / 4]) {
        char *q = (hdr + ((int *)hdr)[(0x74) / 4]);
        int n = *(int *)q;
        int i;

        D_L39_0024C11C = heap;
        D_L39_0024C120 = n;
        q += 0x10;
        heap += n * 0x90;
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        if (n)
            func_00388440(D_L39_0024C11C, 0, n * 0x90);
        for (i = 0; i < D_L39_0024C120; i++) {
            func_00388550(D_L39_0024C11C + i * 0x90, q, 0x90);
            q += 0x80;
        }
    }

    /* sections 0x68, 0x6C, 0x70: cuboids, spheres and cylinders */
    if (((int *)hdr)[0x68 / 4]) {
        char *q = (hdr + ((int *)hdr)[(0x68) / 4]);
        int n = *(int *)q;
        int i;

        level_cuboids_mp_us = heap;
        q += 0x10;
        D_L39_0024C104 = n;
        heap += n << 7;
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        if (n)
            func_00388440(level_cuboids_mp_us, 0, n << 7);
        for (i = 0; i < D_L39_0024C104; i++) {
            func_00388550(level_cuboids_mp_us + (i << 7), q, 0x80);
            q += 0x80;
        }
    }
    if (((int *)hdr)[0x6C / 4]) {
        char *q = (hdr + ((int *)hdr)[(0x6C) / 4]);
        int n = *(int *)q;
        int i;

        D_L39_0024C124 = heap;
        q += 0x10;
        D_L39_0024C128 = n;
        heap += n << 7;
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        if (n)
            func_00388440(D_L39_0024C124, 0, n << 7);
        for (i = 0; i < D_L39_0024C128; i++) {
            func_00388550(D_L39_0024C124 + (i << 7), q, 0x80);
            q += 0x80;
        }
    }
    if (((int *)hdr)[0x70 / 4]) {
        char *q = (hdr + ((int *)hdr)[(0x70) / 4]);
        int n = *(int *)q;
        int i;

        D_L39_0024C12C = heap;
        q += 0x10;
        D_L39_0024C130_0059F650 = n;
        heap += n << 7;
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        if (n)
            func_00388440(D_L39_0024C12C, 0, n << 7);
        for (i = 0; i < D_L39_0024C130_0059F650; i++) {
            func_00388550(D_L39_0024C12C + (i << 7), q, 0x80);
            q += 0x80;
        }
    }

    /* section 0x88 */
    if (((int *)hdr)[0x88 / 4]) {
        char *s = (hdr + ((int *)hdr)[(0x88) / 4]);
        int size = *(int *)s;

        D_L39_0024B9C0 = heap;
        s += 0x10;
        size += 0x4000;
        heap += size;
        func_00388550(D_L39_0024B9C0, s, size);
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
    }

    /* section 0x80 */
    if (((int *)hdr)[0x80 / 4]) {
        char *s = (hdr + ((int *)hdr)[(0x80) / 4]);
        int n = *(int *)s;

        D_L39_0024BED4 = heap;
        s += 0x10;
        D_L39_0024BED0 = n;
        heap = (char *)(((int)heap + (n << 4) + 0x83F) & 0xFFFFFFC0u);
        if (n)
            func_00388550(D_L39_0024BED4, s, (n << 4) + 0x800);
        else
            func_00388550(D_L39_0024BED4, s, 0x800);
    }

    /* section 0x8C */
    if (((int *)hdr)[0x8C / 4]) {
        char *s = (hdr + ((int *)hdr)[(0x8C) / 4]);
        int n = *(int *)s;

        D_001E0830_sda = heap;
        s += 0x10;
        D_L39_0024C0AC = n;
        heap += n << 5;
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        if (n)
            func_00388550(D_001E0830_sda, s, n << 5);
    }
    D_L39_0024C288_0059F650 = heap;
    D_L39_0025F780_0059F650.mark64 = heap;
    heap += 0x20000;
    D_L39_0024C290 = -1;
    D_L39_0024C28C = 0;
    D_001E0A04_sda = 0;
    func_00388468(D_L39_002960C0, 0x200);
    if (current_level_mp_us >= 0)
        mp_transition_state_us.hero = 0;

    heap = (char *)(((int)heap + 0xF) & ~0xF);

    /* section 0x98: the group record and its five tables */
    {
        char *s;
        int size;
        int i;

        s = (hdr + ((int *)hdr)[(0x98) / 4]);
        mp_level_paths_us = (Groups_59F650 *)heap;
        size = *(int *)s;
        heap += size;
        func_00388550(mp_level_paths_us, s + 4, size);
        if (mp_level_paths_us->p4)
            mp_level_paths_us->p4 += (int)mp_level_paths_us;
        else
            mp_level_paths_us->p4 = 0;
        if (mp_level_paths_us->p8)
            mp_level_paths_us->p8 += (int)mp_level_paths_us;
        else
            mp_level_paths_us->p8 = 0;
        if (mp_level_paths_us->pC)
            mp_level_paths_us->pC += (int)mp_level_paths_us;
        else
            mp_level_paths_us->pC = 0;
        if (mp_level_paths_us->p10)
            mp_level_paths_us->p10 += (int)mp_level_paths_us;
        else
            mp_level_paths_us->p10 = 0;
        if (mp_level_paths_us->p14)
            mp_level_paths_us->p14 += (int)mp_level_paths_us;
        else
            mp_level_paths_us->p14 = 0;
        for (i = 0; i < mp_level_paths_us->count; i++) {
            GroupEntry_59F650 *e;

            e = (GroupEntry_59F650 *)mp_level_paths_us + i;
            if (e[1].h0)
                e[1].iC += (int)mp_level_paths_us->p4;
            else
                e[1].iC = 0;
            e = (GroupEntry_59F650 *)mp_level_paths_us + i;
            if (e[1].h2)
                e[1].i10 += (int)mp_level_paths_us->p8;
            else
                e[1].i10 = 0;
            e = (GroupEntry_59F650 *)mp_level_paths_us + i;
            if (e[1].h4)
                e[1].i14 += (int)mp_level_paths_us->pC;
            else
                e[1].i14 = 0;
            e = (GroupEntry_59F650 *)mp_level_paths_us + i;
            if (e[1].h6)
                e[1].i18 += (int)mp_level_paths_us->p10;
            else
                e[1].i18 = 0;
            e = (GroupEntry_59F650 *)mp_level_paths_us + i;
            if (e[1].h8)
                e[1].i1C += (int)mp_level_paths_us->p14;
            else
                e[1].i1C = 0;
        }
        {
            int bytes;

            D_L39_0024BD48_0059F650 = (int)heap;
            bytes = mp_level_paths_us->count * 0xE0;
            heap += bytes;
            func_00388440((void *)D_L39_0024BD48_0059F650, 0, bytes);
        }
    }

    if (level_occlusion_data_mp_us && ((int *)hdr)[0x90 / 4]) {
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
        if (level_chunk_current_mp_us.count) {
            q += n1 * 2;
            if (level_chunk_current_mp_us.i18 == n1)
                bad1 = 0;
            level_chunk_current_mp_us.i1C = bad1 == 0;
        } else if (D_001E1214_sda == n1) {
            int i;

            bad1 = 0;
            for (i = 0; i < n1; i++) {
                if (((Tfrag_59F650 *)D_001E1210_sda)[i].b3D != q[1])
                    bad1 = 1;
                q += 2;
            }
        } else {
            q += n1 * 2;
        }
        bad2 = 1;
        if (D_001E1258_sda - D_001E1254_sda == n2) {
            int i;

            bad2 = 0;
            for (i = 0; i < n2; i++) {
                int id = (unsigned short)q[1];

                if (D_001E1254_sda[i].h10 != id)
                    bad2 = 1;
                q += 2;
            }
        } else {
            q += n2 * 2;
        }
        {
            Moby_59F650 *m;
            unsigned short *table;
            int i;

            table = D_001E1264_sda + 0x78000;
            func_00388440(table, -1, 0x10000);
            for (i = 0; i < n3; i++) {
                if ((unsigned)(q[i * 2 + 1] + 0x4000) < 0x8000)
                    table[q[i * 2 + 1] + 0x4000] = q[i * 2];
            }
            for (m = D_001E07CC_sda; m->state != 0xFF; m++) {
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
            if (D_001E1214_sda > 0) {
                unsigned short *e = (unsigned short *)(D_001E1210_sda + 0x3A);
                int left = D_001E1214_sda;

                do {
                    *e = 0x7F80;
                    e = (unsigned short *)((char *)e + 0x40);
                } while (--left);
            }
        } else if (level_chunk_current_mp_us.count) {
            int i;

            q = q0 + 4;
            for (i = 0; i < n1; i++) {
                int w = q[0];

                level_chunk_current_mp_us.bits[i] = ((w >> 3) << 8) | (1 << (w & 7));
                q += 2;
            }
        } else {
            int i;

            q = q0 + 4;
            for (i = 0; i < n1; i++) {
                int w = q[0];

                ((Tfrag_59F650 *)D_001E1210_sda)[i].h3A = ((w >> 3) << 8) | (1 << (w & 7));
                q += 2;
            }
        }
        if (bad2) {
            Tie_59F650 *t;
            unsigned short *table;
            int i;

            table = D_001E1264_sda + 0x78000;
            q = &q0[n1 * 2 + 4];
            func_00388440(table, 0xFFFEFFFE, 0x8000);
            for (i = 0; i < n2; i++) {
                if ((unsigned)q[i * 2 + 1] < 0x4000)
                    table[q[i * 2 + 1]] = q[i * 2];
            }
            for (t = D_001E1254_sda; t != D_001E1258_sda; t++) {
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

                D_001E1254_sda[i].h10 = ((w >> 3) << 8) | (1 << (w & 7));
                q += 2;
            }
        }
        D_001E0404_sda = 2;
    } else {
        Moby_59F650 *moby;
        Tie_59F650 *tie;

        for (moby = D_001E07CC_sda; moby != mp_moby_instances_last_us; moby++)
            moby->h36 = 0x7F80;
        for (tie = D_001E1254_sda; tie != D_001E1258_sda; tie++)
            tie->h10 = 0x7F80;
        if (D_001E1214_sda > 0) {
            unsigned short *e = (unsigned short *)(D_001E1210_sda + 0x3A);
            int left = D_001E1214_sda;

            do {
                *e = 0x7F80;
                e = (unsigned short *)((char *)e + 0x40);
            } while (--left);
        }
        D_001E0404_sda = 0;
        level_chunk_current_mp_us.i1C = 0;
    }
    if (D_L39_00242E20 >= 2) {
        int i;

        for (i = 1; i < D_L39_00242E20; i++) {
            int j;

            for (j = 0; j < D_001E1260_sda; j++)
                tie_instances_by_view_mp_us[i][j].h10 = tie_instances_by_view_mp_us[0][j].h10;
        }
    }
    func_00383848();
    cameras_level_init_mp();
    camera_update_all_mp();
    pad_history_clear(0);
    projectile_fx_init_mp();
    entity_slots_reset();
    font_color_codes_on_level();
    rocket_moby_list_mp_us = 0;
    {
        int i;

        for (i = 7; i >= 0; i--)
            player_mine_lists_mp_us[i].h0 = 0;
    }
    D_L39_00243338 = 0xE0;
    D_L39_00243340 = 0xE0;
    D_L39_00243344 = 0xE0;
    D_L39_00243348 = 0xE0;
    D_L39_0024334C = 0xE0;
    D_L39_00294438[0] = 0;
    mp_stream_reset_wait_frames = 0;
    D_L39_0024C1C0 = 0;
    frame_count_mp_us = 0;
    D_001E04A4_sda = 0;
    screen_fade_in_start(0, 8.0f);
    switch (current_level_mp_us) {
    case 2:
    case 5:
    case 6:
    case 7:
    case 8:
    case 10:
        D_001E0230_sda = D_L39_00242658;
        break;
    default:
        D_001E0230_sda = D_L39_00242628;
        break;
    }
    D_L39_00242688 = D_001E0230_sda;
    return heap;
}
/* localdecomp:end func_L39_0059F650 */
