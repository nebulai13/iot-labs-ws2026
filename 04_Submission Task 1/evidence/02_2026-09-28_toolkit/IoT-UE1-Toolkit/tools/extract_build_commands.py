#!/usr/bin/env python3
"""
extract_build_commands.py - IoT Lab UE1, task P3.2

Reads the verbose output of an Arduino IDE / arduino-cli build (compile and,
optionally, upload) and lists every program that was called, with all of its
parameters, grouped by build phase.

How to get the input:
  Arduino IDE > Settings/Preferences > "Show verbose output during" [x] compile [x] upload
  Build (check mark) or Upload (arrow), click into the Output panel,
  select all (Ctrl/Cmd+A), copy, paste into a text file, e.g. build_log.txt

Usage:
  python3 extract_build_commands.py build_log.txt                 # condensed Markdown table
  python3 extract_build_commands.py build_log.txt --full          # every single command
  python3 extract_build_commands.py build_log.txt --csv > cmds.csv
  python3 extract_build_commands.py build_log.txt --explain 5     # explain every parameter of command #5
  python3 extract_build_commands.py build_log.txt --no-shorten    # keep full paths
  pbpaste | python3 extract_build_commands.py -                   # read from stdin (macOS clipboard)

Standard library only (Python 3.8+). Same logic as the "Build log analyzer" in the UE1 manual.
"""
import argparse
import csv
import io
import re
import sys

# ---------------------------------------------------------------- tokenizer
def tokenize(line):
    """Split like arduino-cli prints commands: a quote only opens a quoted part at
    the start of a word; inside double quotes only \\\\ and \\" are escapes; outside
    quotes a backslash is a normal character (Windows paths)."""
    out, cur, in_tok, q = [], "", False, None
    i = 0
    while i < len(line):
        c = line[i]
        if q:
            if q == '"' and c == "\\" and i + 1 < len(line) and line[i + 1] in '"\\':
                cur += line[i + 1]
                i += 2
                continue
            if c == q:
                q = None
            else:
                cur += c
            i += 1
            continue
        if c in "\"'" and not in_tok:
            q, in_tok = c, True
        elif c in " \t":
            if in_tok:
                out.append(cur)
                cur, in_tok = "", False
        else:
            cur += c
            in_tok = True
        i += 1
    if in_tok:
        out.append(cur)
    return out


def base_name(p):
    return re.split(r"[\\/]", p.strip("\"'"))[-1]


def strip_exe(n):
    return re.sub(r"\.exe$", "", n, flags=re.I)


# ---------------------------------------------------------------- shortening
PATH_RULES = [
    (re.compile(r"[A-Za-z]:(?:\\\\|\\|/)[^\s\"']*?(?:\\\\|\\|/)arduino(?:\\\\|\\|/)sketches(?:\\\\|\\|/)[0-9A-F]{32}"), "{build}"),
    (re.compile(r"/[^\s\"']*?/arduino/sketches/[0-9A-F]{32}"), "{build}"),
    (re.compile(r"[A-Za-z]:(?:\\\\|\\|/)[^\s\"']*?(?:\\\\|\\|/)arduino(?:\\\\|\\|/)cores(?:\\\\|\\|/)[A-Za-z0-9_]+"), "{core-cache}"),
    (re.compile(r"/[^\s\"']*?/arduino/cores/[A-Za-z0-9_]+"), "{core-cache}"),
    (re.compile(r"[A-Za-z]:(?:\\\\|\\|/)[^\s\"']*?Arduino15"), "{Arduino15}"),
    (re.compile(r"/[^\s\"']*?/(?:\.arduino15|Arduino15)"), "{Arduino15}"),
    (re.compile(r"/(?:tmp|var/folders/[^\s\"']*?/T)/[0-9]{6,}"), "{tmp}"),
]
ARG_RULES = [
    # the path must start at a drive letter or "/", so option prefixes such as
    # -I, -L, @ or -Wl,--Map= stay in front of the placeholder
    (re.compile(r"^(.*?)(?:[A-Za-z]:|/)[^\"']*?[\\/]arduino[\\/]sketches[\\/][0-9A-F]{32}"), "{build}"),
    (re.compile(r"^(.*?)(?:[A-Za-z]:|/)[^\"']*?[\\/]arduino[\\/]cores[\\/][A-Za-z0-9_]+"), "{core-cache}"),
    (re.compile(r"^(.*?)(?:[A-Za-z]:|/)[^\"']*?(?:\.arduino15|Arduino15)(?=[\\/]|$)"), "{Arduino15}"),
    (re.compile(r"^(.*?)(?:/private)?/(?:tmp|var/folders/[^\"']*?/T)/[0-9]{6,}"), "{tmp}"),
    (re.compile(r"^(.*?)[A-Za-z]:[^\"']*?[\\/]Temp[\\/][0-9]{6,}"), "{tmp}"),
]


