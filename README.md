# Moxa ioPAC 8600 CPU30 — ARM Cross-Compile Toolchain Setup

A step-by-step guide for setting up the ARM cross-compilation toolchain on a Linux host and deploying C/C++ applications to the **Moxa ioPAC 8600-CPU30** series programmable RTU controller.

---

## Target Hardware

| Item | Value |
|---|---|
| Device | Moxa ioPAC 8600-CPU30 |
| CPU | ARM Cortex-A8 (ARMv7) |
| OS | Linux 4.1.15 with PREEMPT_RT real-time patch |
| Compiler prefix | `arm-linux-gnueabihf-` (GCC 5.1.1, glibc 2.21) |
| Default LAN1 IP | `192.168.127.254` (eth0) |
| Default LAN2 IP | `192.168.126.254` (eth1) |

---

## Prerequisites

- Ubuntu/Debian Linux host (64-bit)
- `wget`, `unzip`, `file`, `make` installed
- The Moxa toolchain package — download from the [Moxa official support page](https://www.moxa.com/en/support/product-support/software-and-documentation/search?psid=49970).
  Look for **Software Package for ioPAC 8600 Series** → `cpu30 toolchain 64bit` → v1.1 (Jun 05, 2020, 335.4 MB)

---

## 1. Place the Moxa Sysroot

Extract the sysroot archive to your home directory:

```bash
tar -xzf moxa-sysroot.tar.gz -C /home/$USER/
```

This preserves all file permissions, symlinks, and execute bits across the 5000+ files in the sysroot.

---

## 2. Extract and Install the Toolchain

Once downloaded, unzip and run the installer:

```bash
unzip moxa-iopac-8600-series-cpu30-toolchain-64bit-software-package-v1.1.zip
chmod +x ioPAC_CPU30_toolchain_V1.1.0.0_Build20043016.sh
sudo ./ioPAC_CPU30_toolchain_V1.1.0.0_Build20043016.sh
```

Verify the installation:

```bash
ls /usr/local/arm-linux-gnueabihf/
```

You should see `bin/`, `lib/`, `include/`, and related toolchain directories.

---

## 3. Configure Your Shell Environment

Add the cross-compiler to your `PATH` permanently:

```bash
echo 'export PATH=/usr/local/arm-linux-gnueabihf/bin:$PATH' >> ~/.bashrc
source ~/.bashrc
```

Confirm the compiler is accessible:

```bash
arm-linux-gnueabihf-g++ --version
```

---

## 4. Project Structure

```
project/
├── src/
│   └── main.cpp
├── bin/               # created by make
├── build/             # object files (created by make)
└── Makefile
```

---

## 5. Makefile

The Makefile below is the **single source of truth** for building any ioPAC 8600 application. Replace `/home/<your-username>` with your actual home directory path.

```makefile
# ─────────────────────────────────────────────────────────────────────────────
# Moxa ioPAC 8600 CPU30 — Cross-Compile Makefile
# Host compiler : arm-linux-gnueabihf-g++ (GCC 5.1.1)
# Target        : ARMv7 / Linux 4.1.15 PREEMPT_RT
#
# Targets:
#   make          → bin/app  (release)
#   make debug    → bin/app-debug
#   make clean    → remove build/ and bin/
# ─────────────────────────────────────────────────────────────────────────────

MOXA_ROOT := /home/<your-username>/moxa-sysroot

# ── Toolchain ────────────────────────────────────────────────────────────────
CROSS  := arm-linux-gnueabihf-
CXX    := $(CROSS)g++
STRIP  := $(CROSS)strip

# ── Flags ────────────────────────────────────────────────────────────────────
INC := -I$(MOXA_ROOT)/include \
       -I$(MOXA_ROOT)/include/RTU

LIBDIRS   := -L$(MOXA_ROOT)/lib -L$(MOXA_ROOT)/lib/RTU
MOXA_LIBS := -lmoxa_rtu -lrtu_common -ltag -lmxml -lpthread
RPATH     := -Wl,-rpath,/lib/RTU/
LDFLAGS   := $(LIBDIRS) $(MOXA_LIBS) $(RPATH) -Wl,--allow-shlib-undefined

CXXFLAGS     := -Wall -Wextra -O2 -std=c++11 -pthread $(INC)
CXXFLAGS_DBG := -Wall -Wextra -O0 -ggdb -std=c++11 -pthread $(INC)

# ── Sources ───────────────────────────────────────────────────────────────────
SRCS := $(wildcard src/*.cpp)
OBJS := $(patsubst src/%.cpp,build/%.o,$(SRCS))

# ── Targets ───────────────────────────────────────────────────────────────────
.PHONY: all debug clean

all: bin/app

debug: bin/app-debug

build bin:
	mkdir -p $@

build/%.o: src/%.cpp | build
	$(CXX) $(CXXFLAGS) -c $< -o $@

bin/app: $(OBJS) | bin
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)
	$(STRIP) --strip-unneeded $@
	@echo "[OK] Release build → $@"

bin/app-debug: $(SRCS) | bin
	$(CXX) $(CXXFLAGS_DBG) -o $@ $^ $(LDFLAGS)
	@echo "[OK] Debug build → $@"

clean:
	rm -rf build bin
	@echo "Cleaned."
```

> **Note:** Always run `make` from the project root directory.

---

## 6. Build

```bash
make
```

Verify the output binary is an ARM ELF:

```bash
file bin/app
# Expected: ELF 32-bit LSB executable, ARM, EABI5 version 1 (SYSV), dynamically linked ...
```

---

## 7. Deploy and Run on the ioPAC

Transfer the binary via SCP (or FTP using `vsftpd`):

```bash
scp bin/app moxa@192.168.127.254:/home/moxa/
```

SSH into the device and run:

```bash
ssh moxa@192.168.127.254
sudo ./app
```

A successful run confirms the full toolchain pipeline — from host compilation to ARM execution — is working correctly.

---

## Hello ioPAC — Toolchain Smoke Test

The `src/main.cpp` smoke test calls a handful of Moxa API functions that work on any ioPAC regardless of which I/O modules are fitted — API/system version, slot count, hardware RTC, power supply status, and an LED blink as a visual confirmation.

> **C++ note:** The Moxa library is a C library, so always wrap its include in `extern "C"` when building C++ files:
> ```cpp
> extern "C" {
> #include <libmoxa_rtu.h>
> }
> ```
> Omitting this causes linker errors due to C++ name mangling.

Expected output on the device:

```
=================================
  Welcome to Moxa ioPAC 8600
=================================

API version : 0x...
SYS version : 0x...

Total slots : 4

RTC time    : 2024/06/05  14:32:10

Power 1     : OK
Power 2     : OK

LED test    : GREEN -> RED -> OFF

=================================
  Cross-compile: SUCCESS
=================================
```

---

## Useful Device Commands

| Command | Purpose |
|---|---|
| `sudo kversion -a` | Show full RTU / API / HW version info |
| `file <binary>` | Confirm ARM ELF architecture |
| `systemctl start vsftpd.service` | Start FTP server for file transfer |
| `hwclock -r` | Read hardware RTC |
| `setdef` | Factory reset and reboot |

---

## License

This toolchain guide is provided as-is for use with Moxa ioPAC 8600 series hardware. Refer to Moxa's official documentation for SDK licensing terms.

---

## Disclaimer

The `moxa-sysroot`, toolchain installer, and all associated Moxa SDK headers and libraries are the intellectual property of **Moxa Inc.** and are subject to their respective licensing terms. They are included here solely to assist with development setup and must not be redistributed without explicit permission from Moxa Inc.

The Makefile, smoke-test application, and documentation in this repository are original contributions and are provided freely for use and modification.

---
