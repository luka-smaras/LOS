#define CMOS_PORT 0x70
#define CMOS_PORT_DATA 0x71

#define RTC_SEC 0x00
#define RTC_MIN 0x02
#define RTC_HR 0x04
#define RTC_DAY 0x07
#define RTC_MO 0x08
#define RTC_YR 0x09
#define RTC_STATUS_A 0xA
#define RTC_STATUS_B 0x0B

#include <stdint.h>

struct RTCTime{
    unsigned char sec;
    unsigned char min;
    unsigned char hr;
    unsigned char day;
    unsigned char mo;
    unsigned int yr;
};

bool is_rtc_update();
unsigned char read_rtc_register(int reg);
RTCTime get_time();
void get_timestamp(uint8_t array[12]);
void time();
void date();
void now();
