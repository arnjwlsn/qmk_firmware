MOUSEKEY_ENABLE = no
RGBLIGHT_ENABLE = no
RGB_MATRIX_ENABLE = no
OLED_ENABLE     = yes
WPM_ENABLE      = yes
LTO_ENABLE      = yes
BOOTLOADER      = atmel-dfu
COMBO_ENABLE    = no

# Replaces QMK's EXEC_DFU, for flash, dfu-split-left and dfu-split-right. It stops
# if erasing or writing fails, and doesn't fail when only the final restart
# reports an error (254), most likely because the board drops off USB as it
# restarts. $(1) is the file that sets the side, if any.
DFU = dfu-programmer $(MCU)
override define EXEC_DFU
	echo "Waiting for the bootloader, press the reset button (Ctrl+C to cancel)"; \
	until $(DFU) get bootloader-version >/dev/null 2>&1; do printf "."; sleep 0.5; done; echo; \
	$(DFU) erase && \
	$(if $(1),$(DFU) flash --force --eeprom $(QUANTUM_PATH)/split_common/$(1) &&) \
	$(DFU) flash $(BUILD_DIR)/$(TARGET).hex && \
	{ $(DFU) reset || echo "Written and validated. If the keyboard doesn't restart, replug it."; }
endef
