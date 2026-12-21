#include "common.h"

/* declared by functions of L39_006DC228.c, which this file was cut from */
s32 func_001205B0(s32, s32);
s32 func_L39_006E1478(s32, s32);

/* localdecomp:start func_L39_006E0D90 */
__asm__(".extern D_L39_0024A0C0, 16");
extern void *D_L39_0024A0C0;
extern f32 D_L39_001A6A44[];

/* mp_skill_expected_exponent: (rating, opponentRating, opponentDeviation) Return the negative
 * weighted rating gap divided by the rating scale for the base-ten exponent. */
f32 func_L39_006E0D90(f32 rating, f32 opponentRating, f32 opponentDeviation) {
    f32 (*weightForDeviation)(f32) = (f32 (*)(f32))D_L39_0024A0C0;
    f32 weight;

    weight = weightForDeviation(opponentDeviation);
    return (-weight) * (rating - opponentRating) / D_L39_001A6A44[0];
}
/* localdecomp:end func_L39_006E0D90 */

/* localdecomp:start func_L39_006E0DE8 */
__asm__(".extern D_L39_0024A0C4, 16");
extern void *D_L39_0024A0C4;
double func_001321C8(f32);
double func_00136C98(double, double);
double func_00131680(double, double);
double func_001319E8(double, double);
f32 func_00131ED8(double);

/* mp_skill_expected_score: Compute one over one plus ten raised to the weighted exponent. The
 * matched void definition ends with the float conversion. */
void func_L39_006E0DE8(void) {
    double term = func_001321C8(((f32 (*)(void))D_L39_0024A0C4)());
    term = func_00136C98(10.0, term);
    term = func_00131680(term, 1.0);
    term = func_001319E8(1.0, term);
    func_00131ED8(term);
}
/* localdecomp:end func_L39_006E0DE8 */

/* localdecomp:start func_L39_006E0E58 */
__asm__(".extern D_L39_0024A0C0, 16");
extern void *D_L39_0024A0C0;
__asm__(".extern D_L39_0024A0C8, 16");
extern void *D_L39_0024A0C8;
__asm__(".extern D_L39_0024A0BC, 16");
extern void *D_L39_0024A0BC;

/* mp_skill_variance: (rating, opponentRating, opponentDeviation) Return the rating variance
 * term from the opponent weight and the expected score. */
f32 func_L39_006E0E58(f32 rating, f32 opponentRating, f32 opponentDeviation) {
    f32 weight = ((f32 (*)(f32))D_L39_0024A0C0)(opponentDeviation);
    f32 expected = ((f32 (*)(f32, f32, f32))D_L39_0024A0C8)(rating, opponentRating, opponentDeviation);
    f32 factorSquared = ((f32 (*)(void))D_L39_0024A0BC)();
    return 1.0f / (factorSquared * (weight * weight) * expected * (1.0f - expected));
}
/* localdecomp:end func_L39_006E0E58 */

/* localdecomp:start func_L39_006E0EF0 */
__asm__(".extern D_L39_0024A0CC, 16");
extern void *D_L39_0024A0CC;
__asm__(".extern D_L39_0024A0C0, 16");
extern void *D_L39_0024A0C0;
extern void *D_001DE9A8_sda;

/* mp_skill_update_scale: (rating, opponentRating, deviation, opponentDeviation) Return the
 * multiplier for a score residual using both players' rating deviations. */
f32 func_L39_006E0EF0(f32 rating, f32 opponentRating, f32 deviation, f32 opponentDeviation) {
    f32 variance = ((f32 (*)(f32, f32, f32))D_L39_0024A0CC)(rating, opponentRating, opponentDeviation);
    f32 weight = ((f32 (*)(f32))D_L39_0024A0C0)(opponentDeviation);
    f32 factor = ((f32 (*)(void))D_001DE9A8_sda)();
    return factor / (1.0f / (deviation * deviation) + 1.0f / variance) * weight;
}
/* localdecomp:end func_L39_006E0EF0 */

/* localdecomp:start func_L39_006E0F78 */
__asm__(".extern D_L39_0024A0D0, 16");
extern void *D_L39_0024A0D0;
__asm__(".extern D_L39_0024A0C8, 16");
extern void *D_L39_0024A0C8;

