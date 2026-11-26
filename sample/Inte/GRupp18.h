
#ifndef GRUPP18
#define GRUPP18

#include <nrfx.h>
#include <nrf5340_application.h>
#include <nrfx_config.h>
#include <nrf.h>
#include <nrf_gpio.h>
#include <nrfx_uarte.h>
#include <nrfx_systick.h>
#include <nrfx_rtc.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>




extern nrfx_uarte_t instance;
extern const nrfx_rtc_t rtc_instance;

void ReadString(char str[],  int lenght, char buffer);


void uarte_write(char* data, int length);


void SendInt(int number, char str[]);


int ReadInt(char numbers[], int lenght, char buffer);


    
#endif
