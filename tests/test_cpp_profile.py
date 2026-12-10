"""Whole-input linkage, driver stages and dependency reuse for an opt-in C++ profile."""
import contextlib
import importlib.util
import io
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile
from types import SimpleNamespace
import unittest
from unittest.mock import patch

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / 'tools'))
import build_text
import includes
import objcache

CPP = ['-x', 'c++', '-g', '-fno-exceptions']
HOST_CPP = shutil.which('c++') or shutil.which('g++')
NM = shutil.which('nm')
HAVE_CHECK = bool(importlib.util.find_spec('elftools') and importlib.util.find_spec('capstone'))


class ProfileTest(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory(prefix='cpp_profile_')
        self.addCleanup(self.temp.cleanup)
        self.root = Path(self.temp.name)
        self.srcdir = self.root / 'source folder'
        self.srcdir.mkdir()
        self.source = self.srcdir / 'unit.c'
        self.source.write_text('#include "local.h"\nint first(void) { return VALUE; }\n'
                               'int second(void) { return first(); }\n')
        self.header = self.srcdir / 'local.h'
        self.header.write_text('#include "nested.h"\nint first(void);\n')
        self.nested = self.srcdir / 'nested.h'
        self.nested.write_text('#define VALUE 7\n')
        self.assembly = self.root / 'unit.s'
        self.obj = self.root / 'unit.o'

    def test_default_commands_and_explicit_language_override(self):
        for flags, explicit in ((['-O2'], False), (CPP, True),
                                (CPP + ['-x', 'none'], False), (['-xc++'], True)):
            with self.subTest(flags=flags), patch.object(build_text.subprocess, 'run') as run:
                run.return_value.returncode = 0
                with contextlib.redirect_stdout(io.StringIO()):
                    build_text._compile('cc', flags, flags, [], [], str(self.source),
                                        str(self.assembly), 'test')
                    build_text._assemble('cc', flags, flags, [], [], str(self.assembly),
                                         str(self.obj), 'test')
                compile_cmd, assemble_cmd = [c.args[0] for c in run.call_args_list]
                if explicit:
                    self.assertNotEqual(compile_cmd[-1], str(self.source))
                    self.assertEqual(assemble_cmd[-5:-3], ['-x', 'assembler'])
                else:
                    self.assertEqual(compile_cmd, ['cc', '-S'] + flags +
                                     ['-o', str(self.assembly), str(self.source)])
                    self.assertEqual(assemble_cmd, ['cc', '-c'] + flags +
                                     ['-o', str(self.obj), str(self.assembly)])

    @unittest.skipUnless(HOST_CPP and NM, 'needs a host C++ compiler and nm, no game toolchain')
    def test_complete_input_keeps_c_linkage_local_includes_and_source_locations(self):
        with contextlib.redirect_stdout(io.StringIO()):
            build_text._compile(HOST_CPP, CPP, CPP, [], [], str(self.source),
                                str(self.assembly), 'host probe')
            build_text._assemble(HOST_CPP, CPP, CPP, [], [], str(self.assembly),
                                 str(self.obj), 'host probe')
        symbols = subprocess.run([NM, '-g', str(self.obj)], check=True,
                                 capture_output=True, text=True).stdout
        self.assertRegex(symbols, r'(?m)\bT _?first$')
        self.assertRegex(symbols, r'(?m)\bT _?second$')
        self.assertNotIn('_Z', symbols)
        self.assertIn(self.source.name, self.assembly.read_text())

    @unittest.skipUnless(HOST_CPP, 'needs a host C++ compiler, no game toolchain')
    def test_complete_input_compiles_from_non_ascii_source_and_output_paths(self):
        source_dir = self.root / 'Jos\u00e9 source'
        shutil.copytree(self.srcdir, source_dir)
        source = source_dir / self.source.name
        output_dir = self.root / 'r\u00e9sultats'
        output_dir.mkdir()
        assembly = output_dir / 'unit.s'
        obj = output_dir / 'unit.o'
        # Positive control: this compiler can open the real source and its local headers.
        subprocess.run([HOST_CPP, '-S'] + CPP + ['-o', str(output_dir / 'direct.s'), str(source)],
                       check=True, capture_output=True, text=True)
        with contextlib.redirect_stdout(io.StringIO()):
            build_text._compile(HOST_CPP, CPP, CPP, [], [], str(source), str(assembly), 'Unicode path')
            build_text._assemble(HOST_CPP, CPP, CPP, [], [], str(assembly), str(obj), 'Unicode path')
        self.assertGreater(obj.stat().st_size, 0)

    def test_compile_and_assembly_reuse_follow_original_source_and_nested_header(self):
        self.assembly.write_text('.text\n')
        with patch.object(build_text.CACHE, 'enabled', True), \
                patch.object(build_text, '_sn_tools'), \
                patch.object(build_text, '_system_dirs', return_value=[]), \
                patch.object(objcache, 'common_digest', return_value='profile test'), \
                patch.object(objcache, '_SCANNERS', {}):
            def keys(flags=CPP):
                return (build_text.compile_key('cc', flags, [], flags, [], str(self.source),
                                                str(self.assembly)),
                        build_text.assemble_key('cc', flags, [], flags, [], str(self.assembly),
                                                 str(self.obj), str(self.source)))
            before = keys()
            self.assertEqual([k.hexdigest() for k in before], [k.hexdigest() for k in keys()])
            self.nested.write_text('#define VALUE 19\n')
            self.assertTrue(all(k.changed() for k in before))
            changed_header = keys()
            self.assertTrue(all(a.hexdigest() != b.hexdigest() for a, b in zip(before, changed_header)))
            self.source.write_text(self.source.read_text().replace('return VALUE', 'return VALUE + 1'))
            changed_source = keys()
            self.assertTrue(all(a.hexdigest() != b.hexdigest() for a, b in zip(changed_header, changed_source)))
            for flags in (['-O2'], CPP + ['-O1'], CPP + ['-g0'], CPP + ['-fexceptions']):
                self.assertTrue(all(a.hexdigest() != b.hexdigest() for a, b in zip(changed_source, keys(flags))))
            source_key = keys()[0]
            wrapper = Path(build_text.compiler_input(str(self.source), CPP, str(self.assembly)))
            state = wrapper.stat().st_mtime_ns
            build_text.compiler_input(str(self.source), CPP, str(self.assembly))
            self.assertEqual(wrapper.stat().st_mtime_ns, state)
            self.assertFalse(source_key.changed())

    def test_cache_records_the_commands_that_both_stages_execute(self):
        self.assembly.write_text('.text\n')
        original_key = objcache.Key
        class RecordedKey(original_key):
            def __init__(self, kind):
                self.commands = []
                super().__init__(kind)
            def text(self, label, value):
                if label == 'command':
                    self.commands.append(value)
                return super().text(label, value)
        with patch.object(build_text.CACHE, 'enabled', True), \
                patch.object(build_text, '_sn_tools'), \
                patch.object(build_text, '_system_dirs', return_value=[]), \
                patch.object(objcache, 'common_digest', return_value='command test'), \
                patch.object(objcache, '_SCANNERS', {}), \
                patch.object(objcache, 'Key', RecordedKey), \
                patch.object(build_text.subprocess, 'run') as run:
            run.return_value.returncode = 0
            compile_key = build_text.compile_key('cc', CPP, [], CPP, [], str(self.source), str(self.assembly))
            assemble_key = build_text.assemble_key('cc', CPP, [], CPP, [], str(self.assembly),
                                                   str(self.obj), str(self.source))
            with contextlib.redirect_stdout(io.StringIO()):
                build_text._compile('cc', CPP, CPP, [], [], str(self.source), str(self.assembly), 'test')
                build_text._assemble('cc', CPP, CPP, [], [], str(self.assembly), str(self.obj), 'test')
            self.assertEqual(compile_key.commands + assemble_key.commands,
                             [c.args[0] for c in run.call_args_list])

    def test_windows_wrapper_cannot_hide_source_or_local_header_edits_from_either_cache(self):
        # Model the compiler input emitted on Windows, while keeping all real
        # source/header/cache files in this fixture on every test platform.
        wrapper = self.root / 'windows-wrapper.cpp'
        wrapper.write_text('extern "C" {\n#include "C:/native checkout/unit.c"\n}\n')
        self.assertIsNone(includes.Scanner(root=str(self.root)).scan(
            [(wrapper.read_text(), str(self.root))]))
        self.assembly.write_text('.text\n')
        self.obj.write_bytes(b'previous stage output')
        original = self.source.read_text()
        for changed in ('source', 'nested header'):
            self.source.write_text(original)
            self.nested.write_text('#define VALUE 7\n')
            with patch.object(build_text.CACHE, 'enabled', True), \
                    patch.dict(objcache.os.environ, {'UYA_NO_CACHE': ''}), \
                    patch.object(build_text, 'compiler_input', return_value=str(wrapper)), \
                    patch.object(build_text, '_sn_tools'), \
                    patch.object(build_text, '_system_dirs', return_value=[]), \
                    patch.object(objcache, 'ROOT', str(self.root)), \
                    patch.object(objcache, 'common_digest', return_value='Windows wrapper test'), \
                    patch.object(objcache, '_SCANNERS', {}):
                cache = objcache.Cache(root=str(self.root / ('cache-' + changed)))
                def keys():
                    return (build_text.compile_key('cc', CPP, [], CPP, [], str(self.source),
                                                    str(self.assembly)),
                            build_text.assemble_key('cc', CPP, [], CPP, [], str(self.assembly),
                                                     str(self.obj), str(self.source)))
                before = keys()
                for key in before:
                    cache.store(key.hexdigest(), str(self.obj))
                    self.assertTrue(cache.fetch(key.hexdigest(), str(self.root / 'warm.out')))
                if changed == 'source':
                    self.source.write_text(original.replace('return VALUE', 'return VALUE + 1'))
                else:
                    self.nested.write_text('#define VALUE 19\n')
                for stage, old, new in zip(('compile', 'assemble'), before, keys()):
                    with self.subTest(changed=changed, stage=stage):
                        self.assertFalse(cache.fetch(new.hexdigest(), str(self.root / 'reused.out')),
                                         'reused the previous output after an original input changed')
                        self.assertTrue(old.changed())

    def test_syntax_check_uses_the_complete_input_and_cleans_its_wrapper(self):
        seen = []
        def run(cmd, **kwargs):
            wrapper = Path(cmd[-1])
            source = Path(cmd[cmd.index('-o') + 1].replace('.s', '.c'))
            seen.append((wrapper.read_text(), source.read_text()))
            return subprocess.CompletedProcess(cmd, 0, '', '')
        text = ('/* localdecomp:start func_00100000 */\nint func_00100000(void) { return 1; }\n'
                '/* localdecomp:end func_00100000 */\n')
        with patch.object(build_text.subprocess, 'run', side_effect=run):
            self.assertEqual(build_text.compile_errors('original.c', text, [(0, CPP)],
                                                       ['cc'], [], str(self.root)), [])
        self.assertIn('extern "C" {', seen[0][0])
        self.assertIn('#line 1 "original.c"', seen[0][1])
        self.assertIn('int func_00100000(void)', seen[0][1])
        self.assertEqual(list(self.root.glob('*.c-linkage.cpp')), [])

    @unittest.skipUnless(HAVE_CHECK, 'check.py needs pyelftools and capstone')
    def test_checker_wraps_after_context_and_uses_the_same_assembly_stage(self):
        import check
        for context in ('level', 'us', 'none'):
            with self.subTest(context=context):
                owned = self.root / context
                owned.mkdir()
                source = owned / 'snippet.c'
                source.write_text('/* common.h */\nint selected(void) { return earlier(); }\n')
                args = SimpleNamespace(no_context=context == 'none', toolchain=str(owned), runner=None)
                seen = []
                def run(cmd, **kwargs):
                    if '-S' in cmd:
                        wrapper = Path(cmd[-1])
                        text = wrapper.read_text()
                        compiler_src = (owned / 't.c').read_text()
                        seen.append((text, compiler_src))
                        Path(cmd[cmd.index('-o') + 1]).write_text('.text\n')
                    else:
                        self.assertEqual(cmd[-5:-3], ['-x', 'assembler'])
                        Path(cmd[cmd.index('-o') + 1]).write_bytes(b'owned test object')
                    return subprocess.CompletedProcess(cmd, 0, '', '')
                level = dict(check.LEVEL, names={} if context == 'level' else None,
                             context='int earlier(void);\n', fe=set())
                us = dict(check.US, context='int earlier(void);\n' if context == 'us' else None)
                with patch.dict(check.LEVEL, level), patch.dict(check.US, us), \
                        patch.object(check.tempfile, 'mkdtemp', return_value=str(owned)), \
                        patch.object(check, 'expand', return_value=CPP), \
                        patch.object(check.subprocess, 'run', side_effect=run), \
                        patch.object(check, 'dnas_step', return_value=True):
                    result = check.compile_c(str(source), CPP, args)
                self.assertEqual(Path(result).read_bytes(), b'owned test object')
                self.assertIn('extern "C" {', seen[0][0])
                self.assertIn('selected(void)', seen[0][1])
                self.assertEqual('int earlier(void);' in seen[0][1], context != 'none')


if __name__ == '__main__':
    unittest.main()
