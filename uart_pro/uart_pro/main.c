

#include "uart_atmega328p.h"

#include <util/delay.h>
#include <string.h>

/* ============================================================================
 * APPLICATION CALLBACKS (Optional)
 * ============================================================================ */

// Callback for received line (command processing)
void process_command(char *cmd) {
    if (strcmp(cmd, "status") == 0) {
        uart_printf(&uart0_dev, "TX: %lu, RX: %lu, Errors: %lu\n\r",
                   uart_get_tx_count(&uart0_dev),
                   uart_get_rx_count(&uart0_dev),
                   uart_get_error_count(&uart0_dev));
    }
    else if (strcmp(cmd, "help") == 0) {
        uart_puts(&uart0_dev, "Commands: status, help, reset, echo <text>\n\r");
    }
    else if (strcmp(cmd, "reset") == 0) {
        uart_reset_statistics(&uart0_dev);
        uart_puts(&uart0_dev, "Statistics reset\n\r");
    }
    else if (strncmp(cmd, "echo ", 5) == 0) {
        uart_puts(&uart0_dev, cmd + 5);
        uart_puts(&uart0_dev, "\n\r");
    }
    else {
        uart_printf(&uart0_dev, "Unknown command: %s\n\r", cmd);
    }
}

/* ============================================================================
 * MAIN APPLICATION
 * ============================================================================ */

int main(void) {
    
    /* ------------------------------------------------------------------------
     * 1. INITIALIZATION - Configure and start UART
     * ------------------------------------------------------------------------ */
    
    // Method 1: Use default configuration (9600 baud, 8N1)
    uart_config_t config = UART_DEFAULT_CONFIG();
    
    // Method 2: Customize configuration
    config.baud = UART_BAUD_38400;          // High speed
    config.data_bits = UART_DATA_8BIT;       // 8 data bits
    config.parity = UART_PARITY_NONE;        // No parity
    config.stop_bits = UART_STOP_1BIT;       // 1 stop bit
    config.double_speed = false;             // Normal speed mode
    config.enable_tx_interrupt = true;       // Buffered TX
    config.enable_rx_interrupt = true;       // Buffered RX
    
    // Initialize UART with configuration
    uart_init(&uart0_dev, &config);
    
    // Enable global interrupts (REQUIRED for buffered I/O)
    sei();
    
    /* ------------------------------------------------------------------------
     * 2. STARTUP MESSAGE
     * ------------------------------------------------------------------------ */
    
    uart_puts(&uart0_dev, "\n\r");
    uart_puts(&uart0_dev, "========================================\n\r");
    uart_puts(&uart0_dev, "  ATmega328P UART Professional Library\n\r");
    uart_printf(&uart0_dev, "  %lu baud, 8N1\n\r", (uint32_t)config.baud);
    uart_puts(&uart0_dev, "========================================\n\r");
    uart_printf(&uart0_dev, "F_CPU: %lu Hz\n\r", F_CPU);
    uart_printf(&uart0_dev, "TX Buffer: %d bytes\n\r", UART_TX_BUFFER_SIZE);
    uart_printf(&uart0_dev, "RX Buffer: %d bytes\n\r", UART_RX_BUFFER_SIZE);
    uart_puts(&uart0_dev, "Type 'help' for commands\n\r\n\r");
    
    /* ------------------------------------------------------------------------
     * 3. APPLICATION VARIABLES
     * ------------------------------------------------------------------------ */
    
    char rx_line[128];
    uint8_t rx_idx = 0;
    uint32_t counter = 0;
    uint32_t last_heartbeat = 0;
    
    /* ------------------------------------------------------------------------
     * 4. MAIN LOOP - Demonstrates common patterns
     * ------------------------------------------------------------------------ */
    
    while (1) {
        
        // Pattern 1: NON-BLOCKING CHARACTER RECEPTION
        // Best for: Real-time systems, command line interfaces
        uint8_t c;
        if (uart_getc(&uart0_dev, &c)) {
            
            // Echo character back
            uart_putc(&uart0_dev, c);
            
            // Build line buffer
            if (c == '\r' || c == '\n') {
                if (rx_idx > 0) {
                    uart_puts(&uart0_dev, "\n\r");
                    rx_line[rx_idx] = '\0';
                    
                    // Process complete line
                    process_command(rx_line);
                    
                    // Reset buffer
                    rx_idx = 0;
                    uart_puts(&uart0_dev, "> ");
                }
            }
            else if (c == 127 || c == 8) {  // Backspace
                if (rx_idx > 0) {
                    rx_idx--;
                    uart_puts(&uart0_dev, "\b \b");
                }
            }
            else if (rx_idx < sizeof(rx_line) - 1) {
                rx_line[rx_idx++] = c;
            }
        }
        
        // Pattern 2: CHECK BUFFER STATUS
        // Useful for: Flow control, debugging
        if (uart_tx_buffer_free(&uart0_dev) < 10) {
            // TX buffer nearly full, slow down or wait
            _delay_ms(1);
        }
        
        // Pattern 3: ERROR CHECKING
        // Best practice: Check periodically in critical systems
        uart_error_t err = uart_get_error(&uart0_dev);
        if (err != UART_ERR_NONE) {
            uart_printf(&uart0_dev, "\n\rERROR: %s\n\r", uart_error_string(err));
            uart_clear_error(&uart0_dev);
            uart_puts(&uart0_dev, "> ");
        }
        
        // Pattern 4: PERIODIC TRANSMISSION
        // Example: Heartbeat every ~1 second
        counter++;
        if (counter - last_heartbeat > 50000) {
            // Only send if we have buffer space
            if (uart_tx_buffer_free(&uart0_dev) > 50) {
                // Silent heartbeat (could be a LED blink instead)
            }
            last_heartbeat = counter;
        }
        
        // Pattern 5: BULK READ
        // uart_read() takes many bytes at once. Don't use it together with
        // Pattern 1: bytes taken here never reach the command line above.
    }
    
    return 0;
}

