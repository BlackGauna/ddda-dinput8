MAKEFLAGS += -rR

CC=i686-w64-mingw32-gcc
CXX=i686-w64-mingw32-gcc
AR=i686-w64-mingw32-ar
OPT=-O2 -fno-math-errno -ffunction-sections
OPTXX=$(OPT) -fno-exceptions -fno-rtti -fno-threadsafe-statics
WARN=-Wall
WARNXX=$(WARN) -Wno-class-memaccess
DEFS=-D__USE_MINGW_ANSI_STDIO=0
DEPFLAGS=-MMD -MP
CFLAGS=-std=c11 $(OPT) $(WARN) $(DEFS) $(DEPFLAGS)
CXXFLAGS=-std=c++11 -nostdinc++ $(OPTXX) $(WARNXX) $(DEFS) $(DEPFLAGS)
LDFLAGS=-s -static -Wl,--gc-sections,--kill-at
LIBS=$(IG_LIB) $(MH_LIB) -ld3dx9_43

BUILD=build

LIB=$(BUILD)/dinput8.dll
CFILES=DamageLog.cpp InGameUI.cpp ItemEditor.cpp Misc.cpp Cheats.cpp d3d9.cpp Hotkeys.cpp InGameClock.cpp dinput8.cpp iniConfig.cpp PlayerStats.cpp Portcrystals.cpp SaveBackup.cpp Server.cpp WeaponSets.cpp Lists.cpp
OFILES=$(CFILES:%.cpp=$(BUILD)/%.o)

MH_LIB=$(BUILD)/MinHook/MinHook.a
MH_CFILES=MinHook/hook.c MinHook/trampoline.c MinHook/buffer.c MinHook/hde32.c
MH_OFILES=$(MH_CFILES:%.c=$(BUILD)/%.o)

IG_LIB=$(BUILD)/ImGui/ImGui.a
IG_CFILES=ImGui/imgui.cpp ImGui/imgui_draw.cpp ImGui/imgui_impl_dx9.cpp
IG_OFILES=$(IG_CFILES:%.cpp=$(BUILD)/%.o)

ALL_OFILES=$(OFILES) $(MH_OFILES) $(IG_OFILES)

.PHONY: all clean

all: $(LIB)

$(LIB): $(OFILES) $(IG_LIB) $(MH_LIB)
	$(CXX) $(LDFLAGS) -shared -o $@ $(OFILES) $(LIBS)

$(MH_LIB): $(MH_OFILES)
	$(AR) rcs $@ $^

$(IG_LIB): $(IG_OFILES)
	$(AR) rcs $@ $^

$(BUILD)/%.o: %.cpp
	@mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) -o $@ -c $<

$(BUILD)/%.o: %.c
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -o $@ -c $<

clean:
	rm -rf $(BUILD)

-include $(ALL_OFILES:.o=.d)