/* mp_skill_delta: (rating, opponentRating, deviation, opponentDeviation, outcome) Return the
 * change in rating as the scaled difference between actual and expected score. */
f32 func_L39_006E0F78(f32 rating, f32 opponentRating, f32 deviation, f32 opponentDeviation, f32 outcome) {
    f32 scale = ((f32 (*)(f32, f32, f32, f32))D_L39_0024A0D0)(rating, opponentRating, deviation, opponentDeviation);
    f32 expected = ((f32 (*)(f32, f32, f32))D_L39_0024A0C8)(rating, opponentRating, opponentDeviation);
    return scale * (outcome - expected);
}
/* localdecomp:end func_L39_006E0F78 */

/* localdecomp:start func_L39_006E0FF8 */
/* mp_skill_mean: (count, values) Return the arithmetic mean of the supplied floats. The caller
 * supplies a positive count. */
f32 func_L39_006E0FF8(s32 count, f32 *values) {
    f32 sum = 0.0f;
    s32 remaining;
    if (count > 0) {
        remaining = count;
        do {
            sum += *values++;
            remaining--;
        } while (remaining != 0);
    }
    return sum / (f32)count;
}
/* localdecomp:end func_L39_006E0FF8 */

/* localdecomp:start func_L39_006E1040 */
f32 func_L39_006E0FF8(s32, f32 *);
double func_001321C8(f32);
double func_00136CB0(double);
f32 func_00131ED8(double);

/* mp_skill_standard_deviation: (count, values) Return the population standard deviation,
 * dividing squared differences by the full count. */
f32 func_L39_006E1040(s32 count, f32 *values) {
    f32 mean = func_L39_006E0FF8(count, values);
    f32 sum = 0.0f;
    s32 i;
    for (i = 0; i < count; i++) {
        f32 difference = values[i] - mean;
        sum += difference * difference;
    }
    return func_00131ED8(func_00136CB0(func_001321C8(sum / count)));
}
/* localdecomp:end func_L39_006E1040 */

/* localdecomp:start func_L39_006E10D0 */
/* mp_skill_name_hash: (name) Return a base-37 rolling hash of the name bytes for the match
 * report. */
s32 func_L39_006E10D0(u8 *name) {
    s32 hash;
    u8 *cursor;
    u8 character;

    cursor = name;
    hash = 0;
    if (*cursor != 0) {
        do {
            character = *cursor;
            cursor += 1;
            hash = character + (hash * 0x25);
        } while (*cursor != 0);
    }
    return hash;
}
/* localdecomp:end func_L39_006E10D0 */

/* localdecomp:start func_L39_006E1108 */
typedef struct {
    u8 bytes[0x10];
} SendSummaryHalf;
typedef struct {
    SendSummaryHalf first;
    SendSummaryHalf second;
} SendSummaryHeader;
typedef struct {
    u8 kills;
    u8 deaths;
} SendSummaryCombat;
typedef struct {
    f32 ratings[8];
    f32 deviations[8];
    f32 performance[8];
    SendSummaryHeader hdr;
    char names[8][15];
    u8 active[8];
    u8 teams[8];
    SendSummaryCombat combat[8];
    u8 objectives[8];
    u8 secondaryObjectives[8];
    s16 contribution[8];
    u8 captures[8];
    u8 returns[8];
    u8 winner;
    u8 target;
    u8 suicides[8];
    SendSummaryCombat weaponStats[8][9];
    u8 mode;
    u8 map;
    u8 matchFlag;
    u8 playerFlag;
    char pad[2];
} SendSummaryReport;
typedef struct {
    SendSummaryHeader hdr;
    char pad[0x30 - 0x20];
    u8 playerFlag;
} SendSummaryProfile;
typedef struct {
    s32 ids[8];
    f32 ratings[8];
    f32 deviations[8];
    f32 performance[8];
    char pad[0x8C - 0x80];
    s32 count;
    char pad2[0xA4 - 0x90];
} SendSummaryTeam;
typedef struct { u8 value; u8 pad[3]; } SendSummaryByte;
typedef struct { u8 killsLow; u8 killsHigh; u8 deathsLow; u8 deathsHigh; } SendSummaryCombatBytes;
typedef struct {
    u8 names[8][0x20];
    SendSummaryByte active[8];
    SendSummaryByte teams[8];
    SendSummaryCombatBytes combat[8];
    u8 objectives[8];
    u8 secondaryObjectives[8];
    u8 captures[8];
    u8 returns[8];
    f32 contribution[8];
    char pad1A0[8];
    u8 winner;
    char pad1A9[3];
    u8 target;
    char pad1AD[0x1B8 - 0x1AD];
    s16 suicides[8];
    u8 weaponStats[8][36];
    char pad2E8[0x2E8 - 0x1C8 - 8 * 36];
    SendSummaryTeam teamResults[8];
    char pad808[4];
    u8 mode;
    char pad80D[3];
    u8 map;
} SendSummaryMatch;
extern SendSummaryMatch D_001FD7E8;
extern SendSummaryProfile D_001A5D58;
__asm__(".extern D_L39_00240400, 16");
extern u8 D_L39_00240400;
extern char D_L39_0024A0E8[];
extern u8 D_001FD9A0[];
extern u8 D_001FD9B0[];
extern char D_001A5EB2[];
void func_0011D534(void *, s32, s32);
s32 func_00120048(char *, char *, ...);
s32 func_00120884(void *);
void func_0014C280(char *, char *);
void func_0014AB98(s32, char *, s32, s32, s32, void *);
s32 func_L39_006E10D0(u8 *arg0);

