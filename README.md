# 3460Network_Flow_Moniter_Final_Class_Structure-

Network flow monitor: captures packets on an interface, groups them into TCP/UDP flows, and prints the top flows every interval.

```
main <interface> <bytes|packets> <interval_seconds> <top_n>
```

## Windows (Cygwin)
cd 
./build.sh
//The command below should build it as well in cygwin. 
./build/Debug/flow_monitor.exe '\Device\NPF_{DFCFD80E-D1E6-4E09-B693-670A3FA79C95}' bytes 5 10

```

Stop with Ctrl+C.
use `'\Device\NPF_{YOUR-GUID}'` as the interface (single quotes, single backslashes).

## Linux

Requires libpcap (`libpcap-dev` / `libpcap`).
```
### PowerShell
.\build\Debug\flow_monitor.exe '\Device\NPF_{DFCFD80E-D1E6-4E09-B693-670A3FA79C95}' bytes 5 10

```bash
./build.sh                    # or: cmake -S . -B build && cmake --build build
ip -br link                   # find your interface, e.g. wlan0
sudo ./main wlan0 bytes 10 10
```

