#include <stdio.h>
#include <stdint.h>

#include <linux/i2c-dev.h> 
#include <linux/i2c.h>
#include <fcntl.h>
#include <errno.h> // For error integer
#include <unistd.h> // write(), read(), close()
#include <sys/ioctl.h>
#include <i2c/smbus.h>

static int i2c_fd = -1; // Bus file descriptor 

// Funktion som kombinerar två uint8_t till en uint16_t
static uint16_t combine_u8_to_u16(uint8_t lsb, uint8_t msb)
{
    uint16_t high_byte = (uint16_t)msb << 8;
    uint16_t low_byte = lsb;

    return (high_byte | low_byte);
}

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
        perror("Failed to open the i2c bus");
        return -1;
    }

    // 4. Set slave adress
    if (ioctl(fd, I2C_SLAVE, LTR303_I2C_ADDRESS) < 0)// I2C_SLAVE is defined in library
    {
        perror("Failed to set slave address");
        close(fd);
        return -1;
    }

    // 5. Store file descriptor in the driver's file-level variable (i2c-fd)
    i2c_fd = fd;
    return 0;
}

int32_t set_active(void)
{
    if (i2c_fd < 0)
    {
        return -1; // I2C bus not initialized
    }

    //int result = write_2byte(fd, 0x01, 0x80);   //LTR303_ALS_GAIN_X1, LTR303_REGISTER_ALS_CONTR
    int result = write_2byte(i2c_fd, LTR303_REGISTER_ALS_CONTR, LTR303_ALS_GAIN_X1); // Set gain 1x and activate sensor (bit 0 = 1) in ALS_CONTR register
    usleep(100000);
    return result;// returneera om de lyckas elle rej 
}

int32_t has_new_data(void)
{
    if (i2c_fd < 0)
    {
        return -1; // I2C bus not initialized
    }

    int32_t status = read_byte(i2c_fd, LTR303_REGISTER_ALS_STATUS);
    //int32_t status= read_byte(fd, 0x8C);//LTR303_REGISTER_ALS_STATUS
    
    if (status < 0)
    {
        return -1;
    }

    /*if (status == -1)
    {
        return -1;
    }
    */

    // alt 1. return ((status & LTR303_ALS_NEW_DATA_IS_READY) != 0);

    // alt 2 för den är  ännu tydligare 
    if ((status & LTR303_ALS_NEW_DATA_IS_READY) != 0)
    {
        return 1;
    }
    else 
    {
        return 0;
    }

    // Vi har redan kollat status om det är < 0, (1 << 2) är per definition LTR303_ALS_NEW_DATA_IS_READY
    //return (status &(1 <<2)) !0; //==if status & 0x04 !=0  ) return 1 )else ) return 0 

}

uint16_t sample_data_ch1(void)
{
    if (i2c_fd < 0)
    {
        return -1; 
    }

    int lsb = read_byte(i2c_fd, LTR303_REGISTER_ALS_DATA_CH1_0);
    int msb = read_byte(i2c_fd, LTR303_REGISTER_ALS_DATA_CH1_1);

    if (lsb < 0 || msb < 0)
    {
        return -1;
    }

    return (uint32_t)combine_u8_to_u16(lsb, msb);
}

uint16_t sample_data_ch0(void)
{
    if (i2c_fd < 0)
    {
        return -1; 
    }

    int lsb = read_byte(i2c_fd, LTR303_REGISTER_ALS_DATA_CH0_0);
    int msb = read_byte(i2c_fd, LTR303_REGISTER_ALS_DATA_CH0_1);

    if (lsb < 0 || msb < 0)
    {
        return -1;
    }

    return (uint32_t)combine_u8_to_u16(lsb, msb);
}


int write_2byte( int fd, uint8_t reg, uint8_t value)//andra ett register. skriv varde xx i register yy
{
    uint8_t buffer[2] = {reg, value};

    if (write(fd, buffer, 2) != 2)
    {
        return -1;
    }

    return 0; 
}

int write_byte(int fd, uint8_t reg)//valjer status register sa vi kan lasa
{
    if (write(fd, &reg, 1) != 1)
    {
       return -1;
    }

    return 0;
}

int read_byte(int fd, uint8_t reg)
{
    uint8_t data = 0;

    if (write_byte(fd, reg) != 0)
    {
        return -1;
    }

    if (read(fd, &data, 1) != 1)
    {
        return-1;
    }

    return data;// antal lästa byte
}