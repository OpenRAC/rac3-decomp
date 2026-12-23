#include "common.h"
#include "vu0.h"

typedef struct {
    char pad[0x410];
    int level;
} Unk1F3FA0_0042E3A8;

/* localdecomp:start func_L01_0042DB28 */
extern u8 D_001426E0[];

/* Returns bit `bit` of the bit array at 0x142720 (D_001426E0+0x40). The map setup calls it with
   the level number to decide whether that level has saved exploration data. */
s32 func_L01_0042DB28(s32 bit) {
    s32 byte_index = bit / 8;
    s32 bit_index = bit % 8;
    s32 result;
    if ((u32)bit_index < 8) { result = (D_001426E0[0x40 + byte_index] >> bit_index) & 1; } else { result = 0; }
    return result;
}
/* localdecomp:end func_L01_0042DB28 */

/* localdecomp:start func_L01_0042DB70 */
extern void func_L01_0042FEB0(s32 *out, s32 a1, s32 a2);
extern void func_L01_0042E768(s32 a);
typedef struct {
    s32 a;
    s32 b;
    s32 p;
    s32 pad;
} E_42AD60;

typedef struct {
    s32 w0;
    s32 w4;
    s32 w8;
    s32 fog_mask;
    s32 w16;
    s32 span_table;
    u8 pad18[40 - 24];
    s32 loaded;
    u8 pad2c[48 - 44];
    E_42AD60 e[8];
    u8 padB0[180 - 176];
    f32 f180[61];
    s32 a424[61];
    s32 a668[61];
    u8 pad390[1040 - 912];
    s32 idx;
    u8 pad414[1048 - 1044];
    s32 w1048;
    s32 w1052;
    s32 w1056;
} G_42AD60;

typedef struct {
    s32 off;
    s32 size;
} P_42AD60;

typedef struct {
    u8 pad0[18772];
    s32 base;
    u8 pad4958[24008 - 18776];
    P_42AD60 a[60];
    P_42AD60 b[60];
} T_42AD60;

extern G_42AD60 D_L01_001F3FA0;
extern P_42AD60 D_L01_002E71F8[];
extern s32 D_001D545C;
extern T_42AD60 D_00160C40;
extern u8 D_00142CA0[];
extern s32 *D_L01_001EA950[];
extern char D_L01_001D7120[];
extern char D_L01_001D7138[];
extern u8 D_001A9318[];
extern u8 D_L01_001F4330[];

extern s32 func_003A26F0(s32 *, s32, s32);
extern s32 func_003A8678(s32 *, s32, s32, char *);
extern s32 func_003A0760(s32 *, s32 *);
extern s32 func_003932C0(s32, s32, char *, s32);
extern void func_0038CD28(s32, void *, s32);
extern s32 func_L01_0042DB28(s32);
extern void func_L01_00430A80(s32, u8 *, s32);

/* Sets up the in-game map for the current level: default zoom and scroll for every level, loads
   the level's map data from disc, unpacks it into new buffers, resets the tile cache, builds the
   fog mask (from the saved one if there is one) and the circular reveal mask. With no data for
   the level it clears the map pointers. */
void func_L01_0042DB70(void) {
    s32 i;
    s32 slot;
    s32 px;
    s32 py;
    s32 map_bytes;
    s32 *unpacked;
    s32 *load_buffer;
    s32 size;
    char *source_file;
    s32 size2;
    f32 dy;
    f32 dx;
    f32 radius_sq;
    f32 center;

    D_L01_001F3FA0.w16 = 1;
    for (i = 0; i < 61; i++) {
        D_L01_001F3FA0.a424[i] = D_L01_002E71F8[i].off;
        D_L01_001F3FA0.f180[i] = 0.65f;
        D_L01_001F3FA0.a668[i] = D_L01_002E71F8[i].size;
    }
    D_L01_001F3FA0.w1048 = -1;
    ((s32 (*)(s32))func_L01_0042E768)(D_001D545C);
    if ((D_00160C40.a[D_L01_001F3FA0.idx].size != 0 && D_00142CA0[5] == 0) || (D_00160C40.b[D_L01_001F3FA0.idx].size != 0 && D_00142CA0[5] != 0)) {
        D_L01_001F3FA0.loaded = 1;
        map_bytes = (D_00142CA0[5] != 0 ? D_00160C40.b[D_L01_001F3FA0.idx].size : D_00160C40.a[D_L01_001F3FA0.idx].size) << 7;
        unpacked = D_L01_001EA950[0];
        load_buffer = (s32 *)((u8 *)unpacked + 0x9A800);
        if (D_00142CA0[5] != 0) {
            func_003A26F0(load_buffer, D_00160C40.b[D_L01_001F3FA0.idx].off + D_00160C40.base, D_00160C40.b[D_L01_001F3FA0.idx].size);
            D_L01_001F3FA0.w1052 = 1;
        } else {
            func_003A26F0(load_buffer, D_00160C40.a[D_L01_001F3FA0.idx].off + D_00160C40.base, D_00160C40.a[D_L01_001F3FA0.idx].size);
            D_L01_001F3FA0.w1052 = 0;
        }
        D_L01_001F3FA0.w1048 = func_003A8678(load_buffer, map_bytes, 16640, D_L01_001D7120);
        source_file = D_L01_001D7138;
        D_L01_001F3FA0.w1056 = map_bytes;
        func_003A0760(load_buffer, unpacked);
        size = unpacked[1] - unpacked[0];
        D_L01_001F3FA0.w0 = func_003932C0(size, 0, source_file, 876);
        func_0038CD28(D_L01_001F3FA0.w0, (u8 *)unpacked + unpacked[0], size);
        D_L01_001F3FA0.w0 += 8;
        D_L01_001F3FA0.w4 = D_L01_001F3FA0.w0;
        size2 = unpacked[2] - unpacked[1];
        D_L01_001F3FA0.span_table = func_003932C0(size2, 0, source_file, 893);
        func_0038CD28(D_L01_001F3FA0.span_table, (u8 *)unpacked + unpacked[1], size2);
        D_L01_001F3FA0.w8 = func_003932C0(4096, 0, source_file, 900);
        for (slot = 0; slot < 8; slot++) {
            D_L01_001F3FA0.e[slot].a = -1;
            D_L01_001F3FA0.e[slot].b = -1;
            D_L01_001F3FA0.e[slot].p = D_L01_001F3FA0.w8 + (slot << 9);
        }
        D_L01_001F3FA0.fog_mask = func_003932C0(0x8000, 0, D_L01_001D7138, 909);
        if (func_L01_0042DB28(D_L01_001F3FA0.idx)) {
            func_L01_00430A80(D_L01_001F3FA0.fog_mask, D_001A9318 + (D_L01_001F3FA0.idx << 11), D_L01_001F3FA0.span_table);
        } else {
            ((void (*)(s32, s32, s32))func_L01_0042FEB0)(D_L01_001F3FA0.fog_mask, D_L01_001F3FA0.w0, D_L01_001F3FA0.w4);
        }
        /* One bit per pixel of a 32x32 square, set outside a radius of 16: the part that
           exploring does not reveal. */
        radius_sq = 256.0f;
        center = 15.5f;
        for (py = 0; py < 32; py++) {
            dy = center - py;
            for (px = 0; px < 32; px++) {
                dx = center - px;
                if (radius_sq < dx * dx + dy * dy) {
                    D_L01_001F4330[px / 8 + py * 4] |= 1 << (px % 8);
                }
            }
        }
    } else {
        D_L01_001F3FA0.w0 = 0;
        D_L01_001F3FA0.w8 = 0;
        D_L01_001F3FA0.fog_mask = 0;
        D_L01_001F3FA0.w4 = 0;
        D_L01_001F3FA0.loaded = 0;
    }
}
/* localdecomp:end func_L01_0042DB70 */

/* localdecomp:start func_L01_0042DF90 */
extern G_42AD60 D_L01_001F3FA0;
extern T_42AD60 D_00160C40;
extern u8 D_00142CA0[];
extern s32 D_001D545C;
typedef struct {
    u8 pad0[0x24];
    s32 w24;
    u8 pad28[0x410 - 0x28];
    s32 idx;
    s32 w414;
    s32 w418;
    s32 w41C;
    s32 w420;
    u8 pad424[0x428 - 0x424];
    s32 w428;
    u8 pad42C[0x468 - 0x42C];
    s32 w468;
    s32 w46C;
    s32 w470;
    s32 w474;
    s32 w478;
    s32 w47C;
    s32 w480;
    s32 w484;
    s32 w488;
    s32 w48C;
    s32 w490;
    u8 pad494[0x498 - 0x494];
    s32 w498;
} G_42DF90;
extern void func_L01_00431808_0042DF90(void);
extern void func_L01_00438028(s32, s32);
extern s32 func_003A26F0(s32 *, s32, s32);
extern void func_003A2750(s32);
extern void func_L01_004B1160(s32, s32, s32, s32);
extern void func_L01_004B11E0(s32, s32, s32, s32, s32);
extern void func_003A5348(s32, s32, s32);

