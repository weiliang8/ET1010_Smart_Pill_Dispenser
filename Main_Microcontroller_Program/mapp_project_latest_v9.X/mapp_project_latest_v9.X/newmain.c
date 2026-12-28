//Set interval working
//Next pill display working with sec interval function
//time from 0000000 to 235959
//interval from 000001 to 235959
//buzzer with IR working
#include <xc.h>
#include "lcd.h"
#include "delays.h"
#include "keypad.h"

unsigned char hour, minute, second; //interrupt
unsigned char hourA, minuteA, secondA; //store timing interval
unsigned char nexthour, nextminute, nextsecond; //next alarm timing
unsigned char num_pill = 4;
unsigned char waitTelegramEmpty, waitTelegramLow;
unsigned char waitsec, waitmin;
unsigned char pill_taken, start = 0;

char int_2_char(unsigned char int1) {
    char char1;
    switch (int1) {
        case 0: char1 = '0';
            break;
        case 1: char1 = '1';
            break;
        case 2: char1 = '2';
            break;
        case 3: char1 = '3';
            break;
        case 4: char1 = '4';
            break;
        case 5: char1 = '5';
            break;
        case 6: char1 = '6';
            break;
        case 7: char1 = '7';
            break;
        case 8: char1 = '8';
            break;
        case 9: char1 = '9';
            break;
        default: char1 = '?';
    }
    return (char1);
}

unsigned char char_2_int(char char1) {
    unsigned char int1;
    switch (char1) {
        case '0': int1 = 0;
            break;
        case '1': int1 = 1;
            break;
        case '2': int1 = 2;
            break;
        case '3': int1 = 3;
            break;
        case '4': int1 = 4;
            break;
        case '5': int1 = 5;
            break;
        case '6': int1 = 6;
            break;
        case '7': int1 = 7;
            break;
        case '8': int1 = 8;
            break;
        case '9': int1 = 9;
            break;
        default: int1 = 0;
    }
    return (int1);
}

void interrupt ISR_Timer0_Int() {
    unsigned char hour10, hour1, minute10, minute1, second10, second1;
    if (INTCONbits.TMR0IF == 1) {
        TMR0H = 0x48;
        TMR0L = 0xE5;

        second = second + 1;
        if (second > 59) {
            second = 0;
            minute = minute + 1;
            if (minute > 59) {
                minute = 0;
                hour = hour + 1;
                if (hour > 23)
                    hour = 0;
            }
        }

        hour10 = hour / 10;
        hour1 = hour - hour10 * 10;

        minute10 = minute / 10;
        minute1 = minute - minute10 * 10;

        second10 = second / 10;
        second1 = second - second10 * 10;

        lcd_write_cmd(0x80);
        lcd_write_data('T');
        lcd_write_data('i');
        lcd_write_data('m');
        lcd_write_data('e');
        lcd_write_data(' ');
        lcd_write_data('=');
        lcd_write_data(' ');
        lcd_write_data(int_2_char(hour10));
        lcd_write_data(int_2_char(hour1));
        lcd_write_data(':');
        lcd_write_data(int_2_char(minute10));
        lcd_write_data(int_2_char(minute1));
        lcd_write_data(':');
        lcd_write_data(int_2_char(second10));
        lcd_write_data(int_2_char(second1));
        lcd_write_data(' ');
        lcd_write_data(0xF2);
        lcd_write_data(int_2_char(num_pill));
        lcd_write_data(' ');

        if ((num_pill <= 2)&&(num_pill > 0))lcd_write_data('L');
        else if (num_pill == 0)lcd_write_data('E');
        else lcd_write_data(' ');

        INTCONbits.TMR0IF = 0;
    }
}