/* mp_skill_send_summary: Gather ratings, performance, name hashes and combat totals for up to
 * eight players. Send the report if a destination is configured. */
void func_L39_006E1108(void) {
    SendSummaryReport report;
    char destination[0x10];
    s32 i;
    s32 member;
    s32 nameHash;

    i = 0;
    func_0011D534(&report, 0, sizeof(report));
    report.hdr.first = D_001A5D58.hdr.first;
    report.hdr.second = D_001A5D58.hdr.second;
    report.winner = D_001FD7E8.winner;
    report.target = D_001FD7E8.target;
    report.mode = D_001FD7E8.mode;
    report.map = D_001FD7E8.map;
    report.matchFlag = D_L39_00240400;
    report.playerFlag = D_001A5D58.playerFlag;
    for (; i < 8; i++) {
        for (member = 0; member < D_001FD7E8.teamResults[i].count; member++) {
            s32 slot = D_001FD7E8.teamResults[i].ids[member];
            report.ratings[slot] = D_001FD7E8.teamResults[i].ratings[member];
            report.deviations[slot] = D_001FD7E8.teamResults[i].deviations[member];
            report.performance[slot] = D_001FD7E8.teamResults[i].performance[member];
        }
        nameHash = func_L39_006E10D0(D_001FD7E8.names[i]);
        func_00120048(report.names[i], D_L39_0024A0E8, nameHash);
        report.active[i] = D_001FD7E8.active[i].value;
        report.teams[i] = D_001FD7E8.teams[i].value;
        report.combat[i].kills = D_001FD7E8.combat[i].killsLow;
        report.combat[i].deaths = D_001FD7E8.combat[i].deathsLow;
        report.objectives[i] = D_001FD7E8.objectives[i];
        report.secondaryObjectives[i] = D_001FD7E8.secondaryObjectives[i];
        report.contribution[i] = D_001FD7E8.contribution[i];
        report.captures[i] = D_001FD7E8.captures[i];
        report.returns[i] = D_001FD7E8.returns[i];
        report.suicides[i] = D_001FD7E8.suicides[i];
        for (member = 0; member < 9; member++) {
            report.weaponStats[i][member].kills = D_001FD7E8.weaponStats[i][member * 4];
            report.weaponStats[i][member].deaths = D_001FD7E8.weaponStats[i][member * 4 + 2];
        }
    }
    if (func_00120884(D_001A5EB2) != 0) {
        func_0014C280(destination, D_001A5EB2);
        func_0014AB98(0, destination, 2, 0, sizeof(report), &report);
    }
}
/* localdecomp:end func_L39_006E1108 */

/* localdecomp:start func_L39_006E1478 */
typedef struct { s32 key; f32 *ptr; } ApplySettingRecord;
extern ApplySettingRecord D_L39_004B2258[];
s32 func_00118F70(s32);
f32 func_00131ED8(double);
s32 func_001205B0(s32, s32);

