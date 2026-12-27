#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "common.h"
#include "structs/shared_collision_records.h"
#include "structs/collision_types.h"
#include "structs/globals_ui.h"
#include "structs/globals_save.h"
#include "structs/gameplay_types.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_enemies.h"

/* localdecomp:start func_L01_004252F0 */


typedef struct {
    /* 0x000 */ char pad00[0x25C];
    /* 0x25C */ int i23C;
    /* 0x260 */ int i240;
    /* 0x264 */ int i244;
} Cfg;
typedef struct {
    /* 0x00 */ void *hero;
    /* 0x04 */ char pad04[0x3C];
    /* 0x40 */ int unk_40;
    /* 0x44 */ int unk_44;
    /* 0x48 */ int unk_48;
} Sel;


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
extern LevelRail *D_L01_001DFD10_004252F0;
extern int D_L01_001DFD14_004252F0;
extern char *D_L01_001E02F8_004252F0;
extern int D_L01_001E02FC_004252F0;
extern int D_L01_001E0300_004252F0;
extern int D_L01_001E0304_004252F0;

extern LoadCtx D_L01_001EA9C0_004252F0;
extern struct DiscToc disc_toc_us;
extern char *level_wad_buffer_us;
extern char D_L01_001E2900_004252F0[];
extern char D_L01_001F47C0_004252F0[];
extern struct DisplayIs50hz display_is_50hz_us;
extern float frame_time_scale_us;
extern struct CollResult D_L01_001EAA80_004252F0;
extern char D_L01_001EAB00_004252F0[];
extern char D_L01_001DFC40_004252F0[];
extern char D_L01_00201DE0_004252F0[];
extern char D_L01_0021DDE0_004252F0[];
extern Cfg D_L01_001E7600_004252F0;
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
extern Sel D_0016C580;
extern Tutorial D_L01_001F3FC0_004252F0;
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
extern char *D_L01_001E0F10_004252F0;
typedef struct {
    /* 0x00 */ char pad00[0x2C];
    /* 0x2C */ int count;
} HelpTextHeader;
extern HelpTextHeader D_L01_002E5F70_004252F0;
extern HelpTable *D_L01_001DFD40_004252F0;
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
extern int moby_pvar_table_init_us(int, char *);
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
extern Bank D_L01_0021FB38_004252F0[];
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

extern int disc_read_us(void *, int, int);
extern void flush_cache_syscall(int);
extern void wad_decompress_us(void *, void *);
extern void fill_words_us(void *, int, int);
extern void anim_pose_slots_clear_us(void);
extern void set_video_timing(int);
extern void zero_qwords_us(void *, int);
extern void fog_apply_us(int);
extern void gfx_set_fill_color_us(int, int, int);
extern void vif0_send_chain_us(void *);
extern void copy_memory_aligned_us(void *, void *, int);
extern void tfrag_lights_apply_us(void *);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern float vec_length_us(void *);
extern void vec4_scale_us(void *, void *, float);
#include "vu0.h"
extern void restore_draw_environment_us(void *, void *, int);
extern void shrub_lights_apply_us(void *);
extern void resolve_lookup_record(void *);
extern void moby_init_us(void *, int);
extern float raycast_down_height_us(void *, int, int, float);
extern void moby_update_bounds_us(void *);
extern void moby_pack_render_fields_us(void *, int, int, int, int);
extern void reset_draw_queues_us(void);
extern void camera_system_init(void);
extern void camera_manager_update_us(void);
extern void pad_history_clear(int);
extern void shared_state_reset(void);
extern void entity_slots_reset(void);
extern void func_L01_00410098_004252F0(void);
extern void screen_fade_in_start(int, float);
extern struct Hero hero_us;
extern int D_L01_001D669C_004252F0;
extern unsigned char progress_flags_us[];
extern unsigned char moby_kill_counts_us[];
typedef struct {
    /* 0x000 */ char pad00[0x464];
    /* 0x464 */ unsigned char spent[1];
} Spent;
extern Spent D_L01_00237880_004252F0;
extern unsigned char D_L01_001DFF00_004252F0[1];
extern LoadedMoby *D_L01_001DF9CC_004252F0;
extern int D_L01_0023ACF0_004252F0[];
extern int D_L01_001E240C_004252F0;
extern void rand_seed_set(int);
extern int nanotech_amount_pick(int);
extern void store_current_level_table_value(void *, int);
extern LoadedMoby *moby_spawn_us(int, int);
extern void ship_update(void *);
extern void hero_reset_us(void);
extern void hero_level_start(void);
extern void func_L01_00454238(void);
extern void func_L01_00454268(void);
extern void death_list_clear(void);


typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ int unk_04;
    /* 0x08 */ int unk_08;
} LevelLoadGameplayData;

typedef struct {
    /* 0x00 */ u8 pad_00[0x38];
    /* 0x38 */ long light;
} SelHero;

typedef struct {
    /* 0x00 */ u8 pad_00[0x1C];
    /* 0x1C */ int unk_1C;
    /* 0x20 */ u8 pad_20[0x20];
} LevelLoadGameplayDataEntry;

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ int unk_10;
} LevelLoadGameplayLang;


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

/* Loads the level's gameplay data and unpacks it onto the level heap: header settings, help text,
   ties, shrubs, mobys, paths, rails, volumes and occlusion. fresh_load is 0 when the file has to
   be read from disc again, and mobys recorded as destroyed then stay away. Returns the new end of
   the heap. */
