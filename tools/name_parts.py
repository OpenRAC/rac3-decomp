"""Build the per-program C name headers and apply them to matched sources."""
from collections import Counter, defaultdict
from functools import lru_cache
from pathlib import Path
import re

import name_variants
import srcfiles
import srcnames

ROOT = Path(__file__).resolve().parents[1]
PROGRAMS = ("boot_elf", "frontbin", "i5bootn", "levels", "us")
LEVEL = re.compile(r"^(?:func|D)_(?:U_)?L(\d\d)_")
SUFFIX = re.compile(r"^((?:func|D)_(?:U_)?(?:L\d\d_)?[0-9A-F]{5,8})_")
# Keep the language, preprocessor and common library/builtin names available
# even in files that don't yet call them or include the corresponding header.
RESERVED = set("""
auto break case char const continue default do double else enum extern float for goto if
inline int long register restrict return short signed sizeof static struct switch typedef
union unsigned void volatile while asm typeof NULL FILE EOF size_t ptrdiff_t va_list
stdin stdout stderr errno assert offsetof abort abs acos asin atan atan2 atexit atof atoi
atol bsearch calloc ceil clearerr clock close cos cosh ctime difftime div exit exp fabs
fclose feof ferror fflush fgetc fgetpos fgets floor fmod fopen fprintf fputc fputs fread
free freopen frexp fscanf fseek fsetpos ftell fwrite getc getchar getenv gets gmtime
isalnum isalpha iscntrl isdigit isgraph islower isprint ispunct isspace isupper isxdigit
labs ldexp ldiv localeconv localtime log log10 longjmp malloc mblen mbstowcs mbtowc memchr
memcmp memcpy memmove memset mktime modf open perror pow printf putc putchar puts qsort
raise rand read realloc remove rename rewind scanf setbuf setjmp setlocale setvbuf signal
sin sinh sprintf snprintf sqrt srand sscanf strcat strchr strcmp strcoll strcpy strcspn
strerror strftime strlen strncat strncmp strncpy strpbrk strrchr strspn strstr strtod strtok
strtol strtoul strxfrm system tan tanh time tmpfile tmpnam tolower toupper ungetc vfprintf
vprintf vsprintf vsnprintf wcstombs wctomb write
""".split())
DEF = re.compile(r"^[ \t]*(?!(?:extern|typedef|return)\b)[A-Za-z_][\w \t*]*?\b"
                 r"(func_\w+)\s*\([^;{}]*\)\s*(?:[\w \t*]+;\s*)*\{", re.M)


def sources():
    for program in PROGRAMS:
        for path in sorted((ROOT / "src" / program).rglob("*.c")):
            scope = "us/" + path.relative_to(ROOT / "src/us").parts[0] if program == "us" else program
            yield scope, path


def fields(table):
    with (ROOT / "config" / table).open() as f:
        for line in f:
            if line.strip() and not line.startswith("#"):
                yield line.rstrip("\n").split("\t")


def pal_scopes(row):
    """An executable owns its own front end. Only the engine is resident."""
    from version_map import RESIDENT_END
    if row["program"]:
        return (row["program"],)
    key = row["symbol"]
    if LEVEL.match(key):
        return ("levels",)
    owner = re.search(r"\bsrc/(boot_elf|frontbin|i5bootn|levels)/", row.get("evidence", ""))
    address = int(key.split("_")[1], 16)
    if (owner and owner[1] == "i5bootn") or (not owner and 0x800000 <= address < 0x900000):
        return ("i5bootn",)
    if address < RESIDENT_END:
        if owner and key.startswith("D_"):
            return (owner[1], "us/" + owner[1])
        return ("boot_elf", "frontbin", "levels", "us/boot_elf", "us/frontbin", "us/levels")
    return (owner[1] if owner else "boot_elf",)


