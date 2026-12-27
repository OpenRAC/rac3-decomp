#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_35.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "structs/vidcomic_5_records.h"

/* localdecomp:start func_L35_003A2C40 */
extern struct Hero hero;
extern f32 vidcomic_block_spark_speed;
extern s32 vidcomic_block_spark_axis;
extern s32 vidcomic_block_spark_count;
extern s32 vidcomic_block_spark_life;
extern void vidcomic_spark_spray(u8 *, u8 *, s32, s32, f32, f32);
extern void vec_scale(s32, s32, f32);
__asm__(".extern D_L35_001DE9E0, 4");
__asm__(".extern D_L35_001DE9C8, 4");
__asm__(".extern D_L35_001DE9E4, 4");

/* Sprays sparks from a hit breakable block in both directions along an axis of the hero's
   weapon, more weakly when the hit did not come from that weapon. */
void vidcomic_block_hit_sparks(struct Moby *moby, struct VidcomicBlockHitSparksHit *hit) {
    struct Hero *ratchet = &hero;
    struct BodyRecord *weapon = (struct BodyRecord *)ratchet->body_moby;
    struct Moby *attacker = hit->attacker;
    f32 speed = vidcomic_block_spark_speed;
    f32 reverse[4];

    if (attacker->oclass != weapon->unk_AA) {
        speed = speed * 0.3f;
    }
    vidcomic_spark_spray(&moby->position, (u8 *)weapon + ((vidcomic_block_spark_axis << 4) + 0xC0), vidcomic_block_spark_count, vidcomic_block_spark_life, speed, 1.0f);
    vec_scale((s32)reverse, (s32)((u8 *)ratchet->body_moby + ((vidcomic_block_spark_axis << 4) + 0xC0)), -1.0f);
    vidcomic_spark_spray(&moby->position, (u8 *)reverse, (s32)((f32)vidcomic_block_spark_count * 0.5f), vidcomic_block_spark_life, speed * 0.5f, 0.6f);
}
/* localdecomp:end func_L35_003A2C40 */
