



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


// // #include <nrfx.h>
// // #include <nrfx_uarte.h>
// // #include <nrf5340_application.h>
// // #include <stdint.h>

// // // nRF5340 DK
// // // P1.04 = TX till Raspberry Pi
// // // P1.05 = RX från Raspberry Pi
// // #define UART_TX_PIN 36
// // #define UART_RX_PIN 37

// // // UARTE1
// // static const nrfx_uarte_t uart = NRFX_UARTE_INSTANCE(1);

// // // Buffertar för EasyDMA
// // static uint8_t rx_data[1];
// // static uint8_t tx_data[1];

// // int main(void)
// // {
// //     nrfx_uarte_config_t config =
// //         NRFX_UARTE_DEFAULT_CONFIG(UART_TX_PIN, UART_RX_PIN);

// //     // Samma hastighet som Minicom
// //     config.baudrate = NRF_UARTE_BAUDRATE_115200;

    

// //     // NULL = blockerande kommunikation, inga callbacks
// //     nrfx_err_t err = nrfx_uarte_init(&uart, &config, NULL);

// //     if (err != NRFX_SUCCESS)
// //     {
// //         while (1)
// //         {
// //             // Initiering misslyckades
// //         }
// //     }

// //     while (1)
// //     {
// //         // Vänta tills Raspberry Pi skickar en byte
// //         err = nrfx_uarte_rx(&uart, rx_data, 1);

// //         if (err == NRFX_SUCCESS)
// //         {
// //             // Kopiera mottagen byte
// //             tx_data[0] = rx_data[0];

// //             // Skicka samma byte tillbaka
// //             nrfx_uarte_tx(&uart, tx_data, 1, 0);
// //         }
// //     }
// // }



// #include <nrfx.h>
// #include <nrfx_uarte.h>
// #include <nrf5340_application.h>
// #include <stdint.h>
// #include <stdbool.h>

// // ========================================
// // PIN CONFIGURATION
// // ========================================

// // UARTE0 - PC
// #define PC_TX_PIN 20
// #define PC_RX_PIN 22

// // UARTE1 - Raspberry Pi
// #define RPI_TX_PIN 36
// #define RPI_RX_PIN 37

// // ========================================
// // UART INSTANCES
// // ========================================

// static const nrfx_uarte_t uart0 =
//     NRFX_UARTE_INSTANCE(0);

// static const nrfx_uarte_t uart1 =
//     NRFX_UARTE_INSTANCE(1);

// // ========================================
// // BUFFERS
// // ========================================

// static uint8_t pc_rx;
// static uint8_t rpi_rx;
// static uint8_t rpi_tx;

// static uint8_t startup_msg[] =
//     "nRF5340 STARTED\r\n";

// // ========================================
// // FLAGS
// // ========================================

// static volatile bool startup_done = false;
// static volatile bool echo_tx_done = false;
// static volatile bool rx_ready = false;

// // ========================================
// // UARTE0 EVENT HANDLER
// // ========================================

// static void uart0_handler(
//     nrfx_uarte_event_t const *event,
//     void *context)
// {
//     (void)context;

//     if (event->type == NRFX_UARTE_EVT_RX_DONE)
//     {
//         nrfx_uarte_rx(&uart0, &pc_rx, 1);
//     }
//     else if (event->type == NRFX_UARTE_EVT_ERROR)
//     {
//         nrfx_uarte_rx(&uart0, &pc_rx, 1);
//     }
// }

// // ========================================
// // UARTE1 EVENT HANDLER
// // ========================================

// static void uart1_handler(
//     nrfx_uarte_event_t const *event,
//     void *context)
// {
//     (void)context;

//     if (event->type == NRFX_UARTE_EVT_TX_DONE)
//     {
//         if (!startup_done)
//         {
//             // Startup message finished
//             startup_done = true;

//             // Start receiving from Raspberry Pi
//             nrfx_uarte_rx(&uart1, &rpi_rx, 1);
//         }
//         else
//         {
//             // Echo transmission finished
//             echo_tx_done = true;

//             // Receive next character
//             nrfx_uarte_rx(&uart1, &rpi_rx, 1);
//         }
//     }

//     else if (event->type == NRFX_UARTE_EVT_RX_DONE)
//     {
//         // Copy received character
//         rpi_tx = rpi_rx;

//         // Send it back to Raspberry Pi
//         nrfx_uarte_tx(&uart1, &rpi_tx, 1, 0);

//         rx_ready = true;
//     }

//     else if (event->type == NRFX_UARTE_EVT_ERROR)
//     {
//         // Restart reception after error
//         nrfx_uarte_rx(&uart1, &rpi_rx, 1);
//     }
// }

