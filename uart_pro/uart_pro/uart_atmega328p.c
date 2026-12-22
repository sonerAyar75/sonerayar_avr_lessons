

#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include <util/atomic.h>
#include "uart_atmega328p.h"

// Global device instance
uart_device_t uart0_dev = {
	.regs = UART0,
	.tx_buffer = {.head = 0, .tail = 0, .count = 0},
	.rx_buffer = {.head = 0, .tail = 0, .count = 0},
	.last_error = UART_ERR_NONE,
	.tx_count = 0,
	.rx_count = 0,
	.error_count = 0
};

/* ============================================================================
 * INITIALIZATION AND CONFIGURATION
 * ============================================================================ */

void uart_init(uart_device_t *dev, const uart_config_t *config) {
    // Disable UART during configuration
    dev->regs->ucsrb.bits.txen = 0;
    dev->regs->ucsrb.bits.rxen = 0;
    
    // Set baud rate
    uart_set_baud(dev, config->baud, config->double_speed);
    
    // Set frame format
    uart_set_frame_format(dev, config->data_bits, config->parity, config->stop_bits);
    
    // Set mode
    dev->regs->ucsrc.bits.umsel0 = (config->mode & 0x01);
    dev->regs->ucsrc.bits.umsel1 = (config->mode & 0x02) >> 1;
    
    // Clear buffers
    uart_flush_tx(dev);
    uart_flush_rx(dev);
    
    // Clear error flags
    dev->last_error = UART_ERR_NONE;
    
    // Enable TX and RX
    dev->regs->ucsrb.bits.txen = 1;
    dev->regs->ucsrb.bits.rxen = 1;
    
    // Configure interrupts
    if (config->enable_rx_interrupt) {
        dev->regs->ucsrb.bits.rxcie = 1;
    }
    
    if (config->enable_tx_interrupt) {
        dev->regs->ucsrb.bits.udrie = 0;  // Will be enabled when data is available
    }
}

void uart_deinit(uart_device_t *dev) {
    // Disable interrupts
    dev->regs->ucsrb.bits.rxcie = 0;
    dev->regs->ucsrb.bits.txcie = 0;
    dev->regs->ucsrb.bits.udrie = 0;
    
    // Disable TX and RX
    dev->regs->ucsrb.bits.txen = 0;
    dev->regs->ucsrb.bits.rxen = 0;
    
    // Clear buffers
    uart_flush_tx(dev);
    uart_flush_rx(dev);
}

void uart_set_baud(uart_device_t *dev, uart_baud_t baud, bool double_speed) {
    uint16_t ubrr_val;
    
    dev->regs->ucsra.bits.u2x = double_speed ? 1 : 0;
    
    // Round to the nearest divisor (plain division always rounds down)
    if (double_speed) {
        ubrr_val = ((F_CPU + 4UL * baud) / (8UL * baud)) - 1;
    } else {
        ubrr_val = ((F_CPU + 8UL * baud) / (16UL * baud)) - 1;
    }
    
    dev->regs->ubrr.bytes.high = (uint8_t)(ubrr_val >> 8);
    dev->regs->ubrr.bytes.low = (uint8_t)ubrr_val;
}

void uart_set_frame_format(uart_device_t *dev, uart_data_bits_t data_bits, 
                          uart_parity_t parity, uart_stop_bits_t stop_bits) {
    // Set character size
    dev->regs->ucsrc.bits.ucsz0 = (data_bits & 0x01);
    dev->regs->ucsrc.bits.ucsz1 = (data_bits & 0x02) >> 1;
    dev->regs->ucsrb.bits.ucsz2 = (data_bits & 0x04) >> 2;
    
    // Set parity
    dev->regs->ucsrc.bits.upm0 = (parity & 0x01);
    dev->regs->ucsrc.bits.upm1 = (parity & 0x02) >> 1;
    
    // Set stop bits
    dev->regs->ucsrc.bits.usbs = stop_bits;
}

