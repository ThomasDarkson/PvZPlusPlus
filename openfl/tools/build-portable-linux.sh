#!/usr/bin/env bash
set -euo pipefail
root=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/../.." && pwd)
engine= jobs=4 image=pvz-portable-lime:glibc228 limit=2.27 rebuild=0 refresh=0 clean=0 report=0
jit_version=0.1.6 sysinfo_version=1.2.1
usage() { cat <<'HELP'
Usage: bash openfl/tools/build-portable-linux.sh
Do NOT run this as root! If Docker complains, follow "Manage Docker as a non-root user":
https://docs.docker.com/engine/install/linux-postinstall/
HELP
}
while (($#)); do
 case "$1" in
 --jobs) jobs=${2:?}; shift 2;;
 --engine) engine=${2:?}; shift 2;;
 --image) image=${2:?}; shift 2;;
 --max-glibc) limit=${2:?}; shift 2;;
 --rebuild-image) rebuild=1; shift;;
 --refresh-deps) refresh=1; shift;;
 --clean) clean=1; shift;;
 --report) report=1; shift;;
 -h|--help) usage; exit 0;;
 *) echo "Unknown argument: $1" >&2; exit 2;;
 esac
done
[[ $jobs =~ ^[1-9][0-9]*$ && ( $limit == 2.27 || $limit == 2.28 ) ]] || { usage >&2; exit 2; }
[[ $(uname -m) == x86_64 ]] || { echo '64-Bit Linux is required' >&2; exit 1; }
if [[ -z $engine ]]; then
 for e in docker podman; do if command -v "$e" >/dev/null; then engine=$e; break; fi; done
fi
[[ $engine == docker || $engine == podman ]] && command -v "$engine" >/dev/null || { echo 'Docker is required' >&2; exit 1; }
command -v python3 >/dev/null || { echo 'python3 is required' >&2; exit 1; }
rt="$root/openfl/runtime-linux"
for f in lime.ndll lime.ndll.original libSDL3.so.0 libSDL3_ttf.so.0 libportaudio.so.2 libpvz_codecs.so libbass.so; do
 [[ -f $rt/$f ]] || { echo "Missing runtime input: $rt/$f" >&2; exit 1; }
done
if cmp -s "$rt/lime.ndll" "$rt/lime.ndll.original"; then echo 'Portable and original Lime must be distinct.' >&2; exit 1; fi
out="$root/export/linux"
mkdir -p "$out"
command -v flock >/dev/null || { echo 'flock is required' >&2; exit 1; }
exec 9>"$out/.build.lock"
flock -n 9 || { echo 'Another build is running' >&2; exit 1; }
stage="$out/.portable-build"
mkdir -p "$stage"
log() { if ((report)); then tee "$stage/$1"; else cat; fi; }
exp="$root/export/linux"; dest="$exp/bin"; prev="$exp/.bin.previous"
if [[ ! -e $dest && -d $prev ]]; then mv "$prev" "$dest"; fi
if [[ ! -e $out/reports && -d $out/.reports.previous ]]; then
 mv "$out/.reports.previous" "$out/reports"
fi
rm -rf -- "$stage/bin" "$stage/image" "$stage/publish-reports"
rm -f -- "$stage/"*.log "$stage/"*-report.txt "$stage/lime-before-overlay.txt"

if ((rebuild)) || ! "$engine" image inspect "$image" >/dev/null 2>&1; then
 mkdir -p "$stage/image"
 cat > "$stage/image/Dockerfile" <<'DOCKERFILE'
ARG BASE_IMAGE=quay.io/pypa/manylinux_2_28_x86_64:latest
FROM ${BASE_IMAGE}
RUN dnf -y install git curl tar gzip gcc gcc-c++ make cmake clang pkgconf-pkg-config \
    libX11-devel libXext-devel libXcursor-devel libXi-devel libXfixes-devel \
    libXrandr-devel libXScrnSaver-devel libXinerama-devel libxkbcommon-devel libXtst-devel \
    mesa-libGL-devel mesa-libEGL-devel mesa-libGLES-devel mesa-libGLU-devel \
    wayland-devel wayland-protocols-devel alsa-lib-devel pulseaudio-libs-devel \
    libdrm-devel dbus-devel systemd-devel epel-release && \
    dnf -y install nekovm && dnf clean all
