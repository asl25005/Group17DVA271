#include "GRupp18.h"

nrfx_uarte_t instance = NRFX_UARTE_INSTANCE(0);
const nrfx_rtc_t rtc_instance = NRFX_RTC_INSTANCE(0);

void uarte_write(char* data, int length)
{
nrfx_uarte_tx(&instance, data, length, 0);
}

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


void SendInt(int number, char str[])
{  
sprintf(str, "%d", number);
}

int ReadInt(char numbers[], int lenght, char buffer){
    
    ReadString(numbers, lenght, buffer);
    int num = atoi(numbers);
    return num;
}