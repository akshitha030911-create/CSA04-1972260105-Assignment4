# Task 4 – Disk scheduling

Given cylinders 0–199, initial head 53, queue `98, 183, 37, 122, 14, 124, 65, 67`.

The supplied program's convention for SCAN is movement toward 0 first, then toward the high end. C-SCAN moves toward 199, then wraps to 0; the sample's reported total excludes/labels the wrap separately. State this convention when presenting results.

Expected supplied-sheet values:
- FCFS: 640 cylinders
- SSTF: 236 cylinders; order 65, 67, 37, 14, 98, 122, 124, 183
- SCAN: 236 cylinders for the sheet's path and accounting
- C-SCAN: 183 cylinders plus 199 cylinders for the wrap (as shown by the sheet)

Compile and run:
```bash
gcc -std=c11 -Wall -Wextra Task04/disk_scheduling.c -o disk_scheduling
./disk_scheduling
gcc -std=c11 -Wall -Wextra Task04/scheduler_sim.c -o scheduler_sim
./scheduler_sim
```

SSTF can starve a far request if nearer requests keep arriving. C-SCAN provides more uniform service opportunities because it services requests in one direction and wraps, rather than giving some cylinders repeated advantage based on direction. SSDs have no mechanical seek arm, so seek-optimising policies often provide little benefit; `none` or `mq-deadline` may be suitable depending on workload and kernel/device. Check your own device:
```bash
lsblk -o NAME,TYPE,ROTA
cat /sys/block/DEVICE/queue/scheduler
```
Replace DEVICE with the actual block-device name.
