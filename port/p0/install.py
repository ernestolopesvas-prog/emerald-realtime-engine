"""Install our sources in a clean, private native checkout only."""
from pathlib import Path
import shutil
import subprocess
import sys

base = Path(sys.argv[1]).resolve()
here = Path(__file__).resolve().parent
arena = here.parents[1] / "arena"
pin = "8236144c4a6fe48304f3196a19a68809b5ab1772"
if subprocess.check_output(["git", "rev-parse", "HEAD"], cwd=base, text=True).strip() != pin:
    sys.exit("Unexpected native revision")
target = base / "src/battle_main.c"
if subprocess.check_output(["git", "hash-object", target], text=True).strip() != "5ac7d92dc66136f1533fae4ce7c51734c15fa2b5":
    sys.exit("Unexpected battle source")
code = target.read_text()
anchor = "        ResetSentPokesToOpponentValue();"
if code.count(anchor) != 1:
    sys.exit("Unexpected callback structure")
files = [arena / (name + ext) for name in ("motion", "combat") for ext in (".c", ".h")]
files += [here / name for name in ("practice.h", "practice.c", "scene.c")]
pairs = [(f, base / ("include" if f.suffix == ".h" else "src/p0") / f.name) for f in files]
if any(dst.exists() for _, dst in pairs):
    sys.exit("Refusing to overwrite local work")
(base / "src/p0").mkdir()
for src, dst in pairs:
    shutil.copyfile(src, dst)
target.write_text(code.replace(anchor, anchor + """
#ifdef PLATFORM_NATIVE
        extern void P0TryPractice(void);
        P0TryPractice();
#endif"""))
