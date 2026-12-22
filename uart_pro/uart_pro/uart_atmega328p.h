#ifndef UART_ATMEGA328P_H
#define UART_ATMEGA328P_H

#ifndef F_CPU
#define F_CPU 16000000UL  // 16 MHz clock
#endif

#include <stdint.h>
#include <stdbool.h>
#include <avr/io.h>
#include <avr/interrupt.h>

/* ============================================================================
 * HARDWARE REGISTER DEFINITIONS WITH BITFIELDS
 * ============================================================================ */

typedef struct {
    union {
        uint8_t reg;
        struct {
            uint8_t mpcm   : 1;  // Multi-processor Communication Mode
            uint8_t u2x    : 1;  // Double UART Transmission Speed
            uint8_t upe    : 1;  // USART Parity Error
            uint8_t dor    : 1;  // Data OverRun
            uint8_t fe     : 1;  // Frame Error
            uint8_t udre   : 1;  // USART Data Register Empty
            uint8_t txc    : 1;  // USART Transmit Complete
            uint8_t rxc    : 1;  // USART Receive Complete
        } bits;
    } ucsra;
    
    union {
        uint8_t reg;
        struct {
            uint8_t txb8   : 1;  // Transmit Data Bit 8
            uint8_t rxb8   : 1;  // Receive Data Bit 8
            uint8_t ucsz2  : 1;  // Character Size bit 2
            uint8_t txen   : 1;  // Transmitter Enable
            uint8_t rxen   : 1;  // Receiver Enable
            uint8_t udrie  : 1;  // USART Data Register Empty Interrupt Enable
            uint8_t txcie  : 1;  // TX Complete Interrupt Enable
            uint8_t rxcie  : 1;  // RX Complete Interrupt Enable
        } bits;
    } ucsrb;
    
    union {
        uint8_t reg;
        struct {
            uint8_t ucpol  : 1;  // Clock Polarity
            uint8_t ucsz0  : 1;  // Character Size bit 0
            uint8_t ucsz1  : 1;  // Character Size bit 1
            uint8_t usbs   : 1;  // Stop Bit Select
            uint8_t upm0   : 1;  // Parity Mode bit 0
            uint8_t upm1   : 1;  // Parity Mode bit 1
            uint8_t umsel0 : 1;  // USART Mode Select bit 0
            uint8_t umsel1 : 1;  // USART Mode Select bit 1
        } bits;
    } ucsrc;
    
    uint8_t reserved;
    
    union {
        uint16_t reg;
        struct {
            uint8_t low;
            uint8_t high;
        } bytes;
    } ubrr;
    
    uint8_t udr;  // USART Data Register
} uart_regs_t;

// Map the struct to hardware registers
#define UART0 ((volatile uart_regs_t*)&UCSR0A)

/* ============================================================================
 * CONFIGURATION ENUMERATIONS
 * ============================================================================ */

typedef enum {
    UART_BAUD_2400   = 2400,
    UART_BAUD_4800   = 4800,
    UART_BAUD_9600   = 9600,
    UART_BAUD_14400  = 14400,
    UART_BAUD_19200  = 19200,
    UART_BAUD_28800  = 28800,
    UART_BAUD_38400  = 38400,
    UART_BAUD_57600  = 57600,
    UART_BAUD_76800  = 76800,
    UART_BAUD_115200 = 115200,
    UART_BAUD_230400 = 230400,
    UART_BAUD_250000 = 250000,
    UART_BAUD_500000 = 500000
} uart_baud_t;

typedef enum {
    UART_DATA_5BIT = 0,
    UART_DATA_6BIT = 1,
    UART_DATA_7BIT = 2,
    UART_DATA_8BIT = 3,
    UART_DATA_9BIT = 7
} uart_data_bits_t;

typedef enum {
    UART_PARITY_NONE = 0,
    UART_PARITY_EVEN = 2,
    UART_PARITY_ODD  = 3
} uart_parity_t;

typedef enum {
    UART_STOP_1BIT = 0,
    UART_STOP_2BIT = 1
} uart_stop_bits_t;

typedef enum {
    UART_MODE_ASYNC = 0,
    UART_MODE_SYNC  = 1,
    UART_MODE_MSPIM = 3  // Master SPI Mode
} uart_mode_t;

typedef enum {
    UART_ERR_NONE    = 0x00,
    UART_ERR_FRAME   = 0x01,
    UART_ERR_OVERRUN = 0x02,
    UART_ERR_PARITY  = 0x04,
    UART_ERR_BUFFER_FULL = 0x08
} uart_error_t;

