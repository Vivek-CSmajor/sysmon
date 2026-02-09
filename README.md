# PREFACE
- wanted to develop this project extensively but i m starting to realise C is not a very good usage of my time as of now.
## sysmon
A simple Linux system monitor written in C.

### Features
- CPU usage (delta-based from `/proc/stat`)
- Memory usage (from `/proc/meminfo`)


### Build
```bash
gcc -Wall -Wextra -Iinclude src/main.c src/mem.c src/cpu.c -o sysmon

### Run
```bash
./{output file name which is sysmon here}

