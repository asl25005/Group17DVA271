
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
#include "GRupp18.h"


#define LED1 (28)
#define LED2 (29)
#define LED3 (30)
#define LED4 (31)
#define BUTTON1 (23)
#define BUTTON2 (24)
#define BUTTON3 (8)
#define BUTTON4 (9)
#define LED_OFF 1
#define LED_ON 0

#define PIN_TX          (20)
#define PIN_RX          (22)


char delay;
char amount;

/*

void ReadString(char str[],  int lenght, char buffer)
{
   int i = 0;
while(i<lenght-1) { 

nrfx_uarte_rx (&instance, &buffer, sizeof(buffer));
//uarte_write(&numbers, sizeof(numbers));

if (buffer != '\r' && buffer != '\n')
{
   str[i] = buffer;
   i++;
}
else {
    str[i]= '\0';
return;
}
 
}
str[i] = '\0';
}
void uarte_write(char* data, int length)
{
nrfx_uarte_tx(&instance, data, length, 0);
}

void SendInt(int number, char str[])
{  
sprintf(str, "%d", number);

}

int ReadInt(char numbers[], int lenght, char buffer){
    
    ReadString(numbers, lenght, buffer);
    int num = atoi(numbers);
    return num;
}

void LEDLight(int amount, int delay){

    int i = 0;
    while(i<amount){
    int sek = nrfx_rtc_counter_get(&rtc_instance);
    srand(sek);
    int randomLED = rand()%4 +1;
    i++;

    switch(randomLED){

        case 1: nrf_gpio_pin_write(LED1, LED_ON);
        nrfx_systick_delay_ms(delay);
        nrf_gpio_pin_write(LED1, LED_OFF);
        break;

        case 2: nrf_gpio_pin_write(LED2, LED_ON);
         nrfx_systick_delay_ms(delay);
         nrf_gpio_pin_write(LED2, LED_OFF);
          break;

        case 3: nrf_gpio_pin_write(LED3, LED_ON);
         nrfx_systick_delay_ms(delay);
         nrf_gpio_pin_write(LED3, LED_OFF);
          break;

        case 4: nrf_gpio_pin_write(LED4, LED_ON); 
         nrfx_systick_delay_ms(delay);
         nrf_gpio_pin_write(LED4, LED_OFF);
         break;

    }
    
}
}*/

 int main(void)
 {
    char Del[15];
    char Amo[15];
    char prod[15];
    
    nrf_gpio_cfg_input(BUTTON1, NRF_GPIO_PIN_PULLUP);
    nrfx_systick_init();
    nrf_gpio_cfg_output(LED1);
    nrf_gpio_cfg_output(LED2);
    nrf_gpio_cfg_output(LED3);
    nrf_gpio_cfg_output(LED4);

    nrf_gpio_pin_write(LED1,LED_OFF);
    nrf_gpio_pin_write(LED2,LED_OFF);
    nrf_gpio_pin_write(LED3,LED_OFF);
    nrf_gpio_pin_write(LED4,LED_OFF);

nrfx_rtc_config_t rtc_config = NRFX_RTC_DEFAULT_CONFIG;
nrfx_err_t rtc_err = nrfx_rtc_init( &rtc_instance, &rtc_config, NULL);
nrfx_rtc_enable(&rtc_instance);

    if (rtc_err != 0)
    { }
const nrfx_uarte_config_t uart_config = NRFX_UARTE_DEFAULT_CONFIG(PIN_TX, PIN_RX);
nrfx_err_t uart_err =nrfx_uarte_init(&instance, &uart_config, NULL);
if (uart_err != 0){
}

while (1)
{
if(nrf_gpio_pin_read(23) == 0 )
{
 char msg3[] = " \n\r delay then amount \n\r";
nrfx_uarte_tx(&instance, msg3, sizeof(msg3), 0);


int d = ReadInt(Del, sizeof(Del), delay);
   
int a = ReadInt(Amo, sizeof(Amo), amount);
 
LEDLight(a, d);
 int produkt = a *d;

SendInt(produkt, prod);

uarte_write(prod, strlen(prod));



}
 }
}





