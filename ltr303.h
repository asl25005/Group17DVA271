#ifndef LTR303_H
#define LTR303_H

#include <stdbool.h>
#include <stdint.h>

#define LTR303_I2C_ADDRESS 0x29

// Registeradresser som jag tror vi kommer att behöva (sida 14 i databladet)
#define LTR303_REGISTER_ALS_CONTR       0x80
#define LTR303_REGISTER_ALS_DATA_CH1_0  0x88
#define LTR303_REGISTER_ALS_DATA_CH1_1  0x89
#define LTR303_REGISTER_ALS_DATA_CH0_0  0x8A
#define LTR303_REGISTER_ALS_DATA_CH0_1  0x8B
#define LTR303_REGISTER_ALS_STATUS      0x8C

// Bitmaskar från datablad sida 25-26 (osäker om namn)
#define LTR303_ALS_GAIN_X1              0x01
#define LTR303_ALS_NEW_DATA_IS_READY    0x04

// Funktioner
int32_t init(int adapter_nr);
int32_t set_active(void);
int32_t has_new_data(void);
uint16_t sample_data_ch1(void);
uint16_t sample_data_ch0(void);

#endif