char *level_load_gameplay_us(int reload)
{
    struct Moby *hdr = D_L01_001EA9C0_004252F0.data;
    char *heap = D_L01_001EA9C0_004252F0.heap;
    short *idx; /* moby index by file order */
    int tmp; /* scratch int: section 0x44's data base, a group's offset and end flag in the group loop */
    struct LevelLoadGameplayRecord5 *p;
    float *ship_pos;

    if (!reload) {
        disc_read_us(heap, disc_toc_us.unk_79C0 + disc_toc_us.unk_79A4, disc_toc_us.unk_79C4);
        level_wad_buffer_us = heap;
    }
    flush_cache_syscall(0);
    wad_decompress_us(level_wad_buffer_us, hdr);
    flush_cache_syscall(0);
    fill_words_us(&hero_us, 0, 0x28E0);
    fill_words_us(D_L01_001E2900_004252F0, 0, 0x190);
    fill_words_us(D_L01_001F47C0_004252F0, 0, 0x400);
    anim_pose_slots_clear_us();
    rand_seed_set(0x4D2);
    if (display_is_50hz_us.state) {
        if (frame_time_scale_us == 1.0f)
            set_video_timing(1);
    } else {
        if (frame_time_scale_us != 1.0f)
            set_video_timing(0);
    }
    D_L01_001EAA80_004252F0.joint_places = D_L01_001EAB00_004252F0;
    D_L01_001EAA80_004252F0.posed_mobys = D_L01_001DFC40_004252F0;
    *(int *)&D_L01_001EAA80_004252F0.next_posed_moby = 0;
    *(int *)&D_L01_001EAA80_004252F0.flags = 0;
    *(int *)&D_L01_001EAA80_004252F0.next_hit = 0;
    zero_qwords_us(D_L01_00201DE0_004252F0, 0x1C000);
    zero_qwords_us(D_L01_0021DDE0_004252F0, 0xC0);

    /* section 0: the level header */
    p = (struct LevelLoadGameplayRecord5 *)((s8 *)hdr + ((int *)hdr)[(0) / 4]);
    D_L01_001E7600_004252F0.i23C = *(int *)p;
    p = (struct LevelLoadGameplayRecord5 *)&p->unk_04;
    D_L01_001E7600_004252F0.i240 = *(int *)p;
    p = (struct LevelLoadGameplayRecord5 *)&p->unk_04;
    D_L01_001E7600_004252F0.i244 = *(int *)p;
    p = (struct LevelLoadGameplayRecord5 *)&p->unk_04;
    D_L01_001DFA64_004252F0 = *(unsigned char *)p;
    p = (struct LevelLoadGameplayRecord5 *)&p->unk_04;
    D_L01_001DFA65_004252F0 = *(unsigned char *)p;
    p = (struct LevelLoadGameplayRecord5 *)&p->unk_04;
    D_L01_001DFA66_004252F0 = *(unsigned char *)p;
    p = (struct LevelLoadGameplayRecord5 *)&p->unk_04;
    D_L01_001DFA68_004252F0 = *(float *)p;
    D_L01_001DFA6C_004252F0 = *(float *)&p->unk_04;
    D_L01_001DFA70_004252F0 = *(float *)&p->unk_08;
    D_L01_001DFA74_004252F0 = *(float *)&p->unk_0C;
    D_L01_001DFCB0_004252F0 = *(float *)&p->ship_pos_x;
    D_L01_001D673C_004252F0 = 0;
    p = (struct LevelLoadGameplayRecord5 *)&p->unk_14;
    if (*(int *)p) {
        D_L01_001D673C_004252F0 = 1;
        D_L01_001DFCD0_004252F0 = *(float *)&p->unk_04;
        D_L01_001DFCD4_004252F0 = *(float *)&p->unk_08;
        D_L01_001DFCD8_004252F0 = *(float *)&p->unk_0C;
        D_L01_001DFCDC_004252F0 = 1.0f;
    }
    ship_pos = (float *)&p->ship_pos_x;
    p = (struct LevelLoadGameplayRecord5 *)(p->unk_20);
    D_0016C580.unk_40 = *(int *)p;
    D_0016C580.unk_44 = *(int *)&p->unk_04;
    D_0016C580.unk_48 = *(int *)&p->unk_08;
    D_L01_001F3FC0_004252F0.count = 0;
    p = (struct LevelLoadGameplayRecord5 *)&p->ship_pos_x;
    if (*(int *)&p->unk_0C) {
        int i;

        D_L01_001F3FC0_004252F0.count = *(int *)&p->unk_0C;
        for (i = 0; i < D_L01_001F3FC0_004252F0.count; i++) {
            float *e = (float *)((char *)&D_L01_001F3FC0_004252F0 + (i << 4));

            e[8] = *(float *)p;
            e[9] = p->unk_04;
            e[10] = p->unk_08;
            e[16] = p->ship_pos_x;
            e[17] = p->unk_14;
            e[18] = p->unk_18;
            p = (struct LevelLoadGameplayRecord5 *)(p->unk_20);
        }
    } else {
        p = (struct LevelLoadGameplayRecord5 *)(p->unk_20);
    }
    D_L01_001D669C_004252F0 = *(int *)p;
    D_L01_001D60EC_004252F0 = *(int *)&p->unk_04;
    fog_apply_us(0);
    D_L01_001E0F40_004252F0 = 983040.0f;
    D_L01_001E0E58_004252F0 = 500.0f;
    D_L01_001E0F94_004252F0 = 0x3C0;
    D_L01_001E00D0_004252F0 = 0x3C0;
    D_L01_001E0308_004252F0 = 0x7D0000;
    gfx_set_fill_color_us(D_L01_001E7600_004252F0.i23C, D_L01_001E7600_004252F0.i240, D_L01_001E7600_004252F0.i244);
    vif0_send_chain_us(mp_scene_vif0_chain_us);
    zero_qwords_us(D_L01_001F1BC0_004252F0, 0x100);
    zero_qwords_us(D_L01_001F1CC0_004252F0, 0x180);
    zero_qwords_us(D_L01_001F17C0_004252F0, 0x400);

    /* section 4: up to twelve 64-byte records */
    {
        char *s = ((s8 *)hdr + ((int *)(s8 *)hdr)[(4) / 4]);
        int n = *(int *)s;

        s += 0x10;
        if (n >= 12)
            n = 12;
        if (n)
            copy_memory_aligned_us(D_L01_001F17C0_004252F0, s, n << 6);
    }

    /* section 0x84 */
    if (((int *)(s8 *)hdr)[0x84 / 4]) {
        char *s = ((s8 *)hdr + ((int *)(s8 *)hdr)[(0x84) / 4]);
        int n = *(int *)s;

        s += 0x10;
        D_L01_001DFEF8_004252F0 = n;
        if (n) {
            char *entries;
            int i;

            copy_memory_aligned_us(D_L01_001F05C0_004252F0, s, n << 4);
            entries = D_L01_001F07C0_004252F0;
            copy_memory_aligned_us(entries, s + (D_L01_001DFEF8_004252F0 << 4), D_L01_001DFEF8_004252F0 << 7);
            for (i = 0; i < D_L01_001DFEF8_004252F0; i++) {
                struct LevelLoadGameplayRecord *e = (struct LevelLoadGameplayRecord *)(entries + (i << 7));

                if (e->unk_48 < 0)
                    e->unk_48 = 11;
                if (e->unk_4C < 0)
                    e->unk_4C = 11;
            }
        }
    } else {
        D_L01_001DFEF8_004252F0 = 0;
    }
    {
        int i;

        for (i = 0; i < D_L01_001E0F14_004252F0; i++)
            ((Tfrag *)D_L01_001E0F10_004252F0)[i].unk_36 = 0xFFFF;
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
            tfrag_lights_apply_us((void *)0x70003000);
        }
    }
    D_L01_001EA9C0_004252F0.mark4C = heap;

    {
        int c;
    /* section 0x10: the help text of the current language (D_001A7BB2[2]) */
    if (((int *)(s8 *)hdr)[0x10 / 4]) {
        int lang = display_is_50hz_us.language * 4;
        char *s = (s8 *)hdr + ((LevelLoadGameplayLang *)((s8 *)hdr + lang))->unk_10;
        int size;
        int i;

        D_L01_002E5F70_004252F0.count = *(int *)s;
        s += 4;
        size = *(int *)s;
        s += 4;
        D_L01_001DFD40_004252F0 = (HelpTable *)heap;
        size += 3;
        size &= ~3;
        copy_memory_aligned_us(heap, s, size);
        for (i = 0; i < D_L01_002E5F70_004252F0.count; i++) {
            int delta = (int)D_L01_001DFD40_004252F0;

            D_L01_001DFD40_004252F0[i].text += delta;
        }
        heap = (char *)(((int)(heap + size) + 0x3F) & 0xFFFFFFC0u);
    }
    D_L01_001EA9C0_004252F0.mark50 = heap;

    /* section 0x34: the ties */
    {
        struct LevelLoadGameplayRecord6 *s = (struct LevelLoadGameplayRecord6 *)((s8 *)hdr + ((int *)(s8 *)hdr)[(0x34) / 4]);
        int n = *(int *)s;
        char *mark;
        int last;
        int i;

        s = (struct LevelLoadGameplayRecord6 *)&s->unk_10;
        D_L01_001E0F60_004252F0 = n;
        if (n >= 0x1000)
            D_L01_001E0F60_004252F0 = 0xFFF;
        D_L01_001E0F54_004252F0 = (TieBounds *)heap;
        D_L01_001E0F64_004252F0 = (unsigned short *)D_L01_001EA9C0_004252F0.unk_14;
        heap += D_L01_001E0F60_004252F0 << 5;
        D_L01_001E0F8C_004252F0 = 0x10000;
        D_L01_001E0F88_004252F0 = D_L01_0023E880_004252F0;
        D_L01_001E0F7C_004252F0 = 0;
        D_L01_001E0F80_004252F0 = 0;
        D_L01_001E0F84_004252F0 = 0;
        if (D_L01_001E0F60_004252F0)
            fill_words_us(D_L01_001E0F54_004252F0, 0, D_L01_001E0F60_004252F0 << 5);
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        D_L01_001E0F5C_004252F0 = (InstanceMatrix *)heap;
        heap += D_L01_001E0F60_004252F0 << 6;
        if (D_L01_001E0F60_004252F0)
            fill_words_us(D_L01_001E0F5C_004252F0, 0, D_L01_001E0F60_004252F0 << 6);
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
            CollisionLoadView *r1;
            CollisionLoadView *r2;

            tie->unk_1D = D_L01_0023C880_004252F0[*(int *)s];
            if (tie->unk_1D != last) {
                D_L01_0023C580_004252F0[tie->unk_1D]->first = i;
                D_L01_0023C580_004252F0[tie->unk_1D]->counter = 0;
                D_L01_0023C580_004252F0[tie->unk_1D]->table = mark;
                last = tie->unk_1D;
            }
            r1 = &m->row[1];
            r2 = &m->row[2];
            D_L01_0023C580_004252F0[tie->unk_1D]->counter++;
            draw = s->unk_04 >> 4;
            if (draw >= 0x100)
                draw = 0xFF;
            mark += ((D_L01_0023C580_004252F0[tie->unk_1D]->unk_38 + 3) >> 1) << 2;
            tie->draw = draw;
            tie->unk_18 = 0;
            tie->unk_1A = 0xFFFF;
            tie->unk_16 = 0;
            tie->unk_14 = 0xFFFF;
            tie->unk_1F = 0xFF;
            occl = s->occl;
            m->row[0].q = *(vu0_q *)&s->unk_10;
            m->row[1].q = *(vu0_q *)&s->unk_20;
            m->row[2].q = *(vu0_q *)&s->unk_30;
            m->row[3].q = *(vu0_q *)&s->unk_40;
            s = (struct LevelLoadGameplayRecord6 *)(s->unk_50);
            if (m->row[0].f[0] * (m->row[1].f[1] * m->row[2].f[2] - m->row[1].f[2] * m->row[2].f[1])
                + m->row[1].f[0] * (m->row[0].f[2] * m->row[2].f[1] - m->row[0].f[1] * m->row[2].f[2])
                + m->row[2].f[0] * (m->row[0].f[1] * m->row[1].f[2] - m->row[0].f[2] * m->row[1].f[1]) < 0.0f)
                tie->unk_1E |= 8;
            tie->occl = occl;
            tie->unk_12 = i;
            m->row[3].f[3] = D_L01_0023C580_004252F0[tie->unk_1D]->unk_40;
            vec_rotate_by_matrix_us(tie, &D_L01_0023C580_004252F0[tie->unk_1D]->sphere, m);
            scale = vec_length_us(&m->row[0]);
            scale = fmax_asm(scale, vec_length_us(r1));
            scale = fmax_asm(scale, vec_length_us(r2));
            tie->bounds.f[3] = D_L01_0023C580_004252F0[tie->unk_1D]->sphere.f[3] * scale;
            vec4_scale_us(tie, tie, m->row[3].f[3]);
            vec_add_ba(tie, tie, &m->row[3]);
            (D_L01_001E0F5C_004252F0 + i)->row[0].f[3] = 1.0f / vec_length_us(&(D_L01_001E0F5C_004252F0 + i)->row[0]);
            (D_L01_001E0F5C_004252F0 + i)->row[1].f[3] = 1.0f / vec_length_us(&(D_L01_001E0F5C_004252F0 + i)->row[1]);
            (D_L01_001E0F5C_004252F0 + i)->row[2].f[3] = 1.0f / vec_length_us(&(D_L01_001E0F5C_004252F0 + i)->row[2]);
            tie->unk_18 = *(unsigned short *)s;
            s = (struct LevelLoadGameplayRecord6 *)&s->unk_10;
        }
        fill_words_us(heap, 0, mark - heap);
        heap = (char *)(((int)(mark) + 0x3F) & 0xFFFFFFC0u);
    }

    /* section 0x94: tie groups */
    if (((int *)(s8 *)hdr)[0x94 / 4]) {
        short *s = (short *)((s8 *)hdr + ((int *)(s8 *)hdr)[(0x94) / 4]);
        int idx = *s++;

        while (idx != -1) {
            if (idx < D_L01_001E0F60_004252F0) {
                TieBounds *tie = D_L01_001E0F54_004252F0 + idx;
                TieClass *cls = D_L01_0023C580_004252F0[tie->unk_1D];
                int n = *s;
                int w = cls->unk_38 + 3;
                char *dst = cls->table + (((w >> 1) * (idx - cls->first)) << 2);

                if (n == (w & 0xFFFE) || ((w & 0xFFFE) == 0x202 && n == 0x200))
                    copy_memory_aligned_us(dst, s + 1, n << 1);
            }
            s += *s + 1;
            idx = *s++;
        }
    }

    /* section 0x38: a relocated pointer table */
    {
        int *s = (int *)((s8 *)hdr + ((int *)(s8 *)hdr)[(0x38) / 4]);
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
            restore_draw_environment_us(base, (char *)(((int)s + 0xF) & ~0xF), size);
    }
    D_L01_001EA9C0_004252F0.mark54 = heap;

    /* section 0x40: the shrubs */
    {
        char *s = ((s8 *)hdr + ((int *)(s8 *)hdr)[(0x40) / 4]);
        int n = *(int *)s;
        int last;
        int i;
        int j;

        D_L01_001E0E48_004252F0 = (ShrubBounds *)heap;
        s += 0x10;
        D_L01_001E0E44_004252F0 = n;
        heap += n << 5;
        if (n)
            fill_words_us(D_L01_001E0E48_004252F0, 0, n << 5);
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        D_L01_001E0E50_004252F0 = (InstanceMatrix *)heap;
        heap += D_L01_001E0E44_004252F0 << 6;
        if (D_L01_001E0E44_004252F0)
            fill_words_us(D_L01_001E0E50_004252F0, 0, D_L01_001E0E44_004252F0 << 6);
        D_L01_001E0E54_004252F0 = (unsigned char *)heap;
        heap += D_L01_001E0E44_004252F0 * 0x60;
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        if (D_L01_001E0E44_004252F0)
            fill_words_us(D_L01_001E0E54_004252F0, 0, D_L01_001E0E44_004252F0 * 0x60);
        last = -1;
        D_L01_001DA550_004252F0[1] = (int)D_L01_001E0E54_004252F0;
        D_L01_001E0E4C_004252F0 = D_L01_001E0E48_004252F0 + D_L01_001E0E44_004252F0;
        for (i = 0; i < D_L01_001E0E44_004252F0; i++) {
            int cls = D_L01_00238670_004252F0[*(int *)s];
            ShrubBounds *shrub = D_L01_001E0E48_004252F0 + i;
            InstanceMatrix *m = D_L01_001E0E50_004252F0 + i;
            CollisionLoadView *r1;
            CollisionLoadView *r2;
            float a, b, scale, t;
            int w, h, r, g, bl;

            shrub->unk_1A = cls;
            if (cls != last) {
                last = cls;
                D_L01_002384F0_004252F0[cls]->first = shrub;
                D_L01_002384F0_004252F0[cls]->counter = 0;
            }
            D_L01_002384F0_004252F0[cls]->counter++;
            shrub->unk_18 = i;
            shrub->unk_10 = ((LevelDataLoadDataView *)s)->unk_04;
            if (shrub->unk_10 < 16.0f)
                shrub->unk_10 = 16.0f;
            shrub->unk_1B = 0;
            shrub->unk_1E = 0xFFFF;
            if (D_L01_002384F0_004252F0[cls]->unk_1C) {
                shrub->unk_17 = *D_L01_002384F0_004252F0[cls]->unk_1C;
                t = shrub->unk_17 + 24.0f;
                if (shrub->unk_10 < t)
                    shrub->unk_10 = t;
            }
            r1 = &m->row[1];
            r2 = &m->row[2];
            m->row[0].q = ((LevelDataLoadDataView *)s)->unk_10;
            m->row[1].q = ((LevelDataLoadDataView *)s)->unk_20;
            m->row[2].q = ((LevelDataLoadDataView *)s)->unk_30;
            m->row[3].q = ((LevelDataLoadDataView *)s)->unk_40;
            m->row[3].f[3] = D_L01_002384F0_004252F0[cls]->unk_20;
            m->row[2].i[3] = 0;
            s += 0x50;
            if (D_L01_002384F0_004252F0[cls]->unk_1C && !((int *)D_L01_002384F0_004252F0[cls]->unk_1C)[7]) {
                a = (vec_length_us(&m->row[0]) + vec_length_us(r1)) * 0.5f;
                b = vec_length_us(r2);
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
            shrub->unk_1C = *(unsigned short *)s;
            s += 0x10;
            vec_rotate_by_matrix_us(shrub, D_L01_002384F0_004252F0[cls], m);
            scale = vec_length_us(&m->row[0]);
            scale = fmax_asm(scale, vec_length_us(r1));
            scale = fmax_asm(scale, vec_length_us(r2));
            shrub->bounds.f[3] = D_L01_002384F0_004252F0[cls]->unk_0C * scale;
            vec4_scale_us(shrub, shrub, m->row[3].f[3]);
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
            shrub_lights_apply_us((void *)0x70000000);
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
            *(int *)&((LevelLoadGameplayDataEntry *)D_L01_001E0E50_004252F0)[c].unk_1C = (b << 16) | (g << 8) | r;
        }
    }

    }
    /* section 0x44: another relocated pointer table */
    {
        int *s = (int *)((s8 *)hdr + ((int *)(s8 *)hdr)[(0x44) / 4]);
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
            restore_draw_environment_us((char *)tmp, (char *)(((int)s + 0xF) & ~0xF), size);
    }

    /* section 8: 32-byte records */
    if (((int *)(s8 *)hdr)[8 / 4]) {
        char *s = ((s8 *)hdr + ((int *)(s8 *)hdr)[(8) / 4]);
        int n = *(int *)s;

        D_L01_001DF884_004252F0 = (CameraInstance *)heap;
        s += 0x10;
        D_L01_001DF888_004252F0 = n;
        heap += n << 5;
        if (n)
            fill_words_us(D_L01_001DF884_004252F0, 0, n << 5);
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        {
            int i;

            for (i = 0; i < D_L01_001DF888_004252F0; i++) {
                CameraInstance *e = &D_L01_001DF884_004252F0[i];

                e->unk_0C = *(int *)s;
                s += 4;
                e->unk_00 = ((vu0_v4 *) s)->x;
                e->unk_04 = ((vu0_v4 *) s)->y;
                e->unk_08 = ((vu0_v4 *) s)->z;
                s += 0xC;
                e->unk_10 = ((vu0_v4 *) s)->x;
                e->unk_14 = ((vu0_v4 *) s)->y;
                e->unk_18 = ((vu0_v4 *) s)->z;
                s += 0xC;
                e->heap = *(int *)s;
                s += 4;
            }
        }
    }

    /* section 0xC: 0x90-byte records */
    if (((int *)(s8 *)hdr)[0xC / 4]) {
        char *s = ((s8 *)hdr + ((int *)(s8 *)hdr)[(0xC) / 4]);
        int n = *(int *)s;

        s += 0x10;
        sound_slots_base_us.count = n;
        if (n) {
            int size = n * 0x90;
            int i;

            sound_slots_base_us.table = (LevelSoundRecord *)heap;
            heap += size;
            heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
            fill_words_us(sound_slots_base_us.table, 0, size);
            for (i = 0; i < sound_slots_base_us.count; i++) {
                LevelSoundRecord *e = sound_slots_base_us.table + i;

                copy_memory_aligned_us(e, s, 0x90);
                s += 0x90;
                resolve_lookup_record(e);
            }
        } else {
            sound_slots_base_us.table = 0;
        }
    }

    /* section 0x4C: the mobys */
    D_L01_001EA9C0_004252F0.mark58 = heap;
    idx = D_L01_001F4BC0_004252F0;
    {
        char *p = ((s8 *)hdr + ((int *)(s8 *)hdr)[(0x4C) / 4]);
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
        fill_words_us(heap, 0, (n + n2) << 8);
        fill_words_us(D_L01_001EFD00_004252F0, 0, 0xC0);
        fill_words_us(D_L01_001EFDC0_004252F0, 0, 0xC0);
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
                moby_init_us(m, *(int *)p);
                p += 4;
                m->uid = uid;
                m->unk_B0 = cls;
                m->unk_B1 = w2 & 0xF;
                if (flags == 0)
                    m->unk_B1 |= 0x80;
                m->bolts = bolts;
                m->xp = xp;
                if (m->pClass)
                    m->scale = ((MobyClassHeader *)m->pClass)->unk_24 * *(float *)p;
                p += 4;
                m->unk_32 = *(unsigned short *)p;
                p += 4;
                m->unk_30 = *(unsigned char *)p;
                p += 0xC;
                m->pos.f[0] = ((vu0_v4 *) p)->x;
                m->pos.f[1] = ((vu0_v4 *) p)->y;
                m->pos.f[2] = ((vu0_v4 *) p)->z;
                p += 0xC;
                m->rot[0] = ((vu0_v4 *) p)->x;
                m->rot[1] = ((vu0_v4 *) p)->y;
                m->rot[2] = ((vu0_v4 *) p)->z;
                p += 0xC;
                m->unk_21 = *(unsigned char *)p;
                p += 4;
                snap = *(int *)p;
                p += 4;
                lift = *(float *)p;
                p += 4;
                if (snap) {
                    float h = raycast_down_height_us(&m->pos, 0, 0, 0.5f);

                    if (0.0f < h)
                        m->pos.f[2] = h + lift;
                }
                p += 4;
                pv = *(int *)p;
                m->unk_36 = 0x7F80;
                p += 4;
                m->heap = pv;
                if (*(int *)p == 0)
                    m->unk_36 = 0;
                p += 4;
                if (m->pClass)
                    ((MobyClassHeader *)m->pClass)->unk_44 |= *(unsigned short *)p;
                m->unk_34 |= *(unsigned short *)p;
                p += 4;
                if (m->pClass)
                    moby_update_bounds_us(m);
                r = *(int *)p;
                p += 4;
                g = *(int *)p;
                p += 4;
                b = *(int *)p;
                p += 4;
                upd = *(int *)p;
                p += 4;
                moby_pack_render_fields_us(m, (b << 16) + (g << 8) + r, 0, 0, 0);
                m->unk_38 = upd;
                m->unk_7E &= 0xFE;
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
            struct Moby *dummy = D_L01_001E009C_004252F0 + count;

            D_L01_001DF9CC_004252F0 = dummy;
            moby_init_us(dummy, 0);
            dummy->state = 0xFD;
            heap += total;
            D_L01_001E00A0_004252F0 = D_L01_001DF9CC_004252F0 + 1;
            D_L01_001E00A0_004252F0->state = 0xFF;
            D_L01_001E00B0_004252F0 = (struct Moby *)heap;
            heap += n2 << 8;
            D_L01_001E00B4_004252F0 = n2 << 2;
            D_L01_001E00A4_004252F0 = (struct Moby *)((char *)D_L01_001E009C_004252F0 + total - 0x100);
            heap = (char *)moby_pvar_table_init_us(n2, (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u));
            D_L01_001EA9C0_004252F0.mark5C = heap;
        }
    }

    /* sections 0x60 / 0x5C: pointed-to blobs copied into the heap */
    if (((int *)(s8 *)hdr)[0x60 / 4]) {
        char *pv = ((s8 *)hdr + ((int *)(s8 *)hdr)[(0x60) / 4]);
        DataBlockEntry *tbl = (DataBlockEntry *)((s8 *)hdr + (s32)hdr->cur_keyframe);
        int i;
        LoadedMoby *m;

        for (i = 0; i < D_L01_001DF888_004252F0; i++) {
            int k = D_L01_001DF884_004252F0[i].heap;

            if (k < 0) {
                D_L01_001DF884_004252F0[i].heap = 0;
            } else {
                int size = tbl[k].size;
                char *src = pv + tbl[k].offset;

                D_L01_001DF884_004252F0[i].heap = (int)heap;
                restore_draw_environment_us(heap, src, size);
                tbl[k].offset = (int)heap;
                heap += size;
            }
        }
        for (i = 0; i < sound_slots_base_us.count; i++) {
            int k = sound_slots_base_us.table[i].heap;

            if (k < 0) {
                sound_slots_base_us.table[i].heap = 0;
            } else {
                int size = tbl[k].size;
                char *src = pv + tbl[k].offset;

                sound_slots_base_us.table[i].heap = (int)heap;
                restore_draw_environment_us(heap, src, size);
                tbl[k].offset = (int)heap;
                heap += size;
            }
        }
        for (m = D_L01_001E009C_004252F0; m != D_L01_001E00A0_004252F0; m++) {
            if (m->oClass == 0) {
                m->heap = 0;
            } else {
                int k = m->heap;

                if (k < 0) {
                    m->heap = 0;
                } else {
                    int size = tbl[k].size;
                    char *src = pv + tbl[k].offset;

                    m->heap = (int)heap;
                    restore_draw_environment_us(heap, src, size);
                    tbl[k].offset = (int)heap;
                    heap += size;
                }
            }
        }
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
    }
    D_L01_001EA9C0_004252F0.mark60 = heap;

    /* section 0x58: moby references through the blob directory */
    if ((s32)hdr->prev_keyframe) {
        int *q = (int *)((s8 *)hdr + (s32)hdr->prev_keyframe);
        DataBlockEntry *tbl = (DataBlockEntry *)((s8 *)hdr + (s32)hdr->cur_keyframe);

        while (q[0] >= 0) {
            int x = tbl[q[0]].offset;
            int off = q[1];

            if (x >= D_L01_001EA9C0_004252F0.unk_18) {
                int *r = (int *)(x + off);

                if (*r >= 0)
                    *r = idx[*r];
            }
            q += 2;
        }
    }

    /* section 0x64: pointer relocations through the blob directory */
    if ((s32)hdr->update) {
        int *q = (int *)((s8 *)hdr + (s32)hdr->update);
        DataBlockEntry *tbl = (DataBlockEntry *)((s8 *)hdr + (s32)hdr->cur_keyframe);

        while (q[0] >= 0) {
            int x = tbl[q[0]].offset;
            int off = q[1];

            if (x >= D_L01_001EA9C0_004252F0.unk_18) {
                int *r = (int *)(x + off);

                *r += x;
            }
            q += 2;
        }
    }

    /* section 0x50: moby groups */
    fill_words_us(D_L01_0021DEA0_004252F0, 0, 0x440);
    {
    int off = (s32)hdr->anim_layer;

    D_L01_001E00D8_004252F0 = 0;
    if (off) {
        char *q = (s8 *)hdr + off;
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
            restore_draw_environment_us(base, q, size);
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
    int off = (s32)hdr->first_joint_layer;

    D_L01_001E00DC_004252F0 = D_L01_001E00D8_004252F0;
    D_L01_001E00D8_004252F0 += 0x20;
    if (off) {
        struct LevelLoadGameplayRecord6 *q = (struct LevelLoadGameplayRecord6 *)((s8 *)hdr + off);
        char *base = heap;
        DataBlockEntry *tbl;
        int size;
        int n;
        int i;

        size = *(int *)q;
        q = (struct LevelLoadGameplayRecord6 *)&q->unk_04;
        n = *(int *)q;
        q = (struct LevelLoadGameplayRecord6 *)&q->occl;
        heap += size;
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        if (size)
            restore_draw_environment_us(base, q, size);
        q = (struct LevelLoadGameplayRecord6 *)((u8 *)q + size);
        tbl = (DataBlockEntry *)((s8 *)hdr + (s32)hdr->cur_keyframe);
        for (i = 0; i < n; i++) {
            int w = *(int *)q;
            int hi = w >> 16;
            int x = tbl[w & 0xFFFF].offset;

            if (x >= D_L01_001EA9C0_004252F0.unk_18)
                *(int *)(x + hi) = (int)(base + q->unk_04);
            q = (struct LevelLoadGameplayRecord6 *)&q->unk_08;
        }
    }

    }

    /* section 0x78: paths */
    if (hdr->glow_color) {
        char *q = ((s8 *)hdr + hdr->glow_color);
        char *src;
        int size;
        int i;

        D_L01_001E01B4_004252F0 = *(int *)q;
        src = q + *(int *)&((LevelLoadGameplayData *)q)->unk_04;
        size = *(int *)&((LevelLoadGameplayData *)q)->unk_08;
        D_L01_001E01B8_004252F0 = heap;
        heap += size;
        q += 0x10;
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        if (size)
            restore_draw_environment_us(D_L01_001E01B8_004252F0, src, size);
        for (i = 0; i < D_L01_001E01B4_004252F0; i++) {
            LevelPathHeader *e = (LevelPathHeader *)(D_L01_001E01B8_004252F0 + *(int *)q);

            D_L01_0021F740_004252F0[i] = (char *)e;
            e->unk_04 = 0;
            q += 4;
        }
    }

    /* section 0x7C: rails */
    if (((int *)(s8 *)hdr)[0x7C / 4]) {
        char *q = ((s8 *)hdr + ((int *)(s8 *)hdr)[(0x7C) / 4]);
        char *src;
        char *copy;
        int n;
        int size;
        int i;

        n = *(int *)q;
        D_L01_001DFD14_004252F0 = n;
        src = q + *(int *)&((LevelLoadGameplayData *)q)->unk_04;
        size = *(int *)&((LevelLoadGameplayData *)q)->unk_08;
        D_L01_001DFD10_004252F0 = (LevelRail *)heap;
        heap += n << 5;
        q += 0x10;
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        for (i = 0; i < D_L01_001DFD14_004252F0; i++) {
            *(vu0_q *)&D_L01_001DFD10_004252F0[i] = *(vu0_q *)q;
            q += 0x10;
            D_L01_001DFD10_004252F0[i].unk_14 = *(int *)q;
            q += 0x10;
        }
        copy = heap;
        heap += size;
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        if (size)
            restore_draw_environment_us(copy, src, size);
        for (i = 0; i < D_L01_001DFD14_004252F0; i++) {
            D_L01_001DFD10_004252F0[i].data = copy + *(int *)q;
            q += 4;
        }
    }

    /* section 0x74: clip volumes, 0x90-byte records from 0x80-byte sources */
    if (((int *)(s8 *)hdr)[0x74 / 4]) {
        char *q = ((s8 *)hdr + ((int *)(s8 *)hdr)[(0x74) / 4]);
        int n = *(int *)q;
        int i;

        D_L01_001E019C_004252F0 = heap;
        D_L01_001E01A0_004252F0 = n;
        q += 0x10;
        heap += n * 0x90;
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        if (n)
            fill_words_us(D_L01_001E019C_004252F0, 0, n * 0x90);
        for (i = 0; i < D_L01_001E01A0_004252F0; i++) {
            copy_memory_aligned_us(D_L01_001E019C_004252F0 + i * 0x90, q, 0x90);
            q += 0x80;
        }
    }

    /* sections 0x68, 0x6C, 0x70: cuboids, spheres and cylinders */
    if ((s32)hdr->pvar) {
        char *q = ((s8 *)hdr + (s32)hdr->pvar);
        int n = *(int *)q;
        int i;

        D_L01_001E0180_004252F0 = heap;
        q += 0x10;
        D_L01_001E0184_004252F0 = n;
        heap += n << 7;
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        if (n)
            fill_words_us(D_L01_001E0180_004252F0, 0, n << 7);
        for (i = 0; i < D_L01_001E0184_004252F0; i++) {
            copy_memory_aligned_us(D_L01_001E0180_004252F0 + (i << 7), q, 0x80);
            q += 0x80;
        }
    }
    if (((int *)(s8 *)hdr)[0x6C / 4]) {
        char *q = ((s8 *)hdr + ((int *)(s8 *)hdr)[(0x6C) / 4]);
        int n = *(int *)q;
        int i;

        D_L01_001E01A4_004252F0 = heap;
        q += 0x10;
        D_L01_001E01A8_004252F0 = n;
        heap += n << 7;
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        if (n)
            fill_words_us(D_L01_001E01A4_004252F0, 0, n << 7);
        for (i = 0; i < D_L01_001E01A8_004252F0; i++) {
            copy_memory_aligned_us(D_L01_001E01A4_004252F0 + (i << 7), q, 0x80);
            q += 0x80;
        }
    }
    if (((int *)(s8 *)hdr)[0x70 / 4]) {
        char *q = ((s8 *)hdr + ((int *)(s8 *)hdr)[(0x70) / 4]);
        int n = *(int *)q;
        int i;

        D_L01_001E01AC_004252F0 = heap;
        q += 0x10;
        D_L01_001E01B0_004252F0 = n;
        heap += n << 7;
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        if (n)
            fill_words_us(D_L01_001E01AC_004252F0, 0, n << 7);
        for (i = 0; i < D_L01_001E01B0_004252F0; i++) {
            copy_memory_aligned_us(D_L01_001E01AC_004252F0 + (i << 7), q, 0x80);
            q += 0x80;
        }
    }

    /* section 0x88 */
    if (((int *)(s8 *)hdr)[0x88 / 4]) {
        char *s = ((s8 *)hdr + ((int *)(s8 *)hdr)[(0x88) / 4]);
        int size = *(int *)s;

        D_L01_001DF8C0_004252F0 = heap;
        s += 0x10;
        size += 0x4000;
        heap += size;
        copy_memory_aligned_us(D_L01_001DF8C0_004252F0, s, size);
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
    }

    /* section 0x80 */
    if (((int *)(s8 *)hdr)[0x80 / 4]) {
        char *s = ((s8 *)hdr + ((int *)(s8 *)hdr)[(0x80) / 4]);
        int n = *(int *)s;

        D_L01_001DFEF4_004252F0 = heap;
        s += 0x10;
        D_L01_001DFEF0_004252F0 = n;
        heap = (char *)(((int)heap + (n << 4) + 0x83F) & 0xFFFFFFC0u);
        if (n)
            copy_memory_aligned_us(D_L01_001DFEF4_004252F0, s, (n << 4) + 0x800);
        else
            copy_memory_aligned_us(D_L01_001DFEF4_004252F0, s, 0x800);
    }

    /* section 0x8C */
    if (((int *)(s8 *)hdr)[0x8C / 4]) {
        char *s = ((s8 *)hdr + ((int *)(s8 *)hdr)[(0x8C) / 4]);
        int n = *(int *)s;

        D_L01_001E0140_004252F0 = heap;
        s += 0x10;
        D_L01_001E0134_004252F0 = n;
        heap += n << 5;
        heap = (char *)(((int)(heap) + 0x3F) & 0xFFFFFFC0u);
        if (n)
            copy_memory_aligned_us(D_L01_001E0140_004252F0, s, n << 5);
    }
    D_L01_001E02F8_004252F0 = heap;
    D_L01_001EA9C0_004252F0.mark64 = heap;
    heap += 0x20000;
    D_L01_001E0300_004252F0 = -1;
    D_L01_001E02FC_004252F0 = 0;
    D_L01_001E0304_004252F0 = 0;
    zero_qwords_us(D_L01_002208C0_004252F0, 0x200);
    if (level_current_us >= 0) {
        D_0016C580.hero = 0;
        if (ship_pos[0] > 0.0f) {
            int i;
            LoadedMoby *ship;

            for (i = 19; i >= 0; i--)
                D_L01_0023ACF0_004252F0[i] = 0;
            ship = moby_spawn_us(0xD54, 0x80);
            ship->pos.f[0] = ship_pos[0];
            ship->pos.f[1] = ship_pos[1];
            ship->pos.f[2] = ship_pos[2];
            ship->rot[2] = ship_pos[3];
            ship->unk_32 = 0xFF;
            ship->unk_30 = 0x10;
            ship->update = (int)ship_update;
            ship->unk_34 &= ~2;
            if (ship->unk_63)
                ship->unk_63 = 8;
            moby_update_bounds_us(ship);
            D_0016C580.hero = ship;
            store_current_level_table_value(ship, 0);
            ((MobyClassHeader *)((LoadedMoby *)D_0016C580.hero)->pClass)->unk_0C = 1;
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

        s = ((s8 *)hdr + hdr->collision);
        D_L01_001DFCCC_004252F0 = (struct ShapeGroupTable *)heap;
        size = *(int *)s;
        heap += size;
        copy_memory_aligned_us(D_L01_001DFCCC_004252F0, s + 4, size);
        if (D_L01_001DFCCC_004252F0->unk_04)
            D_L01_001DFCCC_004252F0->unk_04 += (int)D_L01_001DFCCC_004252F0;
        else
            D_L01_001DFCCC_004252F0->unk_04 = 0;
        if (D_L01_001DFCCC_004252F0->unk_08)
            D_L01_001DFCCC_004252F0->unk_08 += (int)D_L01_001DFCCC_004252F0;
        else
            D_L01_001DFCCC_004252F0->unk_08 = 0;
        if (D_L01_001DFCCC_004252F0->unk_0C)
            D_L01_001DFCCC_004252F0->unk_0C += (int)D_L01_001DFCCC_004252F0;
        else
            D_L01_001DFCCC_004252F0->unk_0C = 0;
        if (D_L01_001DFCCC_004252F0->unk_10)
            D_L01_001DFCCC_004252F0->unk_10 += (int)D_L01_001DFCCC_004252F0;
        else
            D_L01_001DFCCC_004252F0->unk_10 = 0;
        if (D_L01_001DFCCC_004252F0->unk_14)
            D_L01_001DFCCC_004252F0->unk_14 += (int)D_L01_001DFCCC_004252F0;
        else
            D_L01_001DFCCC_004252F0->unk_14 = 0;
        for (i = 0; i < D_L01_001DFCCC_004252F0->count; i++) {
            ShapeGroupEntry *e;

            e = (ShapeGroupEntry *)D_L01_001DFCCC_004252F0 + i;
            if (e[1].unk_00)
                e[1].unk_0C += (int)D_L01_001DFCCC_004252F0->unk_04;
            else
                e[1].unk_0C = 0;
            e = (ShapeGroupEntry *)D_L01_001DFCCC_004252F0 + i;
            if (e[1].unk_02)
                e[1].unk_10 += (int)D_L01_001DFCCC_004252F0->unk_08;
            else
                e[1].unk_10 = 0;
            e = (ShapeGroupEntry *)D_L01_001DFCCC_004252F0 + i;
            if (e[1].unk_04)
                e[1].unk_14 += (int)D_L01_001DFCCC_004252F0->unk_0C;
            else
                e[1].unk_14 = 0;
            e = (ShapeGroupEntry *)D_L01_001DFCCC_004252F0 + i;
            if (e[1].unk_06)
                e[1].unk_18 += (int)D_L01_001DFCCC_004252F0->unk_10;
            else
                e[1].unk_18 = 0;
            e = (ShapeGroupEntry *)D_L01_001DFCCC_004252F0 + i;
            if (e[1].unk_08)
                e[1].unk_1C += (int)D_L01_001DFCCC_004252F0->unk_14;
            else
                e[1].unk_1C = 0;
        }
        {
            int bytes;

            D_L01_001DFCC8_004252F0 = (int)heap;
            bytes = D_L01_001DFCCC_004252F0->count * 0xE0;
            heap += bytes;
            fill_words_us((void *)D_L01_001DFCC8_004252F0, 0, bytes);
        }
    }

    if (D_L01_001DFC00_004252F0 && (s32)hdr->guber) {
        int *q = (int *)((s8 *)hdr + (s32)hdr->guber);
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
            if (D_L01_001F3FC0_004252F0.unk_18 == n1)
                bad1 = 0;
            D_L01_001F3FC0_004252F0.unk_1C = bad1 == 0;
        } else if (D_L01_001E0F14_004252F0 == n1) {
            int i;

            bad1 = 0;
            for (i = 0; i < n1; i++) {
                if (((Tfrag *)D_L01_001E0F10_004252F0)[i].unk_3D != q[1])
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

                if (D_L01_001E0F54_004252F0[i].occl != id)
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
            fill_words_us(table, -1, 0x10000);
            for (i = 0; i < n3; i++) {
                if ((unsigned)(q[i * 2 + 1] + 0x4000) < 0x8000)
                    table[q[i * 2 + 1] + 0x4000] = q[i * 2];
            }
            for (m = D_L01_001E009C_004252F0; m->state != 0xFF; m++) {
                if (m->unk_36 != 0x7F80) {
                    if ((unsigned)(m->uid + 0x4000) < 0x8000) {
                        short v = table[m->uid + 0x4000];

                        if (v < 0)
                            m->unk_36 = 0x7F80;
                        else
                            m->unk_36 = ((v >> 3) << 8) | (1 << (v & 7));
                    } else {
                        m->unk_36 = 0x7F80;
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

                ((Tfrag *)D_L01_001E0F10_004252F0)[i].unk_3A = ((w >> 3) << 8) | (1 << (w & 7));
                q += 2;
            }
        }
        if (bad2) {
            TieBounds *t;
            unsigned short *table;
            int i;

            table = D_L01_001E0F64_004252F0 + 0x78000;
            q = &q0[n1 * 2 + 4];
            fill_words_us(table, 0xFFFEFFFE, 0x8000);
            for (i = 0; i < n2; i++) {
                if ((unsigned)q[i * 2 + 1] < 0x4000)
                    table[q[i * 2 + 1]] = q[i * 2];
            }
            for (t = D_L01_001E0F54_004252F0; t != D_L01_001E0F58_004252F0; t++) {
                int id = t->occl;

                if ((unsigned)id < 0x4000) {
                    short v = table[id];

                    if (v < 0)
                        t->occl = 0x7F80;
                    else
                        t->occl = ((v >> 3) << 8) | (1 << (v & 7));
                } else {
                    t->occl = 0x7F80;
                }
            }
        } else {
            int i;

            q = &q0[n1 * 2 + 4];
            for (i = 0; i < n2; i++) {
                int w = q[0];

                D_L01_001E0F54_004252F0[i].occl = ((w >> 3) << 8) | (1 << (w & 7));
                q += 2;
            }
        }
        D_L01_001DFC14_004252F0 = 2;
    } else {
        LoadedMoby *moby;
        TieBounds *tie;

        for (moby = D_L01_001E009C_004252F0; moby != D_L01_001E00A4_004252F0; moby++)
            moby->unk_36 = 0x7F80;
        for (tie = D_L01_001E0F54_004252F0; tie != D_L01_001E0F58_004252F0; tie++)
            tie->occl = 0x7F80;
        if (D_L01_001E0F14_004252F0 > 0) {
            unsigned short *e = (unsigned short *)(D_L01_001E0F10_004252F0 + 0x3A);
            int left = D_L01_001E0F14_004252F0;

            do {
                *e = 0x7F80;
                e = (unsigned short *)((char *)e + 0x40);
            } while (--left);
        }
        D_L01_001DFC14_004252F0 = 0;
        D_L01_001F3FC0_004252F0.unk_1C = 0;
    }
    reset_draw_queues_us();
    hero_reset_us();
    hero_level_start();
    camera_system_init();
    camera_manager_update_us();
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
            D_L01_0021FB38_004252F0[i].unk_00 = 0;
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
        ((SelHero *)D_0016C580.hero)->light = hero_us.body_moby->light;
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