def native_pairs():
    """Translate reliable PAL rows only through recorded US placements.

    A level global can have a value in dozens of overlays. Use its own
    canonical level's placement, never its PAL digits as a US address.
    """
    from version_map import RESIDENT_END
    for pal, program, us, _, _, state, status, *_ in fields("us/map.tsv"):
        if pal == "-" or state == "near" or status not in ("match", "differs", "asm"):
            continue
        if program == "levels":
            yield program, pal, us
        elif program != "mp_core" and int(us[5:], 16) >= RESIDENT_END:
            yield program, pal, "func_U_" + us[5:]
    for program, pal, value, how in fields("us/names.tsv"):
        if program != "mp_core" and how == "build" and int(value, 16) >= RESIDENT_END:
            yield program, pal, "D_U_" + value
    for number, pal, value in fields("us/levels/names.tsv"):
        if pal.startswith("D_L" + number + "_"):
            yield "levels", pal, "D_L" + number + "_" + value


STORY = "levels/boot_elf"
MULTIPLAYER = "levels/mp_core"


def placements():
    """Use every placement, including shared routines outside the menu."""
    return {row[0]: {int(place.partition(":")[0]) for place in row[6].split(",")}
            for row in fields("levels/functions.tsv") if len(row) >= 7}


def copies():
    """The catalogue key of each address at which only one shared routine is built."""
    found = defaultdict(set)
    for row in fields("levels/functions.tsv"):
        if len(row) >= 7:
            for place in row[6].split(","):
                level, _, address = place.partition(":")
                found[f"func_L{level}_{address}"].add(row[0])
    return {copy: min(keys) for copy, keys in found.items() if len(keys) == 1 and copy not in keys}


def multiplayer_functions(catalogue):
    return {key for key, levels in catalogue.items() if levels and levels <= set(range(39, 54))}


def resident(text, multiplayer):
    owners = set(srcnames.OWNER.findall(text))
    return MULTIPLAYER if owners and owners <= multiplayer else STORY


def scoped_names(rows, labels):
    """{program: {key: readable name}}. Explicit source labels take priority."""
    names = defaultdict(dict)
    for row in rows:
        if row["program"] == "mp_core" or row["tier"] not in ("recovered", "descriptive"):
            continue
        for scope in pal_scopes(row):
            names[scope][row["symbol"]] = row["name"]
    for (scope, key), row in labels.items():
        if scope != "mp_core" and not SUFFIX.match(key):
            names[scope][key] = row["name"]

    # The front end is linked twice. Follow the actual code pairs, even
    # when a completely different function starts at the same address.
    boot, front = names["boot_elf"], names["frontbin"]
    for b, f in fields("frontend_pairs.tsv"):
        name = front.get(f) or boot.get(b)
        if name:
            boot[b] = front[f] = name
    for key, kind, *_ in fields("levels/functions.tsv"):
        if kind == "frontbin" and key in front:
            names["levels"][key] = front[key]

    pairs = defaultdict(set)
    for program, pal, us in native_pairs():
        pairs[program, us].add(pal)
    for (program, us), pals in pairs.items():
        if len(pals) == 1:
            name = names[program].get(next(iter(pals)))
            if name:
                names["us/" + program].setdefault(us, name)
    # Only level files change resident program. Keep native placements,
    # front-end calls and explicit level globals in their own scopes.
    from version_map import RESIDENT_END
    for row in rows:
        if row["program"] == "mp_core" and row["tier"] in ("recovered", "descriptive"):
            names[MULTIPLAYER].setdefault(row["symbol"], row["name"])
    for key in list(names["levels"]):
        if LEVEL.match(key) or not re.fullmatch(r"(?:func|D)_[0-9A-F]{8}", key):
            continue
        if (key in names[MULTIPLAYER] or
                int(key.split("_")[1], 16) < RESIDENT_END and key in boot):
            names[STORY][key] = names["levels"].pop(key)
    return names


