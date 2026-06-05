# ─────────────────────────────────────────────────────────────────────────────
# Moxa ioPAC 8600 CPU30 — Cross-Compile Makefile
# Host compiler : arm-linux-gnueabihf-g++ (GCC 5.1.1)
# Target        : ARMv7 / Linux 4.1.15 PREEMPT_RT
# Usage         : make          → release binary in bin/
#                 make debug    → unstripped debug binary in bin/
#                 make clean    → remove build artefacts
# ─────────────────────────────────────────────────────────────────────────────

CROSS       := arm-linux-gnueabihf-
CXX         := $(CROSS)g++
STRIP       := $(CROSS)strip

MOXA_ROOT   := /usr/local/arm-linux
SYSROOT     := /home/<your-username>/moxa-sysroot

INC         := -I$(MOXA_ROOT)/include \
               -I$(MOXA_ROOT)/include/RTU \
               -Iinclude

LIBDIRS     := -L$(MOXA_ROOT)/lib \
               -L$(MOXA_ROOT)/lib/RTU \
               -L$(SYSROOT)/usr/lib

MOXA_LIBS   := -lmoxa_rtu -lrtu_common -ltag -lmxml -lpthread
RPATH       := -Wl,-rpath,/lib/RTU/
LDFLAGS     := $(LIBDIRS) $(MOXA_LIBS) $(RPATH) -Wl,--allow-shlib-undefined

SRCS        := $(wildcard src/*.cpp)
OBJS        := $(patsubst src/%.cpp,build/%.o,$(SRCS))
TARGET      := bin/app

CXXFLAGS    := -Wall -Wextra -O2 -std=c++11 $(INC)
CXXFLAGS_D  := -Wall -Wextra -O0 -ggdb -std=c++11 $(INC)

.PHONY: all release debug clean

all: release

release: $(OBJS) | bin
	$(CXX) $(CXXFLAGS) -o $(TARGET) $^ $(LDFLAGS)
	$(STRIP) $(TARGET)
	@echo "[OK] Release build → $(TARGET)"

debug: $(SRCS) | bin
	$(CXX) $(CXXFLAGS_D) -o $(TARGET)-debug $^ $(LDFLAGS)
	@echo "[OK] Debug build  → $(TARGET)-debug"

build/%.o: src/%.cpp | build
	$(CXX) $(CXXFLAGS) -c $< -o $@

build bin:
	mkdir -p $@

clean:
	rm -rf build bin