/* mp_skill_apply_setting: (key, text) Parse a floating-point setting and write it through the
 * matching table entry. Return 1 for a recognized key, otherwise 0. */
s32 func_L39_006E1478(s32 key, s32 text) {
    s32 matched = 0;
    s32 i;
    f32 value;

    if (key != 0 && text != 0) {
        i = 0;
        value = ((f32 (*)(s32))func_00131ED8)(func_00118F70(text));
        while (D_L39_004B2258[i].key != 0) {
            if (func_001205B0(key, D_L39_004B2258[i].key) == 0) {
                matched = 1;
                *D_L39_004B2258[i].ptr = value;
                break;
            }
            i++;
        }
    }
    return matched;
}
/* localdecomp:end func_L39_006E1478 */

/* localdecomp:start func_L39_006E1538 */
/* Round arg0 up to a multiple of arg1 (divu remainder, then add the gap). */
/* mp_block_pool_align: (address, alignment) Return the first aligned address at or above the
 * input. */
s32 func_L39_006E1538(u32 address, u32 alignment) {
    u32 remainder = address % alignment;
    if (remainder != 0) {
        address += alignment - remainder;
    }
    return address;
}
/* localdecomp:end func_L39_006E1538 */

/* localdecomp:start func_L39_006E1558 */
s32 func_L39_006E1538(u32, u32);

typedef struct {
    s32 header;
    s32 blockSize;
    u32 stride;
    s32 linkOffset;
    u8 *first;
    s32 capacity;
    s32 freeCount;
    u8 *head;
} InitializePool;

/* mp_block_pool_initialize: (memory, size, blockSize, alignment) Place a free list after the
 * header and link every complete block by its trailing pointer. Return the pool address. */
s32 func_L39_006E1558(s32 memory, s32 size, s32 blockSize, s32 alignment) {
    InitializePool *pool = (InitializePool *)memory;
    u8 *block;
    u8 *previous;
    s32 firstOffset;
    u32 stride;
    u32 remaining;

    pool->blockSize = blockSize;
    /* Round the payload to a word boundary before reserving the next pointer. */
    pool->linkOffset = func_L39_006E1538(blockSize, 4);
    pool->stride = func_L39_006E1538(pool->linkOffset + 4, alignment);
    pool->freeCount = 0;
    firstOffset = func_L39_006E1538(memory + 0x20, alignment) - memory;
    block = pool->first = (u8 *)memory + firstOffset;
    remaining = size - firstOffset;
    previous = 0;
    stride = pool->stride;
    while (remaining >= stride) {
        u8 *next = block + stride;
        *(u8 **)(block + pool->linkOffset) = next;
        previous = block;
        block = next;
        remaining -= pool->stride;
        pool->freeCount++;
        stride = pool->stride;
    }
    pool->capacity = pool->freeCount;
    if (previous != 0) {
        *(u8 **)(previous + pool->linkOffset) = 0;
    }
    pool->head = pool->first;
    return memory;
}
/* localdecomp:end func_L39_006E1558 */

/* localdecomp:start func_L39_006E1648 */
s32 func_L01_00521C90(s32, s32);
s32 func_L39_006E1558(s32, s32, s32, s32);

/* block_pool_create: (memory, size, blockSize, alignment) Construct a fixed-size block pool in
 * caller storage. Callers use the pool address despite this wrapper's void declaration. */
void func_L39_006E1648(s32 memory, s32 size, s32 blockSize, s32 alignment) {
    func_L39_006E1558(func_L01_00521C90(0x20, memory), size, blockSize, alignment);
}
/* localdecomp:end func_L39_006E1648 */

/* localdecomp:start func_L39_006E16A0 */
/* block_pool_bytes_needed: (memory, count, blockSize, alignment) Return the bytes from the
 * start of the header through the last aligned block, including free-list links. */
s32 func_L39_006E16A0(s32 memory, s32 count, s32 blockSize, s32 alignment) {
    s32 stride;
    s32 aligned;

    aligned = func_L39_006E1538(blockSize, 4);
    stride = func_L39_006E1538(aligned + 4, alignment);
    /* The pool header occupies 0x20 bytes before alignment. */
    aligned = func_L39_006E1538(memory + 0x20, alignment);
    return aligned + stride * count - memory;
}
/* localdecomp:end func_L39_006E16A0 */