RUN dnf -y install nekovm-devel pcre2-devel zlib-devel mbedtls-devel patch diffutils unzip which m4 autoconf && dnf clean all
RUN curl -fsSL --retry 3 https://github.com/ocaml/opam/releases/download/2.2.0/opam-2.2.0-x86_64-linux -o /usr/local/bin/opam && \
    echo '3790ab9076fc2a7060a588a51e0af8ead536a9a1235371b8641b0c6200ad49066a8ad4b9b5f8c510ba274e54f48c2f3f007e3e1ac13161c3d5b16c22ba342d5a  /usr/local/bin/opam' | sha512sum -c - && chmod 755 /usr/local/bin/opam && opam --version
RUN opam init --bare --disable-sandboxing --no-setup --yes && \
    opam switch create haxe-build ocaml-base-compiler.5.2.0 --yes --jobs=4
RUN git clone --branch 4.3.6 --depth 1 --recurse-submodules https://github.com/HaxeFoundation/haxe.git /opt/haxe-source
WORKDIR /opt/haxe-source
RUN dnf -y install rsync && dnf clean all
RUN opam pin add haxe . --kind=path --no-action --yes && \
    opam install haxe extlib.1.7.9 --deps-only --yes --jobs=4 && \
    opam install extlib.1.7.9 --yes && \
    opam exec -- make haxe && opam exec -- make haxelib && \
    make install INSTALL_DIR=/opt/haxe
ENV PATH=/opt/haxe/bin:$PATH
ENV HAXE_STD_PATH=/opt/haxe/share/haxe/std
WORKDIR /
RUN haxe --version && neko -version && haxelib version
DOCKERFILE
 "$engine" build --platform linux/amd64 -t "$image" "$stage/image" 2>&1 | log image.log
fi
cat > "$stage/build.sh" <<'BUILD'
set -euo pipefail
umask 022
jobs=$1; limit=$2; refresh=$3; clean=$4; image_id=$5; jit_version=$6; sysinfo_version=$7
[[ $(getconf GNU_LIBC_VERSION) == 'glibc 2.28' ]] || { echo 'Expected glibc 2.28' >&2; exit 1; }
export HOME=/stage/home HXCPP_COMPILE_THREADS="$jobs"
if ((refresh)); then rm -rf /stage/haxelib; fi
mkdir -p "$HOME" /stage/haxelib /stage/project
haxelib setup /stage/haxelib
ensure_lib() {
 local name=$1 ver=$2 dir="/stage/haxelib/${1,,}/${2//./,}"
 if python3 - "$dir/haxelib.json" "$name" "$ver" <<'PYCACHE'
import json, sys
try:
    with open(sys.argv[1]) as f: data = json.load(f)
    assert data['name'].lower() == sys.argv[2].lower()
    assert data['version'] == sys.argv[3]
except (OSError, ValueError, KeyError, AssertionError):
    sys.exit(1)
PYCACHE
 then
  echo "Reusing $name $ver"
 else
  echo "Installing $name $ver"
  haxelib install "$name" "$ver" --always
 fi
}
ensure_lib hxcpp 4.3.2
ensure_lib lime 8.3.2
ensure_lib openfl 9.5.2
ensure_lib hxcpp_JIT "$jit_version"
ensure_lib HxSysInfo "$sysinfo_version"
haxelib set hxcpp 4.3.2
haxelib set lime 8.3.2
haxelib set openfl 9.5.2
haxelib set hxcpp_JIT "$jit_version"
haxelib set HxSysInfo "$sysinfo_version"
rm -f /stage/haxelib/hxcpp_jit/.dev /stage/haxelib/hxsysinfo/.dev
libdir() {
 local d
 d=$(haxelib libpath "$1" | tr -d '\r')
 [[ -f ${d%/}/haxelib.json ]] || { echo "Cannot locate $1: $d" >&2; return 1; }
 printf '%s\n' "${d%/}"
}
jit=$(libdir hxcpp_JIT)
sysinfo=$(libdir HxSysInfo)
printf 'hxcpp_JIT: %s\nHxSysInfo: %s\n' "$jit" "$sysinfo"
for f in src/hxcpp_jit/Cpp.hx native build-linux/libhxcpp_JIT.so build-linux/libgcc_s.so.1 build-linux/linux/include/c++/string build-linux/linux/include/stdio.h build-linux/clang-resources/include build-linux/licenses; do
 [[ -e $jit/$f ]] || { echo "Incomplete hxcpp_JIT: $jit/$f" >&2; exit 1; }