/* Carves the map's work buffers out of two allocation cursors, builds the level's map icons, and
   starts fetching the challenge-style map data if it is wanted and not loaded yet (reading it
   from disc, or copying it back from where it was stashed). */
void func_L01_0042DF90(s32 *cursor_a, s32 *cursor_b) {
    s32 map_bytes;
    s32 frame_target;

    func_L01_00431808_0042DF90();
    func_L01_00438028((*(G_42DF90 *)&D_L01_001F3FA0).idx, 1);
    (*(G_42DF90 *)&D_L01_001F3FA0).w428 = *cursor_a;
    *cursor_a += 0x9A800;
    (*(G_42DF90 *)&D_L01_001F3FA0).w468 = 0;
    (*(G_42DF90 *)&D_L01_001F3FA0).w46C = *cursor_a;
    *cursor_a += 0x48000;
    (*(G_42DF90 *)&D_L01_001F3FA0).w470 = *cursor_b;
    *cursor_b += 0x48000;
    (*(G_42DF90 *)&D_L01_001F3FA0).w474 = 0;
    (*(G_42DF90 *)&D_L01_001F3FA0).w478 = 0;
    (*(G_42DF90 *)&D_L01_001F3FA0).w47C = -1;
    (*(G_42DF90 *)&D_L01_001F3FA0).w480 = -1;
    (*(G_42DF90 *)&D_L01_001F3FA0).w484 = -1;
    (*(G_42DF90 *)&D_L01_001F3FA0).w488 = -1;
    (*(G_42DF90 *)&D_L01_001F3FA0).w48C = -1;
    (*(G_42DF90 *)&D_L01_001F3FA0).w490 = -1;
    if ((*(G_42DF90 *)&D_L01_001F3FA0).w418 != -1 && (*(G_42DF90 *)&D_L01_001F3FA0).w41C == 0 && D_00142CA0[5] != 0) {
        map_bytes = D_00160C40.b[(*(G_42DF90 *)&D_L01_001F3FA0).idx].size << 7;
        func_003A26F0((s32 *)(*(G_42DF90 *)&D_L01_001F3FA0).w46C, D_00160C40.b[(*(G_42DF90 *)&D_L01_001F3FA0).idx].off + D_00160C40.base, D_00160C40.b[(*(G_42DF90 *)&D_L01_001F3FA0).idx].size);
        func_003A2750(1);
        (*(G_42DF90 *)&D_L01_001F3FA0).w41C = 1;
        (*(G_42DF90 *)&D_L01_001F3FA0).w420 = map_bytes;
        (*(G_42DF90 *)&D_L01_001F3FA0).w498 = map_bytes;
        func_L01_004B1160((*(G_42DF90 *)&D_L01_001F3FA0).w46C, (*(G_42DF90 *)&D_L01_001F3FA0).w418, 0, map_bytes);
        (*(G_42DF90 *)&D_L01_001F3FA0).w414 = -2;
        (*(G_42DF90 *)&D_L01_001F3FA0).w24 = 1;
        (*(G_42DF90 *)&D_L01_001F3FA0).w480 = D_001D545C + 0x100;
    } else if ((*(G_42DF90 *)&D_L01_001F3FA0).w418 != -1) {
        (*(G_42DF90 *)&D_L01_001F3FA0).w498 = (*(G_42DF90 *)&D_L01_001F3FA0).w420;
        func_L01_004B11E0((*(G_42DF90 *)&D_L01_001F3FA0).w46C, (*(G_42DF90 *)&D_L01_001F3FA0).w418, 0, (*(G_42DF90 *)&D_L01_001F3FA0).w420, 0);
        frame_target = D_001D545C;
        if (D_00142CA0[5] != 0) {
            frame_target += 0x100;
        }
        (*(G_42DF90 *)&D_L01_001F3FA0).w480 = frame_target;
        (*(G_42DF90 *)&D_L01_001F3FA0).w24 = 1;
        (*(G_42DF90 *)&D_L01_001F3FA0).w414 = -2;
    } else {
        (*(G_42DF90 *)&D_L01_001F3FA0).w24 = 0;
    }
    func_003A5348(0x11, 0, 0);
}
/* localdecomp:end func_L01_0042DF90 */

/* localdecomp:start func_L01_0042E170 */
typedef struct {
    s32 a[5];
    s32 b[5];
} Slots_42B360;

extern Slots_42B360 D_L01_001F4408;

/* Returns the index of a map cache slot that has a buffer but no map in it, searching from the
   last slot when `from_end` is set, or -1. */
s32 func_L01_0042E170(s32 from_end)
{
    s32 *buffers = D_L01_001F4408.a;
    s32 *map_ids = D_L01_001F4408.b;
    s32 n;
    s32 slot;

    for (n = 0; n < 5; n++) {
        slot = from_end ? 4 - n : n;
        if (buffers[slot] != 0 && map_ids[slot] == -1) {
            return slot;
        }
    }
    return -1;
}
/* localdecomp:end func_L01_0042E170 */

/* localdecomp:start func_L01_0042E1D8 */
extern G_42AD60 D_L01_001F3FA0;
typedef struct {
    u8 pad[1128];
    s32 b[5];
    s32 a[5];
} S42B3C8;

extern s32 func_L01_0042E170(s32);
extern void func_L01_0042E278(s32, s32);

/* Picks the map cache slot to load into. If a free slot other than 0 exists (or none at all)
   that result is returned; otherwise the contents of the first other slot not holding a
   0x1000-flagged id are moved into slot 0 and the vacated slot is returned. */
s32 func_L01_0042E1D8(void) {
    s32 slot = func_L01_0042E170(1);

    if (slot != 0) {
        return slot;
    }
    for (slot = 1; slot < 5; slot++) {
        if (!((*(S42B3C8 *)&D_L01_001F3FA0).a[slot] & 0x1000) && (*(S42B3C8 *)&D_L01_001F3FA0).b[slot] != 0) {
            break;
        }
    }
    func_L01_0042E278(0, slot);
    return slot;
}
/* localdecomp:end func_L01_0042E1D8 */

/* localdecomp:start func_L01_0042E278 */
extern G_42AD60 D_L01_001F3FA0;
extern void func_0038CD28(s32, void *, s32);
typedef struct {
    u8 pad[1128];
    s32 a[5];
    s32 b[6];
    s32 c[1];
} S_42B468;


/* Moves the map held in cache slot j into slot i: copies its data (length in quadwords), its id
   and its size, and marks slot j empty. */
void func_L01_0042E278(s32 dst_slot, s32 src_slot) {
    ((void (*)(s32, s32, s32))func_0038CD28)((*(S_42B468 *)&D_L01_001F3FA0).a[dst_slot], (*(S_42B468 *)&D_L01_001F3FA0).a[src_slot], (*(S_42B468 *)&D_L01_001F3FA0).c[src_slot] << 4);
    (*(S_42B468 *)&D_L01_001F3FA0).b[dst_slot] = (*(S_42B468 *)&D_L01_001F3FA0).b[src_slot];
    (*(S_42B468 *)&D_L01_001F3FA0).c[dst_slot] = (*(S_42B468 *)&D_L01_001F3FA0).c[src_slot];
    (*(S_42B468 *)&D_L01_001F3FA0).b[src_slot] = -1;
}
/* localdecomp:end func_L01_0042E278 */

/* localdecomp:start func_L01_0042E318 */
extern G_42AD60 D_L01_001F3FA0;
typedef struct {
    char pad[1128];
    int active[5];
    int id[5];
} Unk1F4020;


/* Returns the map cache slot holding map `id`, or -1. */
int func_L01_0042E318(int id)
{
    int slot;

    for (slot = 0; slot < 5; slot++) {
        if ((*(Unk1F4020 *)&D_L01_001F3FA0).active[slot] != 0 && (*(Unk1F4020 *)&D_L01_001F3FA0).id[slot] == id) {
            return slot;
        }
    }
    return -1;
}
/* localdecomp:end func_L01_0042E318 */

/* localdecomp:start func_L01_0042E360 */
/* Returns whether map `map_id` has any data on disc: bit 0x100 of the id selects which of the
   two per-level tables is checked, the low byte is the level. */
int func_L01_0042E360(int map_id) {
    if ((map_id & 0x100) == 0) {
        T_42AD60 *toc;
        P_42AD60 *entries;

        map_id &= 0xFF;
        toc = &D_00160C40;
        entries = toc->b;
        map_id *= sizeof(P_42AD60);
        return ((P_42AD60 *)((u8 *)entries + map_id))->size > 0;
    } else {
        T_42AD60 *toc;
        P_42AD60 *entries;

        map_id &= 0xFF;
        toc = &D_00160C40;
        entries = toc->a;
        map_id *= sizeof(P_42AD60);
        return ((P_42AD60 *)((u8 *)entries + map_id))->size > 0;
    }
}
/* localdecomp:end func_L01_0042E360 */

/* localdecomp:start func_L01_0042E3A8 */
extern G_42AD60 D_L01_001F3FA0;
extern s32 *D_L01_001D8D50;
extern u8 D_00142CA0[];
extern int func_L01_0042E318(int id);
extern int func_L01_0042E360(int id);