void SetupTime() {
    unsigned char msgindex, outchar, ctemp;
    unsigned char hour10, hour1, minute10, minute1, second10, second1;
    char Message[ ] = "Set time hhmmss:    ";
    lcd_write_cmd(0x80);
    for (msgindex = 0; msgindex < 20; msgindex++) {
        outchar = Message[msgindex];
        lcd_write_data(outchar);
    }
    lcd_write_cmd(0xC0); // Move cursor to line 2 position 1
    ctemp = getkey(); // waits and get an ascii key number when pressed
    lcd_write_data(ctemp); //display on LCD
    
    hour10 = char_2_int(ctemp);
    ctemp = getkey();
    lcd_write_data(ctemp);
    hour1 = char_2_int(ctemp);

    ctemp = getkey();
    lcd_write_data(ctemp);
    minute10 = char_2_int(ctemp);
    ctemp = getkey();
    lcd_write_data(ctemp);
    minute1 = char_2_int(ctemp);

    ctemp = getkey();
    lcd_write_data(ctemp);
    second10 = char_2_int(ctemp);
    ctemp = getkey();
    lcd_write_data(ctemp);
    second1 = char_2_int(ctemp);

    hour = hour10 * 10 + hour1;
    minute = minute10 * 10 + minute1;
    second = second10 * 10 + second1;
    delay_ms(500);
    lcd_write_cmd(0x01);
}

void SetupIntervalTime() {
    unsigned char msgindex, outchar, ctemp;
    unsigned char hour10, hour1, minute10, minute1, second10, second1;

    char Message[ ] = "Set interval hhmmss:";
    lcd_write_cmd(0x80);
    for (msgindex = 0; msgindex < 19; msgindex++) {
        outchar = Message[msgindex];
        lcd_write_data(outchar);
    }
    lcd_write_cmd(0xC0); // Move cursor to line 2 position 1

    ctemp = getkey();
    lcd_write_data(ctemp); 
    hour10 = char_2_int(ctemp);
    ctemp = getkey();
    lcd_write_data(ctemp);
    hour1 = char_2_int(ctemp);

    ctemp = getkey();
    lcd_write_data(ctemp);
    minute10 = char_2_int(ctemp);
    ctemp = getkey();
    lcd_write_data(ctemp);
    minute1 = char_2_int(ctemp);

    ctemp = getkey();
    lcd_write_data(ctemp);
    second10 = char_2_int(ctemp);
    ctemp = getkey();
    lcd_write_data(ctemp);
    second1 = char_2_int(ctemp);


    hourA = hour10 * 10 + hour1;
    minuteA = minute10 * 10 + minute1;
    secondA = second10 * 10 + second1;
    nexthour = hour + hourA; //Adding current time(hour) and hourA interval
    nextminute = minute + minuteA; //Adding current time(minute) and minuteA interval
    nextsecond = second + secondA; //Adding current time(second) and secondA interval

    if (nextsecond > 59) {
        nextsecond -= 60;
        nextminute += 1;
    }
    if (nextminute > 59) {
        nextminute -= 60;
        nexthour += 1;
    }
    if (nexthour > 23)
        nexthour -= 24;
    delay_ms(500);
    lcd_write_cmd(0x01);
}

void SetupTimerInterruptRegisters() {
    RCONbits.IPEN = 1;//Enable high priority levels on interrupt 
    INTCONbits.GIEH = 1;//Enable Global Interrupt Enable
    T0CON = 0b00000111; //Timer ON, 16-bit, Fosc/4, pre-scalar 32
    INTCON2 = 0b10000100;//All portB pull-ups disabled, high priority TMR0 Overflow int
    TMR0H = 0x48;//Setting 1 second interrupt
    TMR0L = 0xE5;
    T0CONbits.TMR0ON = 1;//Turn on timer
    INTCONbits.TMR0IE = 1;//Enable TMR0 overflow
    INTCONbits.TMR0IF = 0;//Clear flag
}

void displayAlarmOn() {
    unsigned char msgindex, outchar;
    char Message[ ] = "Take your pill now  ";

    lcd_write_cmd(0xC0);
    for (msgindex = 0; msgindex < 20; msgindex++) {
        outchar = Message[msgindex];
        lcd_write_data(outchar);
    }
}

