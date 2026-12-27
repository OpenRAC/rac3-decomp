#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/multiplayer_menu_records.h"

/* localdecomp:start func_L39_006D8DF0 */
typedef struct E_006DB948 {
    u8 pad00[0x1C];
    s32 sel;
    u16 player_count;
    u8 pad22[6];
    s32 kind;
    u8 pad2C[0x10];
    u8 name[0xB];
    u8 event[1];
} E_006DB948;
typedef struct L_006DB948 {
    s32 unk_00;
    s32 count;
    E_006DB948 **items;
} L_006DB948;

typedef struct AutoPickRecord57 {
    /* 0x00 */ u8 pad[0x78];
    /* 0x78 */ s32 unk_78;
} AutoPickRecord57;
extern AutoPickRecord57 D_001A5E50_006D8DF0;
extern u8 mp_channel_number_format_us[];
s32 mp_strlen_us(void *);
s32 sceTtyHandler(void *, void *, s32 *);
s32 mp_channel_get_or_create();

/* Join the previous or next numbered city room. Target -1 tries the current room, occupancy
   groups and creation in turn. Return 1 on success with the world id, otherwise 0. */
s32 mp_channel_auto_pick_us(struct MpCityChannels *obj, s32 city_id, s32 *out, s32 target, s32 mode) {
    s32 result = 0;
    L_006DB948 *list;

    if (obj->unk_199 == 0) {
        list = 0;
        if (obj->unk_1AC >= 0) {
            list = (L_006DB948 *)((u8 *)obj + 0x1B4 + obj->unk_1AC * 12);
        }
        if (list != 0 && list->count > 0) {
            s32 found = 0;
            s32 lo = 99999;
            s32 best0 = -1;
            s32 i = 0;
            s32 best1 = -1, best2 = -1, any = -1;
            s32 hi = 0;
            s32 sel = -1;
            s32 v28 = 0, v2C = 0, v30 = 0;
            s32 none = -1;

            for (; i < list->count; i++) {
                E_006DB948 *e = list->items[i];
                s32 id;
                if (target != none) {
                    s32 num = none;
                    s32 n;
                    if (e->kind == 1) {
                        if ((u32)mp_strlen_us(e->name) < 13) {
                            n = 0;
                            goto have;
                        }
                        sceTtyHandler(e->event, mp_channel_number_format_us, &num);
                    }
                    n = num;
                have:
                    if (mode == 0) {
                        if (n >= hi && n < target && e->player_count < 0xDB) {
                            hi = n;
                            sel = e->sel;
                        }
                    } else if (mode == 1) {
                        if (n <= lo && target < n && e->player_count < 0xDB) {
                            sel = e->sel;
                            lo = n;
                        }
                    }
                }
                if (e->sel == D_001A5E50_006D8DF0.unk_78 && e->sel != none && e->player_count <= 0xDA) {
                    found = 1;
                }
                if (e->player_count >= 1 && e->player_count < 32) {
                    if (best0 == none || v28 < e->player_count) {
                        best0 = e->sel;
                        v28 = e->player_count;
                    }
                }
                if (e->player_count >= 32 && e->player_count < 64) {
                    if (best1 == none || e->player_count < v2C) {
                        best1 = e->sel;
                        v2C = e->player_count;
                    }
                }
                if ((e->player_count >= 64 && e->player_count < 219 && best2 == none) || e->player_count < v30) {
                    v30 = e->player_count;
                    best2 = e->sel;
                }
                if (e->player_count == 0 && any == none) {
                    any = e->sel;
                }
            }
            if (target != -1) {
                if (sel != -1) {
                    result = mp_channel_join_us(obj, sel, 0);
                    if (result) {
                        *out = sel;
                    }
                }
            } else if (found) {
                result = mp_channel_join_us(obj, D_001A5E50_006D8DF0.unk_78, 0);
                if (result) {
                    *out = D_001A5E50_006D8DF0.unk_78;
                }
            } else if (best0 != -1) {
                result = mp_channel_join_us(obj, best0, 0);
                if (result) {
                    *out = best0;
                }
            } else if (best1 != -1) {
                result = mp_channel_join_us(obj, best1, 0);
                if (result) {
                    *out = best1;
                }
            } else if (list->count >= 256 && best2 != -1) {
                result = mp_channel_join_us(obj, best2, 0);
                if (result) {
                    *out = best2;
                }
            } else if (any != -1) {
                result = mp_channel_join_us(obj, any, 0);
                if (result) {
                    *out = any;
                }
            } else {
                result = mp_channel_get_or_create(obj, city_id, out);
                if (result != 0 || obj->unk_DC == -0x3CE) {
                    result = mp_channel_join_us(obj, *out, 0);
                }
            }
        } else {
            result = mp_channel_get_or_create(obj, city_id, out);
            if (result != 0 || obj->unk_DC == -0x3CE) {
                result = mp_channel_join_us(obj, *out, 0);
            }
        }
    }
    return result;
}
/* localdecomp:end func_L39_006D8DF0 */
