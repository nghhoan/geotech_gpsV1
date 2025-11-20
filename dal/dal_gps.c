/*
 * dal_gps.c
 *
 *  Created on: Oct 7, 2025
 *      Author: Hoan
 */
#include "dal_gps.h"
#include "string.h"

extern UART_HandleTypeDef huart3;
extern UART_HandleTypeDef huart2;
extern UART_HandleTypeDef huart1;

static volatile uint8_t pBufUart[MAX_QUEUE];
static volatile unsigned int topQueue = 0;
static volatile unsigned int bottomQueue = 0;
static volatile uint8_t rx_temp = 0;

static char gpsBuffer[GPS_BUF_LEN];
static int gpsIndex = 0;
static int gpsReceiving = 0;

static char rmc[GPS_BUF_LEN];
static volatile int rmcReady = 0;

void initUART(void){
    topQueue = 0;
    bottomQueue = 0;
    HAL_UART_Receive_IT(&huart2, (uint8_t*)&rx_temp, 1);
}


char readUART(void){ // blocking read
    char temp;
    while (topQueue == bottomQueue); // chờ có dữ liệu
    temp = pBufUart[topQueue];
    topQueue++;
    if (topQueue == MAX_QUEUE) topQueue = 0;
    return temp;
}


void writeUART(char data){
    HAL_UART_Transmit(&huart3, (uint8_t*)(&data), 1, 100);
}


unsigned int queueLengthUART(void){
    return (bottomQueue>=topQueue) ? (bottomQueue - topQueue) : ((MAX_QUEUE - topQueue) + bottomQueue);
}


void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == USART2) {
        pBufUart[bottomQueue] = rx_temp;
        bottomQueue++;
        if (bottomQueue == MAX_QUEUE) bottomQueue = 0;
        HAL_UART_Receive_IT(&huart2, (uint8_t*)&rx_temp, 1);
    }
}

int dal_is_rmc_ready(void) {
    return rmcReady ? 1 : 0;
}

int dal_get_rmc(char *outbuf, int maxlen) {
    if (!outbuf || maxlen <= 0) return 0;
    if (!rmcReady) return 0;

    __disable_irq();
    strncpy(outbuf, rmc, (size_t)(maxlen - 1));
    outbuf[maxlen - 1] = '\0';
    rmcReady = 0;
    __enable_irq();
    return 1;
}

void processGPSChar(char c) {
    if (c == '$') {
        gpsIndex = 0;
        gpsReceiving = 1;
        gpsBuffer[gpsIndex++] = c;
    } else if (gpsReceiving) {
        if (c == '\n' || c == '\r') {
            gpsBuffer[gpsIndex] = '\0'; // kết thúc chuỗi
            gpsReceiving = 0;

            if (strncmp(gpsBuffer, "$GPRMC", 6) == 0 || strncmp(gpsBuffer, "$GNRMC", 6) == 0) {
                strncpy(rmc, gpsBuffer, GPS_BUF_LEN - 1);
                rmc[GPS_BUF_LEN - 1]  = '\0';
                rmcReady = 1;
            }
        } else {
            if (gpsIndex < GPS_BUF_LEN - 1) {
                gpsBuffer[gpsIndex++] = c;
            } else {
                // tràn buffer -> reset
                gpsIndex = 0;
                gpsReceiving = 0;
            }
        }
    }
}