def part_for(scope, key, shared):
    if scope.endswith("levels"):
        if shared.get((scope, key)) == "frontbin":
            return scope + "/frontbin"
        match = LEVEL.match(key)
        if shared.get((scope, key)) == "data":
            return scope + "/data_" + match[1]
        level = "level_" + match[1] if match and (scope, key) not in shared else "shared"
        return scope + "/" + level
    return scope


def identifiers(text):
    return set(srcnames.WORD.findall(srcnames.NON_CODE.sub(" ", text)))


def header_identifiers():
    common = RESERVED.copy()
    for path in (ROOT / "include").rglob("*.h"):
        if srcnames.PARTS not in path.parents and path.name not in ("names.h", "bytematch_names.h"):
            common.update(identifiers(path.read_text()))
    return common


def plan(rows, labels):
    """Omit a macro if its spelling is already in use in a potential consumer."""
    names = scoped_names(rows, labels)
    shared = {}
    for prefix in ("", "us/"):
        for key, kind, *_ in fields(prefix + "levels/functions.tsv"):
            if kind in ("frontbin", "shared"):
                shared[prefix + "levels", key] = kind
    # A unit can use functions from many levels and data from only one.
    # Give repeated data names their own part, outside the function part.
    for scope in ("levels", "us/levels"):
        counts = Counter(names[scope].values())
        for key, name in names[scope].items():
            if key.startswith("D_L") and counts[name] > 1:
                shared[scope, key] = "data"
    catalogue = placements()
    multiplayer = multiplayer_functions(catalogue)
    places = copies()
    variants, omitted = {}, []
    shifted = {(k, label): names["levels"][k] for program, k, label in native_pairs()
               if program == "levels" and k in names["levels"] and k != label
               and (program, k) not in labels and ("us/levels", label) not in labels}
    slots = defaultdict(dict)
    for (scope, key), row in labels.items():
        if key.endswith("_sda"):
            slots[scope][key] = row["name"]
    views = {p: names[p] | names["levels"] for p in (MULTIPLAYER, STORY)}
    occupied = defaultdict(set)
    # A level and its resident executable can use the same word with
    # different linker keys (e.g. a level placement and the fixed address).
    level_names = set(names["levels"].values())
    resident_names = set(names[STORY].values()) | set(names[MULTIPLAYER].values())
    overlap = level_names & resident_names
    mixed = {(p, k) for p in ("levels", STORY, MULTIPLAYER)
             for k, name in names[p].items() if name in overlap}
    qualify = set()
    available = set()
    used = defaultdict(set)
    common = header_identifiers()
    for scope, path in sources():
        text = path.read_text()
        # An existing include accounts for names put here by a previous pass.
        # A new file, without that include, gets no such exemption.
        old = srcnames.aliases(text)
        words = identifiers(text)
        keys = set(srcnames.KEY.findall(text))
        if old:
            keys.update(old[w] for w in srcnames.WORD.findall(text) if w in old)
        if scope == "levels":
            keys.update(srcnames.padded(m[1]) for k in list(keys)
                        if (m := srcnames.ADDRESS.fullmatch(k)) and not LEVEL.match(m[1]))
        local = words.difference(old)
        consumers = set()
        scopes = (scope, resident(text, multiplayer)) if scope == "levels" else (scope,)
        if scope == "us/levels" and old:
            # A typed alias in a native file may still carry a PAL base.
            # Retain its exact C token as well as its shifted assembler label.
            mapping = {}
            previous = {n: k for h in srcnames.INCLUDE.findall(text)
                        if h.startswith(name_variants.PREFIX) for n, k in srcnames.part(h).items()}
            for word, label in srcnames.labeled(text):
                key = previous.get(word, word)
                m = SUFFIX.match(key)
                if m and (name := shifted.get((m[1], label))):
                    new = name + key[len(m[1]):]
                    if new not in common and new not in local:
                        mapping[key] = new
            if mapping:
                variants[name_variants.part(path.relative_to(ROOT))] = mapping
        if not scope.startswith("us/"):
            levels = set()
            for owner in srcnames.OWNER.findall(text):
                levels.update(catalogue.get(owner, ()))
            table = views[scopes[1]] if scope == "levels" else names[scope]
            mapping, skipped = name_variants.plan(text, words, old, table, common, levels, slots[scopes[-1]],
                                                  places if scope == "levels" else {})
            if mapping:
                part = name_variants.part(path.relative_to(ROOT))
                if part in variants:
                    raise ValueError(f"duplicate variant header {part}")
                variants[part] = mapping
            omitted.extend(f"{path.relative_to(ROOT)}: {line}" for line in skipped)
        for program in scopes:
            used[program].update(keys)
            for k in keys.intersection(names[program]):
                consumers.add(part_for(program, k, shared))
                if names[program][k] not in local:
                    available.add((program, k))
        data = {k for k in keys if shared.get((scope, k)) == "data"}
        if scope == "levels" and data:
            counts = Counter(names[scope][k] for k in data)
            qualify.update(k for k in data if names[scope][k] in local or counts[names[scope][k]] > 1)
            mixed.update((scope, k) for k in data if k in qualify)
        if len({k[:5] for k in data}) > 1:
            mixed.update((scope, k) for k in data)
        for part in consumers.union(srcnames.INCLUDE.findall(text)):
            occupied[part].update(local)

    parts = defaultdict(dict, variants)
    for scope, table in names.items():
        by_name = defaultdict(list)
        for key, name in table.items():
            if ((scope.startswith("us/") or scope == MULTIPLAYER)
                    and key not in used[scope] and (scope, key) not in labels):
                continue
            by_name[name].append(key)
        for name, keys in by_name.items():
            # Different overlays can call their own instance of a variable
            # by the same name. Split only bindings that can meet in one file.
            overlay = all(k.startswith("D_L") for k in keys)
            chosen = keys if overlay else [k for k in keys if (scope, k) in labels] or keys
            for key in keys:
                part = part_for(scope, key, shared)
                if not overlay and (len(chosen) != 1 or key != chosen[0]):
                    reason = "ambiguous name"
                elif name in common or srcnames.KEY.fullmatch(name):
                    reason = "reserved or already an identifier"
                elif name in occupied[part] and (scope, key) not in available:
                    reason = "reserved or already an identifier"
                else:
                    if name in occupied[part] or (scope, key) in mixed:
                        part = scope + "/single/" + key.lower()
                    parts[part][key] = name
                    continue
                omitted.append(f"{part}: {name} ({key}): {reason}")
    if qualify:
        import levels
        for key in sorted(qualify):
            level = levels.NAMES[int(LEVEL.match(key)[1])][0]
            name = names["levels"][key] + "_" + level
            if name not in common and name not in occupied["levels/qualified"]:
                parts["levels/qualified"][key] = name
    return parts, sorted(omitted)