done
haxelib list | tee /stage/haxelib-report.txt
python3 - "$image_id" "$jit" "$sysinfo" <<'PYINPUT' > /stage/inputs.next
import hashlib, os, sys
from pathlib import Path
h = hashlib.sha256(sys.argv[1].encode())
jit, sysinfo = Path(sys.argv[2]), Path(sys.argv[3])
roots = [jit / 'src', jit / 'native', jit / 'build-linux', sysinfo]
for f in [jit / 'haxelib.json', Path('/project/project.xml')]:
    h.update(str(f).encode()); h.update(f.read_bytes())
for root in roots:
    for base, dirs, files in os.walk(root):
        dirs[:] = sorted(d for d in dirs if d not in {'.git', '.linux-build', 'export', 'obj', '.haxelib'})
        for name in sorted(files):
            f = Path(base) / name
            h.update(str(f).encode() + b'\0')
            if f.is_symlink():
                h.update(os.readlink(f).encode())
            if f.is_file():
                with f.open('rb') as stream:
                    for chunk in iter(lambda: stream.read(1024*1024), b''):
                        h.update(chunk)
            h.update(b'\0')
print(h.hexdigest())
PYINPUT
if ((clean || refresh)) || ! cmp -s /stage/inputs.next /stage/inputs.previous; then
 rm -rf /stage/project/export
fi
rm -f /stage/inputs.previous
cd /project
rsync -rlpc --delete \
 --exclude='/export/' \
 --exclude='.git/' --exclude='.haxelib/' --exclude='/.haxelib' \
 --exclude='/saves/' --exclude='/userdata/' \
 ./ /stage/project/
