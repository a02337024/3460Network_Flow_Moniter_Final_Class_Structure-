#!/usr/bin/env bash
set -euo pipefail
shopt -s nullglob

echo "Building"

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$SCRIPT_DIR"
SOURCES=(
    ArgumentParser.cpp
    FlowMoniter.cpp
    PacketCapture.cpp
    PacketParser.cpp
    FlowAggregator.cpp
    Reporter.cpp
)

OS="$(uname -s)"
CXX="g++"
EXT=""
PCAP_CFLAGS=()
PCAP_LIBS=(-lpcap)

find_npcap_sdk() {
    local candidates=()
    [[ -n "${NPCAP_SDK:-}" ]] && candidates+=("$NPCAP_SDK")
    candidates+=("$SCRIPT_DIR/third_party/npcap-sdk" "$SCRIPT_DIR"/third_party/npcap-sdk-*)
    candidates+=(/c/npcap-sdk* "$HOME"/Downloads/npcap-sdk* "$HOME"/npcap-sdk*)

    for dir in "${candidates[@]}"; do
        if command -v cygpath >/dev/null 2>&1; then
            dir="$(cygpath -u "$dir")"
        fi
        if [[ -f "$dir/Include/pcap.h" ]]; then
            echo "$dir"
            return 0
        fi
    done
    return 1
}

case "$OS" in
    CYGWIN*|MINGW*|MSYS*)
        EXT=".exe"
        if [[ "$OS" == CYGWIN* ]] && command -v x86_64-w64-mingw32-g++ >/dev/null 2>&1; then
            CXX="x86_64-w64-mingw32-g++"
        fi

        if ! SDK_DIR="$(find_npcap_sdk)"; then
            echo "Error: Npcap SDK not found in third_party/npcap-sdk or NPCAP_SDK." >&2
            exit 1
        fi

        PCAP_CFLAGS=(-I"$SDK_DIR/Include")
        PCAP_LIBS=(-L"$SDK_DIR/Lib/x64" -lwpcap -lws2_32)
        ;;
esac

"$CXX" -std=c++17 main.cpp "${SOURCES[@]}" -o "main${EXT}" -I. "${PCAP_CFLAGS[@]}" "${PCAP_LIBS[@]}"
if [[ -f tests/test_main.cpp ]]; then
    "$CXX" -std=c++17 tests/test_main.cpp "${SOURCES[@]}" -o "run_tests${EXT}" -I. "${PCAP_CFLAGS[@]}" "${PCAP_LIBS[@]}"
    "./run_tests${EXT}"
else
    echo "No tests found, skipping"
fi
echo "Building finished"
