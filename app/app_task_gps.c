#include "app_task_gps.h"
#include "dal_gps.h"
#include "gps.h"
#include <string.h>
#include <stdio.h>

#define GPS_BUF_LEN 128

// access UART handle defined in main.c

extern UART_HandleTypeDef huart3;
extern UART_HandleTypeDef huart2;
//extern UART_HandleTypeDef huart1;

static char *field[GPS_MAX_FIELDS];

void app_gps_task_init(void)
{

}
void app_gps_task_loop(void)
{
    while (queueLengthUART() > 0) {
        char c = readUART();
        processGPSChar(c);
    }

    char rmc_buf[GPS_BUF_LEN];

    if (dal_get_rmc(rmc_buf, sizeof(rmc_buf))) {

    	HAL_UART_Transmit(&huart3, (uint8_t*)rmc_buf, strlen(rmc_buf), 200);
    	//writeUART_GPS((char)rmc_buf);
		uint8_t fcount = parsing(rmc_buf, field);


		if(fcount >= 10 && strcmp(field[2], "A") == 0){
			uint8_t hour = 0, minute = 0, second = 0;
			double lat = 0, lon = 0;
			uint16_t lat_deg = 0, lon_deg = 0;
			double lat_min = 0, lon_min = 0;
			uint8_t day = 0, month = 0, year = 0;
			//char *field[GPS_BUF_LEN];


			timeProcessing(field[1], &hour, &minute, &second);
			latProcessing(field[3], field[4], &lat, &lat_deg, &lat_min);
			lonProcessing(field[5], field[6], &lon, &lon_deg, &lon_min);
			dateProcessing(field[9], &day, &month, &year);

			char date[GPS_BUF_LEN], time[GPS_BUF_LEN], lat_t[GPS_BUF_LEN], lon_t[GPS_BUF_LEN];

			HAL_UART_Transmit(&huart3, (uint8_t*)"\r\n", 2, 100);
			//writeUART_GPS((char)"\r\n");
			snprintf(date, sizeof(date),"Date: %02d-%02d-%02d\r\n",day,month,year);
			snprintf(time, sizeof(time),"Time: %02u:%02u:%02u\r\n",hour,minute,second);
			snprintf(lat_t, sizeof(lat_t),"Lat: %.6f\r\n",lat);
			snprintf(lon_t, sizeof(lon_t),"Lon: %.6f\r\n",lon);


//			writeUART_GPS((char)date);
//			writeUART_GPS((char)time);
//			writeUART_GPS((char)lat_t);
//			writeUART_GPS((char)lon_t);
//			writeUART_GPS((char)"\r\n");


			HAL_UART_Transmit(&huart3, (uint8_t*) date, strlen(date), 200);
			HAL_UART_Transmit(&huart3, (uint8_t*) time, strlen(time), 200);
			HAL_UART_Transmit(&huart3, (uint8_t*) lat_t, strlen(lat_t), 200);
			HAL_UART_Transmit(&huart3, (uint8_t*) lon_t, strlen(lon_t), 200);
			HAL_UART_Transmit(&huart3, (uint8_t*)"\r\n", 2, 100);

			//HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_15);
		}
    }
}
