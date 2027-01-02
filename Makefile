# make SRC=exs/blink/blink-01.ceu            compiles to build/blink-01.hex
# make SRC=exs/blink/blink-01.ceu upload     and sends it to the board
# make test                                  runs the examples in a simulator
#
# `ceu` calls avr-gcc, as in `env.cfg`.

LANG_DIR ?= ../lang
SRC      ?= exs/blink/blink-01.ceu
PORT     ?= /dev/ttyACM0

OUT = build/$(basename $(notdir $(SRC)))

all: $(OUT).hex

$(OUT).hex: $(SRC) env.ceu env.h env.cfg $(LANG_DIR)/ceu $(LANG_DIR)/src/ceu.h
	$(LANG_DIR)/ceu --env=. $(SRC)
	avr-objcopy -O ihex -R .eeprom $(OUT) $@
	avr-size $(OUT)

$(LANG_DIR)/ceu: $(LANG_DIR)/src/ceu.c
	$(MAKE) -C $(LANG_DIR)

upload: $(OUT).hex
	avrdude -p atmega328p -c arduino -b 115200 -P $(PORT) -U flash:w:$<:i

test:
	LANG_DIR=$(LANG_DIR) sh tst/run.sh

clean:
	rm -rf build

.PHONY: all upload test clean
