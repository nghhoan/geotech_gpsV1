/*
 * gps.c
 *
 *  Created on: Oct 7, 2025
 *      Author: Hoan
 */

#ifndef GPS_C_
#define GPS_C_

#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define GPS_SENTENCE_MAX 128
#define GPS_MAX_FIELDS 16

typedef enum {
  GPS_OK = 0,
  GPS_ERR_INVALID_FORMAT,
  GPS_ERR_TOO_LONG,
  GPS_ERR_NO_CHECKSUM,
  GPS_ERR_BAD_CHECKSUM,
  GPS_ERR_NOT_ACTIVE,
  GPS_ERR_PARSE,
  GPS_ERR_TIME,
  GPS_ERR_OUT_OF_RANGE
} gps_status_t;


typedef struct {
    double lat;    // decimal degrees (+north, -south)
    double lon;    // decimal degrees (+east, -west)
    uint8_t hour, minute, second;
    uint8_t day, month, year;
    char status;   // 'A' or 'V'
} gps_fix_t;

int isValidNMEA(char *buffer);
int isChecksumInString(char *buffer);
char *AddressOfCheckSumSign(char *buffer);
gps_status_t getChecksum(char *buffer, char checksum[3]);
gps_status_t isLengValid(char *buffer);
uint8_t calChecksum(char *line);
//static int validateTime(uint8_t h, uint8_t m, uint8_t s);
//static int validateLat(uint16_t deg, double minutes, double val);
//static int validateLon(uint16_t deg, double minutes, double val);
int parsing(char line[], char *field[]);
gps_status_t timeProcessing(char* field, uint8_t *hour, uint8_t *minute, uint8_t *second);
gps_status_t latProcessing(char* field_toado, char* dir,double *toado, uint16_t *dd, double *min);
gps_status_t lonProcessing(char* field_toado, char* dir,double *toado, uint16_t *dd, double *min);
gps_status_t dateProcessing(char* field, uint8_t *day, uint8_t *month, uint8_t *year);



#endif /* GPS_C_ */