def header_text(part, table):
    guard = "UYA_NAMES_" + part.upper().replace("/", "_") + "_H"
    lines = ["/* Generated by tools/names.py header. See docs/contributing/names.md. */",
             "#ifndef " + guard, "#define " + guard, ""]
    for key, name in sorted(table.items()):
        if part.startswith(name_variants.PREFIX):
            # This file may also need a program part that defines the plain
            # name for a different spelling of the same address.
            lines.append(f"#undef {name}")
        lines.append(f"#define {name} {key}")
    lines.extend(["", "#endif"])
    return "\n".join(lines) + "\n"


def existing():
    return {path.relative_to(srcnames.PARTS).with_suffix("").as_posix(): path
            for path in srcnames.PARTS.rglob("*.h")}


def header_errors(parts):
    current = existing()
    for name in sorted(parts.keys() | current.keys()):
        if name not in current or name not in parts or current[name].read_text() != header_text(name, parts[name]):
            yield f"include/names/{name}.h is out of date: python3 tools/names.py header"


def retire(parts):
    """Restore address keys before replacing a macro that a source still uses."""
    changed = {}
    for part in existing():
        removed = {name: key for name, key in srcnames.part(part).items()
                   if parts.get(part, {}).get(key) != name}
        if removed:
            changed[part] = removed
    if not changed:
        return
    for _, path in sources():
        text = path.read_text()
        old = {}
        for part in srcnames.INCLUDE.findall(text):
            old.update(changed.get(part, {}))
        if old:
            active = srcnames.aliases(text)
            old = {n: k for n, k in old.items() if active.get(n) == k}
            result, _ = srcnames.rewrite(text, old, reverse=True)
            result = srcnames.INCLUDE.sub(lambda m: m[0] if m[1] in parts else "", result)
            if result != text:
                path.write_text(result, newline="\n")


