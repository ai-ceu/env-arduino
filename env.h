// Ceu: the main loop of Arduino, included by `env.ceu`.

// The last value of each pin that the program awaits.
#define CEU_OLD(evt,n) static bool ceu_old_##evt;
CEU_AWAITS_pin(CEU_OLD)

// Emits the pin `n`, if it changed.
__attribute__((unused))
static void ceu_pin (int evt, uint8_t n, bool* old) {
#ifdef CEU_AWAIT_pin    // all pins: skips the ones in mode `:output`
    if (*portModeRegister(digitalPinToPort(n)) & digitalPinToBitMask(n)) {
        return;
    }
#endif
    Ceu_pin e = { n, digitalRead(n) };
    if (e.v != *old) {
        *old = e.v;
        ceu_emit(evt, &e);
    }
}

void setup (void) {
#define CEU_FIRST(evt,n) ceu_old_##evt = digitalRead(n);
    CEU_AWAITS_pin(CEU_FIRST)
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
#define CEU_PIN(evt,n) ceu_pin(evt, n, &ceu_old_##evt);
    CEU_AWAITS_pin(CEU_PIN)
}
