# Benchmark for ver.0.1.2

Commit ID: bf6b0c800709395ca074ab6f7e85b9dd4b280c2e

## Environment

USB Hub Usage: No

```powershell
(.venv) PS C:\Users\kiyomaro> function prompt { "> " }
> (Get-CimInstance Win32_Processor).Name         
13th Gen Intel(R) Core(TM) i7-13620H
> (Get-CimInstance Win32_ComputerSystem).TotalPhysicalMemory / 1GB
15.6787643432617
> (Get-CimInstance Win32_OperatingSystem).Caption                 
Microsoft Windows 11 Home
> (Get-CimInstance Win32_OperatingSystem).Version
10.0.26300
> $PSVersionTable.PSVersion.ToString()
7.6.11
> python --version
Python 3.13.14
> pip freeze
pyserial==3.5
> 
```

## CDC Speed Test

```powershell
> python ./test/cdc_speed_test.py COM8 --rx --chunk-size 16 --iteration 2 --duration 10
usb port name: COM8

serial number: NEC02
slcan version: VL2K0
detail:
    v: hardware="CANable2.0", software="v0.1.2", url="github.com/Nakakiyo092/canable2kai.git"

can port status: closed

ping: [187, 234, 162, 123, 160] us

tx speed:    215.80 kB/s          1726.41 kbits/s
rx speed:    647.40 kB/s          5179.24 kbits/s
message loss:  0  /  1079008

device status: 
detail:
    z: time_ms=0x1997, time_us=0x12459B35, cycle_time_us_ave_max=[0x00A, 0x05A], theoretical_bus_load_percent=00

tx speed:    208.52 kB/s          1668.17 kbits/s
rx speed:    625.56 kB/s          5004.52 kbits/s
message loss:  0  /  1042608

device status: 
detail:
    z: time_ms=0x4250, time_us=0x12E4AE36, cycle_time_us_ave_max=[0x00A, 0x05B], theoretical_bus_load_percent=00

> python ./test/cdc_speed_test.py COM8 --tx --chunk-size 16 --iteration 2 --duration 10
usb port name: COM8

serial number: NEC02
slcan version: VL2K0
detail:
    v: hardware="CANable2.0", software="v0.1.2", url="github.com/Nakakiyo092/canable2kai.git"

can port status: closed

ping: [258, 170, 226, 246, 327] us

tx speed:    420.34 kB/s          3362.69 kbits/s
rx speed:      3.02 kB/s            24.19 kbits/s
message loss:  0  /  30240

device status: 
detail:
    z: time_ms=0x7D75, time_us=0x13CBB50A, cycle_time_us_ave_max=[0x00A, 0x05D], theoretical_bus_load_percent=00

tx speed:    426.12 kB/s          3408.95 kbits/s
rx speed:      3.07 kB/s            24.52 kbits/s
message loss:  0  /  30656

device status: 
detail:
    z: time_ms=0xA632, time_us=0x146AD8CE, cycle_time_us_ave_max=[0x00A, 0x05D], theoretical_bus_load_percent=00

> 
```

## CAN Communication Test

```powershell
> python ./test/communication_test.py                                                  
.
================================================================
test_full_grid_report  (S = nominal index, Y = data index)
Legend: .=pass  E=bus_error  P=passive  O=bus-off  -=skip  ?=other

      Y0  Y1  Y2  Y3  Y4  Y5  Y6  Y7  Y8  Y9 
 S0   E   P   O   -   O   P   -   -   -   - 
 S1   .   E   P   -   O   P   -   -   -   - 
 S2   .   .   E   -   P   P   -   -   -   - 
 S3   .   .   .   -   E   E   -   -   -   - 
 S4   .   .   .   -   .   E   -   -   -   - 
 S5   .   .   .   -   .   .   -   -   -   - 
 S6   .   .   .   -   .   .   -   -   -   - 
 S7   .   .   .   -   .   .   -   -   -   - 
 S8   .   .   .   -   .   .   -   -   -   - 
 S9   .   .   .   -   E   P   -   -   -   - 

summary:  pass=33  busErr=7  passive=7  busOff=3  skip=50  other=0
================================================================
.
================================================================
test_sp_grid_report  (nominal S8, rows = data SP, columns = data bit rate)
CAN clock: DUT 80 MHz, AUX 80 MHz
Legend: .=pass  E=bus_error  P=passive  O=bus-off  -=not representable  ?=other

         1M   2M   4M   5M   8M  10M  16M  20M
  20%    .    .    .    -    O    -    -    - 
  25%    .    .    .    .    -    O    -    - 
  30%    .    .    .    -    O    -    -    - 
  35%    .    .    .    -    -    -    -    - 
  40%    .    .    .    -    .    -    O    - 
  45%    .    .    .    -    -    -    -    - 
  50%    .    .    .    .    .    .    -    O 
  55%    .    .    .    -    -    -    -    - 
  60%    .    .    .    -    .    -    O    - 
  65%    .    .    .    -    -    -    -    - 
  70%    .    .    .    -    .    -    -    - 
  75%    .    .    .    .    -    .    -    O 
  80%    .    .    .    -    .    -    .    - 
  85%    .    .    .    -    -    -    -    - 
  90%    .    .    .    -    .    -    -    - 
  95%    .    .    .    -    -    -    -    - 

summary:  pass=60  busErr=0  passive=0  busOff=7  skip=61  other=0
================================================================
.
----------------------------------------------------------------------
Ran 3 tests in 374.318s

OK
> 
```