for f in project.xml; do [[ -f /stage/project/$f ]] || { echo "Missing source: $f" >&2; exit 1; }; done
shopt -s nullglob
dll_manifests=(/stage/project/*dlls.json)
shopt -u nullglob
((${#dll_manifests[@]})) || echo 'Warning: no *dlls.json in project root.' >&2
rm -rf /stage/project/export/linux/bin
cd /stage/project
haxelib run lime build linux -release
bin=/stage/project/export/linux/bin
[[ -x $bin/PvZ++ && -f $bin/lime.ndll ]] || { echo 'Missing expected output.' >&2; exit 1; }
sha256sum "$bin/lime.ndll" > /stage/lime-before-overlay.txt
cp /project/openfl/runtime-linux/lime.ndll "$bin/lime.ndll"
mkdir -p "$bin/legacy"
cp /project/openfl/runtime-linux/lime.ndll.original "$bin/legacy/lime.ndll"
rm -f "$bin/pvz-runtime/lime.ndll" "$bin/pvz-runtime/lime.ndll.original"
cmp /project/openfl/runtime-linux/lime.ndll "$bin/lime.ndll"
cmp /project/openfl/runtime-linux/lime.ndll.original "$bin/legacy/lime.ndll"
for f in libSDL3.so.0 libSDL3_ttf.so.0 libportaudio.so.2 libpvz_codecs.so libbass.so; do
 cmp "/project/openfl/runtime-linux/$f" "$bin/pvz-runtime/$f"
done
for f in libhxcpp_JIT.so libgcc_s.so.1; do cmp "$jit/build-linux/$f" "$bin/$f"; done
for f in pvz-src/openfl/jit/api.hpp pvz-src/openfl/jit/linux-imports.cpp linux/include/stdio.h clang-resources/include; do
 [[ -e $bin/$f ]] || { echo "Missing required portable-build file: $bin/$f" >&2; exit 1; }
done
python3 /stage/audit.py "$bin" "$limit" | tee /stage/elf-report.txt
for f in "$bin/PvZ++" "$bin/lime.ndll" "$bin/libhxcpp_JIT.so" "$bin/libgcc_s.so.1" "$bin/pvz-runtime/"*.so*; do
 echo "=== $f ==="
 LD_LIBRARY_PATH="$bin:$bin/pvz-runtime" ldd "$f"
done | tee /stage/loader-report.txt
if grep -E 'not found|undefined symbol' /stage/loader-report.txt; then exit 1; fi
sha256sum "$bin/PvZ++" "$bin/lime.ndll" "$bin/legacy/lime.ndll" > /stage/sha256-report.txt
mv "$bin" /stage/bin
mv /stage/inputs.next /stage/inputs.previous
BUILD
cat > "$stage/audit.py" <<'PYTHON'
import argparse
from pathlib import Path
import re
import subprocess


def readelf(path, *args):
    return subprocess.check_output(['readelf', '-W', *args, str(path)], text=True, stderr=subprocess.STDOUT)


def version(s):
    return tuple(map(int, s.split('.')))


def audit(path, limit):
    header = readelf(path, '-h')
    dynamic = readelf(path, '-d')
    versions = readelf(path, '-V')
    needs = versions.partition('Version needs section')[2]
    names = re.findall(r'Name:\s+(\S+)', needs)
    glibc = [n[6:] for n in names if re.fullmatch(r'GLIBC_\d+(?:\.\d+)+', n)]
    highest = max(glibc, key=version, default='none')
    errors = []
    if 'Advanced Micro Devices X86-64' not in header or not re.search(r'Class:\s+ELF64', header):
        errors.append('not x86-64 ELF64')
    if highest != 'none' and version(highest) > limit:
        errors.append('glibc requirement exceeds baseline')
    if any(n.startswith('GLIBC_') and not re.fullmatch(r'GLIBC_\d+(?:\.\d+)+', n) for n in names):
        errors.append('non-numeric GLIBC requirement (manual audit needed)')
    for paths in re.findall(r'\((?:RPATH|RUNPATH)\).*?\[(.*?)\]', dynamic):
        for entry in paths.split(':'):
            if entry not in ('$ORIGIN', '${ORIGIN}'):
                errors.append('unapproved search path: ' + repr(entry))
    needed = re.findall(r'\(NEEDED\).*?\[(.*?)\]', dynamic)
    if any('/' in n for n in needed):
        errors.append('path-bearing DT_NEEDED')
    abi = sorted(set(n for n in names if n.startswith(('GLIBCXX_', 'CXXABI_'))))
    print(f'{"FAIL" if errors else "PASS"} {path}: GLIBC {highest}; NEEDED {", ".join(needed) or "none"}')
    if abi:
        print('  C++ ABI requirements: ' + ', '.join(abi))
    for error in errors:
        print('  ' + error)
    return not errors


def main():
    import sys
    root = Path(sys.argv[1]); limit = version(sys.argv[2])
    files = [root/'PvZ++', root/'lime.ndll', root/'libhxcpp_JIT.so', root/'libgcc_s.so.1']
    files += sorted((root/'pvz-runtime').glob('*.so*'))
    ok = True
    for f in files:
        if not f.is_file():
            print('Missing:', f); ok = False; continue
        ok = audit(f, limit) and ok
    audit(root/'legacy/lime.ndll', (999,))
    print(f'{len(files)} active ELF files; {"PASS" if ok else "FAIL"}')
    return 0 if ok else 1

if __name__ == '__main__':
    raise SystemExit(main())
PYTHON
image_id=$("$engine" image inspect --format '{{.Id}}' "$image")
opts=(--rm --platform linux/amd64 --user "$(id -u):$(id -g)")
if [[ $engine == podman ]]; then opts+=(--userns=keep-id); fi
"$engine" run "${opts[@]}" --entrypoint /bin/bash -v "$root:/project:ro" -v "$stage:/stage:rw" -w /stage "$image" /stage/build.sh "$jobs" "$limit" "$refresh" "$clean" "$image_id" "$jit_version" "$sysinfo_version" 2>&1 | log build.log
if ((report)); then
 mkdir -p "$stage/publish-reports"
 cp "$stage/"*-report.txt "$stage/lime-before-overlay.txt" "$stage/build.log" "$stage/publish-reports/"
 if [[ -f $stage/image.log ]]; then cp "$stage/image.log" "$stage/publish-reports/"; fi
fi
rm -f -- "$stage/"*-report.txt "$stage/lime-before-overlay.txt" "$stage/build.log" "$stage/image.log"
mkdir -p "$exp"
rm -rf -- "$prev" "$out/.reports.previous"
publish_rollback() {
 local status=$?
 trap - EXIT
 if ((status != 0)); then
  if [[ -d $prev ]]; then rm -rf -- "$dest"; mv "$prev" "$dest"; fi
  if ((report)) && [[ -d $out/.reports.previous ]]; then
   rm -rf -- "$out/reports"
   mv "$out/.reports.previous" "$out/reports"
  fi
 fi
 exit "$status"
}
trap publish_rollback EXIT
if [[ -e $dest ]]; then mv "$dest" "$prev"; fi
if ((report)) && [[ -e $out/reports ]]; then mv "$out/reports" "$out/.reports.previous"; fi
mv "$stage/bin" "$dest"
if ((report)); then mv "$stage/publish-reports" "$out/reports"; fi
trap - EXIT
rm -rf -- "$prev" "$out/.reports.previous" "$stage/image"
echo "Release: $dest"
if ((report)); then echo "Reports: $out/reports"; fi
