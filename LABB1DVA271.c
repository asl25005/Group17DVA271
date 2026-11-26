#include <nrf_gpio.h>
#include <nrfx.h>
#include <nrfx_uarte.h>
#include <nrf5340_application.h>
#include <stdint.h>
#include <stdbool.h>
#include <dwt.h>
 

// UARTE0 - PC
#define PC_TX_PIN 20 
#define PC_RX_PIN 22

// UARTE1 - Raspberry Pi

#define RPI_TX_PIN 36// P1.04 -> Raspberry Pi RX
#define RPI_RX_PIN 37// P1.05 <- Raspberry Pi TX
#define PC_TX2_PIN 33 //P1.01
#define BAUDRATE 115200 //exempel 
#define DATAS  '5'//exempel 

// byt 04 til 01

static const nrfx_uarte_t uart0 =NRFX_UARTE_INSTANCE(0);

static const nrfx_uarte_t uart1 =NRFX_UARTE_INSTANCE(1);

// bufer
static uint8_t pc_rx;//from datro
static uint8_t rpi_rx;//from rpi
static uint8_t rpi_tx;//till rpi

static uint8_t startup_msg[] ="nRF5340 STARTED\r\n";
volatile int data; 

// falggor- funkar som strombrytare
static volatile bool startup_done = false;//fardigskickad?
static volatile bool echo_busy = false;//haller pa att skicka ?
static volatile bool rx_ready = false;//data mottagen?



void uart_bb_tx(uint32_t pin, uint8_t data, float baudrate)
{
    uint32_t cycles_per_bit =(uint32_t)(SystemCoreClock / baudrate);

    uint32_t next_cycle = dwt_get_cycle();

    nrf_gpio_pin_clear(pin);

    next_cycle += cycles_per_bit;
    dwt_delay_until_cycle(next_cycle);

    for (int i = 0; i < 8; i++)
    {
        if (data & (1 << i))
        {
            nrf_gpio_pin_set(pin);
        }
        else
        {
            nrf_gpio_pin_clear(pin);
        }

        next_cycle += cycles_per_bit;
        dwt_delay_until_cycle(next_cycle);
    }

    // Stoppbit = 1
    nrf_gpio_pin_set(pin);

    next_cycle += cycles_per_bit;
    dwt_delay_until_cycle(next_cycle);
}
//
void printbinary(uint8_t value)
{
 
    for (int i =7; i>= 0;i--)
    {
        
        if (value&(1 << i)) 
        {
            uart_bb_tx(33, '1', 115200);
        }
        else 
        {
           uart_bb_tx(33, '0', 115200);
        }
    }
    uart_bb_tx(33, '\r', 115200);
    uart_bb_tx(33, '\n', 115200);
        
}



static void uart0_handler(nrfx_uarte_event_t const *event,void *context)// UARTE0 INTERRUPT CALLBACK
{
    (void)context;

    if (event->type == NRFX_UARTE_EVT_RX_DONE)
    {
        nrfx_uarte_rx(&uart0, &pc_rx, 1);
    }
    else if (event->type == NRFX_UARTE_EVT_ERROR)
    {
        nrfx_uarte_rx(&uart0, &pc_rx, 1);
    }
}


static void uart1_handler(nrfx_uarte_event_t const *event,void *context)// UARTE1 INTERRUPT CALLBACK
{
    (void)context;

   //
   //f (event->type == NRFX_UARTE_EVT_TX_DONE) // Transmission finished
   //
   //   rx_ready = true;
   //   //if (!startup_done)
   //   //{
   //   //    startup_done = true;
   //   //}
   //   //else
   //   //{
   //   //    echo_busy = false;
   //   //}
   //


    if (event->type == NRFX_UARTE_EVT_RX_DONE) // Character received from Raspberry Pi
    {
        //rpi_tx = rpi_rx;
        rx_ready = true;
     // uart_bb_tx(33, 'A', 115200);
        //
        //if (!echo_busy && startup_done)// Echo received character
        //{
        //    echo_busy = true;
        //    
        //    nrfx_uarte_tx(&uart1,&rpi_tx,1,0);//AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA
        //}
        // nrfx_uarte_rx(&uart1, &rpi_rx, 1); // Prepare to receive next character
    }


    else if (event->type == NRFX_UARTE_EVT_ERROR) // UART error
    {
      
        nrfx_uarte_rx( &uart1, &rpi_rx,1);
    }
}


int main(void)
{
    dwt_init();
    nrfx_err_t err;


    nrfx_uarte_config_t config0 =NRFX_UARTE_DEFAULT_CONFIG(PC_TX_PIN,PC_RX_PIN);  // Initialize UARTE0

    config0.baudrate =NRF_UARTE_BAUDRATE_115200;

    err = nrfx_uarte_init(&uart0,&config0,uart0_handler);

    if (err != NRFX_SUCCESS)
    {
        while (1) {}
    }


    nrfx_uarte_config_t config1 = NRFX_UARTE_DEFAULT_CONFIG(RPI_TX_PIN,RPI_RX_PIN); // Initialize UARTE1

    config1.baudrate =NRF_UARTE_BAUDRATE_115200;

    err = nrfx_uarte_init(&uart1,&config1,uart1_handler);

    if (err != NRFX_SUCCESS)
    {
        while (1) {}
    }

    

    NVIC_ClearPendingIRQ(SERIAL0_IRQn);  // ENABLE INTERRUPTS
    NVIC_EnableIRQ(SERIAL0_IRQn);

    NVIC_ClearPendingIRQ(SERIAL1_IRQn);
    NVIC_EnableIRQ(SERIAL1_IRQn);

  __enable_irq();// GAME CHANGER

    err = nrfx_uarte_rx(&uart0,&pc_rx, 1 );    // Start receiving on UARTE0

    if (err != NRFX_SUCCESS)
    {
        while (1) {}
    }


   //err = nrfx_uarte_rx( &uart1,&rpi_rx,1);    // Start receiving on UARTE1

   //if (err != NRFX_SUCCESS)
   //{
   //    while (1) {}
   //}


    //err = nrfx_uarte_tx(&uart1,startup_msg,sizeof(startup_msg) - 1,0);    // Send startup message 

    //if (err != NRFX_SUCCESS)
    //{
    //    while (1) {}
    //}

    nrf_gpio_cfg_output(33);
    nrf_gpio_pin_set(33);


    err = nrfx_uarte_rx(&uart1, &rpi_rx, 1);

    if (err != NRFX_SUCCESS)
    {
        uart_bb_tx(33, 'E', 115200);
        while (1) {}
    }

    uart_bb_tx(33, 'K', 115200);

   while (1)
{
    if (rx_ready)
    {
        rx_ready = false;

        printbinary(rpi_rx);

        nrfx_uarte_rx(&uart1, &rpi_rx, 1);
    }
}
    
  // 
  // //uart_bb_tx(33, '5', 115200);

  //uint32_t next = dwt_get_cycle() + SystemCoreClock / 2;

  //dwt_delay_until_cycle(next);

  // while (1)  // Main loop
  // {
  //     __WFE();
  // }
  //
  // //uart_bb_tx( pin , data, baudrate) ;
}