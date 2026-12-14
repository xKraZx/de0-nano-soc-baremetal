PROJECT_ROOT ?= $(abspath $(CURDIR)/..)

BUILD_DIR := build
COMPONENTS := components
HWLIB_DIR := $(COMPONENTS)/hwlib
UBOOT_DIR := $(BUILD_DIR)/uboot-socfpga
SRC_DIR := src
OBJ_DIR := $(BUILD_DIR)/obj
HW_PRJ_NAME := de0_nano_soc

UBOOT_ARCHIVE := $(COMPONENTS)/uboot_socfpga.tar.gz

TARGET 	:= $(HW_PRJ_NAME)_baremetal

CROSS_COMPILE := arm-none-eabi-
ARCH := arm

BSP_GENERATOR := $(UBOOT_DIR)/arch/arm/mach-socfpga/cv_bsp_generator/cv_bsp_generator.py
MKIMAGE := $(UBOOT_DIR)/tools/mkimage

CXX					:= $(CROSS_COMPILE)g++
CC 					:= $(CROSS_COMPILE)gcc
LD 					:= $(CROSS_COMPILE)g++
NM 					:= $(CROSS_COMPILE)nm
OD 					:= $(CROSS_COMPILE)objdump
OC 					:= $(CROSS_COMPILE)objcopy
AS 					:= $(CROSS_COMPILE)as
RE 					:= $(CROSS_COMPILE)readelf

#//////////////
INCLUDES := \
    -I$(HWLIB_DIR)/include \
    -I$(HWLIB_DIR)/include/soc_cv_av \
    -I$(HWLIB_DIR)/include/soc_cv_av/socal \
    -I$(PROJECT_ROOT)/hw/qsys_headers

SRC_INCLUDES := $(shell find $(SRC_DIR) -type d)
SRC_INCLUDES := $(addprefix -I,$(SRC_INCLUDES))

DEFINES	:= -Dsoc_cv_av \
			-DALT_FPGA_ENABLE_DMA_SUPPORT=1 \
			-DALT_BRIDGE_PROVISION_F2S_SUPPORT \
			-DALT_INT_PROVISION_VECTOR_SUPPORT=0 \
			-DPRINTF_UART

LINKER_SCRIPT 		:= $(COMPONENTS)/$(TARGET).ld
MULTILIBFLAGS 		:= -mfloat-abi=softfp -mcpu=cortex-a9 -mfpu=neon
LDFLAGS				:= -Wl,--gc-sections,-Map=$(BUILD_DIR)/$(TARGET).map --specs=nosys.specs
ASFLAGS 			:= -mcpu=cortex-a9 -I$(PROJECT_ROOT)/hw
CFLAGS 				:= $(MULTILIBFLAGS) -g -O0 -Wall \
							-fdata-sections -ffunction-sections \
							$(INCLUDES) \
							$(DEFINES)
CXXFLAGS			:= $(INCLUDES) \
						$(SRC_INCLUDES) \
						$(MULTILIBFLAGS) \
						$(DEFINES) \
						-g -O0 -Wall -Wextra -std=c++17 \
						-fdata-sections -ffunction-sections \
						-fno-exceptions -fno-rtti \
						-MMD -MP

