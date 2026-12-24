.SILENT:
.PHONY: help all 26 uni flash-26 flash-uni test clean format autocorrect copy-boards
.DEFAULT_GOAL := help

QMK_USERSPACE := $(patsubst %/,%,$(dir $(shell realpath "$(lastword $(MAKEFILE_LIST))")))
UF2_DIR := $(QMK_USERSPACE)/uf2

KEYMAP := default
KEYMAP_TESTS := smallcat smallcat/indicator_led smallcat/indicator_rgb
QMK_COMPILE := QMK_USERSPACE=$(QMK_USERSPACE) qmk compile
QMK_FLASH := QMK_USERSPACE=$(QMK_USERSPACE) qmk flash

# Shell commands that set $qmk_firmware to the checkout qmk compile uses, as the
# QMK CLI resolves it: user.qmk_home, then $QMK_HOME, then ~/qmk_firmware.
define find_qmk_firmware
qmk_env="$$(qmk env)" || { \
	echo "error: qmk env failed, the QMK CLI needs reinstalling if it cannot import qmk_cli"; \
	exit 1; \
}; \
qmk_firmware="$$(printf '%s\n' "$$qmk_env" | sed -n 's/^QMK_FIRMWARE="\(.*\)"$$/\1/p')"; \
if [ -z "$$qmk_firmware" ] || [ ! -d "$$qmk_firmware/keyboards" ]; then \
	echo "error: no qmk_firmware checkout found, set one with qmk config user.qmk_home=<path>"; \
	exit 1; \
fi
endef

# QMK leaves the UF2 file at the root of this userspace, when flashing too.
define keep_uf2
mkdir -p $(UF2_DIR)
mv $(QMK_USERSPACE)/smallcat_$(1)_$(KEYMAP).uf2 $(UF2_DIR)/
endef

all: 26 uni

# Every build and flash copies the keyboard definitions first, so an edited
# keyboard.json is always the one built.
26: copy-boards
	$(QMK_COMPILE) -kb smallcat/26 -km $(KEYMAP)
	$(call keep_uf2,26)

uni: copy-boards
	$(QMK_COMPILE) -kb smallcat/uni -km $(KEYMAP)
	$(call keep_uf2,uni)

flash-26: copy-boards
	$(QMK_FLASH) -kb smallcat/26 -km $(KEYMAP)
	$(call keep_uf2,26)

flash-uni: copy-boards
	$(QMK_FLASH) -kb smallcat/uni -km $(KEYMAP)
	$(call keep_uf2,uni)

# Types on the whole keymap in QMK's simulator, see tests/typist.hpp. QMK only
# builds the tests found in its own tests folder. They run one after the other,
# as they share the build of the test library.
test:
	$(find_qmk_firmware); \
	rm -rf "$$qmk_firmware/tests/smallcat"; \
	cp -Rp tests "$$qmk_firmware/tests/smallcat"; \
	for test in $(KEYMAP_TESTS); do \
		QMK_USERSPACE="$(QMK_USERSPACE)" $(MAKE) -C "$$qmk_firmware" "test:$$test" || exit 1; \
	done

clean:
	qmk clean

format:
	find . features -maxdepth 1 -name '*.[ch]' ! -name 'autocorrect_data.h' \
		-exec clang-format -i {} +
	find tests \( -name '*.[ch]' -o -name '*.[ch]pp' \) -exec clang-format -i {} +
	clang-format -i keyboards/smallcat/*/keymaps/default/*.c
	clang-format -i keyboards/smallcat/*/keymaps/default/*.h 2>/dev/null || true

# Copies the keyboard definitions into qmk_firmware. The keymaps stay in this
# userspace: given a keymap folder in qmk_firmware, qmk compile silently takes
# its rules.mk and config.h. cp -p keeps the timestamps, so QMK only rebuilds
# when a definition changed.
copy-boards:
	$(find_qmk_firmware); \
	rm -rf "$$qmk_firmware/keyboards/smallcat"; \
	cp -Rp keyboards/smallcat "$$qmk_firmware/keyboards/smallcat"; \
	rm -rf "$$qmk_firmware"/keyboards/smallcat/*/keymaps

autocorrect:
	qmk generate-autocorrect-data $(QMK_USERSPACE)/autocorrection_dict.txt \
		-o $(QMK_USERSPACE)/autocorrect_data.h

help:
	@echo "Usage: make [target]"
	@echo ""
	@echo "Build targets:"
	@echo "  all        Build all keyboards (26, uni)"
	@echo "  26         Build smallcat/26"
	@echo "  uni        Build smallcat/uni"
	@echo ""
	@echo "Flash targets:"
	@echo "  flash-26   Flash smallcat/26"
	@echo "  flash-uni  Flash smallcat/uni"
	@echo ""
	@echo "Other targets:"
	@echo "  test          Test the keymap in QMK's simulator"
	@echo "  clean         Clean build artifacts"
	@echo "  format        Format C code with clang-format"
	@echo "  autocorrect   Generate autocorrect data from dictionary"
	@echo "  copy-boards   Copy keyboard definitions to qmk_firmware (builds do it too)"
	@echo "  help          Show this help message"