/* ============================================================================
 * BASIC TX/RX FUNCTIONS
 * ============================================================================ */

bool uart_putc(uart_device_t *dev, uint8_t data) {
    uint8_t sreg = SREG;
    cli();
    
    if (dev->tx_buffer.count >= UART_TX_BUFFER_SIZE) {
        SREG = sreg;
        return false;
    }
    
    dev->tx_buffer.buffer[dev->tx_buffer.head] = data;
    dev->tx_buffer.head = (dev->tx_buffer.head + 1) % UART_TX_BUFFER_SIZE;
    dev->tx_buffer.count++;
    
    // Enable data register empty interrupt
    dev->regs->ucsrb.bits.udrie = 1;
    
    SREG = sreg;
    return true;
}

bool uart_getc(uart_device_t *dev, uint8_t *data) {
    uint8_t sreg = SREG;
    cli();
    
    if (dev->rx_buffer.count == 0) {
        SREG = sreg;
        return false;
    }
    
    *data = dev->rx_buffer.buffer[dev->rx_buffer.tail];
    dev->rx_buffer.tail = (dev->rx_buffer.tail + 1) % UART_RX_BUFFER_SIZE;
    dev->rx_buffer.count--;
    
    SREG = sreg;
    return true;
}

void uart_putc_blocking(uart_device_t *dev, uint8_t data) {
    while (!uart_putc(dev, data));
}

uint8_t uart_getc_blocking(uart_device_t *dev) {
    uint8_t data;
    while (!uart_getc(dev, &data));
    return data;
}

/* ============================================================================
 * STRING AND BUFFER FUNCTIONS
 * ============================================================================ */

uint16_t uart_write(uart_device_t *dev, const uint8_t *data, uint16_t len) {
    uint16_t written = 0;
    for (uint16_t i = 0; i < len; i++) {
        if (!uart_putc(dev, data[i])) {
            break;
        }
        written++;
    }
    return written;
}

uint16_t uart_read(uart_device_t *dev, uint8_t *data, uint16_t len) {
    uint16_t read = 0;
    for (uint16_t i = 0; i < len; i++) {
        if (!uart_getc(dev, &data[i])) {
            break;
        }
        read++;
    }
    return read;
}

void uart_puts(uart_device_t *dev, const char *str) {
    while (*str) {
        uart_putc_blocking(dev, *str++);
    }
}

void uart_printf(uart_device_t *dev, const char *fmt, ...) {
    char buffer[128];
    va_list args;
    va_start(args, fmt);
    vsnprintf(buffer, sizeof(buffer), fmt, args);
    va_end(args);
    uart_puts(dev, buffer);
}

/* ============================================================================
 * STATUS AND CONTROL FUNCTIONS
 * ============================================================================ */

bool uart_tx_ready(uart_device_t *dev) {
    return dev->tx_buffer.count < UART_TX_BUFFER_SIZE;
}

bool uart_rx_available(uart_device_t *dev) {
    return dev->rx_buffer.count > 0;
}

uint16_t uart_tx_buffer_free(uart_device_t *dev) {
    return UART_TX_BUFFER_SIZE - dev->tx_buffer.count;
}

uint16_t uart_rx_buffer_count(uart_device_t *dev) {
    return dev->rx_buffer.count;
}

void uart_flush_tx(uart_device_t *dev) {
    uint8_t sreg = SREG;
    cli();
    dev->tx_buffer.head = 0;
    dev->tx_buffer.tail = 0;
    dev->tx_buffer.count = 0;
    SREG = sreg;
}

void uart_flush_rx(uart_device_t *dev) {
    uint8_t sreg = SREG;
    cli();
    dev->rx_buffer.head = 0;
    dev->rx_buffer.tail = 0;
    dev->rx_buffer.count = 0;
    SREG = sreg;
}

/* ============================================================================
 * ERROR HANDLING
 * ============================================================================ */