/* ============================================================================
 * CIRCULAR BUFFER IMPLEMENTATION
 * ============================================================================ */

#ifndef UART_TX_BUFFER_SIZE
#define UART_TX_BUFFER_SIZE 128
#endif

#ifndef UART_RX_BUFFER_SIZE
#define UART_RX_BUFFER_SIZE 128
#endif

typedef struct {
    volatile uint8_t buffer[UART_TX_BUFFER_SIZE];
    volatile uint16_t head;
    volatile uint16_t tail;
    volatile uint16_t count;
} uart_tx_buffer_t;

typedef struct {
    volatile uint8_t buffer[UART_RX_BUFFER_SIZE];
    volatile uint16_t head;
    volatile uint16_t tail;
    volatile uint16_t count;
} uart_rx_buffer_t;

/* ============================================================================
 * UART CONFIGURATION STRUCTURE
 * ============================================================================ */

typedef struct {
    uart_baud_t baud;
    uart_data_bits_t data_bits;
    uart_parity_t parity;
    uart_stop_bits_t stop_bits;
    uart_mode_t mode;
    bool double_speed;
    bool enable_tx_interrupt;
    bool enable_rx_interrupt;
} uart_config_t;

/* ============================================================================
 * UART DEVICE STRUCTURE
 * ============================================================================ */

typedef struct {
    volatile uart_regs_t *regs;
    uart_tx_buffer_t tx_buffer;
    uart_rx_buffer_t rx_buffer;
    volatile uart_error_t last_error;
    volatile uint32_t tx_count;
    volatile uint32_t rx_count;
    volatile uint32_t error_count;
} uart_device_t;

/* ============================================================================
 * GLOBAL DEVICE INSTANCE
 * ============================================================================ */

extern uart_device_t uart0_dev;

/* ============================================================================
 * API FUNCTION DECLARATIONS
 * ============================================================================ */

// Initialization and configuration
void uart_init(uart_device_t *dev, const uart_config_t *config);
void uart_deinit(uart_device_t *dev);
void uart_set_baud(uart_device_t *dev, uart_baud_t baud, bool double_speed);
void uart_set_frame_format(uart_device_t *dev, uart_data_bits_t data_bits, 
                          uart_parity_t parity, uart_stop_bits_t stop_bits);

// Basic TX/RX functions
bool uart_putc(uart_device_t *dev, uint8_t data);
bool uart_getc(uart_device_t *dev, uint8_t *data);
void uart_putc_blocking(uart_device_t *dev, uint8_t data);
uint8_t uart_getc_blocking(uart_device_t *dev);

// String and buffer functions
uint16_t uart_write(uart_device_t *dev, const uint8_t *data, uint16_t len);
uint16_t uart_read(uart_device_t *dev, uint8_t *data, uint16_t len);
void uart_puts(uart_device_t *dev, const char *str);
void uart_printf(uart_device_t *dev, const char *fmt, ...);

// Status and control functions
bool uart_tx_ready(uart_device_t *dev);
bool uart_rx_available(uart_device_t *dev);
uint16_t uart_tx_buffer_free(uart_device_t *dev);
uint16_t uart_rx_buffer_count(uart_device_t *dev);
void uart_flush_tx(uart_device_t *dev);
void uart_flush_rx(uart_device_t *dev);

// Error handling
uart_error_t uart_get_error(uart_device_t *dev);
void uart_clear_error(uart_device_t *dev);
const char* uart_error_string(uart_error_t error);

// Interrupt control
void uart_enable_tx_interrupt(uart_device_t *dev);
void uart_disable_tx_interrupt(uart_device_t *dev);
void uart_enable_rx_interrupt(uart_device_t *dev);
void uart_disable_rx_interrupt(uart_device_t *dev);

// Statistics
uint32_t uart_get_tx_count(uart_device_t *dev);
uint32_t uart_get_rx_count(uart_device_t *dev);
uint32_t uart_get_error_count(uart_device_t *dev);
void uart_reset_statistics(uart_device_t *dev);

/* ============================================================================
 * HELPER MACROS
 * ============================================================================ */

#define UART_DEFAULT_CONFIG() {        \
    .baud = UART_BAUD_9600,            \
    .data_bits = UART_DATA_8BIT,       \
    .parity = UART_PARITY_NONE,        \
    .stop_bits = UART_STOP_1BIT,       \
    .mode = UART_MODE_ASYNC,           \
    .double_speed = false,             \
    .enable_tx_interrupt = true,       \
    .enable_rx_interrupt = true        \
}

#endif // UART_ATMEGA328P_H

