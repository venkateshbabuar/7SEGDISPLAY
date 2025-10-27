#include <LPC21xx.H>

#define SEG_MASK 0xFF << 0
#define SEG1 (1 << 8)
#define SEG2 (1 << 9)
#define SEG3 (1 << 10)
#define SEG4 (1 << 11)

unsigned char seg_lut[10] = {
    0xC0, 0xF9, 0xA4, 0xB0,
    0x99, 0x92, 0x82, 0xF8,
    0x80, 0x90
};

void delay_ms(int ms) {
    T0TCR = 0x02;
    T0TC = 0;
    T0PR = 15000 - 1;
    T0TCR = 0x01;
    while (T0TC < ms);
    T0TCR = 0x00;
}

void display_minutes(int min) {
    IOCLR0 = SEG_MASK;
    IOSET0 = seg_lut[min % 10];
    IOSET0 = SEG1;
    delay_ms(5);
    IOCLR0 = SEG1;

    IOCLR0 = SEG_MASK;
    IOSET0 = seg_lut[min / 10];
    IOSET0 = SEG2;
    delay_ms(5);
    IOCLR0 = SEG2;
}

void display_seconds(int sec) {
    IOCLR0 = SEG_MASK;
    IOSET0 = seg_lut[sec / 10];
    IOSET0 = SEG3;
    delay_ms(5);
    IOCLR0 = SEG3;

    IOCLR0 = SEG_MASK;
    IOSET0 = seg_lut[sec % 10];
    IOSET0 = SEG4;
    delay_ms(5);
    IOCLR0 = SEG4;
}

int main() {
    int min, sec, t;
    IODIR0 = 0x00000FFF;

    while (1) {
        for (min = 0; min < 60; min++) {
            for (sec = 0; sec < 60; sec++) {
                for (t = 0; t < 50; t++) {
                    display_minutes(min);
                    display_seconds(sec);
                }
            }
        }
    }
}
