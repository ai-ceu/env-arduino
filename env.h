// Ceu: the functions of `env.ceu` that are larger.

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
    Ceu_pin e = { evt, digitalRead(n) };
    if (e.v != *old) {
        *old = e.v;
        ceu_emit(evt, &e);
    }
}

// The first values, before the program starts.
static void ceu_first (void) {
#define CEU_FIRST(evt,n) ceu_old_##evt = digitalRead(n);
    CEU_AWAITS_pin(CEU_FIRST)
}

// Emits the input pins that changed.
static void ceu_pins (void) {
#define CEU_PIN(evt,n) ceu_pin(evt, n, &ceu_old_##evt);
    CEU_AWAITS_pin(CEU_PIN)
}

// The time that passed since the last call, in microseconds, if the program
// awaits time.
static long ceu_elapsed (void) {
#if defined(CEU_CLOCK) || defined(CEU_AWAIT_clock)
    static uint32_t old = 0;
    uint32_t now = micros();
    long dt = now - old;
    old = now;
    return dt;
#else
    return 0;
#endif
}