void newAlarmTiming() {
    nexthour = hour + hourA; //Adding current time(hour) and hourA interval
    nextminute = minute + minuteA; //Adding current time(minute) and minuteA interval
    nextsecond = second + secondA; //Adding current time(second) and secondA interval
    if (nextsecond > 59) {
        nextsecond -= 60;
        nextminute += 1;
    }
    if (nextminute > 59) {
        nextminute -= 60;
        nexthour += 1;
    }
    if (nexthour > 23)
        nexthour -= 24;


}

void setWaitTiming() {
    waitsec = nextsecond + 10;
    waitmin = nextminute;
    if (waitsec > 59) {
        waitsec -= 60;
        waitmin++;
    }
    if (waitmin > 59) {
        waitmin = 0;
    }
}

void displayAlarmOff() {
    unsigned char msgindex, outchar;
    unsigned char hour10, hour1, minute10, minute1, second10, second1;

    hour10 = nexthour / 10;
    hour1 = nexthour - hour10 * 10;

    minute10 = nextminute / 10;
    minute1 = nextminute - minute10 * 10;

    second10 = nextsecond / 10;
    second1 = nextsecond - second10 * 10;

    lcd_write_cmd(0xC0);
    lcd_write_data('N');
    lcd_write_data('e');
    lcd_write_data('x');
    lcd_write_data('t');
    lcd_write_data(' ');
    lcd_write_data('p');
    lcd_write_data('i');
    lcd_write_data('l');
    lcd_write_data('l');
    lcd_write_data(' ');
    lcd_write_data('=');
    lcd_write_data(' ');
    lcd_write_data(int_2_char(hour10));
    lcd_write_data(int_2_char(hour1));
    lcd_write_data(':');
    lcd_write_data(int_2_char(minute10));
    lcd_write_data(int_2_char(minute1));
    lcd_write_data(':');
    lcd_write_data(int_2_char(second10));
    lcd_write_data(int_2_char(second1));
}

void displayNoPill() {
    unsigned char msgindex, outchar;
    char Message[ ] = "No pill! Pls refill!";

    lcd_write_cmd(0xC0);
    for (msgindex = 0; msgindex < 20; msgindex++) {
        outchar = Message[msgindex];
        lcd_write_data(outchar);
    }
}

void displayNotTakenAlert() {
    unsigned char msgindex, outchar;
    unsigned char waitingtime;
    char Message[ ] = "Alert: Not taken!   ";

    lcd_write_cmd(0xC0);
    for (msgindex = 0; msgindex < 20; msgindex++) {
        outchar = Message[msgindex];
        lcd_write_data(outchar);
    }
    waitingtime = second + 2;
    if (waitingtime > 59)waitingtime -= 60;
    while (waitingtime != second);
}

void led(int status) {
    unsigned char waitingtime;
    if (status == 1) {
        PORTAbits.RA1 = 1;
    } else if (status == 0) {
        PORTAbits.RA1 = 0;
    }
}

void buzzer(int status) //Function to generate one tone
{
    unsigned int k;
    if (status == 1) {
        PORTAbits.RA5 = 1; //Invert logic level at RC0

    } else if (status == 0) PORTAbits.RA5 = 0;
}

int detectmotion() {
    if ((PORTAbits.RA4 == 1)&&(PORTAbits.RA0 == 0)) {//no RA0 stop button no R4 IR sensor
        pill_taken = 0; //pill not taken
        return 0;
    } else {
        pill_taken = 1;
        return 1;
    }
}