def shorten_paths(s):
    for rx, tag in PATH_RULES:
        s = rx.sub(tag, s)
    return s


def shorten_arg(a):
    for rx, tag in ARG_RULES:
        a = rx.sub(lambda m, tag=tag: m.group(1) + tag, a, count=1)
    return a


def join_args(args, shorten):
    out = []
    for a in args:
        v = shorten_paths(shorten_arg(a)) if shorten else a
        out.append('"' + v.replace('"', '\\"') + '"' if re.search(r"\s", v) else v)
    return " ".join(out)


# ---------------------------------------------------------------- phases
HEADERS = [
    (re.compile(r"^Detecting libraries used"), "libraries"),
    (re.compile(r"^Generating function prototypes"), "prototypes"),
    (re.compile(r"^Compiling sketch"), "sketch"),
    (re.compile(r"^Compiling libraries"), "compile-libraries"),
    (re.compile(r'^Compiling library "'), "compile-libraries"),
    (re.compile(r"^Compiling core"), "core"),
    (re.compile(r"^Linking everything together"), "link"),
]
PHASES = {
    "prebuild": (1, "Pre-build hooks"),
    "libraries": (2, "Library detection"),
    "prototypes": (3, "Prototype generation"),
    "sketch": (4, "Compile the sketch"),
    "compile-libraries": (5, "Compile libraries"),
    "core": (6, "Compile the Arduino core"),
    "link": (7, "Link"),
    "postlink": (8, "Post-link: images"),
    "size": (9, "Size report"),
    "upload": (10, "Upload"),
}
ROLE = {
    "gcc": "GNU C/C++ compiler driver for the Xtensa ESP32-S3 (preprocess, compile, link)",
    "gcc-ar": "archiver: packs the compiled core files into core.a",
    "ctags": "lists the functions in your sketch for prototype generation",
    "esptool": "Espressif's image and flashing tool",
    "flasher": "core wrapper around esptool (fast reflash via --diff-with)",
    "gen_esp32part": "turns partitions.csv into the binary partition table",
    "size": "reports section sizes of the ELF",
    "shell": "shell running a small hook script of the ESP32 core",
    "cp": "copies a file",
}
NOT_COMMAND = re.compile(
    r"^(FQBN:|Using |Detecting |Generating |Compiling |Linking |Archiving |Sketch uses|Global variables|"
    r"Used (platform|library)|Multiple libraries|Error|Warning|esptool v|Serial port|Connecting|Connected|"
    r"Chip type|Features|Crystal|USB mode|MAC|Uploading|Running|Stub|Changing|Changed|Configuring|"
    r"Flash will|Compressed|Writing|Wrote|Hash of|Hard resetting|Leaving|Verifying|Merged|Creating|"
    r"Successfully|New upload port|Sketch|A fatal|Failed|For troubleshooting)")


def looks_like_command(t):
    if not t or NOT_COMMAND.match(t):
        return False
    if re.match(r'^"?(?:[A-Za-z]:[\\/]|/)', t):
        return True
    if re.match(r'^"?(python3?|py|cmd|bash|sh|env)(\.exe)?"?\s', t):
        return True
    return bool(re.match(r'^"?[^\s"]*(esptool|flasher|gen_esp32part|xtensa-[a-z0-9-]+|riscv32-[a-z0-9-]+)(\.exe)?"?\s', t))


