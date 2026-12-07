#include "ltr303.h"

#include <stdio.h>
#include <stdint.h>

#include <linux/i2c-dev.h>
#include <linux/i2c.h>
#include <fcntl.h>
#include <errno.h> // For error integer
#include <unistd.h> // write(), read(), close()


#include <sys/ioctl.h>
#include <i2c/smbus.h>



int32_t init(int adapter_nr){}
int32_t set_active(void){}
int32_t has_new_data(void){}
uint16_t sample_data_ch1(void){}
uint16_t sample_data_ch0(void){}