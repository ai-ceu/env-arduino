# make SRC=exs/blink/blink-01.ceu            compiles to build/blink-01.hex
# make SRC=exs/blink/blink-01.ceu upload     and sends it to the board
# make test                                  runs the examples in a simulator

LANG_DIR ?= ../lang
SRC      ?= exs/blink/blink-01.ceu
PORT     ?= /dev/ttyACM0
AVR      ?= /usr/share/arduino/hardware/arduino/avr

OUT    = build/$(basename $(notdir $(SRC)))
CORE   = $(AVR)/cores/arduino
CFLAGS = -mmcu=atmega328p -DF_CPU=16000000L -DARDUINO=10819 -DARDUINO_ARCH_AVR \
         -Os -ffunction-sections -fdata-sections -Wl,--gc-sections \
         -I$(CORE) -I$(AVR)/variants/standard -I$(LANG_DIR)/src -I.

all: $(OUT).hex

$(OUT).hex: $(SRC) env.ceu env.h $(LANG_DIR)/ceu $(LANG_DIR)/src/ceu.h
	@mkdir -p build
	$(LANG_DIR)/ceu env.ceu $(SRC) > $(OUT).c
	avr-gcc $(CFLAGS) $(OUT).c $(CORE)/wiring.c $(CORE)/wiring_digital.c \
	    $(CORE)/hooks.c $(CORE)/main.cpp -o $(OUT).elf
	avr-objcopy -O ihex -R .eeprom $(OUT).elf $@
	avr-size $(OUT).elf

$(LANG_DIR)/ceu: $(LANG_DIR)/src/ceu.c
	$(MAKE) -C $(LANG_DIR)

upload: $(OUT).hex
	avrdude -p atmega328p -c arduino -b 115200 -P $(PORT) -U flash:w:$<:i

test:
	LANG_DIR=$(LANG_DIR) sh tst/run.sh

clean:
	rm -rf build

.PHONY: all upload test clean
