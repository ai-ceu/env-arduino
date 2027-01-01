// Ceu: the main loop of Arduino, included by `env.ceu`.

static uint32_t ceu_pins_in;    // pins in mode `:input`
static uint32_t ceu_pins_v;     // their last values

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