def write_header(parts):
    current = existing()
    for name, table in sorted(parts.items()):
        path = srcnames.PARTS / (name + ".h")
        text = header_text(name, table)
        if name not in current or path.read_text() != text:
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_text(text, newline="\n")
    for name in current.keys() - parts.keys():
        current[name].unlink()
    srcnames.part.cache_clear()
    paired_labels.cache_clear()
    print(f"{sum(map(len, parts.values()))} bindings in {len(parts)} headers")


QUOTED = re.compile(r'^[ \t]*#[ \t]*include[ \t]+"([^"\n]+)"', re.M)
DIRECTIVE = re.compile(r"^[ \t]*#(?:[^\n]*\\\n)*[^\n]*", re.M)
ATTRIBUTE = re.compile(r"\b(?:__asm__|__attribute__)\s*\((?:[^()]|\((?:[^()]|\([^()]*\))*\))*\)")
TOKEN = re.compile(r"[A-Za-z_]\w*|\S", re.ASCII)


def declared(text):
    """Identifiers of the file-scope declarations and definitions, and of
    `extern` declarations inside functions. Typedefs and types are left out."""
    code = ATTRIBUTE.sub(" ", DIRECTIVE.sub(" ", srcnames.NON_CODE.sub(" ", text)))
    names, statement, braces, depth = set(), [], [], 0

    def declarators(tokens):
        if not tokens or "typedef" in tokens:
            return
        part, level = [], 0
        for token in tokens + [","]:
            if token in "([":
                level += 1
            elif token in ")]":
                level -= 1
            if token != "," or level:
                part.append(token)
                continue
            if "=" in part:
                part = part[:part.index("=")]
            for n, word in enumerate(part):
                if word == "(" and part[n + 1:n + 2] == ["*"]:
                    names.update(part[n + 2:n + 3])
                    break
                if word in "([":
                    names.update(part[n - 1:n])
                    break
            else:
                if len(part) > 1 and not (len(part) == 2 and part[0] in ("struct", "union", "enum")):
                    names.add(part[-1])
            part = []

    for token in TOKEN.findall(code):
        if token == "{":
            body = bool(statement) and statement[-1] == ")" and "=" not in statement
            if body and not braces:
                declarators(statement)
                statement = []
            # A struct body or an initializer belongs to its statement.
            braces.append("body" if body else "block" if braces and braces[-1] != "data"
                          and (not statement or statement[-1] in (")", "else", "do")) else "data")
            if braces[-1] != "data":
                statement = []
        elif token == "}":
            if braces and braces.pop() != "data":
                statement = []
        elif braces and braces[-1] == "data":
            continue
        else:
            depth += (token == "(") - (token == ")")
            if token == ";" and depth <= 0:
                if not braces or statement[:1] == ["extern"]:
                    declarators(statement)
                statement, depth = [], 0
            else:
                statement.append(token)
    return names


ASIA_CALL = re.compile(r"\b(?:ASIA_ONLY|KOREA_ONLY)\(")


