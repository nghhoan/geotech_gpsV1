/*
 * dal_gps.h
 *
 *  Created on: Oct 7, 2025
 *      Author: Hoan
 */

#ifndef DAL_GPS_H_
#define DAL_GPS_H_

#include "stm32f1xx_hal.h"
#include <stdint.h>

#define GPS_BUF_LEN 128
#define MAX_QUEUE 300

void initUART(void);
char readUART(void);
void writeUART_GPS(char data);
unsigned int queueLengthUART(void);
void processGPSChar(char c);

int dal_is_rmc_ready(void);
int dal_get_rmc(char *outbuf, int maxlen);

#endif /* DAL_GPS_H_ */