HWLIB_SRC := $(HWLIB_DIR)/src/utils/alt_p2uart.c \
			$(HWLIB_DIR)/src/utils/alt_printf.c \
			$(wildcard $(HWLIB_DIR)/src/hwmgr/*.c) \
			$(wildcard $(HWLIB_DIR)/src/hwmgr/soc_cv_av/*.c) \
			$(HWLIB_DIR)/src/hwmgr/soc_cv_av/alt_bridge_f2s_gnu.s

SRC := $(HWLIB_SRC)\
		$(shell find $(SRC_DIR) -type f -name '*.cpp') \
		$(shell find $(SRC_DIR) -type f -name '*.s') \
		./main.cpp

OBJS := $(SRC)
OBJS := $(OBJS:.c=.o)
OBJS := $(OBJS:.cpp=.o)
OBJS := $(OBJS:.s=.o)
OBJS := $(addprefix $(OBJ_DIR)/,$(OBJS))

DEPS := $(OBJS:.o=.d)

GIT_VERSION := $(shell git --no-optional-locks -C $(PROJECT_ROOT) describe --always --dirty 2>/dev/null || echo unknown)
VERSION_FILE := $(BUILD_DIR)/version
$(shell mkdir -p $(BUILD_DIR) && echo '$(GIT_VERSION)' | cmp -s - $(VERSION_FILE) || echo '$(GIT_VERSION)' > $(VERSION_FILE))

BENCH_GROUPS ?=
BENCH_GROUPS_FILE := $(BUILD_DIR)/bench_groups
$(shell mkdir -p $(BUILD_DIR) && echo '$(BENCH_GROUPS)' | cmp -s - $(BENCH_GROUPS_FILE) || echo '$(BENCH_GROUPS)' > $(BENCH_GROUPS_FILE))

C_KERNEL_FLAGS ?= -O0
C_KERNEL_FLAGS_FILE := $(BUILD_DIR)/c_kernel_flags
$(shell mkdir -p $(BUILD_DIR) && echo '$(C_KERNEL_FLAGS)' | cmp -s - $(C_KERNEL_FLAGS_FILE) || echo '$(C_KERNEL_FLAGS)' > $(C_KERNEL_FLAGS_FILE))

-include $(DEPS)

#///////
BAREMETAL_WITH_SPL := $(BUILD_DIR)/baremetal-with-spl.sfp
SPL := $(BUILD_DIR)/baremetal-spl.sfp
ELF := $(BUILD_DIR)/$(TARGET).axf
BIN := $(BUILD_DIR)/$(TARGET).bin
BINMKIMAGE 	:= $(BUILD_DIR)/$(TARGET)_mk.bin
RBF := $(PROJECT_ROOT)/hw/$(HW_PRJ_NAME).rbf
CONFIG_STAMP := $(BUILD_DIR)/.config
QTS_STAMP := $(BUILD_DIR)/.qts
UNTAR_STAMP := $(BUILD_DIR)/.untar
#///////
.PHONY: all
all: $(BAREMETAL_WITH_SPL)

SPL_PAD := $(BUILD_DIR)/uboot-spl-pad.sfp
SPLX4   := $(BUILD_DIR)/uboot-splx4.sfp

$(BAREMETAL_WITH_SPL): $(SPL) $(BINMKIMAGE)
	$(OC) -I binary -O binary --gap-fill=0x0 \
		--pad-to=0x10000 \
		$(SPL) $(SPL_PAD)
	cat $(SPL_PAD) $(SPL_PAD) $(SPL_PAD) $(SPL_PAD) > $(SPLX4)
	cat $(SPLX4) $(BINMKIMAGE) > $@
#///////////
.PHONY: binary_mk
binary_mk: $(BINMKIMAGE)

$(BINMKIMAGE): $(BIN) $(ELF) $(MKIMAGE)
	ENTRYPOINT=$$($(RE) -h $(ELF) | awk '/Entry point address/ {print $$4}'); \
	LOADADDR=$$($(RE) -l $(ELF) | awk '$$1 == "LOAD" {print $$4; exit}'); \
	$(MKIMAGE) -A arm -O u-boot  -T standalone -C none -a $$LOADADDR -e $$ENTRYPOINT -n $(TARGET)  -d $(BIN) $(BINMKIMAGE)

.PHONY: binary_file
binary_file: $(BIN)

$(BIN): $(ELF)
	$(OC) -O binary $(ELF) $@

$(ELF): $(OBJS) $(LINKER_SCRIPT)
	$(LD) $(LDFLAGS) -T$(LINKER_SCRIPT) $(MULTILIBFLAGS) $(OBJS) -o $@

$(OBJ_DIR)/%.o : %.cpp Makefile
	mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJ_DIR)/%.o : %.c Makefile
	mkdir -p $(@D)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR)/%.o: %.s Makefile
	mkdir -p $(@D)
	$(AS) $(ASFLAGS) -c $< -o $@

$(OBJ_DIR)/src/fpga/fpga_bitstream.o: $(RBF)

$(OBJ_DIR)/src/platform/sysinfo.o: $(VERSION_FILE)
$(OBJ_DIR)/src/platform/sysinfo.o: CXXFLAGS += -DBUILD_VERSION='"$(GIT_VERSION)"'

$(OBJ_DIR)/src/bench/runner.o: $(BENCH_GROUPS_FILE)
$(OBJ_DIR)/src/bench/runner.o: CXXFLAGS += -DBENCH_GROUPS='"$(BENCH_GROUPS)"'

$(OBJ_DIR)/src/bench/kernels/c_kernels.o: $(C_KERNEL_FLAGS_FILE)
$(OBJ_DIR)/src/bench/kernels/c_kernels.o: CXXFLAGS += $(C_KERNEL_FLAGS)

$(OBJ_DIR)/src/bench/registry.o: $(C_KERNEL_FLAGS_FILE)
$(OBJ_DIR)/src/bench/registry.o: CXXFLAGS += -DC_KERNEL_FLAGS='"$(C_KERNEL_FLAGS)"'

#///////////
.PHONY: spl
spl: $(SPL)

$(SPL): $(CONFIG_STAMP) $(QTS_STAMP)
	make CROSS_COMPILE=$(CROSS_COMPILE) ARCH=$(ARCH) -j$$(nproc) -C $(UBOOT_DIR) spl/u-boot-spl.sfp
	cp $(UBOOT_DIR)/spl/u-boot-spl.sfp $@
#///////////
.PHONY: build-mkimage
build-mkimage: $(MKIMAGE)

$(MKIMAGE): $(UNTAR_STAMP) $(CONFIG_STAMP)
	make CROSS_COMPILE=$(CROSS_COMPILE) ARCH=$(ARCH) -C $(UBOOT_DIR) tools/mkimage
	@touch $@
#///////////
.PHONY: config
config: $(CONFIG_STAMP)

UBOOT_CONFIG := socfpga_de0_nano_soc_defconfig
CONFIG_OVERRIDE := $(COMPONENTS)/$(TARGET).config

$(CONFIG_STAMP): $(UNTAR_STAMP) $(CONFIG_OVERRIDE)
	make CROSS_COMPILE=$(CROSS_COMPILE) ARCH=$(ARCH) -C $(UBOOT_DIR) $(UBOOT_CONFIG)
	cd $(UBOOT_DIR) && \
		./scripts/kconfig/merge_config.sh -m \
			.config \
			$(CURDIR)/$(CONFIG_OVERRIDE)
	make CROSS_COMPILE=$(CROSS_COMPILE) ARCH=$(ARCH) -C $(UBOOT_DIR) olddefconfig
	@touch $@
#///////////
.PHONY: generate-qts
generate-qts: $(QTS_STAMP)

HANDOFF_DIR := $(PROJECT_ROOT)/hw/hps_isw_handoff/$(HW_PRJ_NAME)_hps_0
HANDOFF_FILES := $(wildcard $(HANDOFF_DIR)/*)
QTS_DIR := $(UBOOT_DIR)/board/terasic/de0-nano-soc/qts

$(QTS_STAMP): $(UNTAR_STAMP) $(HANDOFF_FILES)
	python3 $(BSP_GENERATOR) -i $(HANDOFF_DIR) -o $(QTS_DIR)
	@touch $@
#///////////
.PHONY: unpack-uboot
unpack-uboot: $(UNTAR_STAMP)

$(UNTAR_STAMP): $(UBOOT_ARCHIVE)
	@rm -rf $(UBOOT_DIR)
	@mkdir -p $(UBOOT_DIR)
	tar -xzf "$(UBOOT_ARCHIVE)" -C $(UBOOT_DIR)
	@touch $@
#///////////

.PHONY: clean
clean:
	rm -rf $(BUILD_DIR)