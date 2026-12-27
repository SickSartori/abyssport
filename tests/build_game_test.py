"""tools/build_game.py over the updates a player goes through, with a game of one line: python tests/build_game_test.py <llvm-mingw>"""
import os
import re
import subprocess
import sys
import tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import build_game
from build_game import LIBS

with tempfile.TemporaryDirectory() as top:
    recomp, runtime, program = (os.path.join(top, d) for d in ("recomp", "runtime", "abyss.exe"))
    for d in (recomp, os.path.join(recomp, "obj"), *(os.path.join(runtime, d) for d in ("lib", "include", "bin"))): os.makedirs(d)

    def write(text, *path):
        with open(os.path.join(*path), "w", newline="\n") as f: f.write(text)

    def build(version, header, first=build_game.FIRST):
        """The runtime of a version, then build_game.py: (it went well, files compiled)."""
        write(version, runtime, "version"); write(header, runtime, "include", "rt.h")
        r = subprocess.run([sys.executable, "-c", f"import sys; sys.path.insert(0, {os.path.join(ROOT, 'tools')!r}); import build_game; build_game.FIRST = {first!r}; build_game.main()",
                            recomp, runtime, sys.argv[1], program], capture_output=True, text=True)
        n, bar = re.search(r"compiling (\d+) of", r.stdout), [int(k) for k in re.findall(r"^  (\d+)/100$", r.stdout, re.M)]
        assert bar == sorted(bar) and (r.returncode or bar[-1] == 100), bar
        return r.returncode == 0, int(n.group(1)) if n else -1

    def there():
        """What the player would start, and the version the launcher reads beside it."""
        marker = program + ".version"
        return subprocess.run([program]).returncode, open(marker).read() if os.path.isfile(marker) else None

    for l in LIBS:
        if l.endswith(".a"): write("!<arch>\n", runtime, "lib", l)
    write("", runtime, "include", "win32_compat.h"); write("a", runtime, "bin", "a.dll")
    write('#include "rt.h"\nint main(void) { return V + PART; }\n', recomp, "game.c")
    write('#include "rt.h"\nint part(void) { return V; }\n', recomp, "game_part0.c")

    one, two = "#define V 1\n#define PART 0\n", "#define V 2\n#define PART 0\n"
    assert build("1", one) == (True, 2) and there() == (1, "1")
    # 0.1.3 and before: no marks at all; the same headers as theirs: only linked
    def unmarked(): os.remove(program + ".version"); os.remove(os.path.join(recomp, "obj", "made-with"))
    unmarked(); assert there() == (1, None)
    first = build_game.made_with(os.path.join(runtime, "include"), os.path.join(sys.argv[1], "bin", "x86_64-w64-mingw32-clang.exe"))
    assert build("2", one, first) == (True, 0) and there() == (1, "2")
    unmarked()
    assert build("2", two, first) == (True, 2) and there() == (2, "2")
    assert build("2", two) == (True, 0) and there() == (2, "2"), "the same version compiles nothing"
    assert build("3", two) == (True, 0) and there() == (2, "3"), "the same headers: only linked"
    # compiling fails, then linking: the program and its version stay as they were
    assert build("4", "#define V 4\n") == (False, 2) and there() == (2, "3")
    assert build("4", "#define V 4\nint missing(void);\n#define PART missing()\n")[0] is False and there() == (2, "3")
    assert build("4", "#define V 4\n#define PART 0\n") == (True, 2) and there() == (4, "4")
    # stopped halfway: one object done, only the other is compiled
    os.remove(os.path.join(recomp, "obj", "game.o"))
    assert build("4", "#define V 4\n#define PART 0\n") == (True, 1) and there() == (4, "4")
    assert not [f for f in os.listdir(top) if ".new" in f]
print("ok")
