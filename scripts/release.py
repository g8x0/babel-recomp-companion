#!/usr/bin/env python3
"""Cut a release in one command (Windows, on the owner's machine).

    python scripts/release.py 0.4.11 notes.md            # everything
    python scripts/release.py 0.4.11 notes.md --dry-run  # stop before commit/push/release

notes.md holds the bullets for "## New in <version>" (Markdown, no heading).

What it does, stopping at the first failure:
  1. checks the tree is clean, on main and in step with origin;
  2. writes VERSION and the README's "Current build" line;
  3. builds the game (--build, default the owner's native build directory) and
     checks the executable carries the new version;
  4. runs the quick tests and checks the Companion launcher is current;
  5. packages the Windows zip with the GaiaLabs data (scripts/package_release.py);
  6. smoke-tests the zip: RecompLauncher's file unchanged, the game boots from
     the player's ROM to frame 1500 at full speed (headless, no controllers);
  7. commits "Version <v>: <title>" and pushes;
  8. creates the GitHub release (Latest) with the Windows zip and notes built
     from the previous release's;
  9. runs .local/release-hooks/after-release.* if present (the website button;
     kept out of the repository because it names a private server).

Publishing the release starts .github/workflows/platforms.yml, which builds
Linux and the universal Mac package and attaches them by itself. Nothing to
watch here; the Actions page shows the run.
"""
from __future__ import annotations

import argparse
import hashlib
import json
import os
import re
import shutil
import subprocess
import sys
import zipfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
REPO = "rages4calm/babel-recomp-companion"
DEFAULT_BUILD = ROOT / ".local/batch-001/sdk-update/build"
DEFAULT_GAIALABS = ROOT / ".local/batch-001/release/gaialabs"
DEFAULT_ROM = ROOT / "Illusion of Gaia (USA).sfc"
COMPANION_BIN = ROOT / "companion/bin/Release/net8.0-windows"
PLATFORM_LINE = ("- Linux and macOS downloads (Linux, and one Mac download for both Apple Silicon "
                 "and Intel) are added below automatically, usually within half an hour.")


def step(text: str) -> None:
    print(f"\n== {text}", flush=True)


def run(cmd: list[str], *, cwd: Path = ROOT, capture: bool = False, env: dict | None = None) -> str:
    r = subprocess.run(cmd, cwd=cwd, text=True, capture_output=capture, env=env)
    if r.returncode != 0:
        if capture:
            sys.stderr.write((r.stdout or "") + (r.stderr or ""))
        raise SystemExit(f"failed: {' '.join(str(c) for c in cmd)}")
    return r.stdout if capture else ""


def git(*args: str) -> str:
    return run(["git", *args], capture=True).strip()


def replace_once(path: Path, old: str, new: str) -> None:
    text = path.read_text(encoding="utf-8")
    if text.count(old) != 1:
        raise SystemExit(f"{path.name}: expected exactly one {old!r}")
    path.write_text(text.replace(old, new), encoding="utf-8", newline="")


def check_tree(version: str) -> str:
    step("Checking the repository")
    if git("branch", "--show-current") != "main":
        raise SystemExit("not on main")
    dirty = [l for l in git("status", "--porcelain").splitlines() if l.strip()]
    if dirty:
        raise SystemExit("uncommitted changes:\n" + "\n".join(dirty))
    run(["git", "fetch", "-q", "--tags", "origin"])
    if git("rev-parse", "HEAD") != git("rev-parse", "origin/main"):
        raise SystemExit("main is not in step with origin/main (pull or push first)")
    if git("tag", "-l", f"v{version}"):
        raise SystemExit(f"v{version} already exists")
    previous = (ROOT / "VERSION").read_text(encoding="ascii").strip()
    key = lambda v: tuple(int(x) for x in re.findall(r"\d+", v)[:3])
    if key(version) <= key(previous):
        raise SystemExit(f"{version} is not newer than {previous}")
    print(f"main is clean; {previous} -> {version}")
    return previous


def bump(version: str, previous: str) -> None:
    step("Writing the version")
    (ROOT / "VERSION").write_text(version + "\n", encoding="ascii", newline="")
    replace_once(ROOT / "README.md", f"**Current build:** `{previous}`", f"**Current build:** `{version}`")