/* ============================================================================
 * ALTERNATIVE USAGE PATTERNS
 * ============================================================================ */

#if 0  // Disable compilation of examples

// EXAMPLE 1: Simple echo server (blocking)
void example_blocking_echo(void) {
    uart_config_t cfg = UART_DEFAULT_CONFIG();
    uart_init(&uart0_dev, &cfg);
    sei();
    
    while (1) {
        uint8_t c = uart_getc_blocking(&uart0_dev);
        uart_putc_blocking(&uart0_dev, c);
    }
}

// EXAMPLE 2: Binary data transmission
void example_binary_data(void) {
    uint8_t sensor_data[64];
    
    // Read sensors into buffer
    // ... fill sensor_data ...
    
    // Send header
    uart_puts(&uart0_dev, "DATA:");
    
    // Send binary payload
    uart_write(&uart0_dev, sensor_data, sizeof(sensor_data));
    
    // Send terminator
    uart_puts(&uart0_dev, "\r\n");
}

// EXAMPLE 3: Formatted data logging
void example_data_logging(void) {
    float temperature = 23.5;
    uint16_t humidity = 65;
    uint32_t timestamp = 12345678;
    
    uart_printf(&uart0_dev, "[%lu] Temp: %.2f C, Humidity: %d%%\n",
               timestamp, temperature, humidity);
}

// EXAMPLE 4: Wait for specific response (with timeout)
bool example_wait_response(const char *expected, uint16_t timeout_ms) {
    char buffer[32];
    uint8_t idx = 0;
    uint16_t elapsed = 0;
    
    while (elapsed < timeout_ms) {
        uint8_t c;
        if (uart_getc(&uart0_dev, &c)) {
            if (idx < sizeof(buffer) - 1) {
                buffer[idx++] = c;
                buffer[idx] = '\0';
                
                if (strstr(buffer, expected)) {
                    return true;  // Found!
                }
            }
        }
        _delay_ms(1);
        elapsed++;
    }
    return false;  // Timeout
}