/*
nrfx_uarte_t instance = NRFX_UARTE_INSTANCE(0);
const nrfx_rtc_t rtc_instance = NRFX_RTC_INSTANCE(0);
void uarte_write(char* data, int length)
{
nrfx_uarte_tx(&instance, data, length, 0);
}

void SendInt(int number, char str[])
{  
sprintf(str, "%d", number);

}

 int main(void)
 {
    
    nrf_gpio_cfg_input(BUTTON1, NRF_GPIO_PIN_PULLUP);
     nrfx_systick_init();
nrfx_rtc_config_t rtc_config = NRFX_RTC_DEFAULT_CONFIG;
nrfx_err_t rtc_err = nrfx_rtc_init( &rtc_instance, &rtc_config, NULL);
nrfx_rtc_enable(&rtc_instance);

    if (rtc_err != 0)
    { }
const nrfx_uarte_config_t uart_config = NRFX_UARTE_DEFAULT_CONFIG(PIN_TX, PIN_RX);
nrfx_err_t uart_err =nrfx_uarte_init(&instance, &uart_config, NULL);
if (uart_err != 0){
}

char RTC[100];
while (1)
{
if(nrf_gpio_pin_read(23) == 0 )
{
int sek = nrfx_rtc_counter_get(&rtc_instance);
srand(sek);
int r = rand()%100;
SendInt(r, RTC);
uarte_write(RTC, strlen(RTC));
while (nrf_gpio_pin_read(BUTTON1) == 0)
{
} 
}
}
 }
*/






/* 676767676766776767676767676767676767676767676767676767676766776767676767676767676767676767676767
nrfx_uarte_t instance = NRFX_UARTE_INSTANCE(0);


void uarte_write(char* data, int length)
{
nrfx_uarte_tx(&instance, data, length, 0);
}

char numbers;

void ReadString(char str[],  int lenght)
{
   int i = 0;
while(i<lenght-1) { 

nrfx_uarte_rx (&instance, &numbers, sizeof(numbers));
//uarte_write(&numbers, sizeof(numbers));

if (numbers != '\r' && numbers != '\n')
{
   str[i] = numbers;
   i++;
}
else {
    str[i]= '\0';
return;
}
 
}
str[i] = '\0';
}

int ReadInt(char numbers[], int lenght){
    
    ReadString(numbers, lenght);
    int num = atoi(numbers);
    return num;
}



int main(void)
{
 nrfx_systick_init();
    const nrfx_uarte_config_t config = NRFX_UARTE_DEFAULT_CONFIG(PIN_TX, PIN_RX);
nrfx_err_t errr = nrfx_uarte_init(&instance, &config, NULL);
if (errr != 0){
}



char str[16];

 
int num = ReadInt(str, sizeof(str));

if(num>10 && num<15){
    nrfx_systick_delay_ms(num*1000);
   char msg3[] = " \n\r deb är okej\n\r";
nrfx_uarte_tx(&instance, msg3, sizeof(msg3), 0);
}else{
char msg2[] = " \n\r Skriv något större än 10 men mindre än 15\n\r";
nrfx_uarte_tx(&instance, msg2, sizeof(msg2), 0);
}



676767676766776767676767676767676767676767676767676767676766776767676767676767676767676767676767
}*/
 


















/* UPPGIFT 2 676767676766776767676767676767676767676767676767676767676766776767676767676767676767676767676767
int main(void)
{
    nrfx_systick_init();
    nrf_gpio_cfg_output(LED1);
    nrf_gpio_cfg_output(LED2);
    nrf_gpio_cfg_output(LED3);
    nrf_gpio_cfg_output(LED4);

    nrf_gpio_pin_write(LED1,LED_OFF);
    nrf_gpio_pin_write(LED2,LED_OFF);
    nrf_gpio_pin_write(LED3,LED_OFF);
    nrf_gpio_pin_write(LED4,LED_OFF);

    nrf_gpio_cfg_input(BUTTON1, NRF_GPIO_PIN_PULLUP);
    nrf_gpio_cfg_input(BUTTON2, NRF_GPIO_PIN_PULLUP);
    nrf_gpio_cfg_input(BUTTON3, NRF_GPIO_PIN_PULLUP);
    nrf_gpio_cfg_input(BUTTON4, NRF_GPIO_PIN_PULLUP);

int again1 = 1;
int again2 = 1;
int again3 = 1;
int again4 = 1;

    while(1)
    {

if ( nrf_gpio_pin_read(23) == 0 && again1== 1 )
{

    if (nrf_gpio_pin_out_read(LED1)== LED_OFF)
    {
        nrf_gpio_pin_write(LED1, LED_ON);
    }
     else 
    {
         nrf_gpio_pin_write(LED1, LED_OFF);
    }
    }
    again1 = nrf_gpio_pin_read(23);

    if ( nrf_gpio_pin_read(24) == 0 && again2== 1 )
{

    if (nrf_gpio_pin_out_read(LED2)== LED_OFF)
    {
        nrf_gpio_pin_write(LED2, LED_ON);
    }
     else 
    {
         nrf_gpio_pin_write(LED2, LED_OFF);
    }
    }
    again2 = nrf_gpio_pin_read(24);

    if ( nrf_gpio_pin_read(8) == 0 && again3== 1 )
{

    if (nrf_gpio_pin_out_read(LED3)== LED_OFF)
    {
        nrf_gpio_pin_write(LED3, LED_ON);
    }
     else 
    {
         nrf_gpio_pin_write(LED3, LED_OFF);
    }
    }
    again3 = nrf_gpio_pin_read(8);

    if ( nrf_gpio_pin_read(9) == 0 && again4== 1 )
{

    if (nrf_gpio_pin_out_read(LED4)== LED_OFF)
    {
        nrf_gpio_pin_write(LED4, LED_ON);
    }
     else 
    {
         nrf_gpio_pin_write(LED4, LED_OFF);
    }
    }
    again4 = nrf_gpio_pin_read(9);
    nrfx_systick_delay_ms(50);
    
    }
 }
676767676766776767676767676767676767676767676767676767676766776767676767676767676767676767676767
*/ 