// // ========================================
// // MAIN
// // ========================================

// int main(void)
// {
//     nrfx_err_t err;

//     // ------------------------------------
//     // Initialize UARTE0
//     // ------------------------------------

//     nrfx_uarte_config_t config0 =
//         NRFX_UARTE_DEFAULT_CONFIG(
//             PC_TX_PIN,
//             PC_RX_PIN
//         );

//     config0.baudrate =
//         NRF_UARTE_BAUDRATE_115200;

//     err = nrfx_uarte_init(
//         &uart0,
//         &config0,
//         uart0_handler
//     );

//     if (err != NRFX_SUCCESS)
//     {
//         while (1) {}
//     }

//     // ------------------------------------
//     // Initialize UARTE1
//     // ------------------------------------

//     nrfx_uarte_config_t config1 =
//         NRFX_UARTE_DEFAULT_CONFIG(
//             RPI_TX_PIN,
//             RPI_RX_PIN
//         );

//     config1.baudrate =
//         NRF_UARTE_BAUDRATE_115200;

//     err = nrfx_uarte_init(
//         &uart1,
//         &config1,
//         uart1_handler
//     );

//     if (err != NRFX_SUCCESS)
//     {
//         while (1) {}
//     }

//     // ------------------------------------
//     // Start receiving on UARTE0
//     // ------------------------------------

//     err = nrfx_uarte_rx(
//         &uart0,
//         &pc_rx,
//         1
//     );

//     if (err != NRFX_SUCCESS)
//     {
//         while (1) {}
//     }

//     // ------------------------------------
//     // Send startup message to Raspberry Pi
//     // ------------------------------------

//     err = nrfx_uarte_tx(
//         &uart1,
//         startup_msg,
//         sizeof(startup_msg) - 1,
//         0
//     );

//     if (err != NRFX_SUCCESS)
//     {
//         while (1) {}
//     }

//     // ------------------------------------
//     // Main loop
//     // ------------------------------------

//     while (1)
//     {
//         __WFE();
//     }
// }


// #include "GRupp18.h"
// #include "sorting.h"
// #include "list.h"


// #define LED1 (28)
// #define LED2 (29)
// #define LED3 (30)
// #define LED4 (31)

// #define BUTTON1 (23)
// #define BUTTON2 (24)
// #define BUTTON3 (8)
// #define BUTTON4 (9)

// #define LED_OFF 1
// #define LED_ON 0

// #define RPI_TX_PIN 36
// #define RPI_RX_PIN 37
// #define PIN_TX (20)  
// #define PIN_RX (22)

// static uint8_t RPI_rx_buffer[1];
// static uint8_t RPI_tx_buffer[1];
// static uint8_t rx_buf;
// static uint8_t tx_buf;
   

// nrfx_uarte_t instance = NRFX_UARTE_INSTANCE(0);
// nrfx_uarte_t instance1 = NRFX_UARTE_INSTANCE(1);
// extern void uarte_handler(nrfx_uarte_event_t const *p_event, void *p_context);

// const nrfx_uarte_config_t uart_config = NRFX_UARTE_DEFAULT_CONFIG(PIN_TX, PIN_RX);
// const nrfx_uarte_config_t uart1_config = NRFX_UARTE_DEFAULT_CONFIG(RPI_RX_PIN, RPI_TX_PIN);


// void uarte_handler(nrfx_uarte_event_t const *p_event, void *p_context)// keyboard handler PC
// {
//     nrfx_uarte_t * p_inst = p_context;

//     if (p_event->type == NRFX_UARTE_EVT_RX_DONE)
//     {
    
//         nrfx_uarte_rx(&instance, &rx_buf, 1);
//     }
// }
// void uarte1_handler(nrfx_uarte_event_t const *p_event, void *p_context)// raspberry handler
// {
//     if (p_event->type == NRFX_UARTE_EVT_RX_DONE)
//     {
//         RPI_tx_buffer[0]=RPI_rx_buffer[0];
//         nrfx_uarte_tx(&instance1, RPI_tx_buffer, 1, 0);
//        nrf_gpio_pin_write(LED1, LED_ON);
//        nrfx_systick_delay_ms(500);
//        nrf_gpio_pin_write(LED1, LED_OFF);
//     }
//     else if(p_event->type == NRFX_UARTE_EVT_TX_DONE)
//     {
//         nrfx_uarte_rx(&instance1, RPI_rx_buffer, 1);
//     }
// }