void SetupComponents() {
    unsigned char msgindex, outchar, ctemp, pillcount = 0, count = 0;
    char Message[ ] = "Setting up...       ";
    lcd_write_cmd(0x80); //write on line1
    for (msgindex = 0; msgindex < 20; msgindex++) {
        outchar = Message[msgindex];
        lcd_write_data(outchar);
    }

    TRISAbits.RA4 = 1; //IR sensor
    PORTAbits.RA4 = 0; // initial declare it as zero

    TRISAbits.RA5 = 0; //Buzzer
    PORTAbits.RA5 = 0;

    TRISCbits.RC6 = 0; //telegram
    PORTCbits.RC6 = 0;
    TRISCbits.RC7 = 0;
    PORTCbits.RC7 = 0;

    TRISC = 0b00000000; //ALL Servo motors


    TRISAbits.RA0 = 1; //stop button
    PORTAbits.RA0 = 0;

    TRISAbits.RA2 = 1; //refill button
    PORTAbits.RA2 = 0;

    TRISAbits.RA1 = 0; //LED
    PORTAbits.RA1 = 0;

}

void SendTelegram(int msg) {
    if (msg == 1) {//Pill not taken
        PORTCbits.RC6 = 0;
        PORTCbits.RC7 = 1;
        delay_ms(50);
        PORTCbits.RC6 = 0;
        PORTCbits.RC7 = 0;
    } else if (msg == 2) {//pill low
        PORTCbits.RC6 = 1;
        PORTCbits.RC7 = 0;
        delay_ms(50);
        PORTCbits.RC6 = 0;
        PORTCbits.RC7 = 0;
    } else if (msg == 3) {//pill empty
        PORTCbits.RC6 = 1;
        PORTCbits.RC7 = 1;
        delay_ms(500);
        PORTCbits.RC6 = 0;
        PORTCbits.RC7 = 0;
    } else if (msg == 0) {//nothing
        PORTCbits.RC6 = 0;
        PORTCbits.RC7 = 0;
    }
}

void Main_Servo_Rotate90() {
    unsigned int i;
    for (i = 0; i < 13; i++) {
        PORTCbits.RC0 = 1;
        delay_us(1500);
        PORTCbits.RC0 = 0;
        delay_us(18500);
    }
}

void Bottom_opener_Servo(int status) {
    unsigned int i;
    if (status == 1) {
        for (i = 0; i < 20; i++) {
            PORTCbits.RC2 = 1;
            delay_us(1400);
            PORTCbits.RC2 = 0;
            delay_us(18600);
        };
    } else if (status == 0) {
        for (i = 0; i < 20; i++) {
            PORTCbits.RC2 = 1;
            delay_us(4800); 
            PORTCbits.RC2 = 0;
            delay_us(15200);
        }
    };
}

void Top_opener_Servo(int status) {
    unsigned int i;
    if (status == 1) {
        for (i = 0; i < 20; i++) {
            PORTCbits.RC1 = 1;
            delay_us(4800);
            PORTCbits.RC1 = 0;
            delay_us(15200);
        };
    } else if (status == 0) {
        for (i = 0; i < 20; i++) {
            PORTCbits.RC1 = 1;
            delay_us(1400);
            PORTCbits.RC1 = 0;
            delay_us(18600);
        }
    };
}

void refillpill() {
    unsigned char msgindex, outchar, ctemp, pillcount = 0, count = 0;
    char Message[ ] = "Refilling pill ";
    char Message2[ ] = "Refill btn -> Next";
    lcd_write_cmd(0x01);
    lcd_write_cmd(0xC0); //write on line2
    for (msgindex = 0; msgindex < 18; msgindex++) {
        outchar = Message2[msgindex];
        lcd_write_data(outchar);
    }

    while (pillcount != num_pill) {
        lcd_write_cmd(0x80); //write on line 1
        for (msgindex = 0; msgindex < 15; msgindex++) {
            outchar = Message[msgindex];
            lcd_write_data(outchar);
        }
        ctemp = ' ';
        lcd_write_data('(');
        lcd_write_data(int_2_char(pillcount));
        lcd_write_data('/');
        lcd_write_data(int_2_char(num_pill));
        lcd_write_data(')');
        if (count == 0) {
            Top_opener_Servo(1);
            delay_ms(500);
            count++;
        }
        if ((pillcount != num_pill)&&(pillcount != 0))Main_Servo_Rotate90();
        // while (ctemp != 'C') ctemp = getkey(); //wait c button to be pressed and release
        while (PORTAbits.RA0 == 1); //RA2
        while (PORTAbits.RA0 == 0);
        while (PORTAbits.RA0 == 1);
        pillcount++;
    }
    lcd_write_cmd(0x80);
    for (msgindex = 0; msgindex < 15; msgindex++) {
        outchar = Message[msgindex];
        lcd_write_data(outchar);
    }
    lcd_write_data('(');
    lcd_write_data(int_2_char(num_pill));
    lcd_write_data('/');
    lcd_write_data(int_2_char(num_pill));
    lcd_write_data(')');
    delay_ms(2000);
    lcd_write_cmd(0x01); //clear display
    Top_opener_Servo(0);
    start = 1;
}