def without_asia(text):
    """The text without the parts that only the Japanese and Korean versions
    compile. Those discs have no name headers: the link reads the address of
    every name from the disc's own code (tools/asian.py)."""
    text = srcfiles.drop_version_parts(text)
    while True:
        start = ASIA_CALL.search(text)
        if not start:
            return text
        at, depth = start.end(), 1
        while depth and at < len(text):
            depth += (text[at] == "(") - (text[at] == ")")
            at += 1
        text = text[:start.start()] + text[at:]


def foreign_names():
    """NTSC-U files that declare a name which none of their own headers
    defines, but which some other header gives to a symbol (PAL's name,
    usually). Only the NTSC-U build would notice."""
    defined = {name: set(srcnames.part(name)) for name in existing()}
    every = set().union(*defined.values()) if defined else set()

    @lru_cache(None)
    def reached(header):
        path = ROOT / "include" / header
        if not path.is_file():
            path = ROOT / header
        if not path.is_file():
            return frozenset()
        parts, text = set(), path.read_text()
        if header.startswith("names/"):
            parts.add(header[len("names/"):-len(".h")])
        for child in QUOTED.findall(text):
            parts.update(reached(child))
        return frozenset(parts)

    errors = []
    for path in sorted((ROOT / "src/us").rglob("*.c")):
        text = path.read_text()
        own = set()
        for header in QUOTED.findall(text):
            for part in reached(header):
                own.update(defined.get(part, ()))
        for word in sorted((declared(without_asia(text)) & every) - own):
            errors.append("%s: declares %s, a name no header it includes defines"
                          % (path.relative_to(ROOT).as_posix(), word))
    return errors


def definitions(text, table, used):
    masked = srcnames.NON_CODE.sub(lambda m: re.sub(r"[^\n]", " ", m[0]), text)
    out, start, count = [], 0, 0
    for m in DEF.finditer(masked):
        if m[1] in table:
            used.add(m[1])
            out.extend((text[start:m.start(1)], table[m[1]]))
            start = m.end(1)
            count += 1
    return "".join(out) + text[start:], count


@lru_cache(None)
def paired_labels():
    """US level labels whose C declaration retains the PAL key plus a suffix."""
    local = {(p, key) for p, key, *_ in fields("source_names.tsv")}
    pal = {key: name for h in existing() if h.startswith("levels/") and h != "levels/qualified" and not h.startswith(MULTIPLAYER)
           for name, key in srcnames.part(h).items()}
    pairs = defaultdict(dict)
    for program, key, label in native_pairs():
        if (program == "levels" and key in pal and key != label
                and (program, key) not in local and ("us/levels", label) not in local):
            pairs[label][key] = pal[key]
    return pairs


def suffixes(text, table, owners, included, scope, common, path):
    """Rename only typed aliases that explicitly declare their linker symbol."""
    mapping = {}
    taken = None
    for word, label in sorted(set(srcnames.labeled(text))):
        m = SUFFIX.match(word)
        if not m:
            continue
        base = m[1]
        name = table.get(label) if base == label else None
        if scope == "us/levels" and base != label and included:
            name = paired_labels().get(label, {}).get(base)
        if not name:
            print(f"left out: {path}: {word}: no reliable name for label {label}")
            continue
        if taken is None:
            taken = identifiers(text) | common | set(table.values())
        new = name + word[len(base):]
        if new in taken:
            print(f"left out: {path}: {word}: {new} already in use")
            continue
        mapping[word] = new
        taken.add(new)
        if label in owners:
            included.add(owners[label])
    return srcnames.rewrite(text, mapping, srcnames.KEY)


