# Dreamcast version of Quake III Arena. Run `make classic` or `make classic-debug` in the parent folder.
# Packages of devkitPro: wii-dev, ppc-zlib and ppc-libjpeg-turbo.
ifeq ($(strip $(DEVKITPPC)),)
  $(error Set DEVKITPRO and DEVKITPPC, for example DEVKITPPC=/opt/devkitpro/devkitPPC)
endif
include $(DEVKITPPC)/wii_rules

BASEGAME ?= dcq3
MAXFPS   ?= 60
PICMIP   ?= 0
# Megabytes of MEM2 that malloc keeps; the engine hunk takes the rest.
HEAP_MB  ?= 33
DEBUG    ?= 0
BUILD    := ../build_classic

ifeq ($(DEBUG),1)
  MODE  := -DWII_DEBUG
else
  MODE  := -DNDEBUG
endif

PORTLIBS_DIR := $(DEVKITPRO)/portlibs
SDL_INC      := $(wildcard code/thirdparty/SDL2-*/include)
WIIDRC       := code/thirdparty/libwiidrc

CFLAGS = $(MACHDEP) -pipe -O2 -Wall -Wno-missing-braces -Wno-char-subscripts -Wno-attributes -MMD -MP \
  -msdata=none -G 0 -fno-strict-aliasing -fno-asynchronous-unwind-tables -fno-unwind-tables \
  $(MODE) -DGEKKO -DWII_NATIVE_GX -DWII_NATIVE_MODULES -DBOTLIB -DUSE_LOCAL_HEADERS \
  -DUSE_SPLITSCREEN -DUSE_PROTOCOL_43 -DUSE_INTERNAL_SDL_HEADERS \
  -DWII_BASEGAME=\"$(BASEGAME)\" -DWII_MAXFPS=\"$(MAXFPS)\" -DWII_PICMIP=\"$(PICMIP)\" -DWII_HEAP_MEGS=$(HEAP_MB) \
  -include code/wii/wii_platform.h -Icode/wii/include -I$(LIBOGC_INC) -I$(WIIDRC)/include \
  -I$(SDL_INC) -I$(PORTLIBS_DIR)/wii/include -I$(PORTLIBS_DIR)/ppc/include

LDFLAGS = $(MACHDEP) -G 0 -Lcode/wii -T rvl.ld -Wl,-Map,$(BUILD)/boot.map \
  -Wl,--wrap,calloc -Wl,--wrap,__malloc_lock -Wl,--wrap,__malloc_unlock

LIBS = -L$(LIBOGC_LIB) -L$(WIIDRC)/lib -L$(PORTLIBS_DIR)/wii/lib -L$(PORTLIBS_DIR)/ppc/lib \
  -lwiidrc -lwiiuse -lbte -lwiikeyboard -Wl,--start-group -lasnd -logc -ldi -lfat -lm -Wl,--end-group -lz -ljpeg