/* Picks the next map worth caching: the current level's if it is not cached yet, otherwise the
   nearest level in map-list order (one after, one before, two after, ...) up to three away that
   has data and is not cached. Returns the map id, or -1. */
int func_L01_0042E3A8(void)
{
    int level;
    int variant;
    unsigned int map_id;
    int *entry_ptr;
    int order_index;
    unsigned int step;
    int not_cached;
    int limit;
    int one;
    int neighbor;
    int neighbor_level;

    variant = D_00142CA0[5] ? 0x100 : 0;
    map_id = (*(Unk1F3FA0_0042E3A8 *)&D_L01_001F3FA0).level + variant;
    if (func_L01_0042E318(map_id) == -1) {
        if (func_L01_0042E360(map_id) != 0)
            return map_id;
    }
    level = (*(Unk1F3FA0_0042E3A8 *)&D_L01_001F3FA0).level;
    order_index = 0;
    if (level < 0x3C) {
        entry_ptr = D_L01_001D8D50;
        while (*entry_ptr != level) {
            entry_ptr++;
            order_index++;
        }
    }
    step = 1;
    not_cached = -1;
    one = 1;
    limit = 4;
    do {
        neighbor = order_index + step;
        if (neighbor < 0) goto update;
        if (neighbor >= 0x3C) goto update;
        {
            neighbor_level = D_L01_001D8D50[neighbor];
            if (neighbor_level != 0) {
                map_id = neighbor_level + variant;
                if (func_L01_0042E318(map_id) == not_cached && func_L01_0042E360(map_id) != 0)
                    return map_id;
            }
        }
update:
        step = ((int)step > 0) ? -(int)step : (one - step);
    } while (step != limit);
    return -1;
}
/* localdecomp:end func_L01_0042E3A8 */

/* localdecomp:start func_L01_0042E500 */
extern s32 *D_L01_001D8D50;

/* Returns the position of `level` in the map list, or -1 if it has no place there (also for
   entry 1 when the current level is not 1, and for entry 0xB). */
s32 func_L01_0042E500(s32 level) {
    s32 position = -1;
    s32 i = 0;
    for (i = 0; i < 60; i++) {
        if (D_L01_001D8D50[i] == level) {
            position = i;
            break;
        }
    }
    if (D_L01_001D8D50[position] == 1) {
        if (D_001D545C != 1) {
            position = -1;
        }
    }
    return (D_L01_001D8D50[position] != 0xB) ? position : -1;
}
/* localdecomp:end func_L01_0042E500 */

/* localdecomp:start func_L01_0042E598 */
extern G_42AD60 D_L01_001F3FA0;
typedef struct {
    u8 pad0[0x410];
    s32 level;
    u8 pad414[0x468 - 0x414];
    s32 active[5];
    s32 id[5];
    s32 cur;
} S_0042E598;
extern s32 func_L01_0042E500(s32 p);

/* Chooses which map cache slot to reuse: an empty one if there is one, else the one whose level
   is furthest from the current level in map-list order (never the slot in use). Marks the slot
   empty and returns it. */
s32 func_L01_0042E598(void) {
    s32 best_distance = 0;
    s32 best_slot = -1;
    s32 i;
    s32 j;
    s32 current_position;
    s32 distance;

    if ((*(S_0042E598 *)&D_L01_001F3FA0).level == 0) {
        for (j = 4; j >= 0; j--) {
            if ((*(S_0042E598 *)&D_L01_001F3FA0).active[j] == 0) {
                continue;
            }
            if (j == (*(S_0042E598 *)&D_L01_001F3FA0).cur) {
                continue;
            }
            if ((*(S_0042E598 *)&D_L01_001F3FA0).id[j] == -1) {
                return j;
            }
        }
    }
    current_position = func_L01_0042E500((*(S_0042E598 *)&D_L01_001F3FA0).level);
    if (current_position == -1) {
        return 1;
    }
    for (i = 0; i < 5; i++) {
        if ((*(S_0042E598 *)&D_L01_001F3FA0).active[i] == 0) {
            continue;
        }
        if (i == (*(S_0042E598 *)&D_L01_001F3FA0).cur) {
            continue;
        }
        if ((*(S_0042E598 *)&D_L01_001F3FA0).id[i] == -1) {
            return i;
        }
        distance = abs_asm(func_L01_0042E500((*(S_0042E598 *)&D_L01_001F3FA0).id[i] & 0xFF) - current_position);
        if (best_distance < distance) {
            best_distance = distance;
            best_slot = i;
        }
    }
    if (best_slot == -1) {
        best_slot = 0;
    }
    (*(S_0042E598 *)&D_L01_001F3FA0).id[best_slot] = -1;
    return best_slot;
}
/* localdecomp:end func_L01_0042E598 */

LINKER_REMNANT("asm/levels", func_L01_0042E6F8);

/* localdecomp:start func_L01_0042E700 */
extern void (*D_002560D0[])(void);

/* from rac2-decomp's func_00295BE8, renamed */
void func_L01_0042E700(u8 *out,u8 *src_set,u8 *src_clear,u8 *mask_ptr) {
 s32 i=0;
 do {
  s32 next_i=i+1;
  u32 bit=1;
  u8 *next_mask=mask_ptr+1;
  s32 j=7;
  do {
   u8 byte;
   j--;
   if(*mask_ptr&bit) byte=*src_set; else byte=*src_clear;
   bit<<=1;
   *out=byte;
   src_set++;src_clear++;out++;
  } while(j>=0);
  i=next_i;
  mask_ptr=next_mask;
 } while(i<0x8000);
}
/* localdecomp:end func_L01_0042E700 */

/* localdecomp:start func_L01_0042E768 */
extern s32 func_L01_0042E788(void);
extern s32 D_L01_001F43B0[];
/* Sets the level the map screen shows and refreshes whether it has data. */
void func_L01_0042E768(s32 level) {
    D_L01_001F43B0[0] = level;
    ((void (*)(void))func_L01_0042E788)();
}
/* localdecomp:end func_L01_0042E768 */

/* localdecomp:start func_L01_0042E788 */
extern G_42AD60 D_L01_001F3FA0;
typedef struct {
    u8 pad0[36];
    s32 flag;
    u8 pad1[1000];
    s32 val;
} St0042B978;
extern s32 D_001D545C;
extern s32 func_L01_0042E360(s32);
/* Clamps the map's level to 59 and records whether there is a map to show for it (never for
   level 0 unless level 0 is being played). Returns that flag. */
s32 func_L01_0042E788(void) {
    if ((*(St0042B978 *)&D_L01_001F3FA0).val >= 60) {
        (*(St0042B978 *)&D_L01_001F3FA0).val = 59;
    }
    if (func_L01_0042E360((*(St0042B978 *)&D_L01_001F3FA0).val)) {
        (*(St0042B978 *)&D_L01_001F3FA0).flag = 1;
    } else {
        (*(St0042B978 *)&D_L01_001F3FA0).flag = 0;
    }
    if ((*(St0042B978 *)&D_L01_001F3FA0).val == 0 && D_001D545C != 0) {
        (*(St0042B978 *)&D_L01_001F3FA0).flag = 0;
    }
    return (*(St0042B978 *)&D_L01_001F3FA0).flag != 0;
}
/* localdecomp:end func_L01_0042E788 */

/* localdecomp:start func_L01_0042E818 */
extern G_42AD60 D_L01_001F3FA0;
typedef struct {
    u8 pad0[0x24];
    s32 w24;
    u8 pad28[0xB4 - 0x28];
    f32 scale[61];
    s32 x[61];
    s32 y[61];
    u8 pad390[0x414 - 0x390];
    s32 cur;
} S_0042E818;
extern u8 *D_001D52FC;
extern s32 D_L01_001D7140;
extern s32 D_L01_001D7144;
__asm__(".extern D_L01_001D7140, 4");
__asm__(".extern D_L01_001D7144, 4");
extern void func_L01_00431808_0042E818(void);
extern s32 func_L01_0042E788(void);
extern void func_003A5348(s32, s32, s32);

/* Per-frame input for the map screen: returns 1 (after a sound) when a close button is pressed;
   otherwise applies zoom (held between 0.65 and 1.0) and panning from the sticks, keeping the
   view inside the map. */