def identify(argv):
    first = strip_exe(base_name(argv[0]))
    info = {"program": first, "tool": first, "script": None, "via": None}
    if first == "env" and len(argv) > 1:
        info["program"] = first = strip_exe(base_name(argv[1]))
        info["via"] = "env"
        argv = argv[1:]
    if first in ("bash", "sh") and len(argv) > 1 and argv[1] == "-c":
        info["tool"] = "shell"
        info["script"] = " ".join(argv[2:])
    elif first == "cmd" and len(argv) > 1 and argv[1].lower() == "/c":
        info["tool"] = "shell"
        info["script"] = " ".join(argv[2:])
    elif re.match(r"^python[0-9.]*$", first) and len(argv) > 1:
        info["script"] = base_name(argv[1])
        info["tool"] = re.sub(r"\.py$", "", info["script"])
    elif first in ("flasher", "gen_esp32part", "ctags"):
        info["tool"] = first
    elif first.endswith("-gcc-ar"):
        info["tool"] = "gcc-ar"
    elif first.endswith("-size"):
        info["tool"] = "size"
    elif re.search(r"-(g\+\+|gcc|c\+\+)$", first):
        info["tool"] = "gcc"
    elif first.startswith("esptool"):
        info["tool"] = "esptool"
    elif first in ("cp", "copy"):
        info["tool"] = "cp"
    return info


def classify(info, argv, header):
    joined = " ".join(argv)
    tool = info["tool"]
    if tool == "flasher" or re.search(r"write[-_]flash", joined):
        return "upload"
    if tool == "size":
        return "size"
    if tool == "gen_esp32part":
        return "postlink"
    if tool == "esptool":
        return "postlink" if re.search(r"merge[-_]bin|elf2image", joined) else "upload"
    if tool == "ctags":
        return "prototypes"
    if tool == "gcc-ar":
        return "core"
    if tool == "gcc":
        if re.search(r"\.elf(\s|$)", joined) and "--start-group" in joined:
            return "link"
        if header:
            return header
        return "libraries" if "-E" in argv else "sketch"
    if tool in ("shell", "cp"):
        if header in ("link", "postlink"):
            return "postlink"
        return header if header in ("libraries", "core") else "prebuild"
    return header or "prebuild"


def arg_start(cmd):
    i = 1
    if cmd["via"] == "env":
        i += 1
    if cmd["tool"] == "shell":
        i += 1
    elif re.match(r"^python", cmd["program"]) and cmd["script"]:
        i += 1
    return i


def display_name(cmd):
    if cmd["tool"] == "shell":
        return ("/usr/bin/env " if cmd["via"] == "env" else "") + cmd["program"] + (" /c" if cmd["program"] == "cmd" else " -c")
    if re.match(r"^python", cmd["program"]) and cmd["script"]:
        return cmd["program"] + " " + cmd["script"]
    return cmd["program"]


def parse(text):
    header = None
    commands, notes = [], {"fqbn": None, "platform": None, "sizes": []}
    for n, raw in enumerate(text.replace("\r\n", "\n").replace("\r", "\n").split("\n"), 1):
        t = re.sub(r"\x1b\[[0-9;]*m", "", raw).strip()
        hit = next((ph for rx, ph in HEADERS if rx.match(t)), None)
        if hit:
            header = hit
            continue
        m = re.match(r"^FQBN:\s*(\S+)", t)
        if m:
            notes["fqbn"] = m.group(1)
            continue
        if re.match(r"^(Sketch uses|Global variables use)", t):
            notes["sizes"].append(t)
            continue
        m = re.match(r"^([a-z0-9_-]+:[a-z0-9_-]+)\s+(\d[\w.\-]*)\s+(\S+)", t, re.I)
        if m and "hardware" in m.group(3):
            notes["platform"] = m.group(1) + " " + m.group(2)
            continue
        if not looks_like_command(t):
            continue
        argv = tokenize(t)
        if not argv:
            continue
        info = identify(argv)
        phase = classify(info, argv, header)
        if info["tool"] == "gcc" and phase == "link":
            header = "postlink"
        if info["tool"] == "size":
            header = "size"
        cmd = dict(info, index=len(commands) + 1, line=n, argv=argv, phase=phase)
        commands.append(cmd)
    return commands, notes


