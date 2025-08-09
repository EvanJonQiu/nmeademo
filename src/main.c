#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <nmea/nmea.h>

void show(nmeaINFO info);

int main(int argc, char** argv) {
    const char *buff[] = {
        "$GPRMC,173843,A,3349.896,N,11808.521,W,000.0,360.0,230108,013.4,E*69\r\n",
        "$GPGGA,111609.14,5001.27,N,3613.06,E,3,08,0.0,10.2,M,0.0,M,0.0,0000*70\r\n",
        "$GPGSV,2,1,08,01,05,005,80,02,05,050,80,03,05,095,80,04,05,140,80*7f\r\n",
        "$GPGSV,2,2,08,05,05,185,80,06,05,230,80,07,05,275,80,08,05,320,80*71\r\n",
        "$GPGSA,A,3,01,02,03,04,05,06,07,08,00,00,00,00,0.0,0.0,0.0*3a\r\n",
        "$GPRMC,111609.14,A,5001.27,N,3613.06,E,11.2,0.0,261206,0.0,E*50\r\n",
        "$GPVTG,217.5,T,208.8,M,000.00,N,000.01,K*4C\r\n",
        "$GNGGA,074927.000,4917.236379,N,12043.710968,E,1,20,0.676,678.023,M,0.0,M,0.0,*5A\r\n",
        "$GNGSA,A,3,8,22,17,28,30,21,10,7,1,13,35,27,1.123,0.676,0.897*1E\r\n",
        "$GNRMC,074927.000,A,4917.236379,N,12043.710968,E,0.000,0.000,230321,,E,A*3F\r\n",
        "$GNVTG,217.5,T,208.8,M,000.00,N,000.01,K,A*3f\r\n",
        "$GNGLL,4917.236340,N,12043.710986,E,080647.000,A,A*44\r\n",
        "$BDGSV,3,1,10,161,29,149,44,162,22,224,31,163,33,193,40,164,23,132,33*60\r\n",
        "$BDGSV,3,2,10,165,8,247,5,167,52,169,38,168,63,219,42,170,68,215,45*6D\r\n"
    };

    int it;
    nmeaINFO info;
    nmeaPARSER parser;

    nmea_zero_INFO(&info);
    nmea_parser_init(&parser);

    for(it = 0; it < 14; ++it) {
        nmea_parse(&parser, buff[it], (int)strlen(buff[it]), &info);
        show(info);
        nmea_zero_INFO(&info);
    }

    nmea_parser_destroy(&parser);

    return 0;
}

void show(nmeaINFO info) {
    printf("------\n");
    printf("smask: %d\n", info.smask);
    printf("sig: %d\n", info.sig);
    printf("fix: %d\n", info.fix);
    printf("pdop: %f\n", info.PDOP);
    printf("hdop: %f\n", info.HDOP);
    printf("vdop: %f\n", info.VDOP);
    printf("lat: %f\n", info.lat);
    printf("lon: %f\n", info.lon);
    printf("elv: %f\n", info.elv);
    printf("speed: %f\n", info.speed);
    printf("direction: %f\n", info.declination);
    printf("declination: %f\n", info.declination);

    printf("inuse: %d\n", info.satinfo.inuse);
    printf("inview: %d\n", info.satinfo.inview);

    for (int i = 0; i < NMEA_MAXSAT; i++)
    {
        nmeaSATELLITE *sat = &(info.satinfo.sat[i]);
        if (sat->id > 0) {
            printf("sat id: %d\n", sat->id);
        }
    }
}