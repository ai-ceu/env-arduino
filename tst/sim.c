// Runs an ELF in a simulated Arduino Uno (simavr), and prints the changes of
// the pins 11 to 13, in ms. The pin 2 goes up at 10ms and down at 30ms, and
// the pin 3 at 50ms and 70ms.
//  sim prog.elf <ms>

#include <stdio.h>
#include <stdlib.h>
#include <simavr/sim_avr.h>
#include <simavr/sim_elf.h>
#include <simavr/avr_ioport.h>

static avr_t* avr;

static void pin (avr_irq_t* irq, uint32_t v, void* n) {
    (void) irq;
    printf("%d D%d %u\n", (int)(avr->cycle/16000), (int)(long)n, v&1);
}

int main (int argc, char** argv) {
    elf_firmware_t f = {0};
    if (argc!=3 || elf_read_firmware(argv[1],&f)) {
        return 1;
    }
    avr = avr_make_mcu_by_name("atmega328p");
    avr_init(avr);
    avr->log = LOG_NONE;
    f.frequency = 16000000;
    avr_load_firmware(avr, &f);
    for (long b=3; b<=5; b++) {
        avr_irq_register_notify(avr_io_getirq(avr,AVR_IOCTL_IOPORT_GETIRQ('B'),b), pin, (void*)(8+b));
    }
    static const int IN[][3] = { {10,2,1}, {30,2,0}, {50,3,1}, {70,3,0} };
    int k = 0;
    while (avr->cycle < atoi(argv[2])*16000ull) {
        if (k<4 && avr->cycle>=IN[k][0]*16000ull) {
            avr_raise_irq(avr_io_getirq(avr,AVR_IOCTL_IOPORT_GETIRQ('D'),IN[k][1]), IN[k][2]);
            k++;
        }
        int s = avr_run(avr);
        if (s==cpu_Done || s==cpu_Crashed) {
            printf("crashed\n");
            return 1;
        }
    }
    return 0;
}