def pattern_of(cmd, shorten):
    per_file = cmd["phase"] in ("core", "compile-libraries")
    args = []
    for a in cmd["argv"][arg_start(cmd):]:
        if per_file and re.search(r"\.(c|cpp|cc|S)$", a):
            args.append("<source file>")
        elif per_file and re.search(r"\.(c|cpp|cc|S)\.o$", a):
            args.append("<object file>")
        elif per_file and re.search(r"\.(c|cpp|cc|S)\.d$", a):
            args.append("<dep file>")
        else:
            args.append(shorten_paths(shorten_arg(a)) if shorten else a)
    return display_name(cmd) + " " + join_args(args, False)


# ---------------------------------------------------------------- short explanations
EXPLAIN = {
    "-c": "compile only, do not link (produce a .o object file)",
    "-E": "run only the preprocessor",
    "-CC": "keep comments in the preprocessor output",
    "-x": "next word sets the input language",
    "-w": "hide all warnings",
    "-Os": "optimize for size",
    "-MMD": "also write a .d dependency file (headers used)",
    "-MF": "next word: name of the dependency file",
    "-o": "next word: output file",
    "-iprefix": "next word: base path for the -iwithprefixbefore entries",
    "-Werror=return-type": "missing return value is an error",
    "elf2image": "esptool command: ELF -> flashable image",
    "merge-bin": "esptool command: merge all images into one file",
    "write-flash": "esptool command: write images to flash",
    "-z": "compress data during transfer",
    "--chip": "next word: chip type",
    "--port": "next word: serial port",
    "--baud": "next word: baud rate",
    "--before": "next word: reset method before flashing",
    "--after": "next word: reset method after flashing",
    "--flash-mode": "next word: SPI flash mode",
    "--flash-freq": "next word: SPI flash clock",
    "--flash-size": "next word: flash size",
    "--elf-sha256-offset": "next word: where the ELF SHA-256 is stored in the image",
    "--pad-to-size": "next word: pad merged image to this size",
    "--esptool": "flasher: next word is the esptool path",
    "--build-dir": "flasher: next word is the build folder (for fast reflash)",
    "0x0": "offset of the 2nd-stage bootloader (ESP32-S3)",
    "0x8000": "offset of the partition table",
    "0xe000": "offset of boot_app0.bin (OTA data)",
    "0x10000": "offset of the application (your sketch)",
    "cr": "ar: create archive, insert/replace member",
    "-A": "size: System V format, one line per section",
    "-q": "quiet",
}