s32 func_L01_0042E818(void) {
    f32 pan_speed;
    s32 half_width;
    s32 half_height;
    s32 min_x;
    s32 min_y;
    s32 max_x;
    s32 max_y;

    func_L01_00431808_0042E818();
    func_L01_0042E788();
    if (*(s32 *)(D_001D52FC + 0x1C4) & 0x510) {
        func_003A5348(0x13, 0, 0);
        return 1;
    }
    if ((*(S_0042E818 *)&D_L01_001F3FA0).w24 == 0) {
        return 0;
    }
    if ((*(S_0042E818 *)&D_L01_001F3FA0).cur < 0) {
        return 0;
    }
    (*(S_0042E818 *)&D_L01_001F3FA0).scale[(*(S_0042E818 *)&D_L01_001F3FA0).cur] *= 1.0f - *(f32 *)(D_001D52FC + 0x144) * 0.02f;
    if (1.0f < (*(S_0042E818 *)&D_L01_001F3FA0).scale[(*(S_0042E818 *)&D_L01_001F3FA0).cur]) {
        (*(S_0042E818 *)&D_L01_001F3FA0).scale[(*(S_0042E818 *)&D_L01_001F3FA0).cur] = 1.0f;
    }
    if ((*(S_0042E818 *)&D_L01_001F3FA0).scale[(*(S_0042E818 *)&D_L01_001F3FA0).cur] < 0.65f) {
        (*(S_0042E818 *)&D_L01_001F3FA0).scale[(*(S_0042E818 *)&D_L01_001F3FA0).cur] = 0.65f;
    }
    pan_speed = 3000000.0f / (*(S_0042E818 *)&D_L01_001F3FA0).scale[(*(S_0042E818 *)&D_L01_001F3FA0).cur];
    half_width = 0x1000 - (D_L01_001D7140 << 4);
    half_height = 0xD00 - (D_L01_001D7144 << 4);
    (*(S_0042E818 *)&D_L01_001F3FA0).x[(*(S_0042E818 *)&D_L01_001F3FA0).cur] += (s32)(*(f32 *)(D_001D52FC + 0x148) * pan_speed);
    (*(S_0042E818 *)&D_L01_001F3FA0).y[(*(S_0042E818 *)&D_L01_001F3FA0).cur] += (s32)(*(f32 *)(D_001D52FC + 0x14C) * pan_speed);
    min_x = (s32)((f32)half_width / (*(S_0042E818 *)&D_L01_001F3FA0).scale[(*(S_0042E818 *)&D_L01_001F3FA0).cur]) << 15;
    min_y = (s32)((f32)half_height / (*(S_0042E818 *)&D_L01_001F3FA0).scale[(*(S_0042E818 *)&D_L01_001F3FA0).cur]) << 15;
    max_x = 0x10000000 - min_x;
    max_y = 0x10000000 - min_y;
    if ((*(S_0042E818 *)&D_L01_001F3FA0).x[(*(S_0042E818 *)&D_L01_001F3FA0).cur] < min_x) {
        (*(S_0042E818 *)&D_L01_001F3FA0).x[(*(S_0042E818 *)&D_L01_001F3FA0).cur] = min_x;
    }
    if (max_x < (*(S_0042E818 *)&D_L01_001F3FA0).x[(*(S_0042E818 *)&D_L01_001F3FA0).cur]) {
        (*(S_0042E818 *)&D_L01_001F3FA0).x[(*(S_0042E818 *)&D_L01_001F3FA0).cur] = max_x;
    }
    if ((*(S_0042E818 *)&D_L01_001F3FA0).y[(*(S_0042E818 *)&D_L01_001F3FA0).cur] < min_y) {
        (*(S_0042E818 *)&D_L01_001F3FA0).y[(*(S_0042E818 *)&D_L01_001F3FA0).cur] = min_y;
    }
    if (max_y < (*(S_0042E818 *)&D_L01_001F3FA0).y[(*(S_0042E818 *)&D_L01_001F3FA0).cur]) {
        (*(S_0042E818 *)&D_L01_001F3FA0).y[(*(S_0042E818 *)&D_L01_001F3FA0).cur] = max_y;
    }
    return 0;
}
/* localdecomp:end func_L01_0042E818 */

/* localdecomp:start func_L01_0042EA78 */
extern f32 D_L01_001D7148;
extern f32 D_L01_001D714C;
extern s32 D_L01_001D7150;
__asm__(".extern D_L01_001D7148, 4");
__asm__(".extern D_L01_001D714C, 4");
__asm__(".extern D_L01_001D7150, 4");
extern f32 func_L01_004451A8(f32 f12);
extern s32 func_0038DBD8(s32, s32, f32);

/* Advances the map's pulse value back and forth between 0 and 1 and derives the pulsing marker
   color from it. */
void func_L01_0042EA78(void) {
    f32 direction;

    D_L01_001D7148 += D_L01_001D714C * 0.0249999985f;
    direction = D_L01_001D714C;
    if (D_L01_001D7148 < 0.0f || 1.0f < D_L01_001D7148) {
        direction = -direction;
    }
    D_L01_001D714C = direction;
    D_L01_001D7150 = func_0038DBD8(0x20, 0x2020FF, func_L01_004451A8(D_L01_001D7148));
}
/* localdecomp:end func_L01_0042EA78 */

/* localdecomp:start func_L01_0042EB08 */
typedef struct {
    s32 id;
    s32 color;
} E_0042EB08;
extern E_0042EB08 D_L01_001D7158[1];
__asm__(".extern D_L01_001D7158, 8");
extern f32 D_L01_001D7148;
extern s32 D_L01_001D7150;
extern f32 func_L01_004451A8(f32 f12);
extern s32 func_0038DBD8(s32, s32, f32);

/* Returns the tint for a map icon. For sprite class 0xE99A the tint depends on `frame`: 5-8 come
   from a small table, 1 and 3 pulse, 0 is red; everything else is neutral gray. */
s32 func_L01_0042EB08(s32 sprite, s32 frame) {
    s32 color = 0x7F7F7F;
    s32 i;

    if (sprite == 0xE99A) {
        if ((u32)(frame - 5) < 4) {
            for (i = 0; D_L01_001D7158[i].id != -1; i++) {
                if (D_L01_001D7158[i].id == frame) {
                    break;
                }
            }
            if (D_L01_001D7158[i].id != -1) {
                color = D_L01_001D7158[i].color;
            }
        } else if (frame == 1) {
            color = D_L01_001D7150;
        } else if (frame == 3) {
            color = func_0038DBD8(0x20, 0xE0FFE0, func_L01_004451A8(D_L01_001D7148));
        } else if (frame == 0) {
            color = 0x2020E0;
        }
    }
    return color;
}
/* localdecomp:end func_L01_0042EB08 */

/* localdecomp:start func_L01_0042EBF0 */
typedef struct {
    u8 pad0[4];
    u16 flags;
    u16 id;
    s16 sub;
    u8 padA[4];
    u16 w;
    s16 h;
    s16 ox;
    s16 oy;
    u8 pad16[2];
    f32 fx;
    f32 fy;
    f32 ang;
    s32 on;
} E_0042EBF0;

typedef struct {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
} T_0042EBF0;

typedef struct {
    u8 pad0[8];
    s32 w8;
    u8 padC[0x18 - 0xC];
    s32 w18;
    u8 pad1C[4];
    E_0042EBF0 *list;
    s32 w24;
    u8 pad28[4];
    s32 w2C;
    T_0042EBF0 e[8];
    u8 padB0[4];
    f32 scale[61];
    s32 a[61];
    s32 b[61];
    u8 pad390[0x410 - 0x390];
    s32 level;
    s32 cur;
    u8 pad418[0x42C - 0x418];
    s32 w42C;
} G_0042EBF0;

typedef struct {
    s32 x0;
    s32 y0;
    s32 x1;
    s32 y1;
} R_0042EBF0;

typedef struct {
    s16 h0;
    s16 h2;
} I_0042EBF0;

typedef struct {
    u8 pad0[6];
    u8 b6;
    u8 b7;
} X_0042EBF0;

typedef struct {
    f32 v[4];
} Q_0042EBF0;

typedef struct {
    s16 y0;
    s16 y1;
    s16 x0;
    s16 x1;
    s16 cx;
    s16 ty;
    s16 padC[2];
    s16 c;
    s16 d;
    s16 pad14[4];
} L_0042EBF0;

extern G_0042EBF0 D_L01_001F3FA0_0042EBF0;

extern u8 D_L01_001D7190;
extern f32 D_L01_001D7194;
extern s32 D_L01_001D7198;
extern s32 D_L01_001D719C;
extern s32 D_L01_001D71A0;
extern s32 D_L01_001D71A4;
extern s32 D_L01_001D71A8;
extern s32 D_L01_001D71AC;
extern s32 D_L01_001D71B0;
extern s32 D_L01_001D71B4;
extern u8 D_L01_001D71B8;
extern u8 D_L01_001D71B9;
extern s32 D_L01_001D71BC;
extern f32 D_L01_001D71C0;
extern f32 D_L01_001D71C4;
extern Q_0042EBF0 D_L01_001D71C8;
__asm__(".extern D_L01_001D7190, 1");
__asm__(".extern D_L01_001D7194, 4");
__asm__(".extern D_L01_001D7198, 4");
__asm__(".extern D_L01_001D719C, 4");
__asm__(".extern D_L01_001D71A0, 4");
__asm__(".extern D_L01_001D71A4, 4");
__asm__(".extern D_L01_001D71A8, 4");
__asm__(".extern D_L01_001D71B8, 1");
__asm__(".extern D_L01_001D71B9, 1");
__asm__(".extern D_L01_001D71BC, 4");
__asm__(".extern D_L01_001D71C0, 4");
__asm__(".extern D_L01_001D71C4, 4");
extern s32 D_L01_001E1068;
extern s32 D_L01_001E11A0_0042EBF0;
extern f32 D_L01_001E11A4;
extern I_0042EBF0 *D_L01_001DFD20;
extern X_0042EBF0 *D_L01_001DFD24;
extern f32 D_L01_001F4054[];
extern s32 D_001D4BC0;
extern s32 D_001D4BC4;
extern s32 D_001D4BD0;
extern s32 D_001D4BD4;
extern u8 D_001A4BE0[];