uart_error_t uart_get_error(uart_device_t *dev) {
    return dev->last_error;
}

void uart_clear_error(uart_device_t *dev) {
    dev->last_error = UART_ERR_NONE;
}

const char* uart_error_string(uart_error_t error) {
    switch (error) {
        case UART_ERR_NONE:        return "No error";
        case UART_ERR_FRAME:       return "Frame error";
        case UART_ERR_OVERRUN:     return "Data overrun";
        case UART_ERR_PARITY:      return "Parity error";
        case UART_ERR_BUFFER_FULL: return "Buffer full";
        default:                   return "Unknown error";
    }
}

/* ============================================================================
 * INTERRUPT CONTROL
 * ============================================================================ */

void uart_enable_tx_interrupt(uart_device_t *dev) {
    dev->regs->ucsrb.bits.udrie = 1;
}

void uart_disable_tx_interrupt(uart_device_t *dev) {
    dev->regs->ucsrb.bits.udrie = 0;
}

void uart_enable_rx_interrupt(uart_device_t *dev) {
    dev->regs->ucsrb.bits.rxcie = 1;
}

void uart_disable_rx_interrupt(uart_device_t *dev) {
    dev->regs->ucsrb.bits.rxcie = 0;
}

/* ============================================================================
 * STATISTICS
 * ============================================================================ */

// 32-bit counters are updated in the ISRs: read them with interrupts disabled
static uint32_t read_counter(const volatile uint32_t *counter) {
    uint32_t value;
    ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
        value = *counter;
    }
    return value;
}

uint32_t uart_get_tx_count(uart_device_t *dev) {
    return read_counter(&dev->tx_count);
}

uint32_t uart_get_rx_count(uart_device_t *dev) {
    return read_counter(&dev->rx_count);
}

uint32_t uart_get_error_count(uart_device_t *dev) {
    return read_counter(&dev->error_count);
}

void uart_reset_statistics(uart_device_t *dev) {
    ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
        dev->tx_count = 0;
        dev->rx_count = 0;
        dev->error_count = 0;
    }
}

/* ============================================================================
 * INTERRUPT SERVICE ROUTINES
 * ============================================================================ */

// USART RX Complete Interrupt
ISR(USART_RX_vect) {
    uart_device_t *dev = &uart0_dev;
    
    // Check for errors
    uint8_t status = dev->regs->ucsra.reg;
    uint8_t data = dev->regs->udr;
    
    if (status & (1 << FE0)) {
        dev->last_error |= UART_ERR_FRAME;
        dev->error_count++;
    }
    if (status & (1 << DOR0)) {
        dev->last_error |= UART_ERR_OVERRUN;
        dev->error_count++;
    }
    if (status & (1 << UPE0)) {
        dev->last_error |= UART_ERR_PARITY;
        dev->error_count++;
    }
    
    // Store data in buffer
    if (dev->rx_buffer.count < UART_RX_BUFFER_SIZE) {
        dev->rx_buffer.buffer[dev->rx_buffer.head] = data;
        dev->rx_buffer.head = (dev->rx_buffer.head + 1) % UART_RX_BUFFER_SIZE;
        dev->rx_buffer.count++;
        dev->rx_count++;
    } else {
        dev->last_error |= UART_ERR_BUFFER_FULL;
        dev->error_count++;
    }
}

// USART Data Register Empty Interrupt
ISR(USART_UDRE_vect) {
    uart_device_t *dev = &uart0_dev;
    
    if (dev->tx_buffer.count > 0) {
        dev->regs->udr = dev->tx_buffer.buffer[dev->tx_buffer.tail];
        dev->tx_buffer.tail = (dev->tx_buffer.tail + 1) % UART_TX_BUFFER_SIZE;
        dev->tx_buffer.count--;
        dev->tx_count++;
    } else {
        // No more data, disable interrupt
        dev->regs->ucsrb.bits.udrie = 0;
    }
}
