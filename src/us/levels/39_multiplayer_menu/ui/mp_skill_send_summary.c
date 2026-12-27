#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_ui.h"

/* localdecomp:start func_L39_006DE5A8 */
typedef struct {
    u8 x[0x10];
} S_006E1108_Half;
typedef struct {
    S_006E1108_Half unk_00;
    S_006E1108_Half h1;
} S_006E1108_Hdr;
typedef struct {
    u8 unk_00;
    u8 unk_01;
} S_006E1108_Pair;
typedef struct {
    f32 a[8];
    f32 b[8];
    f32 c[8];
    S_006E1108_Hdr hdr;
    char names[8][15];
    u8 unk_F8[8];
    u8 unk_100[8];
    S_006E1108_Pair unk_108[8];
    u8 unk_118[8];
    u8 unk_120[8];
    s16 unk_128[8];
    u8 unk_138[8];
    u8 unk_140[8];
    u8 unk_148;
    u8 unk_149;
    u8 unk_14A[8];
    S_006E1108_Pair unk_152[8][9];
    u8 unk_1E2;
    u8 unk_1E3;
    u8 mp_previous_level;
    u8 unk_1E5;
    char pad[2];
} SendSummaryReport;
typedef struct {
    S_006E1108_Hdr hdr;
    char pad[0x30 - 0x20];
    u8 unk_30;
} S_006E1108_Src;
typedef struct {
    /* 0x00 */ u8 v;
    /* 0x01 */ u8 pad[3];
} S_006E1108_B4;
typedef struct {
    u8 names[8][0x20];
    S_006E1108_B4 unk_100[8];
    S_006E1108_B4 unk_120[8];
    struct MpResultsBlockCombat unk_140[8];
    u8 unk_160[8];
    u8 unk_168[8];
    u8 unk_170[8];
    u8 unk_178[8];
    f32 unk_180[8];
    char pad1A0[8];
    u8 unk_1A8;
    char pad1A9[3];
    u8 unk_1AC;
    char pad1AD[0x1B8 - 0x1AD];
    s16 unk_1B8[8];
    u8 unk_1C8[8][36];
    char pad2E8[0x2E8 - 0x1C8 - 8 * 36];
    struct MpResultsBlockTeams ent[8];
    char pad808[4];
    u8 unk_80C;
    char pad80D[3];
    u8 unk_810;
} S_006E1108_D;
extern S_006E1108_D mp_results_block_us;
extern S_006E1108_Src mp_local_skill_profile_us;
__asm__(".extern D_L39_00240580, 16");
extern u8 mp_previous_level_mp_us;
extern char mp_match_hash_format_us[];
extern char mp_match_summary_destination_us[];
void mp_memset_us(void *, s32, s32);
s32 mp_sprintf_us(char *, char *, ...);
s32 mp_strlen_us(void *);
void dme_parse_ipv4_us(char *, char *);
void dme_send_to_address_us(s32, char *, s32, s32, s32, void *);
s32 mp_skill_name_hash(u8 *arg0);

/* Gather ratings, performance, name hashes and combat totals for up to eight players. Send the
   report if a destination is configured. */
void mp_skill_send_summary_us(void) {
    SendSummaryReport s;
    char buf[0x10];
    s32 i;
    s32 k;
    s32 h;

    i = 0;
    mp_memset_us(&s, 0, sizeof(s));
    s.hdr.unk_00 = mp_local_skill_profile_us.hdr.unk_00;
    s.hdr.h1 = mp_local_skill_profile_us.hdr.h1;
    s.unk_148 = mp_results_block_us.unk_1A8;
    s.unk_149 = mp_results_block_us.unk_1AC;
    s.unk_1E2 = mp_results_block_us.unk_80C;
    s.unk_1E3 = mp_results_block_us.unk_810;
    s.mp_previous_level = mp_previous_level_mp_us;
    s.unk_1E5 = mp_local_skill_profile_us.unk_30;
    for (; i < 8; i++) {
        for (k = 0; k < mp_results_block_us.ent[i].count; k++) {
            s32 id = mp_results_block_us.ent[i].ids[k];
            s.a[id] = mp_results_block_us.ent[i].ratings[k];
            s.b[id] = mp_results_block_us.ent[i].deviations[k];
            s.c[id] = mp_results_block_us.ent[i].performance[k];
        }
        h = mp_skill_name_hash(mp_results_block_us.names[i]);
        mp_sprintf_us(s.names[i], mp_match_hash_format_us, h);
        s.unk_F8[i] = mp_results_block_us.unk_100[i].v;
        s.unk_100[i] = mp_results_block_us.unk_120[i].v;
        s.unk_108[i].unk_00 = *(u8 *)&mp_results_block_us.unk_140[i].kills;
        s.unk_108[i].unk_01 = *(u8 *)&mp_results_block_us.unk_140[i].deaths;
        s.unk_118[i] = mp_results_block_us.unk_160[i];
        s.unk_120[i] = mp_results_block_us.unk_168[i];
        s.unk_128[i] = mp_results_block_us.unk_180[i];
        s.unk_138[i] = mp_results_block_us.unk_170[i];
        s.unk_140[i] = mp_results_block_us.unk_178[i];
        s.unk_14A[i] = mp_results_block_us.unk_1B8[i];
        for (k = 0; k < 9; k++) {
            s.unk_152[i][k].unk_00 = mp_results_block_us.unk_1C8[i][k * 4];
            s.unk_152[i][k].unk_01 = mp_results_block_us.unk_1C8[i][k * 4 + 2];
        }
    }
    if (mp_strlen_us(mp_match_summary_destination_us) != 0) {
        dme_parse_ipv4_us(buf, mp_match_summary_destination_us);
        dme_send_to_address_us(0, buf, 2, 0, sizeof(s), &s);
    }
}
/* localdecomp:end func_L39_006DE5A8 */