// int main( )
// {
//    nrfx_err_t uart_err = nrfx_uarte_init(&instance, &uart_config, uarte_handler);
//  nrf_gpio_cfg_output(LED1);
// if (uart_err == NRFX_SUCCESS)
// {
//     nrfx_uarte_rx(&instance, &rx_buf, 1);
// }
//     nrfx_err_t uart1_err = nrfx_uarte_init(&instance1, &uart1_config, uarte1_handler);
//     if (uart1_err == NRFX_SUCCESS)
//     {
//         nrfx_uarte_rx(&instance1, RPI_rx_buffer, 1);
//         nrf_gpio_pin_write(LED1, LED_OFF);
//     }
//     while (1)
// {
//     __WFE();
// }
// }





/*extern uint8_t rx_buffer[1];
extern uint8_t rx_buf;

   

extern void uarte_handler(nrfx_uarte_event_t const *p_event, void *p_context);// Dessa finns redan i game.c


int main(void)
{
  
        
   
    nrfx_rtc_config_t rtc_config = NRFX_RTC_DEFAULT_CONFIG;

    nrfx_err_t rtc_err = nrfx_rtc_init(&rtc_instance, &rtc_config, NULL);//RTC INIT

    nrfx_rtc_enable(&rtc_instance);

    if (rtc_err != 0)
    {
    }

   
    nrfx_systick_init();

    
       
    
    NVIC_ClearPendingIRQ(NRFX_IRQ_NUMBER_GET(NRF_UARTE_INST_GET(0)));// UART INIT
    NVIC_EnableIRQ(NRFX_IRQ_NUMBER_GET(NRF_UARTE_INST_GET(0)));

    const nrfx_uarte_config_t uart_config =
        NRFX_UARTE_DEFAULT_CONFIG(PIN_TX, PIN_RX);

    nrfx_err_t uart_err =
        nrfx_uarte_init(&instance, &uart_config, uarte_handler);

    nrfx_uarte_rx(&instance, &rx_buf, 1);

    if (uart_err != 0)
    {
    }

    
       
   
    nrf_gpio_cfg_output(LED1); //LED CONFIG
    nrf_gpio_cfg_output(LED2);
    nrf_gpio_cfg_output(LED3);
    nrf_gpio_cfg_output(LED4);

    nrf_gpio_pin_write(LED1, LED_OFF);
    nrf_gpio_pin_write(LED2, LED_OFF);
    nrf_gpio_pin_write(LED3, LED_OFF);
    nrf_gpio_pin_write(LED4, LED_OFF);

    
       
    
    nrf_gpio_cfg_input(BUTTON1, NRF_GPIO_PIN_PULLUP);// BUTTON CONFIG
    nrf_gpio_cfg_input(BUTTON2, NRF_GPIO_PIN_PULLUP);
    nrf_gpio_cfg_input(BUTTON3, NRF_GPIO_PIN_PULLUP);
    nrf_gpio_cfg_input(BUTTON4, NRF_GPIO_PIN_PULLUP);

   */
      
  /*
int main(void)
{
    
   
    int test = MiniMadnessGAME();// starting the game
    if ( test == 1)
    {
         char won[] = "\n\rCONGRATS YOU WON\n\r";
        nrfx_uarte_tx(&instance, won, sizeof(won), 0);// you won
    }
    else
    {
        char lost[] = "\n\rGAME OVER\n\r";
        nrfx_uarte_tx(&instance, lost, sizeof(lost), 0);// you lost
    }
}
   
*/
/*#include <nrfx.h>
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
#include <assert.h>
//#include "BSTree-5.h"
//#include "hashtable.h"
#include "sorting.h"
#include "list.h"
#include "game.h"
#include <nrfx_gpiote.h>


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
#define SIZE 20
#define PIN_TX          (20)
#define PIN_RX          (22)
#define MY_GPIO_DIR_REG 0x50842500 + 0x014
#define MY_GPIO_OUT_REG 0x50842500 + 0x004
extern uint8_t rx_buffer[1];



int main(void)
{
    
    nrfx_rtc_config_t rtc_config = NRFX_RTC_DEFAULT_CONFIG;
nrfx_err_t rtc_err = nrfx_rtc_init( &rtc_instance, &rtc_config, NULL);
nrfx_rtc_enable(&rtc_instance);

    if (rtc_err != 0)
    { }
nrfx_systick_init();
NVIC_ClearPendingIRQ(NRFX_IRQ_NUMBER_GET(NRF_UARTE_INST_GET(0)));
NVIC_EnableIRQ(NRFX_IRQ_NUMBER_GET(NRF_UARTE_INST_GET(0)));
const nrfx_uarte_config_t uart_config = NRFX_UARTE_DEFAULT_CONFIG(PIN_TX, PIN_RX);
nrfx_err_t uart_err =nrfx_uarte_init(&instance, &uart_config, uarte_handler);
nrfx_uarte_rx(&instance, rx_buffer, 1);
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
if (uart_err != 0)
{
}
int test= ReflexGame();






} 
*/


