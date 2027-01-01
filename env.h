// Ceu: the environment of Arduino, included by the generated code.

#include <Arduino.h>

enum { TAG_input = INPUT, TAG_output = OUTPUT };

// data :pin = [n :int, v :bool]
enum { EVT_pin = EVT_ENV };
typedef struct { long n; bool v; } Ceu_pin;

static uint32_t ceu_pins_in;    // pins in mode `:input`
static uint32_t ceu_pins_v;     // their last values

static void arduino_pin_mode (int n, int mode) {
    pinMode(n, mode);
    if (mode == INPUT) {
        ceu_pins_in |= 1UL << n;
        if (digitalRead(n)) {
            ceu_pins_v |= 1UL << n;
        }
    }
}

#define arduino_digital_write(n,v) digitalWrite(n, v)
#define arduino_digital_read(n)    digitalRead(n)

void setup (void) {
    ceu_go(0);
}

// Each round emits the time that passed, and the input pins that changed.
void loop (void) {
#ifdef CEU_CLOCK
    static uint32_t old = 0;
    uint32_t now = micros();
    ceu_clock(now - old);
    old = now;
#endif
    for (int n=0; n<NUM_DIGITAL_PINS; n++) {
        uint32_t bit = 1UL << n;
        if (ceu_pins_in & bit) {
            Ceu_pin e = { n, digitalRead(n) };
            if (e.v != ((ceu_pins_v & bit) != 0)) {
                ceu_pins_v ^= bit;
                ceu_emit(EVT_pin, &e);
            }
        }
    }
}
