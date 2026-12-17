"""Check the Git index, including changes staged but not committed."""
import json
from pathlib import Path
import re
import subprocess
import sys

blocked = re.compile(
    r"(^|/)(build|dist|logs|recompdata|\.support|disc|original|generated|states|ms0|PSP_GAME|"
    r"HANDOFF\.md|fingerprint\.txt|launcher\.ini|crimsongem|\.env.*)(/|$)|"
    r"\.(iso|cso|chd|bin|prx|pbp|elf|dat|pmf|rgs|bmp|sav|sfo|exe|dll|a|so|o|zip|7z|gz|AppImage|key|pem|log)$|"
    r"/(native_unity_|func_|shard_)\w+\.cpp$", re.I)
entries = subprocess.check_output(["git", "ls-files", "-s", "-z"]).split(b"\0")
objects = {}
for entry in filter(None, entries):
    metadata, name = entry.decode().split("\t", 1)
    mode, oid, stage = metadata.split()
    if blocked.search(name) or stage != "0":
        sys.exit("Review staged path " + name)
    if name == "toolchain/pspdecrypt" and mode == "160000":
        continue
    if mode not in {"100644", "100755"}:
        sys.exit("Unexpected file type " + name)
    objects[name] = oid

with subprocess.Popen(["git", "cat-file", "--batch"], stdin=subprocess.PIPE,
                      stdout=subprocess.PIPE) as git:
    for name, oid in objects.items():
        git.stdin.write(oid.encode() + b"\n")
        git.stdin.flush()
        size = int(git.stdout.readline().split()[2])
        content = git.stdout.read(size)
        git.stdout.read(1)
        if b"\0" in content or re.search(rb"/(?:mnt/Main|home/neonlightning)/", content):
            sys.exit("Binary or private path in " + name)
        if name == "recomplauncher.json":
            profile = json.loads(content)
        if name == "game/project.toml":
            project = content.decode()
        if name == "tools/release/Build.cpp":
            builder = re.sub(r'"\s*"', '', content.decode())
        if name == "scripts/build-game.sh":
            dev_builder = content.decode()
    git.stdin.close()
fingerprint = re.search(r'input_sha256 = "([0-9a-f]{64})"', project)
if not fingerprint or any(fingerprint[1] not in source for source in (builder, dev_builder)):
    sys.exit("Inconsistent ISO fingerprint")
if profile["prepare"]["program"] != profile["start"]["program"]:
    sys.exit("Setup and play must use the same programs")
if len(sys.argv) > 1:
    import jsonschema
    jsonschema.validate(profile, json.loads(Path(sys.argv[1]).read_text()))
print("Checked", len(objects), "source files and RecompLauncher entry points")