/*
const nrfx_uarte_config_t uart_config = NRFX_UARTE_DEFAULT_CONFIG(PIN_TX, PIN_RX);
nrfx_err_t uart_err =nrfx_uarte_init(&instance, &uart_config, NULL);
if (uart_err != 0)
{
}
nrfx_rtc_config_t rtc_config = NRFX_RTC_DEFAULT_CONFIG;
nrfx_err_t rtc_err = nrfx_rtc_init( &rtc_instance, &rtc_config, NULL);
nrfx_rtc_enable(&rtc_instance);

    if (rtc_err != 0)
    { }
*/







/* *((volatile uint32_t *)(MY_GPIO_DIR_REG)) = 0xF0000000;

    while(1)
    {
        nrfx_systick_delay_ms(1000);
        *((volatile uint32_t*)(MY_GPIO_OUT_REG)) = 0x50000000;

        nrfx_systick_delay_ms(1000);
        *((volatile uint32_t*)(MY_GPIO_OUT_REG)) = 0xA0000000;
    }
*/






/*for ( int i= 0; i<TREESIZE; i++)
{
 insert_sorted(&root,i+1 );
}
balance_tree(&root);
nrf_systick_val_clear();
uint32_t pretime = nrf_systick_val_get();
find(root, TREESIZE);
uint32_t posttime = nrf_systick_val_get();
  int time =pretime-posttime;
  SendInt(time, str);

*/






 /*

int main(void)
{
    char test[]="hej\n";
char test2[]="hej2\n";
char test3[]="hej3\n";
char test4[]="hej4\n";
char test5[]="hej5\n";
char test6[]="hej6\n";
 HashTable ht;
initTable(&ht);
insert(&ht,48, test);
insert(&ht,49, test2);
insert(&ht,59, test3);
insert(&ht,69, test4);
insert(&ht,79, test5);
printTable(&ht);
insert(&ht,79, test6);
printTable(&ht);
char* testi = get(&ht, 79);
uarte_write(testi, sizeof(testi));
    int peek;
    int front;
    nrfx_systick_init();
    nrf_gpio_cfg_input(BUTTON1, NRF_GPIO_PIN_PULLUP);
    nrf_gpio_cfg_input(BUTTON2, NRF_GPIO_PIN_PULLUP);
    nrf_gpio_cfg_input(BUTTON3, NRF_GPIO_PIN_PULLUP);
    nrf_gpio_cfg_input(BUTTON4, NRF_GPIO_PIN_PULLUP);
const nrfx_uarte_config_t uart_config = NRFX_UARTE_DEFAULT_CONFIG(PIN_TX, PIN_RX);
nrfx_err_t uart_err =nrfx_uarte_init(&instance, &uart_config, NULL);
if (uart_err != 0)
{
}
nrfx_rtc_config_t rtc_config = NRFX_RTC_DEFAULT_CONFIG;
nrfx_err_t rtc_err = nrfx_rtc_init( &rtc_instance, &rtc_config, NULL);
nrfx_rtc_enable(&rtc_instance);

    if (rtc_err != 0)
    { }
List head = create_empty_list();
List ko = head;
List stack = head;
 
char str1[20];
while(1)
{

if ( nrf_gpio_pin_read(23) == 0)
{
   
   int sek = nrfx_rtc_counter_get(&rtc_instance);
    srand(sek);
    int n = rand()%9 +1; 
    
    if ( n%2== 0)// o jämn
    {
        add_first(&stack, n); // push
       // print_list(stack);
    }
    else
    {
        add_last(&ko, n);// engue
      //  print_list(ko);
    }
     
}
else if(nrf_gpio_pin_read(24) == 0 && stack !=NULL)
{ 
    remove_first(&stack);// pop
   // print_list(stack);
}
else if( nrf_gpio_pin_read(8) == 0 && ko !=NULL)
{
     
    remove_first(&ko);// deque
   // print_list(ko);
}
if(stack !=NULL)
 {

    peek = get_first_element(stack);// peek 
    //print_list(stack);
    SendInt(peek,str1);
 }

 if(ko !=NULL)
 {
 
 front = get_first_element(ko);//front
    //print_list(ko);
    SendInt(front,str1);
 }

 
 nrfx_systick_delay_ms(1000);

}
}

*/  









/*
char delay;
char amount;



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








/*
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


*/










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
 

















/*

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



s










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
    
    