//--------------------------- Main Program  ------------------------------------------------

void main(void) {
    unsigned char displayUpdated;
    displayUpdated = 1;
    unsigned char waiting = 0; // 0 - not waiting; 1 - waiting 
    unsigned char count = 0; // for displayAlarmOn() runs once
    unsigned char count2 = 0; //for displayNoPill() runs once
    unsigned char count3 = 0; //for Sendtelegram(2) runs once

    ADCON1 = 0x0F;
    CMCON = 0x07;

    lcd_init();
    SetupComponents();
    //initialize servo
    Top_opener_Servo(0);
    Bottom_opener_Servo(0);
    delay_ms(500);
    SendTelegram(0);

    refillpill();
    SetupTime();
    SetupIntervalTime();
    SetupTimerInterruptRegisters();

    while (start) {
        if (num_pill != 0) {
            {//check if pill is empty
                if (num_pill == 2 && count3 == 0) {
                    waitTelegramLow = second + 5;
                    if (waitTelegramLow > 60)waitTelegramLow -= 60;
                    count3 += 1;
                }
                if (waitTelegramLow == second && num_pill == 2)
                    SendTelegram(2);
            };
            count2 = 0;
            pill_taken = 0;
            if ((hour == nexthour && minute == nextminute && second == nextsecond) || (waiting)) {//time reached
                waiting = 1; //now waiting
                setWaitTiming();
                buzzer(1);
                led(1);
                if ((displayUpdated == 2) && (count == 0)) {//count ensure it only loop 1 time
                    displayAlarmOn();
                    Main_Servo_Rotate90();
                    delay_ms(500);
                    Bottom_opener_Servo(1);
                    count += 1;
                }
                if ((minute == waitmin && second == waitsec) || detectmotion()) {//wait before reset alarm
                    Bottom_opener_Servo(0);
                    waiting = 0; //initialize waiting and count
                    count = 0;
                    count3 = 0;
                    newAlarmTiming();
                    buzzer(0);
                    led(0);
                    num_pill -= 1;
                    if (!pill_taken) {//if pill not taken
                        displayNotTakenAlert();
                        SendTelegram(1);
                    };
                    displayUpdated = 1;
                }
            } else {
                if (displayUpdated == 1) { // waiting for alarm time to reach
                    displayAlarmOff();
                    displayUpdated = 2;
                    SendTelegram(0);
                }
            }
        } else {
            if (PORTAbits.RA0 == 1) {//RA2
                T0CONbits.TMR0ON = 0;
                num_pill = 4;
                refillpill();
                SetupTime();
                SetupIntervalTime();
                SetupTimerInterruptRegisters();
            }
            if (count2 == 0) {
                displayNoPill();
                //delay_ms(2000);
                //SendTelegram(3);
                waitTelegramEmpty = second + 7;
                if (waitTelegramEmpty > 60)waitTelegramEmpty -= 60;
                while (waitTelegramEmpty != second) {
                    if (PORTAbits.RA0 == 1)waitTelegramEmpty = second;
                };
                if (PORTAbits.RA0 == 1) {
                    break;
                }
                SendTelegram(3);
                count2++;
            }
        }
    }
}