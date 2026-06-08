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

MOXA_ROOT := /home/<insert_your_actual_username_without_the_brackets>/moxa-sysroot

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