def explain(arg):
    if arg in EXPLAIN:
        return EXPLAIN[arg]
    if arg.startswith("-D"):
        return "define macro " + arg[2:]
    if arg.startswith("-I"):
        return "add include folder"
    if arg.startswith("-L"):
        return "add library search folder"
    if arg.startswith("-l"):
        return "link library lib%s.a" % arg[2:]
    if arg.startswith("@"):
        return "response file: read more options from " + base_name(arg[1:])
    if arg.startswith("-Wl,"):
        return "option for the linker: " + arg[4:]
    if arg.startswith("-std="):
        return "language standard " + arg[5:]
    if re.search(r"\.(c|cpp|S|merged)$", arg):
        return "input source file"
    if arg.endswith(".o"):
        return "object file"
    if arg.endswith(".elf"):
        return "ELF file"
    if arg.endswith(".bin"):
        return "binary image"
    return ""


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("logfile", help="text file with the verbose build output, or - for stdin")
    ap.add_argument("--full", action="store_true", help="list every command instead of merging identical patterns")
    ap.add_argument("--csv", action="store_true", help="CSV output (every command)")
    ap.add_argument("--explain", type=int, metavar="N", help="explain each parameter of command number N")
    ap.add_argument("--no-shorten", action="store_true", help="keep full paths")
    args = ap.parse_args()

    text = sys.stdin.read() if args.logfile == "-" else open(args.logfile, encoding="utf-8", errors="replace").read()
    commands, notes = parse(text)
    shorten = not args.no_shorten
    if not commands:
        sys.exit("No commands found. Did you enable 'Show verbose output during compile' in the IDE settings?")

    if args.explain:
        cmd = next((c for c in commands if c["index"] == args.explain), None)
        if not cmd:
            sys.exit("There is no command #%d (found %d)." % (args.explain, len(commands)))
        print("#%d  %s  [%s]" % (cmd["index"], display_name(cmd), PHASES[cmd["phase"]][1]))
        if cmd["tool"] == "shell":
            script = join_args(cmd["argv"][arg_start(cmd):], shorten)
            print("  shell script run by the ESP32 core (a build hook from platform.txt):")
            print("  " + script)
            return
        for a in cmd["argv"][arg_start(cmd):]:
            shown = shorten_paths(shorten_arg(a)) if shorten else a
            print("  %-60s %s" % (shown if len(shown) <= 60 else shown[:57] + "...", explain(a)))
        return

    if args.csv:
        w = csv.writer(sys.stdout)
        w.writerow(["#", "phase", "program", "parameters"])
        for c in commands:
            w.writerow([c["index"], PHASES[c["phase"]][1], display_name(c), join_args(c["argv"][arg_start(c):], shorten)])
        return

    out = io.StringIO()
    if notes["fqbn"]:
        out.write("Board (FQBN): `%s`  \n" % notes["fqbn"])
    if notes["platform"]:
        out.write("Platform: `%s`  \n" % notes["platform"])
    for s in notes["sizes"]:
        out.write(s + "  \n")
    out.write("\n### Programs called\n\n| Program | Calls | Role | Build phases |\n|---|---:|---|---|\n")
    progs = {}
    for c in commands:
        p = progs.setdefault(display_name(c), {"count": 0, "tool": c["tool"], "phases": set()})
        p["count"] += 1
        p["phases"].add(c["phase"])
    for name, p in progs.items():
        phases = ", ".join(PHASES[x][1] for x in sorted(p["phases"], key=lambda x: PHASES[x][0]))
        out.write("| `%s` | %d | %s | %s |\n" % (name.replace("|", "\\|"), p["count"], ROLE.get(p["tool"], ""), phases))
    if args.full:
        out.write("\n### Every command with all parameters\n\n| # | Phase | Program | Parameters |\n|---:|---|---|---|\n")
        for c in commands:
            out.write("| %d | %s | `%s` | `%s` |\n" % (c["index"], PHASES[c["phase"]][1], display_name(c),
                                                    join_args(c["argv"][arg_start(c):], shorten).replace("|", "\\|")))
    else:
        out.write("\n### Distinct calls (same pattern merged, file names as placeholders)\n\n| Phase | Calls | Command with parameters |\n|---|---:|---|\n")
        seen = {}
        order = []
        for c in commands:
            key = pattern_of(c, False)
            if key not in seen:
                seen[key] = {"count": 0, "first": c}
                order.append(key)
            seen[key]["count"] += 1
        order.sort(key=lambda k: (PHASES[seen[k]["first"]["phase"]][0], seen[k]["first"]["index"]))
        for k in order:
            first = seen[k]["first"]
            out.write("| %s | %d | `%s` |\n" % (PHASES[first["phase"]][1], seen[k]["count"],
                                               pattern_of(first, shorten).replace("|", "\\|")))
    if shorten:
        out.write("\nPath placeholders: {Arduino15} = Arduino data folder, {build} = temporary build folder "
                  "of this sketch, {core-cache} = cached core.a, {tmp} = temporary folder.\n")
    sys.stdout.write(out.getvalue())


if __name__ == "__main__":
    main()
