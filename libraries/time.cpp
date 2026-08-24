#include "time.h"
#include "../libraries/IO.h"
#include "../kernel/drivers/io_ports.h"
#include <stdint.h>

bool is_rtc_update(){
    outb(CMOS_PORT, RTC_STATUS_A);
    return (inb(CMOS_PORT_DATA) & 0x80);
}

unsigned char read_rtc_register(int reg){
    outb(CMOS_PORT, reg);
    return inb(CMOS_PORT_DATA);
}

RTCTime get_time(){
    RTCTime time;

    while(is_rtc_update());
    
    time.sec = read_rtc_register(RTC_SEC);
    time.min = read_rtc_register(RTC_MIN);
    time.hr = read_rtc_register(RTC_HR);
    time.day = read_rtc_register(RTC_DAY);
    time.mo = read_rtc_register(RTC_MO);
    time.yr = read_rtc_register(RTC_YR);

    unsigned char status_b = read_rtc_register(RTC_STATUS_B);
    bool is_bcd = !(status_b & 0x04);
    bool is_24h = (status_b & 0x02);
    bool is_pm = !is_24h && (time.hr & 0x80);

    if(is_bcd){
    time.sec = (time.sec & 0x0F) + ((time.sec / 16) * 10);
    time.min = (time.min & 0x0F) + ((time.min / 16) * 10);
    time.hr  = (time.hr  & 0x0F) + (((time.hr & 0x70) >> 4) * 10);
    time.day = (time.day & 0x0F) + ((time.day / 16) * 10);
    time.mo = (time.mo & 0x0F) + ((time.mo / 16) * 10);
    time.yr = (time.yr & 0x0F) + ((time.yr / 16) * 10);
    }

    if (!is_24h) {
        if (is_pm && (time.hr < 12)) {
            time.hr += 12;
        } else if (!is_pm && (time.hr == 12)) {
            time.hr = 0;
        }
    }

    return time;
}

void get_timestamp(size_t array[12]){
    RTCTime time = get_time();

    array[0] = time.hr / 10;
    array[1] = time.hr % 10;
    array[2] = time.min / 10;
    array[3] = time.min % 10;
    array[4] = time.sec / 10;
    array[5] = time.sec % 10;
    array[6] = time.day / 10;
    array[7] = time.day % 10;
    array[8] = time.mo / 10;
    array[9] = time.mo % 10;
    array[10] = time.yr / 10;
    array[11] = time.yr % 10;
}

void time(){
    char buffer[6];
    size_t timestamp[12];
    get_timestamp(timestamp);
    size_t j = 0;
    for(size_t i = 0; i < 5; i++){
        if(i == 2){
            buffer[i] = ':';
        }
        else{
            buffer[i] = timestamp[j] + '0';
            j++;
        }
    }
    buffer[5] = '\0';
    print(buffer);
    putchar('\n');
}

void date(){
    char buffer[9];
    size_t timestamp[12];
    get_timestamp(timestamp);
    size_t j = 6;
    for(size_t i = 0; i < 8; i++){
        if(i == 2 || i == 5){
            buffer[i] = '-';
        }
        else{
            buffer[i] = timestamp[j] + '0';
            j++;
        }
    }
    buffer[8] = '\0';
    print(buffer);
    putchar('\n');
}

void now(){
    char buffer[15];
    size_t timestamp[12];
    get_timestamp(timestamp);
    size_t j = 0;
    for(size_t i = 0; i < 15; i++){
        if(i == 2){
            buffer[i] = ':';
        }
        else if(i == 5){
            buffer[i] = ' ';
            j = 6;
        }
        else if(i == 8 || i == 11){
            buffer[i] = '-';
        }
        else{
            buffer[i] = timestamp[j] + '0';
            j++;
        }
    }
    buffer[14] = '\0';
    print(buffer);
    putchar('\n');
}