extern void func_003A9440(s32, unsigned long);
extern void func_003A9500(s32, s32, s32, s32);
extern s32 func_00396968(s32, s32);
extern unsigned long func_00396A38(s32);
extern void func_L01_00421738(s32, s32, s32, s32, long, s32);
extern void func_00397638(f32, f32, f32, f32, f32, s32, s32, unsigned long);
extern void func_L01_004208E0(s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_00431150(s32, u8 *);
extern s32 func_0011A264(void *, s32, s32);
extern void func_00391130(void *, unsigned long, char *, s32);
extern f32 func_0038DAB8(f32, f32);
extern s32 func_L01_0042FE48(f32 *x, f32 *y);
extern void func_L01_004316B0(f32 x, f32 y, f32 *u, f32 *v, s32 level, s32 m);
extern void func_L01_00420E80(f32, f32, f32, f32, f32, s32, s32, unsigned long, s32, void *);
extern void func_L01_00431810(f32, f32, f32, f32, f32);
extern void func_L01_00431B58(f32, f32, f32, f32, f32);

/* Draws the map screen: the zoomed and panned map with its fog, the level's icons (pushed apart
   where they overlap) with their labels, the hero's arrow and the extra markers. `set_scissor`
   first limits drawing to the map window. */
void func_L01_0042EBF0(s32 set_scissor) {
    s32 left, top, right, bottom;
    s32 ia, pan_x, pan_y, tile_size, map_size;
    s32 q1, q2, q3, q4;
    s32 bg_u, bg_v;
    s32 bg_left, bg_top, bg_right, bg_bottom;
    s32 xx, yy;
    s32 id;
    long lo, clut, t0;
    unsigned long tex;
    f32 zoom, k;
    f32 icon_scale;
    s32 i, ii, j, slot, m;
    u8 *p;
    R_0042EBF0 *icon_rects;

    if (D_L01_001D7190 != 0) return;
    if (D_L01_001F3FA0_0042EBF0.w24 == 0) return;
    if (D_L01_001F3FA0_0042EBF0.cur >= 61) return;
    if (D_L01_001F3FA0_0042EBF0.cur < 0) return;

    zoom = D_L01_001F3FA0_0042EBF0.scale[D_L01_001F3FA0_0042EBF0.cur];
    k = D_L01_001D7194;
    ia = k * 0.65f + (1.0f - zoom) * k;
    pan_x = zoom * (f32)(D_L01_001F3FA0_0042EBF0.a[D_L01_001F3FA0_0042EBF0.cur] >> 15);
    tile_size = zoom * 512.0f;
    map_size = zoom * 8192.0f;
    pan_y = zoom * (f32)((D_L01_001F3FA0_0042EBF0.b[D_L01_001F3FA0_0042EBF0.cur] >> 15) - ia);
    left = 0x1000;
    top = 0x800;
    left -= pan_x;
    right = left + map_size;
    top -= pan_y;
    bottom = top + map_size;
    q1 = (left + tile_size - 1) / tile_size;
    q2 = (0x2000 - right + tile_size - 1) / tile_size;
    bg_u = (q1 + q2) * 512 + 0x2000;
    q3 = (top + tile_size - 1) / tile_size;
    q4 = (0x2000 - bottom + tile_size - 1) / tile_size;
    bg_v = (q3 + q4) * 512 + 0x2000;
    bg_left = left - tile_size * q1;
    bg_right = right + tile_size * q2;
    bg_top = top - tile_size * q3;
    bg_bottom = bottom + tile_size * q4;
    func_003A9440(8, 0);
    func_003A9440(0x47, 0);
    if (set_scissor) {
        { f32 z0 = 0.0f, z1 = 0.0f; xx = (s32)((f32)D_L01_001D719C * D_L01_001E11A4 + 0.5f + (D_L01_001E11A0_0042EBF0 == 1 ? z0 : z1)); }
        { f32 z0 = 0.0f, z1 = 0.0f; yy = (s32)((f32)D_L01_001D71A4 * D_L01_001E11A4 + 0.5f + (D_L01_001E11A0_0042EBF0 == 1 ? z0 : z1)); }
        func_003A9500(D_L01_001D7198, D_L01_001D71A0, xx, yy);
    }
    tex = func_00396A38(func_00396968(0xE999, D_L01_001F3FA0_0042EBF0.cur));
    if (D_L01_001D71B8 != 0) {
        *(s32 *)(D_L01_001E1068 + 0) = 0x10000005;
        *(s32 *)(D_L01_001E1068 + 4) = 0;
        *(s32 *)(D_L01_001E1068 + 8) = 0;
        *(s32 *)(D_L01_001E1068 + 0xC) = 0x50000005;
        D_L01_001E1068 += 0x10;
        p = (u8 *)D_L01_001E1068;
        *(long *)(p + 0) = 0x7400000000008001UL;
        *(long *)(p + 8) = 0x5353106;
        *(long *)(p + 0x10) = tex;
        *(long *)(p + 0x18) = 342;
        *(long *)(p + 0x20) = D_L01_001D71A8 | ((long)D_L01_001D71AC << 8) | ((long)D_L01_001D71B0 << 16) | ((long)D_L01_001D71B4 << 24);
        *(long *)(p + 0x28) = 0;
        *(long *)(p + 0x30) = (bg_left + D_001D4BD0 - 8) | ((long)(bg_top + D_001D4BD4 - 8) << 16) | ((long)D_L01_001F3FA0_0042EBF0.w18 << 32);
        *(long *)(p + 0x38) = bg_u | ((long)bg_v << 16);
        *(long *)(p + 0x40) = (bg_right + D_001D4BD0 - 8) | ((long)(bg_bottom + D_001D4BD4 - 8) << 16) | ((long)D_L01_001F3FA0_0042EBF0.w18 << 32);
        *(long *)(p + 0x48) = 0;
        D_L01_001E1068 = D_L01_001E1068 + 0x50;
    }
    func_003A9440(8, 5);
    func_003A9440(0x47, 0x60B);
    *(s32 *)(D_L01_001E1068 + 0) = 0x10000005;
    *(s32 *)(D_L01_001E1068 + 4) = 0;
    *(s32 *)(D_L01_001E1068 + 8) = 0;
    *(s32 *)(D_L01_001E1068 + 0xC) = 0x50000005;
    lo = (D_L01_001F3FA0_0042EBF0.w42C >> 8) | 0x25320000;
    clut = ((long)(s32)((tex >> 37) & 0x3FFF) << 37) | 0x640000000UL;
    t0 = lo | clut | 0x8000000000000000UL;
    D_L01_001E1068 += 0x10;
    p = (u8 *)D_L01_001E1068;
    *(long *)(p + 0) = 0x7400000000008001UL;
    *(long *)(p + 8) = 0x5353106;
    *(long *)(p + 0x10) = t0;
    *(long *)(p + 0x18) = 342;
    *(long *)(p + 0x20) = D_L01_001D71A8 | ((long)D_L01_001D71AC << 8) | ((long)D_L01_001D71B0 << 16) | ((long)D_L01_001D71B4 << 24);
    *(long *)(p + 0x28) = 0;
    *(long *)(p + 0x30) = (left + D_001D4BD0 - 8) | ((long)(top + D_001D4BD4 - 8) << 16) | ((long)D_L01_001F3FA0_0042EBF0.w18 << 32);
    *(long *)(p + 0x38) = 0x20002000;
    *(long *)(p + 0x40) = (right + D_001D4BD0 - 8) | ((long)(bottom + D_001D4BD4 - 8) << 16) | ((long)D_L01_001F3FA0_0042EBF0.w18 << 32);
    *(long *)(p + 0x48) = 0;
    D_L01_001E1068 = D_L01_001E1068 + 0x50;
    func_003A9440(0x47, 0x360B);

    if (D_L01_001F3FA0_0042EBF0.w2C != 0 && D_L01_001F3FA0_0042EBF0.w8 != 0) {
        s32 dx = right - left;
        s32 dy = bottom - top;
        for (slot = 0; slot < 8; slot++) {
            s32 c = D_L01_001F3FA0_0042EBF0.e[slot].a;
            if (c >= 0) {
                s32 col = c % 16;
                s32 row = c / 16;
                func_L01_00421738(left + col * dx / 16, top + row * dy / 16,
                                  left + (col + 1) * dx / 16, top + (row + 1) * dy / 16, 0x20000000, 1);
            }
        }
    }
    func_L01_0042EA78();
    if (D_L01_001F3FA0_0042EBF0.list != 0) {
        /* First pass: each visible icon's rectangle, built in scratchpad. Flags: 1 hidden, 2 not
           pushed apart, 4 end of list, 0x10 labeled, 0x40 dark backing, 0x80 half as big again,
           0x100 rotated, 0x200 scales with the zoom. */
        icon_rects = (R_0042EBF0 *)0x70000000;
        icon_scale = (D_L01_001F3FA0_0042EBF0.scale[D_L01_001F3FA0_0042EBF0.cur] + D_L01_001F3FA0_0042EBF0.scale[D_L01_001F3FA0_0042EBF0.cur] + 5.0f) / 13.0f;
        for (i = 0; !(D_L01_001F3FA0_0042EBF0.list[i].flags & 4); i++) {
            f32 mul;
            f32 fw, fh, bx0, by0, px, py, sel, ss;
            X_0042EBF0 *t;
            s32 n;
            if (D_L01_001F3FA0_0042EBF0.list[i].on == 0) continue;
            n = D_L01_001F3FA0_0042EBF0.list[i].id;
            if (n == 0) continue;
            if (D_L01_001F3FA0_0042EBF0.list[i].flags & 1) continue;
            mul = 1.0f;
            if (D_L01_001F3FA0_0042EBF0.list[i].flags & 0x80) mul = 1.5f;
            id = func_00396968(n, D_L01_001F3FA0_0042EBF0.list[i].sub);
            t = &D_L01_001DFD24[D_L01_001DFD20[id].h2];
            bx0 = left;
            by0 = top;
            fw = right - left;
            fh = bottom - top;
            px = bx0 + D_L01_001F3FA0_0042EBF0.list[i].fx * fw;
            py = by0 + D_L01_001F3FA0_0042EBF0.list[i].fy * fh;
            if (D_L01_001D71B9 != 0 && i == D_L01_001D71BC) {
                px = bx0 + D_L01_001D71C0 * fw;
                py = by0 + D_L01_001D71C4 * fh;
            }
            sel = icon_scale;
            if (D_L01_001F3FA0_0042EBF0.list[i].flags & 0x200) sel = D_L01_001F3FA0_0042EBF0.scale[D_L01_001F3FA0_0042EBF0.cur];
            ss = mul * sel;
            icon_rects[i].x0 = px - ss * (f32)(1 << (t->b6 + 3));
            icon_rects[i].x1 = (f32)icon_rects[i].x0 + ss * (f32)(1 << (t->b6 + 4));
            icon_rects[i].y0 = py - ss * (f32)(1 << (t->b7 + 3));
            icon_rects[i].y1 = (f32)icon_rects[i].y0 + ss * (f32)(1 << (t->b7 + 4));
        }
        /* Separate overlapping icons along the axis of least overlap, moving each by half. */
        for (ii = 0; !(D_L01_001F3FA0_0042EBF0.list[ii + 1].flags & 4); ii++) {
            if (D_L01_001F3FA0_0042EBF0.list[ii].on == 0 || D_L01_001F3FA0_0042EBF0.list[ii].id == 0 || (D_L01_001F3FA0_0042EBF0.list[ii].flags & 3)) continue;
            for (j = ii + 1; !(D_L01_001F3FA0_0042EBF0.list[j].flags & 4); j++) {
                s32 overlap_left, overlap_right, overlap_up, overlap_down;
                s32 shift_a_x, shift_a_y, shift_b_x, shift_b_y;
                if ((overlap_left = icon_rects[j].x1 - icon_rects[ii].x0) <= 0) continue;
                if ((overlap_right = icon_rects[ii].x1 - icon_rects[j].x0) <= 0) continue;
                if ((overlap_up = icon_rects[j].y1 - icon_rects[ii].y0) <= 0) continue;
                if ((overlap_down = icon_rects[ii].y1 - icon_rects[j].y0) <= 0) continue;
                if (D_L01_001F3FA0_0042EBF0.list[j].on == 0 || D_L01_001F3FA0_0042EBF0.list[j].id == 0 || (D_L01_001F3FA0_0042EBF0.list[j].flags & 3)) continue;
                shift_a_x = 0;
                shift_a_y = 0;
                shift_b_x = 0;
                shift_b_y = 0;
                if (overlap_left <= overlap_right && overlap_left <= overlap_up && overlap_left <= overlap_down) {
                    shift_a_x = overlap_left >> 1;
                    shift_b_x = shift_a_x - overlap_left;
                } else if (overlap_right <= overlap_up && overlap_right <= overlap_down) {
                    shift_b_x = overlap_right >> 1;
                    shift_a_x = shift_b_x - overlap_right;
                } else if (overlap_up <= overlap_down) {
                    shift_a_y = overlap_up >> 1;
                    shift_b_y = shift_a_y - overlap_up;
                } else {
                    shift_b_y = overlap_down >> 1;
                    shift_a_y = shift_b_y - overlap_down;
                }
                icon_rects[ii].x0 += shift_a_x;
                icon_rects[ii].x1 += shift_a_x;
                icon_rects[ii].y0 += shift_a_y;
                icon_rects[ii].y1 += shift_a_y;
                icon_rects[j].x0 += shift_b_x;
                icon_rects[j].x1 += shift_b_x;
                icon_rects[j].y0 += shift_b_y;
                icon_rects[j].y1 += shift_b_y;
            }
        }
        for (m = 0; !(D_L01_001F3FA0_0042EBF0.list[m].flags & 4); m++) {
            u16 fl;
            s32 n6, sub;
            f32 ss;
            if (D_L01_001F3FA0_0042EBF0.list[m].on == 0) continue;
            fl = D_L01_001F3FA0_0042EBF0.list[m].flags;
            if (fl & 1) continue;
            n6 = D_L01_001F3FA0_0042EBF0.list[m].id;
            sub = D_L01_001F3FA0_0042EBF0.list[m].sub;
            if (n6 == 0) continue;
            if (fl & 0x40) {
                func_L01_00421738(icon_rects[m].x0 - 0x20, icon_rects[m].y0 - 0x20, icon_rects[m].x1 + 0x20, icon_rects[m].y1 + 0x20, 0x80000000, 1);
            }
            if (D_L01_001F3FA0_0042EBF0.list[m].flags & 0x200) ss = D_L01_001F4054[D_L01_001F3FA0_0042EBF0.cur];
            else ss = icon_scale;
            if (D_L01_001F3FA0_0042EBF0.list[m].flags & 0x100) {
                f32 arrow_size = ss * 256.0f;
                f32 cx = (f32)(icon_rects[m].x0 + icon_rects[m].x1) * 0.5f;
                f32 cy = (f32)(icon_rects[m].y0 + icon_rects[m].y1) * 0.5f;
                f32 heading = D_L01_001F3FA0_0042EBF0.list[m].ang;
                func_00397638(cx, cy, arrow_size, arrow_size, heading, 0x20, 0x20, func_00396A38(func_00396968(n6, sub)));
            } else {
                s32 col = func_L01_0042EB08(D_L01_001F3FA0_0042EBF0.list[m].id, D_L01_001F3FA0_0042EBF0.list[m].sub);
                func_L01_004208E0(func_00396968(n6, sub), icon_rects[m].x0 + 0x10, icon_rects[m].y0 + 0x10, icon_rects[m].x1 - icon_rects[m].x0 + 0x10, icon_rects[m].y1 - icon_rects[m].y0 + 0x10, 0x80, 0);
                func_L01_004208E0(func_00396968(n6, sub), icon_rects[m].x0, icon_rects[m].y0, icon_rects[m].x1 - icon_rects[m].x0, icon_rects[m].y1 - icon_rects[m].y0, 0x80, col);
            }
            if (D_L01_001F3FA0_0042EBF0.list[m].flags & 0x10) {
                s32 label_w, label_h, label_dx, label_dy, label_x, label_y, label_right;
                char text[0x50];
                L_0042EBF0 label;
                label_w = (s16)D_L01_001F3FA0_0042EBF0.list[m].w;
                label_h = D_L01_001F3FA0_0042EBF0.list[m].h;
                label_dx = D_L01_001F3FA0_0042EBF0.list[m].ox;
                label_dy = D_L01_001F3FA0_0042EBF0.list[m].oy;
                if (label_dx == 0) {
                    label_x = ((icon_rects[m].x0 + icon_rects[m].x1) >> 5) - label_w / 2;
                } else if (label_dx > 0) {
                    label_x = (icon_rects[m].x1 >> 4) - label_w / 2 + label_dx;
                } else {
                    label_x = (icon_rects[m].x0 >> 4) - label_w / 2 + label_dx;
                }
                if (label_dy == 0) {
                    label_y = ((icon_rects[m].y0 + icon_rects[m].y1) >> 5) - label_h / 2;
                } else if (label_dy > 0) {
                    label_y = (icon_rects[m].y1 >> 4) - label_h / 2 + label_dy;
                } else {
                    label_y = (icon_rects[m].y0 >> 4) - label_h / 2 + label_dy;
                }
                label_right = label_x + label_w;
                func_L01_00421738(label_x, label_y, label_right, label_y + label_h * 2, 0x40000000, 0);
                func_L01_00431150(m, (u8 *)text);
                func_0011A264(&label, 0, sizeof(label));
                label.y0 = label_y;
                label.y1 = label_y + label_h;
                label.x0 = label_x;
                label.x1 = label_right;
                label.cx = label_x + label_w / 2;
                label.ty = label_y + 4;
                label.c = 0xF;
                label.d = 0x11;
                func_00391130(&label, 0x80FFA888, text, -1);
            }
        }
    }
    if (D_001D545C == D_L01_001F3FA0_0042EBF0.cur) {
        s32 arrow_sprite, c;
        f32 heading, arrow_size, arrow_angle;
        f32 arrow_pos[2];
        s32 arrow_colors[4];
        Q_0042EBF0 uv;
        u8 *hero;
        s32 st;
        arrow_sprite = func_00396968(0xE99A, 3);
        icon_scale = (D_L01_001F3FA0_0042EBF0.scale[D_L01_001F3FA0_0042EBF0.cur] * 4.0f + 10.0f) * 0.75f / 13.0f;
        hero = D_001A4BE0;
        heading = *(f32 *)(hero + 0x98);
        st = *(s32 *)(hero + 0x25CC) == 0xF;
        if (st) heading = func_0038DAB8(heading, 1.5707964f);
        if (D_001D545C == 0xC) heading = func_0038DAB8(heading, 3.1415927f);
        if (!((s32 (*)(f32, f32, f32 *, f32 *, s32))func_L01_0042FE48)(*(f32 *)(hero + 0x80), *(f32 *)(hero + 0x84), &arrow_pos[0], &arrow_pos[1], D_001D545C)) {
            func_L01_004316B0(*(f32 *)(hero + 0x80), *(f32 *)(hero + 0x84), &arrow_pos[0], &arrow_pos[1], D_001D545C, -1);
        }
        arrow_pos[0] = (f32)left + arrow_pos[0] * (f32)(right - left);
        arrow_pos[1] = (f32)top + arrow_pos[1] * (f32)(bottom - top);
        c = func_L01_0042EB08(0xE99A, 3) | 0x80000000;
        arrow_colors[0] = c;
        arrow_colors[1] = c;
        arrow_colors[2] = c;
        arrow_colors[3] = c;
        uv = D_L01_001D71C8;
        arrow_size = icon_scale * 256.0f;
        arrow_angle = heading - 1.5707964f;
        func_L01_00420E80(arrow_pos[0] + 32.0f, arrow_pos[1] + 32.0f, arrow_size, arrow_size, arrow_angle, 0x20, 0x20, func_00396A38(arrow_sprite), 0, &uv);
        func_L01_00420E80(arrow_pos[0], arrow_pos[1], arrow_size, arrow_size, arrow_angle, 0x20, 0x20, func_00396A38(arrow_sprite), 0, arrow_colors);
    }
    if (D_00142CA0[5] != 0 && D_L01_001F3FA0_0042EBF0.level == 0x1C) {
        func_L01_00431810(left, right, top, bottom, 2.5f);
    }
    if (D_001D545C == D_L01_001F3FA0_0042EBF0.cur) {
        func_L01_00431B58(left, right, top, bottom, 2.5f);
    }
    func_003A9500(0, D_001D4BC0 - 1, 0, D_001D4BC4 - 1);
}
/* localdecomp:end func_L01_0042EBF0 */

/* localdecomp:start func_L01_0042FE48 */
extern s32 D_001D545C;
extern s32 D_L01_001D7BE0;
extern f32 D_L01_001D71D8[2];
extern f32 D_L01_001D71E0[2];
__asm__(".extern D_L01_001D71D8, 4");
__asm__(".extern D_L01_001D71E0, 4");

/* In level 3, gives the hero's map position a fixed value while a challenge numbered 9 or lower
   is running (one spot for 9, another below it). Returns 1 if it set x and y, else 0. */
s32 func_L01_0042FE48(f32 *out_x, f32 *out_y) {
    s32 handled = 0;

    if (D_001D545C == 3) {
        if (D_L01_001D7BE0 == 9) {
            *out_x = D_L01_001D71D8[0];
            *out_y = D_L01_001D71D8[1];
            handled = 1;
        } else if ((u32)D_L01_001D7BE0 < 9) {
            handled = 1;
            *out_x = D_L01_001D71E0[0];
            *out_y = D_L01_001D71E0[1];
        }
    }
    return handled;
}
/* localdecomp:end func_L01_0042FE48 */

/* localdecomp:start func_L01_0042FEB0 */
extern void func_L01_00430000(u8 *, s32, s32, s32);

/* Builds the initial fog mask: decodes each of the 256 map tiles into scratchpad and sets the
   mask bit of every pixel where the map has something. */
void func_L01_0042FEB0(s32 *fog_mask, s32 tile_data, s32 tile_offsets) {
    s32 i;
    s32 j;
    s32 k;
    s32 *dst;
    s32 word;
    u8 pixel;
    u8 *tile;
    s32 tile_x;
    s32 tile_y;

    tile = (u8 *)0x70000000;
    for (i = 0; i < 256; i++) {
        func_L01_00430000((u8 *)0x70000000, i, tile_data, tile_offsets);
        tile_x = i % 16;
        tile_y = i / 16;
        dst = &fog_mask[tile_x + tile_y * 512];
        for (j = 0; j < 32; j++) {
            word = 0;
            for (k = 0; k < 32; k++) {
                pixel = tile[j * 16 + (k >> 1)];
                if (k & 1) {
                    pixel >>= 4;
                } else {
                    pixel &= 0xF;
                }
                if (pixel != 0) {
                    word |= 1 << k;
                }
                if ((k & 31) == 31) {
                    *dst++ = word;
                    word = 0;
                }
            }
            dst += 15;
        }
    }
}
/* localdecomp:end func_L01_0042FEB0 */

/* localdecomp:start func_L01_00430000 */
extern void (*D_002560D0[])(void);

/* Decodes map tile `tile` into `out`. The tile is a run-length stream of 4-bit pixels, 3 nibbles
   per record (color, run length; 0 means 256), packed two pixels to the byte. */
void func_L01_00430000(u8 *out,s32 tile,s32 data_addr,s32 offsets_addr) {
    u8 *base=(u8 *)data_addr;short *offsets=(short *)offsets_addr;
    s32 half_byte=0;
    u8 *start;
    short *table;
    s32 record_count,i;
    if (tile!=0) start=base+(offsets+tile)[-1];
    else start=base+0x200;
    table=(short *)(tile*2+(s32)offsets);
    record_count=((base+*table-start)*2)/3;
    for(i=0;i<record_count;i++) {
        s32 nibble_pos=i*2+i;
        u8 *p=start+(nibble_pos>>1);
        u8 color=p[0],run_byte=p[1],fill;
        s32 run;
        if ((nibble_pos&1)!=0) color>>=4;
        else {
            run_byte=(u8)((run_byte<<4)|(color>>4));
            color&=15;
        }
        run=256;
        if(run_byte!=0) run=run_byte;
        fill=(u8)(color|(color<<4));
        if(half_byte) {
            half_byte=0;run--;
            *out |= color<<4;
            out++;
        }
        if(run!=0) {
            do {*out++=fill;run-=2;} while(run>0);
            if(run!=0) {out--;half_byte=1;*out=color;}
        }
    }
}
/* localdecomp:end func_L01_00430000 */

/* localdecomp:start func_L01_00430110 */
extern u8 D_L01_001D71E8;
/* Sets the flag that, when nonzero, stops exploration from revealing the map. */
void func_L01_00430110(u8 disabled) { D_L01_001D71E8 = disabled; }
/* localdecomp:end func_L01_00430110 */

/* localdecomp:start func_L01_00430118 */
typedef struct Map_430118 {
    unsigned char pad00[0xc];
    unsigned char *bitmap;
    unsigned char pad10[0x18];
    int active;
    unsigned char pad2c[0xc];
    unsigned char *samples;
    unsigned char pad3c[0x354];
    unsigned char mask[32 * 4];
} Map_430118;
extern s32 func_L01_004308B0(s32);
extern s32 D_001D545C;
__asm__(".extern D_L01_001D71E8, 1");
extern u8 D_L01_001D71E8;
extern s32 func_L01_00430778(void);
extern void func_L01_004316B0(f32, f32, f32 *, f32 *, s32, s32);

/* Reveals the map around `position`: within 16 pixels, clears the fog from pixels that show the
   same map color as the one under the position, so only the connected kind of area opens up. */
void func_L01_00430118(float *position)
{
    float map_u, map_v;
    int x, y, maxY, maxX, minY, minX;
    int row, col;
    int region;
    int tile_row, sample_offset;
    unsigned int sample;
    unsigned char *fog_byte;
    int bit;
    if (D_L01_001D71E8 != 0)
        return;
    if (((Map_430118 *)&D_L01_001F3FA0)->active == 0)
        return;
    if (func_L01_00430778())
        return;
    func_L01_004316B0(position[0], position[1], &map_u, &map_v, D_001D545C, -1);
    x = (int)(map_u * 512.0f) + 1;
    y = (int)(map_v * 512.0f) + 1;
    if (x < 0 || y < 0 || x >= 512 || y >= 512)
        return;
    minY = y - 16;
    minX = x - 16;
    maxY = y + 16;
    maxX = x + 16;
    if (minY < 0) minY = 0;
    if (maxY >= 512) maxY = 511;
    if (minX < 0) minX = 0;
    if (maxX >= 512) maxX = 511;
    tile_row = (y >> 5) * 16;
    func_L01_004308B0((x >> 5) + tile_row);
    sample_offset = y & 31;
    sample_offset *= 16;
    {
        unsigned char value;
        int index;
        sample = x & 31;
        index = (int)sample >> 1;
        value = *(((Map_430118 *)&D_L01_001F3FA0)->samples + index + sample_offset);
        if (x & 1) value >>= 4;
        else value &= 15;
        region = value;
    }
    for (row = minY; row < maxY; row++) {
        int dy;
        dy = row - y + 16;
        tile_row = (row >> 5) * 16;
        sample_offset = row & 31;
        sample_offset *= 16;
        for (col = minX; col < maxX; col++) {
            fog_byte = ((Map_430118 *)&D_L01_001F3FA0)->bitmap + row * 64 + col / 8;
            if (*fog_byte != 0) {
                bit = 1 << (col & 7);
                if (*fog_byte & bit) {
                    int dx = col - x + 16;
                    if ((*(((Map_430118 *)&D_L01_001F3FA0)->mask + (dx / 8 + (dy << 2))) >> (dx % 8)) & 1)
                        continue;
                    func_L01_004308B0((col >> 5) + tile_row);
                    sample = (col & 31) / 2;
                    sample = *(((Map_430118 *)&D_L01_001F3FA0)->samples + sample + sample_offset);
                    if (col & 1) sample >>= 4;
                    else sample &= 15;
                    if (region == sample)
                        *fog_byte &= ~bit;
                }
            }
        }
    }
}/* localdecomp:end func_L01_00430118 */

/* localdecomp:start func_L01_00430460 */
typedef struct {
    u8 pad0[0xC];
    u8 *bits;
    u8 pad10[0x18];
    s32 active;
    u8 pad2C[0xC];
    u8 *samples;
    u8 pad3C[0x390 - 0x3C];
    u8 mask[32 * 4];
} S_00430460;

extern void func_L01_004316B0(f32 x, f32 y, f32 *u, f32 *v, s32 level, s32 m);
extern s32 func_L01_004308B0(s32);

/* Returns 1 if any map pixel within `radius` of the world position is already revealed (or lies
   outside the 16-pixel reveal disc), else 0. */
s32 func_L01_00430460(f32 *position, s32 radius) {
    f32 map_u, map_v;
    s32 x, y;
    s32 x0, x1, y0, y1;
    s32 i, j;
    u8 *fog_byte;
    s32 k;
    u8 region;
    s32 bit;

    if ((*(S_00430460 *)&D_L01_001F3FA0).active == 0) {
        return 0;
    }
    func_L01_004316B0(position[0], position[1], &map_u, &map_v, D_001D545C, -1);
    x = (s32)(map_u * 512.0f) + 1;
    y = (s32)(map_v * 512.0f) + 1;
    if (x < 0 || y < 0 || x >= 512 || y >= 512) {
        return 0;
    }
    y0 = y - radius;
    if (y0 < 0) y0 = 0;
    y1 = y + radius;
    if (y1 >= 512) y1 = 511;
    x0 = x - radius;
    if (x0 < 0) x0 = 0;
    x1 = x + radius;
    if (x1 >= 512) x1 = 511;
    func_L01_004308B0((x >> 5) + ((y >> 5) << 4));
    region = *((*(S_00430460 *)&D_L01_001F3FA0).samples + ((x & 31) >> 1) + (y & 31) * 16);
    if (x & 1) {
        region >>= 4;
    } else {
        region &= 15;
    }
    for (j = y0; j < y1; j++) {
        for (i = x0; i < x1; i++) {
            fog_byte = (*(S_00430460 *)&D_L01_001F3FA0).bits + (j << 6) + i / 8;
            if (*fog_byte == 0) {
                return 1;
            }
            bit = 1 << (i & 7);
            if ((*fog_byte & bit) == 0) {
                return 1;
            }
            k = i - x + 16;
            if (((*(S_00430460 *)&D_L01_001F3FA0).mask[k / 8 + (j - y + 16) * 4] >> (k % 8)) & 1) {
                return 1;
            }
        }
    }
    return 0;
}
/* localdecomp:end func_L01_00430460 */

/* localdecomp:start func_L01_00430660 */
extern G_42AD60 D_L01_001F3FA0;
typedef struct {
    u8 pad[12];
    u8 *bits;
} S_0042D7D0;
extern s32 func_L01_004308B0(s32);
/* Puts fog back over a rectangle of the map (pixel coordinates). */
void func_L01_00430660(s32 left, s32 top, s32 width, s32 height) {
    s32 x, y;
    u8 *fog_byte;
    s32 bit;
    s32 tile_row;
    for (y = top; y < top + height; y++) {
        tile_row = (y >> 5) << 4;
        for (x = left; x < left + width; x++) {
            fog_byte = (*(S_0042D7D0 *)&D_L01_001F3FA0).bits + (y << 6) + x / 8;
            bit = 1 << (x & 7);
            func_L01_004308B0((x >> 5) + tile_row);
            *fog_byte |= bit;
        }
    }
}
/* localdecomp:end func_L01_00430660 */

/* localdecomp:start func_L01_00430778 */
extern s32 D_001D545C;
extern u8 D_001426E0[];
extern u8 D_00142CA0[];
extern u8 D_001BBB80[];
extern s32 D_L01_001D71F8[4] __attribute__((section(".sdata")));
extern s32 D_L01_001D7208[4] __attribute__((section(".sdata")));
extern s32 D_L01_001D7218[4] __attribute__((section(".sdata")));
extern void func_L01_00430660(s32 x0, s32 y0, s32 w, s32 h);

/* Level 13 only: once, while item 5 is owned and the matching story flag is still clear, fogs
   over three map rectangles for areas that are not open yet. Always returns 0. */
s32 func_L01_00430778(void) {
    if (D_001D545C == 13) {
        if (D_001426E0[0xE9] == 0 && D_00142CA0[5] != 0 && D_001BBB80[3] == 0) {
            func_L01_00430660(D_L01_001D71F8[0], D_L01_001D71F8[1], D_L01_001D71F8[2], D_L01_001D71F8[3]);
            D_001426E0[0xE9] = 1;
        }
        if (D_001426E0[0xEA] == 0 && D_00142CA0[5] != 0 && D_001426E0[0xB1] == 0) {
            func_L01_00430660(D_L01_001D7208[0], D_L01_001D7208[1], D_L01_001D7208[2], D_L01_001D7208[3]);
            D_001426E0[0xEA] = 1;
        }
        if (D_001426E0[0xEB] == 0 && D_00142CA0[5] != 0 && D_001BBB80[1] == 0) {
            func_L01_00430660(D_L01_001D7218[0], D_L01_001D7218[1], D_L01_001D7218[2], D_L01_001D7218[3]);
            D_001426E0[0xEB] = 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L01_00430778 */

/* localdecomp:start func_L01_004308B0 */
extern void func_L01_00430000(u8 *, s32, s32, s32);
extern G_42AD60 D_L01_001F3FA0;
typedef int s128 __attribute__((mode(TI)));

typedef struct {
    s32 id;
    s32 val;
    s32 w8;
    s32 wC;
} S_42DA20e;

typedef struct {
    s32 w0;
    s32 w4;
    u8 pad8[0x20];
    s32 w28;
    u8 pad2C[4];
    S_42DA20e e[8];
} S_42DA20;

extern s128 D_L01_001F3FD0[];
extern s32 D_L01_001DF948;

/* Makes sure map tile `tile` is decoded in the eight-entry tile cache, decoding it over the
   least recently used entry if not, and moves it to the front. Returns 1 if it had to decode. */
s32 func_L01_004308B0(s32 tile) {

    s32 decoded;
    s32 oldest;
    s32 i;
    s128 swap;


    if ((*(S_42DA20 *)&D_L01_001F3FA0).w28 == 0) {
        return 0;
    }
    decoded = 0;
    oldest = 0;
    for (i = 0; i < 8 && (*(S_42DA20 *)&D_L01_001F3FA0).e[i].id != tile; i++) {
        if ((*(S_42DA20 *)&D_L01_001F3FA0).e[i].val < (*(S_42DA20 *)&D_L01_001F3FA0).e[oldest].val) {
            oldest = i;
        }
    }
    if (i == 8) {
        ((void (*)(s32, s32, s32, s32))func_L01_00430000)((*(S_42DA20 *)&D_L01_001F3FA0).e[oldest].w8, tile, (*(S_42DA20 *)&D_L01_001F3FA0).w0, (*(S_42DA20 *)&D_L01_001F3FA0).w4);
        (*(S_42DA20 *)&D_L01_001F3FA0).e[oldest].id = tile;
        i = oldest;
        decoded = 1;
    }
    if (i != 0) {
        swap = D_L01_001F3FD0[0];
        D_L01_001F3FD0[0] = D_L01_001F3FD0[i];
        D_L01_001F3FD0[i] = swap;
    }
    (*(S_42DA20 *)&D_L01_001F3FA0).e[0].val = D_L01_001DF948;
    return decoded;
}
/* localdecomp:end func_L01_004308B0 */