// UPPGIFT 1  676767676767676767676767676767676767676767676767676767676767676767676767676767676767676767676767
/*#define PIN_TX          (20)
#define PIN_RX          (22)
nrfx_uarte_t instance = NRFX_UARTE_INSTANCE(0);
char uarte_buffer;

void uarte_write(char* data, int length)
{
nrfx_uarte_tx(&instance, data, length, 0);
}



void ReadString(char str[])
{
   int i = 0;
while(i<29) { 

nrfx_uarte_rx (&instance, &uarte_buffer, sizeof(uarte_buffer));
//uarte_write(&uarte_buffer, sizeof(str));

if (uarte_buffer != '\r')
{
   str[i] = uarte_buffer;
   i++;
}
else {
    str[i]= '\0';
return;
}

}
}

int ReadInt(char numbers[]){
    
    ReadString(numbers);
    int num = atoi(numbers);
    return num;
}

void SendInt(int number, char str[]){

   
int written= sprintf(str, "%d", number);

}

int main(void)
{
char sti[30];
 char str[30];
const nrfx_uarte_config_t config = NRFX_UARTE_DEFAULT_CONFIG(PIN_TX, PIN_RX);
nrfx_err_t errr = nrfx_uarte_init(&instance, &config, NULL);
if (errr != 0){
}
char msg1[] = " \n\r Skriv något\n\r";

nrfx_uarte_tx(&instance, msg1, sizeof(msg1), 0);
while(1)
 {
//ReadString(sti);

int convert = ReadInt(sti);
SendInt(convert, str);
//nrfx_uarte_tx(&instance, convert, sizeof(convert),0);
//uarte_write(convert, strlen(convert));

uarte_write(str, strlen(str));
 }
}
676776767676767667676767676767676767676767676767676767676767767676767767676776767677676767677676776767

















/*#include <nrfx.h>
#include <nrf5340_application.h>
#include <nrfx_config.h>
#include <nrf.h>
 #define THIRTYSEVEN 37

const uint8_t arr8bit[] = {70, 33, 83, 107, 80, 105, 110, 78, 65, 114};
const uint64_t arr64bit[] = {31, 14, 52};
const uint8_t msg1[] = "debugging in 2025";
int main(void)
{ 
    uint8_t msg2[] = "Countdown: ";
uint8_t msg3[] = "3";
uint8_t msg4[] = "2";
uint8_t msg5[] = "1";
uint8_t msg6[] = "0..";
uint8_t* ptr1 = &msg2[4];
uint8_t* ptr2 = (uint8_t*)&arr64bit[1]; //Vissa system får error utan typecast här. Kanske inte nödvändigt för er.
uint8_t* ptr3 = &arr8bit[9];
// uint8_t *ptr4 = &msg1[4];
} */
/* #include <nrfx.h>
#include <nrf5340_application.h>
#include <nrfx_config.h>
#include <nrf.h>
#include <nrfx_uarte.h>
//definierar vilka pinnar som ska användas för att skicka och ta emot data:
#define PIN_TXD 20
#define PIN_RXD 22
//Skapar en driver instance för UARTE:
nrfx_uarte_t instance = NRFX_UARTE_INSTANCE(0);
//skapar en buffer att ta emot tecken vi läser över UARTE
char uarte_buffer;
//en funktion för att skicka strängen data av storlek length, över UARTE
void uarte_write(char* data, int length)
{
nrfx_uarte_tx(&instance, data, length, 0);
}
int main(void)
{
//Vi kör med default settings och anger våra TX- och RX-pinnar:
const nrfx_uarte_config_t config = NRFX_UARTE_DEFAULT_CONFIG(PIN_TXD, PIN_RXD);
//Initierar UARTE:
nrfx_err_t errr = nrfx_uarte_init(&instance, &config, NULL);
if (errr != 0){
//Här kan vi implementera felhantering, men för stunden håller vi tummarna att allt funkar
}
char msg1[] = " \n\r Prova skriva något så ska den eka tillbaka 2x det du trycker \n\r";
nrfx_uarte_tx(&instance, msg1, sizeof(msg1), 0);
while(1)
{
//Vi väntar på att läsa ett tecken över UARTE
nrfx_uarte_rx (&instance, &uarte_buffer, sizeof(uarte_buffer));
//Om vi lyckades läsa någonting så skickar vi tillbaka det som togs emot, två gånger
uarte_write(&uarte_buffer, sizeof(uarte_buffer));
uarte_write(&uarte_buffer, sizeof(uarte_buffer));
}
}
*//*
#include <nrfx.h>
#include <nrf5340_application.h>
#include <nrfx_config.h>
#include <nrf.h>
#include <nrf_gpio.h>
#include <nrfx_systick.h>*/