def build(build_dir: Path, version: str) -> None:
    step("Building the game")
    run(["cmake", str(build_dir)], capture=True)
    run(["cmake", "--build", str(build_dir), "--config", "Release"])
    exe = (build_dir / "babel-recomp.exe").read_bytes()
    if f"\0{version}\0".encode() not in exe:
        raise SystemExit(f"babel-recomp.exe does not carry version {version}")
    print("babel-recomp.exe carries", version)


def tests(previous: str) -> None:
    step("Quick tests")
    for script in ("test_package_release.py", "test_iog_hints.py", "test_iog_map_ui.py"):
        out = run([sys.executable, str(ROOT / "scripts" / script)], capture=True)
        print(script, "->", (out.strip().splitlines() or ["ok"])[-1])
    step("Companion launcher")
    feed = ROOT.parent / "CompanionLauncher/packages/Companion.Launcher.Core.0.2.0.nupkg"
    if feed.exists():
        out = run(["powershell", "-NoProfile", "-Command", "& .\\build.ps1 -Test"], cwd=ROOT / "companion", capture=True)
        if '"passed":true' not in out:
            raise SystemExit("Companion tests did not pass")
        print("built and tested")
    else:
        changed = git("log", "--oneline", f"v{previous}..HEAD", "--", "companion")
        if changed:
            raise SystemExit("the launcher changed but its 0.2.0 packages are not built "
                             "(CompanionLauncher/packages); cannot rebuild it:\n" + changed)
        if not (COMPANION_BIN / "illusion-of-gaia.Companion.exe").exists():
            raise SystemExit("no launcher build in companion/bin")
        print(f"unchanged since v{previous}; using the existing build")


def package(build_dir: Path, gaialabs: Path, version: str) -> Path:
    step("Packaging the Windows zip")
    dist = ROOT / "dist"
    for old in dist.glob("babel-recomp-*-windows-x86_64.zip*"):
        old.unlink()
    run([sys.executable, str(ROOT / "scripts/package_release.py"), "--native", "--companion", str(COMPANION_BIN),
         "--gaialabs", str(gaialabs), str(build_dir), "windows-x86_64"])
    archive = dist / f"babel-recomp-{version}-windows-x86_64.zip"
    if not archive.exists():
        raise SystemExit(f"{archive.name} was not made")
    return archive


def smoke(archive: Path, rom: Path) -> None:
    step("Smoke test")
    work = ROOT / ".local/release-smoke"
    shutil.rmtree(work, ignore_errors=True)
    work.mkdir(parents=True)
    try:
        with zipfile.ZipFile(archive) as z:
            z.extractall(work)
        top = work / archive.name.removesuffix(".zip")
        if json.loads((top / "recomplauncher.json").read_text(encoding="utf-8")) != \
                json.loads((ROOT / "recomplauncher.json").read_text(encoding="utf-8")):
            raise SystemExit("recomplauncher.json in the zip differs from the repository")
        print("recomplauncher.json unchanged")
        if not rom.exists():
            raise SystemExit(f"no ROM at {rom} (pass --rom)")
        (top / "config.ini").write_text("[GamepadMap]\nEnableGamepad1 = false\n[Sound]\nEnableAudio = 0\n")
        env = dict(os.environ, SDL_AUDIODRIVER="dummy")
        r = subprocess.run([str(top / "babel-recomp.exe"), "--no-launcher", "--rom", str(rom),
                            "--exit-at-frame", "1500"], cwd=top, text=True, capture_output=True,
                           env=env, timeout=240)
        log = r.stdout + r.stderr
        fps = re.search(r"fps=([0-9.]+)", log)
        if r.returncode != 0 or not fps or float(fps.group(1)) < 55:
            sys.stderr.write(log[-3000:])
            raise SystemExit(f"the game did not run cleanly (exit {r.returncode})")
        print(f"boots and runs 1500 frames at {float(fps.group(1)):.1f} fps")
    finally:
        shutil.rmtree(work, ignore_errors=True)


def commit(version: str, title: str) -> None:
    step("Commit and push")
    files = [f for f in ("VERSION", "README.md", "OPEN-WORK.md", "HANDOFF.md") if git("status", "--porcelain", f)]
    run(["git", "add", *files])
    run(["git", "commit", "-q", "-m", f"Version {version}: {title}"])
    run(["git", "push", "-q", "origin", "main"])
    print(git("log", "--oneline", "-1"))


