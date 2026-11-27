# XAVRX-PS2 — Nintendo 3DS homebrew UI shell
# Requires devkitPro/devkitARM and libctru.

TARGET      := xavrx-ps2
BUILD       := build
SOURCES     := source
INCLUDES    := include

ARCH        := -march=armv6k -mtune=mpcore -mfloat-abi=hard -mtp=soft
CFLAGS      := -g -Wall -Wextra -O2 -mword-relocations -ffunction-sections \
               $(ARCH) $(INCLUDE) -D_3DS
CXXFLAGS    := $(CFLAGS) -fno-rtti -fno-exceptions
ASFLAGS     := $(ARCH)
LDFLAGS     := -specs=3dsx.specs -g $(ARCH) -Wl,-Map,$(notdir $*.map)
LIBS        := -lctru

.PHONY: all clean
all: $(BUILD)/$(TARGET).3dsx

include $(DEVKITPRO)/libctru/base_rules