## CAN Stress Test

```powershell
> python ./test/can_stress_test.py --rate 4000

=========================================================
 stress_test target devices
=========================================================
 DUT (COM9):
   slcan version: VL2K0-DEBUG
   serial number: NEC01
 AUX (COM8):
   slcan version: VL2K0
   serial number: NEC02
=========================================================
Starting: frame_type=b, S8/Y5, payload=64 bytes, rate=4000.0 fps, duration=60 s, ping_id=0x100, echo_id=0x101
Press Ctrl-C to stop early.

  t+    10s  sent=   28846  recv=   28814  pending=   32  corrupt=  0  ~ 2877.0 fps
  t+    20s  sent=   57742  recv=   57684  pending=   58  corrupt=  0  ~ 2882.9 fps
  t+    30s  sent=   86606  recv=   86579  pending=   27  corrupt=  0  ~ 2886.8 fps
  t+    40s  sent=  115174  recv=  115134  pending=   40  corrupt=  0  ~ 2877.5 fps
  t+    50s  sent=  143518  recv=  143493  pending=   25  corrupt=  0  ~ 2870.3 fps
  t+    60s  measuring main loop cycle time for 10 s

======================================================================
 stress_test summary  (elapsed 60.0 s, target 4000.0 fps)
======================================================================
  Pings sent (DUT->AUX):           172062
  Pings observed at AUX:           172062
  Echos sent (AUX->DUT):           172062
  Echos observed at DUT:           172062
  Echos with corrupted payload:    0
  Unexpected frames at DUT:        0
  Unexpected frames at AUX:        0
  Rejected commands ([BELL]):      DUT=0  AUX=0
  End-to-end loss:                 0 (0.00 %)
  Actual achieved rate:            2866.3 fps

  DUT final F: F00
  AUX final F: F00

  Main loop cycle time of DUT (measured after the run):
    ave=25.8 us  max=144 us
======================================================================
> 
```

## Long Time Test

```powershell
> python ./test/long_time_test.py COM8 --with-receiver
usb port name: COM8

serial number: NEC02
slcan version: VL2K0
detail:
    v: hardware="CANable2.0", software="v0.1.2", url="github.com/Nakakiyo092/canable2kai.git"

can port status: open/normal (1M/5Mbps)

ping: [195, 165, 252, 245, 329, 265, 263, 274, 278, 260] us


--- Stats at 0.017 hours ---

sent frames: 1625 / 1625 (-0)
  resync-detected drops: 0

status check: 1625 samples
  no error: 1625
  buffer error: 0
  can bus error: 0

timestamp comparison (host - device): 1624 samples
  ave abs error: 85.1 us
  max abs error: 406 us
  failures: 0
    of which >32767 us: 0
    of which sentinel: 0

clock accuracy: 59 sec
  clock offset: 114.7 ms
  drift upper bound: 1963.0 ppm
  drift lower bound: 1862.1 ppm
  (reference, time.time() based):
    host perf_counter vs wall clock: -0.0 ppm
    device drift vs wall clock:      +1911.4 ppm


... snip ...


--- Stats at 0.317 hours ---

sent frames: 28329 / 28329 (-0)
  resync-detected drops: 0

status check: 28329 samples
  no error: 28329
  buffer error: 0
  can bus error: 0

timestamp comparison (host - device): 28328 samples
  ave abs error: 94.8 us
  max abs error: 13362 us
  failures: 0
    of which >32767 us: 0
    of which sentinel: 0

clock accuracy: 1139 sec
  clock offset: 2229.9 ms
  drift upper bound: 1958.8 ppm
  drift lower bound: 1953.5 ppm
  (reference, time.time() based):
    host perf_counter vs wall clock: -0.0 ppm
    device drift vs wall clock:      +1956.1 ppm

```
