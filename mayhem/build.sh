#!/usr/bin/env bash
#
# mayhem/build.sh — build Celestia's fuzz harnesses and its unit tests.
#
#  1. build-fuzz/  : libcelestia (shared; every src/cel* module is folded into it) with
#                    $SANITIZER_FLAGS + SanCov (-fsanitize=fuzzer-no-link) + DWARF 3.
#  2. /mayhem/fuzz_<name> and /mayhem/fuzz_<name>-standalone for every mayhem/harnesses/fuzz_*.cpp,
#     linked against that library (rpath'd to build-fuzz/).
#  3. build-tests/ : upstream's doctest suites (ENABLE_TESTS) with the project's normal flags;
#                    mayhem/test.sh runs them.
# Both build directories match upstream's `/build*/` .gitignore entry. Re-runnable and offline:
# every dependency comes from apt packages installed in the Dockerfile.
set -euo pipefail

[ -n "${SOURCE_DATE_EPOCH:-}" ] || unset SOURCE_DATE_EPOCH

: "${SANITIZER_FLAGS=-fsanitize=address,undefined -fno-sanitize-recover=all -fno-omit-frame-pointer}"
: "${DEBUG_FLAGS:=-g -gdwarf-3}"
: "${CC:=clang}" ; : "${CXX:=clang++}" ; : "${LIB_FUZZING_ENGINE:=-fsanitize=fuzzer}"
: "${MAYHEM_JOBS:=$(nproc)}"
: "${COVERAGE_FLAGS=}"
export SANITIZER_FLAGS DEBUG_FLAGS CC CXX LIB_FUZZING_ENGINE MAYHEM_JOBS COVERAGE_FLAGS

cd "$SRC"

COMMON_CMAKE=(
  -G Ninja
  -DENABLE_NLS=OFF -DENABLE_CELX=OFF -DENABLE_QT6=OFF -DENABLE_SDL=OFF
  -DENABLE_TOOLS=OFF -DENABLE_SPICE=OFF -DENABLE_FFMPEG=OFF -DENABLE_MINIAUDIO=OFF
  -DENABLE_LIBAVIF=OFF
)

# 1) Sanitized + coverage-instrumented libcelestia.
FUZZ_CFLAGS="$SANITIZER_FLAGS -fsanitize=fuzzer-no-link $DEBUG_FLAGS"
cmake -S . -B build-fuzz "${COMMON_CMAKE[@]}" \
  -DENABLE_TESTS=OFF \
  -DCMAKE_BUILD_TYPE=Debug \
  -DCMAKE_C_FLAGS="$FUZZ_CFLAGS -O1" \
  -DCMAKE_CXX_FLAGS="$FUZZ_CFLAGS -O1" \
  -DCMAKE_C_FLAGS_DEBUG="" -DCMAKE_CXX_FLAGS_DEBUG=""
cmake --build build-fuzz -j"$MAYHEM_JOBS" --target celestia

LIBDIR="$SRC/build-fuzz/src/celestia"
INCS=(-I"$SRC/src" -I"$SRC/build-fuzz" -I"$SRC/build-fuzz/src" -I/usr/include/eigen3)
LIBS=(-L"$LIBDIR" -lcelestia -Wl,-rpath,"$LIBDIR" -lfmt)

# 2) Harnesses: libFuzzer binary + standalone reproducer each.
$CXX $SANITIZER_FLAGS $DEBUG_FLAGS -c mayhem/lsan_off.cc -o build-fuzz/lsan_off.o
$CC $SANITIZER_FLAGS $DEBUG_FLAGS -c "$STANDALONE_FUZZ_MAIN" -o build-fuzz/standalone_main.o
for src in mayhem/harnesses/fuzz_*.cpp; do
  name=$(basename "$src" .cpp)
  $CXX -std=c++20 -O1 $SANITIZER_FLAGS $DEBUG_FLAGS $LIB_FUZZING_ENGINE "${INCS[@]}" \
    "$src" build-fuzz/lsan_off.o "${LIBS[@]}" -o "/mayhem/$name"
  $CXX -std=c++20 -O1 $SANITIZER_FLAGS $DEBUG_FLAGS "${INCS[@]}" \
    "$src" build-fuzz/standalone_main.o build-fuzz/lsan_off.o "${LIBS[@]}" -o "/mayhem/$name-standalone"
done

# 3) Upstream unit + integration tests, normal flags.
cmake -S . -B build-tests "${COMMON_CMAKE[@]}" \
  -DENABLE_TESTS=ON \
  -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_C_FLAGS="$COVERAGE_FLAGS" -DCMAKE_CXX_FLAGS="$COVERAGE_FLAGS"
cmake --build build-tests -j"$MAYHEM_JOBS" --target unit integration