def notes(version: str, previous: str, new_items: str) -> str:
    body = run(["gh", "release", "view", f"v{previous}", "-R", REPO, "--json", "body", "--jq", ".body"],
               capture=True).rstrip() + "\n"
    body = body.replace(f"Companion {previous}**", f"Companion {version}**", 1)
    body = body.replace(f"`babel-recomp-{previous}-windows-x86_64` folder", f"`babel-recomp-{version}-windows-x86_64` folder", 1)
    head = f"## New in {previous}"
    if body.count(head) != 1:
        raise SystemExit(f"the v{previous} notes have no single '{head}' section")
    # The previous section keeps its features but loses its download line.
    a = body.index(head)
    rest = body[a:].replace(head, f"## {previous}", 1)
    rest = "\n".join(l for l in rest.split("\n")
                     if not (l.startswith("- Linux") and ("attached below" in l or "added below" in l or "follow below" in l)))
    section = f"## New in {version}\n\n{new_items.strip()}\n{PLATFORM_LINE}\n\n"
    return body[:a] + section + rest


def release(version: str, title: str, text: str, archive: Path) -> None:
    step("GitHub release")
    path = ROOT / ".local/release-notes.md"
    path.write_text(text, encoding="utf-8")
    try:
        run(["gh", "release", "create", f"v{version}", "-R", REPO, "--target", git("rev-parse", "HEAD"),
             "--title", f"Illusion of Gaia Companion {version}", "--notes-file", str(path), "--latest",
             str(archive), str(archive) + ".sha256"])
    finally:
        path.unlink(missing_ok=True)
    assets = json.loads(run(["gh", "release", "view", f"v{version}", "-R", REPO, "--json", "assets"], capture=True))
    digest = "sha256:" + hashlib.sha256(archive.read_bytes()).hexdigest()
    if not any(a["name"] == archive.name and a.get("digest") == digest for a in assets["assets"]):
        raise SystemExit("the uploaded Windows zip does not match the local one")
    print(f"https://github.com/{REPO}/releases/tag/v{version}")
    print(f"Linux and Mac: https://github.com/{REPO}/actions/workflows/platforms.yml")


def hooks(version: str) -> None:
    for hook in sorted((ROOT / ".local/release-hooks").glob("after-release.*")):
        step(f"Hook {hook.name}")
        cmd = ["bash", str(hook), version] if hook.suffix == ".sh" else [sys.executable, str(hook), version]
        run(cmd)


def main() -> None:
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("version")
    p.add_argument("notes", type=Path, help="Markdown bullets for 'New in <version>'")
    p.add_argument("--title", help="short commit title (default: the first bullet's bold text)")
    p.add_argument("--build", type=Path, default=DEFAULT_BUILD)
    p.add_argument("--gaialabs", type=Path, default=DEFAULT_GAIALABS)
    p.add_argument("--rom", type=Path, default=DEFAULT_ROM)
    p.add_argument("--dry-run", action="store_true", help="stop before commit, push and release")
    a = p.parse_args()
    if not re.fullmatch(r"\d+\.\d+\.\d+", a.version):
        raise SystemExit("version must be X.Y.Z")
    items = a.notes.read_text(encoding="utf-8")
    title = a.title or (re.search(r"\*\*(.+?)\*\*", items) or re.search(r"-\s*(.+)", items)).group(1).rstrip(".")
    previous = check_tree(a.version)
    bump(a.version, previous)
    try:
        build(a.build, a.version)
        tests(previous)
        archive = package(a.build, a.gaialabs, a.version)
        smoke(archive, a.rom)
        text = notes(a.version, previous, items)
    except BaseException:
        if a.dry_run:
            raise
        print("\nStopped before anything was committed; VERSION and README.md are left bumped.", file=sys.stderr)
        raise
    if a.dry_run:
        step("Dry run: stopping here")
        print(f"{archive.name} is ready; VERSION and README.md are bumped (git checkout -- VERSION README.md undoes it).")
        print("\n--- release notes preview ---\n" + text[:1500])
        return
    commit(a.version, title)
    release(a.version, title, text, archive)
    hooks(a.version)
    step(f"Done: v{a.version} is out. Linux and Mac attach themselves.")


if __name__ == "__main__":
    main()
