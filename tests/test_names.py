"""The name headers are translation-unit local. Markers and linker keys stay put."""
from contextlib import redirect_stdout
import hashlib
import io
from pathlib import Path
import sys
import tempfile
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import gen_bytematch_names
import level_tree
import name_parts
import names
import split_text
import srcfiles
import srcnames
import version_map


class NamesTest(unittest.TestCase):
    def setUp(self):
        temp = tempfile.TemporaryDirectory()
        self.addCleanup(temp.cleanup)
        self.root = Path(temp.name)
        self.parts = self.root / "include/names"
        self.rows = []
        self.labels = {}
        self.tables = {}
        for mock in (
            patch.object(name_parts, "ROOT", self.root),
            patch.object(srcnames, "PARTS", self.parts),
            patch.object(name_parts, "fields", lambda table: self.tables.get(table, [])),
            patch.object(names, "read_table", return_value=self.rows),
            patch.object(names, "source_labels", return_value=self.labels),
            patch.object(names, "known_symbols", return_value={"func_L01_004AA760"}),
            patch.object(gen_bytematch_names, "SRC", self.root / "src"),
        ):
            mock.start()
            self.addCleanup(mock.stop)
        srcnames.part.cache_clear()
        self.addCleanup(srcnames.part.cache_clear)
        name_parts.paired_labels.cache_clear()
        self.addCleanup(name_parts.paired_labels.cache_clear)

    def put(self, path, text):
        p = self.root / path
        p.parent.mkdir(parents=True, exist_ok=True)
        p.write_text(text)
        return p

    def label(self, key, name, evidence="from code", tier="descriptive"):
        row = dict.fromkeys(names.COLUMNS, "")
        row.update(symbol=key, name=name, evidence=evidence, source="matched C", tier=tier)
        self.rows.append(row)
        return row

    def command(self, cmd, status=0):
        buf = io.StringIO()
        with redirect_stdout(buf):
            result = names.main([cmd])
        self.assertEqual(result, status, buf.getvalue())
        return buf.getvalue()

    def test_left_counts_identifiers_and_finds_the_definition(self):
        key = "func_003824E0"
        self.tables["levels/functions.tsv"] = [(key, "frontbin")]
        self.put("src/frontbin/definition.c", f"/* localdecomp:start {key} */\n")
        self.put("src/boot_elf/other.c", f"/* localdecomp:start {key} */\n")
        self.put("src/levels/shared/a.c", """
// D_1A4BE0_g
func_003824E0(); func_003824E0(); puts("D_1A4BE0_g");
D_1A4BE0_g++;
""")
        self.put("src/levels/shared/b.c", "D_1A4BE0_g += D_1A4BE0_g; /* func_003824E0 */\n")
        for scope in ("mp_core", "us/levels"):
            self.put("src/" + scope + "/b.c", "D_1A4BE0_g++; func_003824E0();\n")
        self.assertEqual(self.command("left").splitlines(), [
            "symbol\tuses\tfiles\tfile",
            "D_1A4BE0_g\t3\t2\tsrc/levels/shared/b.c",
            "func_003824E0\t2\t1\tsrc/frontbin/definition.c"])

    def test_check_reports_a_pal_name_in_an_ntsc_u_file(self):
        self.put("include/names/levels/shared.h", "#define pal_update func_L01_004AA760\n")
        self.put("include/names/us/levels/shared.h", "#define pal_update_us func_L01_004AA760\n")
        self.put("include/all.h", '#include "names/us/levels/shared.h"\n')
        self.put("src/us/levels/good.c", '''#include "all.h"
extern float pal_update_us[4];
typedef void (*pal_update)(void);
struct S { int pal_update; };
void f(struct S *s) { s->pal_update = 0; puts("pal_update"); }
''')
        self.assertEqual(name_parts.foreign_names(), [])
        for code in ("void pal_update(int a) {}", "extern int pal_update[];",
                     "void g(void) { extern void pal_update(void); pal_update(); }",
                     'int a, *pal_update = 0;', "void (*pal_update[2])(void);"):
            self.put("src/us/levels/bad.c", '#include "all.h"\n' + code + "\n")
            self.assertEqual(name_parts.foreign_names(), [
                "src/us/levels/bad.c: declares pal_update, a name no header it includes defines"], code)

    def test_definitions_apply_rename_and_check(self):
        key = "func_L01_004AA760"
        row = self.label(key, "class_sounds_stop")
        self.label("D_L01_001EAA00", "coll_result")
        self.label("D_L01_00000001", "guess", tier="candidate")
        self.tables["levels/functions.tsv"] = [(key, "shared")]
        before = '''#include "common.h"
/* localdecomp:start func_L01_004AA760 */
extern int D_L01_001EAA00;
extern void func_L01_004AA760(int);
void func_L01_004AA760(
    int a) {
    /* func_L01_004AA760 uses D_L01_001EAA00. Keep the phrase coll_result. */
    if (a) func_L01_004AA760(D_L01_001EAA00);
    puts("func_L01_004AA760");
    D_L01_00000001++;
}
/* localdecomp:end func_L01_004AA760 */
'''
        path = self.put("src/levels/shared/sample.c", before)
        self.command("header")
        self.command("apply-defs")
        defs = path.read_text()
        self.assertIn("void class_sounds_stop(", defs)
        self.assertIn("extern void func_L01_004AA760(", defs)
        self.assertIn("if (a) func_L01_004AA760(", defs)
        self.assertNotIn("level_01.h", defs)
        self.command("apply")
        full = path.read_text()
        self.assertIn("if (a) class_sounds_stop(coll_result)", full)
        self.assertIn("/* `class_sounds_stop` uses `coll_result`. Keep the phrase coll_result.", full)
        self.assertIn("extern void class_sounds_stop(", full)
        self.assertIn("localdecomp:start func_L01_004AA760", full)
        self.assertIn("localdecomp:end func_L01_004AA760", full)
        self.assertIn('puts("func_L01_004AA760")', full)
        self.assertIn("D_L01_00000001++", full)
        self.assertEqual(srcnames.canon(full), before)
        readable = {}
        self.assertEqual(gen_bytematch_names.source_names(readable), set())
        self.assertEqual(readable, {key: "class_sounds_stop"})
        self.command("header")
        self.command("apply")
        self.assertEqual(full, path.read_text())
        self.command("check")
        row["name"] = "stop_sounds"
        self.command("check", 1)
        self.command("rename")
        self.assertIn("stop_sounds(coll_result)", path.read_text())
        row["tier"] = "candidate"
        self.command("rename")
        self.assertIn("func_L01_004AA760(coll_result)", path.read_text())
        self.assertFalse((self.parts / "levels/shared.h").exists())
        self.command("check")

    def test_replay_after_more_names_arrive(self):
        self.label("D_L01_001EAA00", "coll_result")
        path = self.put("src/levels/shared/a.c", '''#include "common.h"
/* localdecomp:start func_L01_004AA760 */
void func_L01_004AA760(void) { D_L01_001EAA00++; }
/* localdecomp:end func_L01_004AA760 */
''')
        before = path.read_text()
        self.command("header")
        self.command("apply")
        self.assertIn("void func_L01_004AA760(void) { coll_result++; }", path.read_text())
        self.label("func_L01_004AA760", "class_sounds_stop")
        self.tables["levels/functions.tsv"] = [("func_L01_004AA760", "shared")]
        self.command("header")
        self.command("apply")
        self.assertEqual(srcnames.canon(path.read_text()), before)
        self.assertIn("void class_sounds_stop(void) { coll_result++; }", path.read_text())
        self.assertEqual(srcnames.INCLUDE.findall(path.read_text()), ["levels/level_01", "levels/shared"])
        self.command("header")
        self.assertIn("0 replacements in 0 files", self.command("apply"))
        self.command("check")

    def test_programs_and_discs(self):
        self.label("func_00381080", "draw_boot", "Read in src/boot_elf/a.c")
        self.labels["frontbin", "func_00381080"] = {"name": "start_front"}
        self.labels["us/frontbin", "func_U_00381080"] = {"name": "start_native"}
        self.tables["us/map.tsv"] = [
            ("func_00381080", "boot_elf", "func_00381180", "-", "8", "C", "differs"),
            ("-", "boot_elf", "func_00381180", "-", "8", "C", "match")]
        self.label("D_L01_001EAA00", "coll_result")
        self.tables["us/levels/names.tsv"] = [("01", "D_L01_001EAA00", "001EAA80")]
        files = [
            ("boot_elf", "func_00381080", "draw_boot"),
            ("frontbin", "func_00381080", "start_front"),
            ("us/frontbin", "func_U_00381080", "start_native"),
            ("us/boot_elf", "func_U_00381180", "draw_boot"),
            ("us/levels", "D_L01_001EAA80", "coll_result"),
        ]
        for scope, key, name in files:
            self.put(f"src/{scope}/a.c", f"extern int {key};\n")
        for scope in ("mp_core", "us/levels", "i5bootn"):
            self.put(f"src/{scope}/b.c", "func_00381080(); D_L01_001EAA00++;\n")
        self.command("header")
        self.command("apply")
        for scope, key, name in files:
            text = (self.root / f"src/{scope}/a.c").read_text()
            self.assertEqual(srcnames.aliases(text), {name: key})
            self.assertIn(f"extern int {name};", text)
        for p in self.root.rglob("b.c"):
            self.assertEqual(p.read_text(), "func_00381080(); D_L01_001EAA00++;\n")

    def test_resident_program_follows_all_placements(self):
        one, both = "func_L39_00400000", "func_L01_00500000"
        self.tables["levels/functions.tsv"] = [
            (one, "shared", "", "", "", "", "39:00400000,53:00400000"),
            (both, "shared", "", "", "", "", "01:00500000,39:00500000")]
        key = "func_001200E0"
        names.known_symbols.return_value.add(key)
        self.label(key, "story_handler")
        self.label(key, "mp_sscanf")["program"] = "mp_core"
        self.labels["levels/mp_core", "D_001A5CD0"] = {"name": "mp_network_state"}
        files = {}
        for name, keys in (("mp", [one]), ("story", [both]), ("mixed", [one, both])):
            text = "".join(f"/* localdecomp:start {k} */\n" for k in keys)
            files[name] = self.put(f"src/levels/shared/{name}.c", text + key + "(D_001A5CD0);\n")
        self.command("header")
        self.command("apply")
        self.assertIn("mp_sscanf(mp_network_state);", files["mp"].read_text())
        for name in ("story", "mixed"):
            self.assertIn("story_handler(D_001A5CD0);", files[name].read_text())
        self.command("check")

    def test_resident_and_level_can_share_a_data_name(self):
        key = "func_L39_00400000"
        self.tables["levels/functions.tsv"] = [(key, "shared", "", "", "", "", "39:00400000")]
        self.label("D_00241128", "mp_current_mode")["program"] = "mp_core"
        self.label("D_L39_00241128", "mp_current_mode")
        self.label("D_001A5CD0", "mp_network_state")["program"] = "mp_core"
        for index, data in enumerate(("D_00241128", "D_L39_00241128")):
            text = f"/* localdecomp:start {key} */\nextern int D_001A5CD0, {data};\n"
            self.put(f"src/levels/shared/{index}.c", text)
        self.command("header")
        self.command("apply")
        for index, data in enumerate(("D_00241128", "D_L39_00241128")):
            text = (self.root / f"src/levels/shared/{index}.c").read_text()
            self.assertIn("mp_network_state, mp_current_mode;", text)
            self.assertEqual(srcnames.aliases(text)["mp_current_mode"], data)

    def test_front_end_uses_catalogue_and_boot_pairs(self):
        key, twin = "func_003824E0", "func_003828C0"
        self.tables["levels/functions.tsv"] = [(key, "frontbin")]
        self.tables["frontend_pairs.tsv"] = [(twin, key)]
        self.label(key, "other_boot")["program"] = "boot_elf"
        self.label(twin, "rand_range_boot")["program"] = "boot_elf"
        boot = self.put("src/boot_elf/a.c", f"{key}(); {twin}();\n")
        front = self.put("src/frontbin/a.c", f"{key}();\n")
        level = self.put("src/levels/shared/a.c", f"{key}(); {twin}();\n")
        self.command("header")
        self.command("apply")
        self.assertIn("rand_range_boot();", boot.read_text())
        self.label(key, "rand_range")["program"] = "frontbin"
        self.command("header")
        self.command("apply")
        self.assertIn("other_boot(); rand_range();", boot.read_text())
        self.assertIn("rand_range();", front.read_text())
        self.assertIn(f"rand_range(); {twin}();", level.read_text())
        self.assertEqual(srcnames.canon(boot.read_text()), f"{key}(); {twin}();\n")

    def test_shared_prototypes_use_the_receivers_type(self):
        old = "extern int flush(OldStream *);"
        new = "extern int flush(Stream *);"
        before = [(stmt, {"flush"}, set()) for stmt in (old, new)]
        with patch.object(split_text, "local_types", return_value={"b.c": {"OldStream": "Stream"}}):
            self.assertEqual(split_text.external_declarations(before, {"flush"}, rel="b.c"), [new])
            self.assertEqual(split_text.external_declarations(before[:1], {"flush"}, rel="b.c"), [old])

    def test_the_last_structure_of_a_name_is_kept(self):
        def st(text):
            return (text, split_text.sf.declared_names(text), split_text.sf.used_names(text))
        first = "typedef struct { u32 f0; } Glyph;"
        last = "typedef struct { u32 w0; u32 w4; } Glyph;"
        before = [st(first), st("extern u8 colour;"), st(last), st(last)]
        self.assertEqual(split_text.external_declarations(before, {"Glyph", "colour"}),
                         ["extern u8 colour;", last])

    def test_level_data_can_share_a_spelling(self):
        a, b = "D_L01_001EAA00", "D_L03_001DF99C"
        self.label(a, "moby_array")
        self.label(b, "moby_array")
        self.label("D_L01_001EAA04", "moby_count")
        one = self.put("src/levels/a.c", f"extern int {a};\n")
        both = self.put("src/levels/shared/b.c", f"extern int {a}, {b};\n")
        other = self.put("src/levels/c.c", f"extern int D_L01_001EAA04, {b};\n")
        self.command("header")
        self.command("apply")
        self.assertEqual(srcnames.aliases(one.read_text())["moby_array"], a)
        self.assertEqual(srcnames.aliases(other.read_text())["moby_array"], b)
        self.assertIn("moby_count, moby_array", other.read_text())
        self.assertIn("extern int moby_array_veldin, moby_array_starship_phoenix;", both.read_text())
        self.assertEqual(srcnames.canon(both.read_text()), f"extern int {a}, {b};\n")
        self.command("check")
        self.assertIn("0 replacements", self.command("apply"))

    def test_local_identifier_only_blocks_its_own_file(self):
        self.label("D_001A4BE0", "hero")
        self.label("D_001A4BF0", "origin")
        a = self.put("src/levels/shared/a.c", "extern int D_001A4BE0;\n")
        b = self.put("src/levels/shared/b.c", "int hero = D_001A4BE0 + D_001A4BF0;\n")
        self.command("header")
        self.command("apply")
        self.assertIn("extern int hero;", a.read_text())
        self.assertIn("int hero = D_001A4BE0 + origin;", b.read_text())
        self.assertNotIn("hero", srcnames.aliases(b.read_text()))
        self.command("check")

    def test_existing_identifiers(self):
        path = self.put("src/levels/shared/a.c", """struct node { int member; };
typedef int scalar;
int f(int param) { int local; return D_L01_00000000; }
""")
        self.put("include/example.h", "extern int elsewhere;\n")
        blocked = "node member scalar param local elsewhere memcpy".split()
        for i, name in enumerate(blocked):
            self.label(f"D_L01_{i:08X}", name)
        self.label("D_L02_00000000", "other_level")
        self.put("src/levels/02_test/b.c", "int local; int other; D_L02_00000000++;\n")
        out = self.command("header")
        for name in blocked:
            self.assertIn(name, out)
        self.command("apply")
        self.assertNotIn("names/", path.read_text())

    def test_carry_hashes_address_view_and_flags(self):
        rel = "src/levels/shared/data.c"
        before = b"/* a hero uses D_L01_001EAA00 */\nextern int D_L01_001EAA00;\n"
        path = self.put(rel, before.decode())
        self.label("D_L01_001EAA00", "hero")
        self.command("header")
        self.command("apply")
        flags = {rel: "-O2"}
        with patch.object(version_map, "ROOT", str(self.root)), patch.object(version_map, "CORE", ()), \
                patch.object(level_tree, "read_parts", return_value=flags), \
                patch.object(version_map, "us_parts", return_value={}), \
                patch.object(version_map, "us_joins", return_value=set()):
            old = {}
            now = version_map.file_hashes(legacy_levels=old)
            self.assertEqual(now[rel], hashlib.sha1(before + b"-O2").hexdigest()[:12])
            self.assertEqual(old[rel], hashlib.sha1(before.replace(b"\n", b"\r\n") + b"-O2").hexdigest()[:12])
            flags[rel] = "-O0"
            self.assertNotEqual(version_map.file_hashes(), now)
            flags[rel] = "-O2"
            path.write_text(path.read_text().replace("int hero", "long hero"))
            changed = {}
            self.assertNotEqual(version_map.file_hashes(legacy_levels=changed), now)
            self.assertNotEqual(changed, old)

    def test_cross_file_declarations_and_assembly_owners(self):
        self.label("func_00381080", "draw_boot", "Read in src/boot_elf/a.c")
        prelude = '#include "common.h"\n\n' + srcfiles.EXT_BEGIN + '\n'
        prototype = 'extern void func_00381080(void);\n'
        files = [("src/boot_elf/a.c", 0x380000), ("src/boot_elf/b.c", 0x381080)]
        self.put(files[0][0], prelude + srcfiles.EXT_END + "\n\n" +
                 "/* localdecomp:start func_00380000 */\n" + prototype +
                 "void func_00380000(void) { func_00381080(); }\n/* localdecomp:end func_00380000 */\n")
        owner = self.put(files[1][0], prelude + prototype + srcfiles.EXT_END +
                         '\n\nASM_FUNC("asm", func_00381080);\n')
        self.assertEqual(split_text.refresh(files, self.root), [])
        self.command("header")
        self.command("apply")
        self.assertIn("extern void draw_boot(void);", owner.read_text())
        self.assertEqual(split_text.refresh(files, self.root), [])
        self.assertIn('ASM_FUNC("asm", func_00381080);', owner.read_text())

    def test_protected_text(self):
        protected = r'''/* localdecomp:start func_00123456 */
INCLUDE_ASM("asm", func_00123456);
ASM_FUNC("asm", func_00123456);
INCLUDE_RODATA("path", D_00123456);
DNAS_BEGIN(func_00123456, 0, func_00123456);
DNAS_STRING("message (func_00123456)");
LINKER_REMNANT("asm", func_00123456);
extern int D_00123456_3A8[] __asm__("D_00123456");
__asm__ volatile("jal func_00123456");
__asm__("nop
    jal func_00123456");
puts("\"func_00123456\"");
#define STRINGIFY(x) #x
/* localdecomp:end func_00123456 */
'''
        mapping = {"D_00123456": "result", "func_00123456": "play"}
        self.assertEqual(srcnames.rewrite(protected, mapping), (protected, 0))
        self.assertEqual(srcnames.rewrite("// D_00123456\nplay();", mapping), ("// `result`\nplay();", 1))

    def test_variants_keep_the_exact_linker_spelling(self):
        self.label("D_001A4BE0", "hero")
        self.label("D_001A1000", "screen")
        single = "extern int D_001A1000, D_1A4BE0_005003D0;\nint f(void) { return D_1A4BE0_005003D0; }\n"
        several = """extern int D_001A4BE0_005003D0;
extern int D_1A4BE0_g;
extern int D_001A4BE0;
#define KEEP D_001A4BE0_g
"""
        a = self.put("src/levels/shared/a.c", single)
        b = self.put("src/levels/shared/b.c", several)
        self.command("header")
        self.command("apply")
        self.assertIn("D_1A4BE0_005003D0", a.read_text())
        self.command("apply-suffixes")
        self.assertIn("return hero;", a.read_text())
        self.assertIn("hero_005003D0;", b.read_text())
        self.assertIn("hero_g;", b.read_text())
        self.assertIn("#define KEEP D_001A4BE0_g", b.read_text())
        self.assertEqual(srcnames.canon(a.read_text()), single)
        self.assertEqual(srcnames.canon(b.read_text()), several)
        self.command("check")
        self.command("header")
        self.assertIn("0 replacements", self.command("apply-suffixes"))

    def test_labelled_alias_survives_a_later_definition_of_its_name(self):
        self.put("include/names/boot_elf.h", "#define rings D_001D4C60\n")
        self.put("include/names/variants/boot_elf/a.h", "#undef rings\n#define rings D_1D4C60\n")
        text = ('#include "names/boot_elf.h"\n#include "names/variants/boot_elf/a.h"\n'
                'extern int rings_a00393F38[2] __asm__("D_001D4C60");\nint *p = rings;\n')
        self.assertEqual(srcnames.canon(text).split(), [
            "extern", "int", "D_001D4C60_a00393F38[2]", '__asm__("D_001D4C60");',
            "int", "*p", "=", "D_1D4C60;"])

    def test_labelled_alias_prefers_the_longest_earlier_name(self):
        self.put("include/names/boot_elf.h", "#define align func_003E91F0\n")
        text = ('#include "names/boot_elf.h"\n'
                'extern void align_boot_a003B5C10(void) __asm__("func_003E91F0");\n')
        with patch.object(srcnames, "alternate_names",
                          return_value={("boot_elf", "func_003E91F0"): ["align_boot"]}):
            self.assertIn("func_003E91F0_a003B5C10(void)", srcnames.canon(text))

    def test_sda_uses_the_program_gp(self):
        key = "func_L39_00400000"
        self.tables["levels/functions.tsv"] = [(key, "shared", "", "", "", "", "39:00400000")]
        self.label("D_001DC204", "other")
        self.label("D_L39_00247914", "mp_menu_manager")
        text = f"/* localdecomp:start {key} */\nextern int D_001DC204_sda;\n"
        path = self.put("src/levels/shared/a.c", text)
        self.command("header")
        self.command("apply-suffixes")
        self.assertIn("extern int mp_menu_manager;", path.read_text())
        self.assertEqual(srcnames.canon(path.read_text()), text)

    def test_assembler_labels_and_collisions(self):
        row = self.label("D_L01_001EAA00", "coll_result")
        self.label("func_L01_004AA760", "class_sounds_stop")
        before = '''#include "common.h"
extern int D_L01_001EAA00_3A8[] __asm__("D_L01_001EAA00");
extern int D_L01_001EAA00_clash __asm__("D_L01_001EAA00");
extern void func_L01_004AA760_alt(int) __asm__("func_L01_004AA760");
/* extern int D_L01_001EAA00_fake __asm__("D_L01_001EAA00"); */
int f(int coll_result_clash) {
    func_L01_004AA760_alt(D_L01_001EAA00_3A8[0]);
    return D_L01_001EAA00_clash + D_L01_001EAA00_fake;
}
'''
        path = self.put("src/levels/shared/example.c", before)
        self.command("header")
        self.command("apply")
        self.assertIn('D_L01_001EAA00_3A8[] __asm__("D_L01_001EAA00")', path.read_text())
        self.assertEqual(srcnames.canon(path.read_text()), before)
        self.assertIn("coll_result_clash already in use", self.command("apply-suffixes"))
        after = path.read_text()
        self.assertIn('coll_result_3A8[] __asm__("D_L01_001EAA00")', after)
        self.assertIn("class_sounds_stop(coll_result_3A8[0])", after)
        self.assertIn("D_L01_001EAA00_clash + D_L01_001EAA00_fake", after)
        self.assertEqual(srcnames.canon(after), before)
        self.assertIn("0 replacements", self.command("apply-suffixes"))
        row["name"] = "collision"
        self.command("rename")
        self.assertIn("collision_3A8", path.read_text())
        self.assertEqual(srcnames.canon(path.read_text()), before)

    def test_shifted_assembler_label_needs_placement(self):
        self.label("D_L01_001EAA00", "coll_result")
        self.label("D_L01_001EAA80", "other_pal")
        self.tables["us/levels/names.tsv"] = [
            ("01", "D_L01_001EAA00", "001EAA80"), ("01", "D_L01_001EAA80", "001EAA80")]
        self.labels["us/levels", "D_00123456"] = {"name": "counter"}
        before = '''extern int D_00123456;
extern int D_L01_001EAA00_3A8[] __asm__("D_L01_001EAA80");
extern int D_L01_001EAA00_other[] __asm__("D_L01_001EAA90");
'''
        path = self.put("src/us/levels/shared/a.c", before)
        self.command("header")
        self.command("apply")
        self.command("apply-suffixes")
        text = path.read_text()
        self.assertIn('coll_result_3A8[] __asm__("D_L01_001EAA80")', text)
        self.assertIn("D_L01_001EAA00_other[]", text)
        self.assertEqual(srcnames.canon(text), before)
