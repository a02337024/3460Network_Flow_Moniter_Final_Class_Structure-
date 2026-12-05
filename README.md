# 3460Network_Flow_Moniter_Final_Class_Structure-

Network flow monitor: captures packets on an interface, groups them into TCP/UDP flows, and prints the top flows every interval.

```
main <interface> <bytes|packets> <interval_seconds> <top_n>
```

## Windows (Cygwin)

Requires: Npcap installed (with "WinPcap API-compatible Mode"), the Npcap SDK extracted to `third_party/npcap-sdk/`, and Cygwin with `g++` (or `mingw64-x86_64-gcc-g++` for a native build).

Run everything from the **Cygwin64 Terminal** (not Git Bash / MINGW64):

```bash
cd /cygdrive/c/Users/water/source/repos/3460NetworkFlowFix/3460Network_Flow_Moniter_Final_Class_Structure-
./build.sh
./main.exe '\Device\NPF_{DFCFD80E-D1E6-4E09-B693-670A3FA79C95}' bytes 10 10
```

Stop with Ctrl+C.

To find your own adapter GUID (use the one that is `Up`, e.g. Wi-Fi):

```bash
powershell -Command "Get-NetAdapter | Where-Object Status -eq 'Up' | Select-Object Name, InterfaceGuid"
```

Then use `'\Device\NPF_{YOUR-GUID}'` as the interface (single quotes, single backslashes).

## Linux

Requires libpcap (`libpcap-dev` / `libpcap`).

```bash
./build.sh                    # or: cmake -S . -B build && cmake --build build
ip -br link                   # find your interface, e.g. wlan0
sudo ./main wlan0 bytes 10 10
```

## Notes

- Only traffic to/from your own machine is shown (non-promiscuous capture).
- Flow totals accumulate over time; they are not reset each interval.
