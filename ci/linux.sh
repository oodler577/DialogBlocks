#!/usr/bin/env bash
set -euo pipefail

repo=$(cd "$(dirname "$0")/.." && pwd)
output=${1:?Pass an output directory}
mkdir -p "$output"
output=$(realpath "$output")
app="$repo/StartingBlocks/apps/dialogblocks"
build=$(mktemp -d)
trap 'rm -rf "$build"' EXIT
cd "$build"
make_args=(-f "$app/src/Makefile" "SBDIR=$repo/StartingBlocks"
  "GUIDELIBDIR=$repo/StartingBlocks/components/guide" "WXDIR=$repo/wxGTK-2.8.12"
  LEVEL=releaseunicode GTKVERSION=2 WXVER=2.8 PLATFORM=linux-debian
  GNOMEPRINT= PCHAVAILABLE=0 CC=gcc-12 CXX=g++-12)
# The legacy recipe invokes make inside shell command lists. Validate its outputs independently.
make "${make_args[@]}" wx
test -x wxwin-build-releaseunicode/wx-config
find wxwin-build-releaseunicode/lib -name '*stc*.a' -print -quit | grep -q .
make "${make_args[@]}" mkbuilddir
make "${make_args[@]}" -j"${JOBS:-2}" dialogblocks
stage="$build/stage"
mkdir -p "$stage/samples"
install -m755 dialogblocks-build-releaseunicode/dialogblocks "$stage/"
install -m644 "$app/src/dialogblocks.bin" "$app/manual/dialogblocks.htb" "$stage/"
python3 "$repo/ci/stage-notices.py" linux "$stage"
cp -R "$app/samples/Frame" "$stage/samples/"
if ldd "$stage/dialogblocks" | tee "$output/linux-dependencies.txt" | grep -q 'not found'; then
  exit 1
fi
sha=$(git -C "$repo" rev-parse --short HEAD)
candidate=$(cat "$repo/ci/candidate-version.txt")
tar -C "$stage" -czf "$output/DialogBlocks-$candidate-linux-x86_64-gtk2-$sha.tar.gz" .
verify="$build/unpacked"
mkdir "$verify"
tar -C "$verify" -xzf "$output/DialogBlocks-$candidate-linux-x86_64-gtk2-$sha.tar.gz"
python3 "$repo/ci/stage-notices.py" linux "$verify" --check
fixture="$verify/samples/Frame/FrameProject.pjd"
xvfb-run -a python3 "$repo/ci/smoke.py" "$verify/dialogblocks" "$fixture" "$output/candidate" --cxx-config "$build/wxwin-build-releaseunicode/wx-config"