/*By Daniel Morberg*/
/*'Requires 'NRFX_SYSTICK_ENABLED 1' in nrfx_config_nrf5340_application.h and nrfx_systic.c included*/
/*Ni kan behöva köra en "make clean" efter ni inkluderat en ny .c fil. */

/*
From the NRF5340DK documentation:

Button 1    P0.23   i.e. 23
Button 2    P0.24
Button 3    P0.08
Button 4    P0.09
LED 1       P0.28   i.e. 28
LED 2       P0.29
LED 3       P0.30
LED 4       P0.31

*/
/*

int main(void)
{
    nrf_gpio_cfg_output(30);
    nrfx_systick_init();

    while (1)
    {
        nrf_gpio_pin_set(30);
        nrfx_systick_delay_ms(500);
        nrf_gpio_pin_clear(30);
        nrfx_systick_delay_ms(500);
    }
}
*/



//SET TX and RX pins. Default is 20 and 22 for NRF5340DK.
//#define PIN_TX          (20)
//#define PIN_RX          (22)

/*
From the NRF5340DK documentation:
Button 1    P0.23   i.e. 23
Button 2    P0.24
Button 3    P0.08
Button 4    P0.09
LED 1       P0.28   i.e. 28
LED 2       P0.29
LED 3       P0.30
LED 4       P0.31
*/

/*#define LED1 (28)
#define LED2 (29)
#define BUTTON1 (23)
#define BUTTON2 (24)
#define LED_OFF 1
#define LED_ON 0
*/

//const nrfx_rtc_t rtc_instance = NRFX_RTC_INSTANCE(0);

/*int main(void)
{

    nrfx_rtc_config_t config = NRFX_RTC_DEFAULT_CONFIG;
    nrfx_err_t errr = nrfx_rtc_init(&rtc_instance, &config, NULL);
    nrfx_rtc_enable(&rtc_instance);
    /*nrfx_systick_init();

    nrf_gpio_cfg_output(LED1);
    nrf_gpio_cfg_output(LED2);

    nrf_gpio_pin_write(LED1, LED_OFF);
    nrf_gpio_pin_write(LED2, LED_OFF);

    nrf_gpio_cfg_input(BUTTON1, NRF_GPIO_PIN_PULLUP);
    nrf_gpio_cfg_input(BUTTON2, NRF_GPIO_PIN_PULLUP);

    while(1){

       nrfx_systick_delay_ms(50);

       if(nrf_gpio_pin_read(23)==0){
        nrf_gpio_pin_write(LED1, LED_ON);
       } else{nrf_gpio_pin_write(LED1, LED_OFF); }

       if(nrf_gpio_pin_read(24)==0){
        nrf_gpio_pin_write(LED2, LED_ON);
        nrfx_systick_delay_ms(3000);
       }
       nrf_gpio_pin_write(LED2, LED_OFF);
                
               
        }
*/
    
    
