DTS_FILES := sj201.dts sj201-pi5.dts sj201-rev10-pwm-fan-overlay.dts \
             sj201-buttons-overlay.dts sj201-buttons-overlay-pi5.dts

OUT_DIR ?= build/dtbo
DTBO_FILES := $(patsubst %.dts,$(OUT_DIR)/%.dtbo,$(DTS_FILES))
DTC ?= dtc
DTC_FLAGS := -@ -H epapr -O dtb -Wno-unit_address_vs_reg

.PHONY: all dtbos module clean

all: dtbos module

dtbos: $(DTBO_FILES)

$(OUT_DIR):
	mkdir -p $@

$(OUT_DIR)/%.dtbo: %.dts | $(OUT_DIR)
	$(DTC) $(DTC_FLAGS) -o $@ $<

module:
	$(MAKE) -C driver all

clean:
	rm -rf build
	$(MAKE) -C driver clean