def transform(text, table, owners, mode, *, scope=None, common=None, path=None, variants=None):
    included = set(srcnames.INCLUDE.findall(text))
    if mode == "rename":
        text = srcnames.canon(text)
        included.clear()
    used = set()
    if mode == "apply-suffixes":
        count = 0
        if variants:
            text, count = srcnames.rewrite(text, variants, srcnames.KEY)
            if count:
                included.add(name_variants.part(path))
        result, typed = suffixes(text, table, owners, included, scope, common, path)
        count += typed
    elif mode == "apply-defs":
        result, count = definitions(text, table, used)
    else:
        result, count = srcnames.rewrite(text, table, srcnames.KEY, used)
    if not count:
        return text, 0
    # Include only parts this file actually needs. Keep the prelude before
    # external declarations so every compiler slice sees the same definitions.
    included.update(owners[key] for key in used)
    result = srcnames.INCLUDE.sub("", result)
    offset = len('#include "common.h"\n') if result.startswith('#include "common.h"\n') else 0
    headers = "".join(f'#include "names/{name}.h"\n' for name in sorted(included))
    return result[:offset] + headers + result[offset:], count


def for_file(text, table, owners, single, qualified):
    """Filter individually included bindings against this file's other uses."""
    if not single:
        return table, owners
    keys = single.intersection(srcnames.KEY.findall(text))
    if not keys:
        return table, owners
    words = identifiers(text)
    aliases = srcnames.aliases(text)
    used = defaultdict(set)
    for key in keys:
        used[table[key]].add(key)
    omit = {k for k in keys if len(used[table[k]]) > 1 or
            table[k] in words and aliases.get(table[k]) != k}
    if not omit:
        return table, owners
    table, owners = table.copy(), owners.copy()
    for k in omit:
        if k in qualified and qualified[k] not in words:
            table[k] = qualified[k]
            owners[k] = "levels/qualified"
        else:
            del table[k]
    return table, owners


def apply(parts, mode):
    tables, owners = defaultdict(dict), defaultdict(dict)
    singles = defaultdict(set)
    for part, table in parts.items():
        if part == "levels/qualified" or part.startswith(name_variants.PREFIX):
            continue
        scope = part.split("/single/")[0]
        if "/single/" in part:
            singles[scope].update(table)
        elif "levels/" in part and part not in (STORY, MULTIPLAYER):
            scope = part.split("levels/")[0] + "levels"
        tables[scope].update(table)
        owners[scope].update(dict.fromkeys(table, part))
    multiplayer = multiplayer_functions(placements())
    for program in (STORY, MULTIPLAYER):
        tables[program].update(tables["levels"])
        owners[program].update(owners["levels"])
        singles[program].update(singles["levels"])
    changes = count = 0
    common = header_identifiers() if mode == "apply-suffixes" else None
    for scope, path in sources():
        original = text = path.read_text()
        if mode == "rename":
            text = srcnames.canon(text)
        if scope == "levels":
            scope = resident(text, multiplayer)
        table, files = for_file(text, tables[scope], owners[scope], singles[scope],
                                parts.get("levels/qualified", {}) if scope in (STORY, MULTIPLAYER) else {})
        rel = path.relative_to(ROOT)
        variants = parts.get(name_variants.part(rel)) if mode == "apply-suffixes" else None
        result, n = transform(text, table, files, mode, scope=scope,
                              common=common, path=rel, variants=variants)
        if result != original:
            path.write_text(result, newline="\n")
            count += n
            changes += 1
    print(f"{count} replacements in {changes} files")


def run(mode, rows, labels):
    if mode == "rename" or mode == "header":
        parts, omitted = plan(rows, labels)
        for line in omitted:
            print("left out:", line)
        if mode == "rename":
            apply(parts, mode)
        else:
            retire(parts)
        write_header(parts)
        if mode == "rename":
            apply(parts, "apply-suffixes")
    else:
        parts = {name: {key: word for word, key in srcnames.part(name).items()} for name in existing()}
        if not parts:
            raise ValueError("run python3 tools/names.py header first")
        apply(parts, mode)
