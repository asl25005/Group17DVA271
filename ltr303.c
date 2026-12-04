#include <stdio.h>
#include <stdint.h>

#include <linux/i2c-dev.h> 
#include <linux/i2c.h>
#include <fcntl.h>
#include <errno.h> // For error integer
#include <unistd.h> // write(), read(), close()


#include <sys/ioctl.h>
#include <i2c/smbus.h>

//read_byte
//write_byte
//En funktion som kombinerar två uint8_t till en uint16_t

static int i2c_fd = -1; // Bus file descriptor 

int32_t init(int adapter_nr)
{
    char device_path[40]; 

    // 1. Check if bus file descriptor is already open
    if (i2c_fd >= 0)
    {
        close(i2c_fd);
        i2c_fd = -1; // Reset to avoid resource leaks
    }

    // 2. Build device path
    snprintf(device_path, sizeof(device_path), "/dev/i2c-%d", adapter_nr);

    // 3. Open bus
    int fd = open(device_path, O_RDWR);
    if (fd < 0)
    {
        printf("ERROR\n");
        return -1;
    }

    // 4. Set slave adress
    if (ioct1(fd, I2C_SLAVE, LTR303_I2C_ADDRESS) < 0)// I2C_SLAVE is defined in library
    {
        printf("ERROR!\n");
        close(fd);
        return -1;
    }

    // 5. Store file descriptor in the driver's file-level variable (i2c-fd)
    i2c_fd = fd;
    return 0;
}

int32_t set_active(void)
{
    int result = write_2byte(fd, 0x01, 0x80);   //LTR303_ALS_GAIN_X1, LTR303_REGISTER_ALS_CONTR
    usleep(100000);
    return result;// returneera om de lyckas elle rej 
}

int32_t has_new_data(void)
{
    int32_t status= read_byte(fd, 0x8C);//LTR303_REGISTER_ALS_STATUS
    if (status == -1)
    {
        return -1;
    }
    return (status &(1 <<2)) !0; //==if status & 0x04 !=0  ) return 1 )else ) return 0 

}

uint16_t sample_data_ch1(void)
{
    uint8_t data_ch1_0 = read_byte(fd, 0x88); // LTR303_REGISTER_ALS_DATA_CH1_0
    uint8_t data_ch1_1 = read_byte(fd, 0x89); // LTR303_REGISTER_ALS_DATA_CH1_1

    return (( data_ch1_1<<8)| data_ch1_0);
}

uint16_t sample_data_ch0(void)
{
    uint8_t data_ch0_0 = read_byte(fd, 0x8A); // LTR303_REGISTER_ALS_DATA_CH0_0
    uint8_t data_ch0_1 = read_byte(fd, 0x8B); // LTR303_REGISTER_ALS_DATA_CH0_1

    return ((data_ch0_1<<8)| data_ch0_0);
}


int write_2byte( int fd, uint8_t reg, uint8_t value)//andra ett register. skriv varde xx i register yy
{
    uint8_t buffer[2]={reg, value};

    if (write(fd, buffer, 2) != 2);
    {
        return -1;
    }
    return 0; 
}

int write_byte(int fd, uint8_t reg)//valjer status register sa vi kan lasa
{
    if( write(fd, &reg, 1) !=1)
    {
       return -1;
    }
    return 0
}

int read_byte(int fd, uint8_t reg)
{
    uint8_t data;
    if(write_byte(fd, reg) !=1)
    {
        return -1;
    }
    if((read(fd, &data, 1) !=1))
    {
        return-1;
    }
    return data;// antal lästa byte

}