ENGINE_SRCS := \
  $(addprefix code/qcommon/,cm_load.c cm_patch.c cm_polylib.c cm_test.c cm_trace.c cmd.c common.c cvar.c \
    files.c huffman.c md4.c md5.c msg.c net_chan.c net_ip.c proto43.c q_math.c q_shared.c unzip.c vm.c \
    vm_interpreted.c) \
  $(addprefix code/client/,cl_cgame.c cl_console.c cl_input.c cl_keys.c cl_main.c cl_net_chan.c cl_parse.c \
    cl_scrn.c cl_sfd.c cl_split.c cl_ui.c snd_adpcm.c snd_codec.c snd_codec_adp.c snd_codec_wav.c snd_dma.c snd_main.c \
    snd_mem.c snd_mix.c snd_openal.c snd_wavelet.c) \
  code/thirdparty/pl_mpeg/pl_mpeg.c \
  $(filter-out %/sv_rankings.c,$(wildcard code/server/*.c)) $(wildcard code/botlib/*.c code/renderergl1/*.c code/wii/*.c) \
  $(addprefix code/renderercommon/,puff.c tr_font.c tr_image_bmp.c tr_image_jpg.c tr_image_pcx.c tr_image_png.c \
    tr_image_pvr.c tr_image_tga.c tr_noise.c)

# The module lists follow cmake/dcgame.cmake.
Q_SRCS      := $(addprefix code/qcommon/,q_math.c q_shared.c)
SHARED_SRCS := $(Q_SRCS) $(addprefix code/dc/game/,bg_itemlist.c bg_misc.c bg_pmove.c bg_slidemove.c)
qagame_SRCS := $(filter-out code/dc/game/bg_%,$(wildcard code/dc/game/*.c)) code/dc/shared/dc_info.c \
  code/game/g_syscalls.c $(SHARED_SRCS)
cgame_SRCS  := $(wildcard code/dc/cgame/*.c) code/dc/shared/dc_draw.c code/cgame/cg_syscalls.c $(SHARED_SRCS)
ui_SRCS     := $(wildcard code/dc/ui/*.c) code/dc/shared/dc_draw.c code/dc/shared/dc_info.c \
  code/dc/game/bg_itemlist.c code/ui/ui_syscalls.c $(Q_SRCS)

OBJS    := $(ENGINE_SRCS:%.c=$(BUILD)/%.o)
MODULES := $(BUILD)/qagame.o $(BUILD)/cgame.o $(BUILD)/ui.o

.PHONY: all force
all: $(BUILD)/boot.dol

# Dolphin rejects a DOL whose size is not a multiple of 32 bytes.
$(BUILD)/boot.dol: $(BUILD)/boot.elf
	elf2dol $< $@
	@truncate -s %32 $@

$(BUILD)/boot.elf: $(OBJS) $(MODULES) code/wii/rvl.ld code/wii/libogc_common.ld
	@echo LD $@
	@$(CC) $(LDFLAGS) $(OBJS) $(MODULES) $(LIBS) -o $@

# net_ip.c uses the BSD socket calls that wii_net.h maps to libogc.
$(BUILD)/code/qcommon/net_ip.o: CFLAGS += -DWII_INCLUDE_NET

$(BUILD)/%.o: %.c $(BUILD)/flags
	@mkdir -p $(@D)
	@echo CC $<
	@$(CC) $(CFLAGS) -c $< -o $@

# Only the entry points and the data limits stay global, so the modules can share function names.
MARKERS := data_start data_end bss_start bss_end
define MODULE_RULES
$(1)_OBJS := $$($(1)_SRCS:%.c=$(BUILD)/$(1)/%.o)

$(BUILD)/$(1)/%.o: %.c $(BUILD)/flags
	@mkdir -p $$(@D)
	@echo "CC [$(1)] $$<"
	@$$(CC) $$(CFLAGS) -fno-common -D$(2) -DvmMain=vmMain_$(1) -DdllEntry=dllEntry_$(1) -c $$< -o $$@

$(BUILD)/$(1).o: $$($(1)_OBJS) code/wii/wii_module.ld
	@echo LD $$@
	@$$(PREFIX)ld -r -T code/wii/wii_module.ld -o $$@.tmp $$($(1)_OBJS)
	@$$(OBJCOPY) -G vmMain_$(1) -G dllEntry_$(1) $$(MARKERS:%=-G wiimod_%) $$@.tmp
	@$$(OBJCOPY) $$(foreach s,$$(MARKERS),--redefine-sym wiimod_$$(s)=wiimod_$(1)_$$(s)) $$@.tmp $$@

-include $$($(1)_OBJS:.o=.d)
endef
$(eval $(call MODULE_RULES,qagame,QAGAME))
$(eval $(call MODULE_RULES,cgame,CGAME))
$(eval $(call MODULE_RULES,ui,UI))

# Changes only when the compiler flags change, and then all objects build again.
$(BUILD)/flags: force
	@mkdir -p $(BUILD)
	@echo '$(CFLAGS)' | cmp -s - $@ || echo '$(CFLAGS)' > $@

-include $(OBJS:.o=.d)