// EXAMPLE 5: Low-power mode (disable when not needed)
void example_power_saving(void) {
    // Disable UART when not in use
    uart_deinit(&uart0_dev);
    
    // ... enter sleep mode ...
    
    // Re-enable when needed
    uart_config_t cfg = UART_DEFAULT_CONFIG();
    uart_init(&uart0_dev, &cfg);
    sei();
}

// EXAMPLE 6: Change baud rate on the fly
void example_dynamic_baud(void) {
    // Start at low speed
    uart_config_t cfg = UART_DEFAULT_CONFIG();
    cfg.baud = UART_BAUD_9600;
    uart_init(&uart0_dev, &cfg);
    sei();
    
    uart_puts(&uart0_dev, "Starting at 9600 baud\r\n");
    uart_flush_tx(&uart0_dev);
    _delay_ms(100);
    
    // Switch to high speed
    uart_set_baud(&uart0_dev, UART_BAUD_115200, true);  // 16 MHz: use double speed (2.1% error)
    _delay_ms(10);
    
    uart_puts(&uart0_dev, "Now at 115200 baud\r\n");
}

// EXAMPLE 7: Multi-byte packet reception
typedef struct {
    uint8_t header;
    uint8_t length;
    uint8_t data[64];
    uint8_t checksum;
} packet_t;

bool example_receive_packet(packet_t *pkt) {
    // Wait for header
    if (!uart_getc(&uart0_dev, &pkt->header)) return false;
    if (pkt->header != 0xAA) return false;
    
    // Get length
    if (!uart_getc(&uart0_dev, &pkt->length)) return false;
    if (pkt->length > 64) return false;
    
    // Get data
    for (uint8_t i = 0; i < pkt->length; i++) {
        if (!uart_getc(&uart0_dev, &pkt->data[i])) return false;
    }
    
    // Get checksum
    if (!uart_getc(&uart0_dev, &pkt->checksum)) return false;
    
    // Verify checksum
    uint8_t calc_sum = pkt->header + pkt->length;
    for (uint8_t i = 0; i < pkt->length; i++) {
        calc_sum += pkt->data[i];
    }
    
    return (calc_sum == pkt->checksum);
}

#endif  // Examples

/* ============================================================================
 * BEST PRACTICES SUMMARY
 * ============================================================================ */

/*
 * 1. ALWAYS call sei() after uart_init() to enable interrupts
 * 
 * 2. USE non-blocking uart_getc() and uart_putc() in main loop
 *    - Better for real-time responsiveness
 *    - Allows multitasking
 * 
 * 3. USE blocking uart_getc_blocking() only when:
 *    - Waiting for specific input is required
 *    - No other tasks need processing
 * 
 * 4. CHECK buffer status with uart_tx_buffer_free() before bulk writes
 *    - Prevents data loss
 *    - Enables flow control
 * 
 * 5. MONITOR errors with uart_get_error() in critical applications
 *    - Detect communication problems early
 *    - Log for debugging
 * 
 * 6. USE uart_flush_tx() before:
 *    - Entering sleep mode
 *    - Switching baud rates
 *    - Resetting communication
 * 
 * 7. TUNE buffer sizes (UART_TX_BUFFER_SIZE, UART_RX_BUFFER_SIZE)
 *    - Larger = more RAM, better burst handling
 *    - Smaller = less RAM, faster response
 * 
 * 8. USE uart_printf() sparingly
 *    - Convenient but uses stack space
 *    - Consider pre-formatted strings for constrained systems
 * 
 * 9. IMPLEMENT command parsing incrementally
 *    - Build line buffers character by character
 *    - Process on newline
 * 
 * 10. MAINTAIN statistics for diagnostics
 *     - Use uart_get_tx_count(), uart_get_rx_count()
 *     - Reset with uart_reset_statistics()
 */
