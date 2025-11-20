/*
 * gps.c
 *
 *  Created on: Oct 7, 2025
 *      Author: Hoan
 */
/*
$GPRMC,123519,A,4807.038,N,01131.000,E,022.4,084.4,230394,003.1,W*6A
- Field[0]: $GPRMC => GPRMC có dạng time, status (A/V), lat, N/S, lon, E/W, date
    còn GPGGA có dạng time, lat, N/S, lon, E/W, fix quality, num satellites, HDOP, altitude
    => phải kiểm tra số lượng field hoặc ',' ứng với dạng sentence.
- Field[1]: 123519 ==> phải đổi thành dạng hh:mm:ss
- Field[2]: A ==> Active
- Field[3]: 4807.038 ==> chỉ số lat có dạng ddmm.mmmm. phải chuyển sang lat_decimal = dd(int) + (mm.mmmm/60)(float)
- Field[4]: N ==> North/South ==> S thì lat_decimal = -lat_decimal, North thì lat_decimal giữ nguyên
- Field[5]: 01131.000 =>> lon: ddmm.mmmm => lon_decimal : dd(int) + (mm.mmmm/60)(float)
- Field[6]: E ==> East/West ==> W thì lon_decimal = -lon_decimal, E thì giữ nguyên.
- Field[7]: 022.4
- Field[8]: 084.4
- Field[9]: 230394 ==> Date
- Field[10]: 003.1
- Field[11]: W*6A ==> checksum = 6A. Tính XOR các kí tự từ sau dấu $ đến trước dấu *, nếu = 6A thì checksum hợp lệ.
*/
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "gps.h"

int isValidNMEA(char *buffer){
    char *ptr = strchr(buffer, '$');
    if(ptr != NULL){
        return GPS_OK;
    }
    else return GPS_ERR_INVALID_FORMAT;
}

//hàm check checksum hợp lệ không
int isChecksumInString(char *buffer){
    char *ptr;
    ptr = strchr(buffer, '*');
    if(ptr != NULL){
        return GPS_OK;
    }
    else return GPS_ERR_NO_CHECKSUM;
}
//trả về địa chỉ dấu checksum
char *AddressOfCheckSumSign(char *buffer){
    char *ptr;
    ptr = strchr(buffer, '*');
    if(ptr != NULL){
        return ptr;
    }
    return NULL;
}
//Hàm trả về checksum
gps_status_t getChecksum(char *buffer, char checksum[3]){
    char *ptr;
    ptr = strchr(buffer, '*');
    if (!ptr || ptr[1] == '\0' || ptr[2] == '\0') { // không đủ 2 ký tự hex
        checksum[0] = '\0';
        return GPS_ERR_NO_CHECKSUM;
    }
    strncpy(checksum, ptr+ 1, 2);
    checksum[2] = '\0';
    return GPS_OK;
}

//hàm check số kí tự có vượt quá 82 không
gps_status_t isLengValid(char *buffer){
    if(strlen(buffer) <= 82){
        return GPS_OK;
    }
    else return GPS_ERR_TOO_LONG;
}


//hàm tính checksum từ chuỗi
uint8_t calChecksum(char *line) {
    uint8_t sum = 0;
    char *p = strchr(line, '$');
    if (!p) return 0;
    p++; // bắt đầu ngay sau '$'
    while (*p != '\0' && *p != '*') {
        sum ^= (uint8_t)(*p);
        p++;
    }
    return sum;

}
//validate
static int validateTime(uint8_t h, uint8_t m, uint8_t s){
    return (h < 24 && m < 60 && s < 60);}
static int validateLat(uint16_t deg, double minutes, double val){
    if (deg > 90) return 0;
    if (minutes < 0 || minutes >= 60) return 0;
    if (val < -90.0 || val > 90.0) return 0;
    return 1; }
static int validateLon(uint16_t deg, double minutes, double val){
    if (deg > 180) return 0;
    if (minutes < 0 || minutes >= 60) return 0;
    if (val < -180.0 || val > 180.0) return 0;
    return 1; }

//xử lí tách các field ra
int parsing(char line[], char *field[]){
    int count = 0;
    char *p = line;
    field[count++] = p;

    while (*p != '\0' && count < GPS_MAX_FIELDS)
    {
        if(*p == ','){
            *p = 0;
            field[count++] = p+1;
        }
        p++;
    }
    return count;
}

//xử lí field time
gps_status_t timeProcessing(char* field, uint8_t *hour, uint8_t *minute, uint8_t *second) {
    if (!field || strlen(field) < 6) return GPS_ERR_OUT_OF_RANGE;
    char buf[3] = {0};
    buf[0] = field[0]; buf[1] = field[1];
    *hour = (uint8_t)atoi(buf);
    buf[0] = field[2]; buf[1] = field[3];
    *minute = (uint8_t)atoi(buf);
    buf[0] = field[4]; buf[1] = field[5];
    *second = (uint8_t)atoi(buf);
    return GPS_OK;
}


//xử lí field toạ độ lat
gps_status_t latProcessing(char* field_toado, char* dir,double *toado, uint16_t *dd, double *min){
    *toado = 0.0; *dd = 0; *min = 0.0;
    if(!field_toado || !dir) return GPS_ERR_PARSE;
    if (sscanf(field_toado, "%2hu%lf", dd, min) != 2){
        return GPS_ERR_PARSE;
    }
    *toado = *dd + (*min/60.0);
    if (*dir == 'S') *toado = -*toado; // N giữ nguyên
    if(!validateLat(*dd, *min, *toado)){
        return GPS_ERR_OUT_OF_RANGE;
    }
    return GPS_OK;
}


//xử lí field toạ độ lon
gps_status_t lonProcessing(char* field_toado, char* dir,double *toado, uint16_t *dd, double *min){
    *toado = 0.0; *dd = 0; *min = 0.0;
    if(!field_toado || !dir) return GPS_ERR_PARSE;
    if (sscanf(field_toado, "%3hu%lf", dd, min) != 2){
        return GPS_ERR_PARSE;
    }
    *toado = *dd + (*min/60.0);
    if (*dir == 'W') *toado = -*toado; // E giữ nguyên
    if(!validateLon(*dd, *min, *toado)){
        return GPS_ERR_OUT_OF_RANGE;
    }
    return GPS_OK;
}

gps_status_t dateProcessing(char* field, uint8_t *day, uint8_t *month, uint8_t *year) {
    if (!field || strlen(field) < 6) return GPS_ERR_PARSE;
    char buf[3] = {0};
    buf[0] = field[0]; buf[1] = field[1];
    *day = (uint8_t)atoi(buf);
    buf[0] = field[2]; buf[1] = field[3];
    *month = (uint8_t)atoi(buf);
    buf[0] = field[4]; buf[1] = field[5];
    *year = (uint8_t)atoi(buf);
    return GPS_OK;
}
