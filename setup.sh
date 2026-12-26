#!/usr/bin/env bash
set -euo pipefail

REQUIRED_TOOLS=("conan" "cmake" "ninja" "gcc" "pkg-config")
MISSING_TOOLS=()
MISSING_PACKAGES=()

for tool in "${REQUIRED_TOOLS[@]}"; do
    if ! command -v "$tool" &>/dev/null; then
        MISSING_TOOLS+=("$tool")
    fi
done

if command -v pkg-config &>/dev/null; then
    if ! pkg-config --exists xres; then
        MISSING_PACKAGES+=("libxres")
    fi
fi

if [ ${#MISSING_TOOLS[@]} -ne 0 ] || [ ${#MISSING_PACKAGES[@]} -ne 0 ]; then
    [ ${#MISSING_TOOLS[@]} -ne 0 ] && echo "Error: Missing required tool(s): ${MISSING_TOOLS[*]}" >&2
    [ ${#MISSING_PACKAGES[@]} -ne 0 ] && echo "Error: Missing required pkg-config package(s): ${MISSING_PACKAGES[*]}" >&2
    echo "On Arch: sudo pacman -S conan cmake ninja base-devel pkgconf libxres" >&2
    exit 1
fi

OPTIONAL_TOOLS=("mold" "ccache")
for tool in "${OPTIONAL_TOOLS[@]}"; do
    if command -v "$tool" &>/dev/null; then
        echo "--> Optional tool found: $tool"
    else
        echo "--> Note: $tool not found (continuing without it)."
    fi
done

if ! conan profile path default &>/dev/null; then
    conan profile detect --force
fi

CONAN_DIR="conan"
BUILD_POLICY="${CONAN_BUILD_POLICY:-missing}"

rm -f CMakeUserPresets.json CMakePresets.json
rm -rf build

run_conan() {
    local label="$1"
    local profile="$2"
    local build_type="$3"
    local arch_args=("${@:4}")

    echo "--> $label..."
    conan install "./$CONAN_DIR" \
        -pr:h="./$CONAN_DIR/profiles/$profile" \
        "${arch_args[@]}" \
        -s "build_type=$build_type" \
        -b="$BUILD_POLICY" \
        --update
}

run_conan "[1/4] x64 Debug"   "linux_x64_gcc" "Debug"
run_conan "[2/4] x64 Release" "linux_x64_gcc" "Release"
run_conan "[3/4] x86 Debug"   "linux_x86_gcc" "Debug"   -s arch=x86
run_conan "[4/4] x86 Release" "linux_x86_gcc" "Release" -s arch=x86

echo "=== Done! All build trees generated. ==="
