
#include <avr/io.h>
#include <avr/interrupt.h>
#include "uart_sa.h"

// Macros ***************************************
#if USE_DOUBLE_SPEED
#define _BAUD(baud) ((F_CPU / (8UL * baud)) - 1)
#else
#define _BAUD(baud) ((F_CPU / (16UL * baud)) - 1)
#endif

// Ring Buffer **********************************
typedef struct{
	uint8_t buffer[UART_RX_BUFFER_SIZE];
	volatile uint8_t head;
	volatile uint8_t tail;
	volatile uint8_t count;
}RingBuffer;

static RingBuffer tx_buffer;
static RingBuffer rx_buffer;

// Overflow Flags ******************************
volatile bool uart_rx_overflow = false;
volatile bool uart_tx_overflow = false;

// Echo ****************************************
bool uart_echo_enabled = false;

// Helper Functions ****************************
// buffer_init
static inline void ring_buffer_init(RingBuffer* rb){
	rb->head = rb->tail = rb->count = 0;
}

// is_full
static inline bool ring_buffer_is_full(RingBuffer* rb, uint8_t size){
	return (rb->count >= size);
}

// is_empty
static inline bool ring_buffer_is_empty(RingBuffer* rb){
	return (rb->count == 0);
}

// buffer_write
static bool ring_buffer_write(RingBuffer* rb, uint8_t data, uint8_t size, volatile bool* overflow){
	if (ring_buffer_is_full(rb, size)) {
		*overflow = true;
		return false;
	}
	rb->buffer[rb->head] = data;
	rb->head = (rb->head + 1) % size;
	rb->count++;
	return true;
}

// buffer_read 
static bool ring_buffer_read(RingBuffer* rb, uint8_t* data, uint8_t size){
	if(ring_buffer_is_empty(rb)) return false;
	*data = rb->buffer[rb->tail];
	rb->tail = (rb->tail + 1) % size;
	rb->count--;
	return true;
}

// uart_putchar (TX)
int uart_putchar(char c, FILE* stream){
	(void)stream;

	// CRLF: \n -> \r\n
	if (c == '\n') {
		while (!ring_buffer_write(&tx_buffer, '\r', UART_TX_BUFFER_SIZE, &uart_tx_overflow));
		UCSR0B |= (1 << UDRIE0);  // start interrupt
	}
	
	const uint16_t TIMEOUT = 1000;
	uint16_t i;
	for ( i = 0; i < TIMEOUT; i++) {
		if (ring_buffer_write(&tx_buffer, c, UART_TX_BUFFER_SIZE, &uart_tx_overflow)) break;
		_delay_us(1);
	}
	UCSR0B |= (1 << UDRIE0);

	return 0;
}


// uart_getchar (RX) – Blocking, echo optional
int uart_getchar(FILE* stream){
	(void)stream;
	uint8_t c;
	
	while(!ring_buffer_read(&rx_buffer, &c, UART_RX_BUFFER_SIZE));  //wait

	// Echo
	if(uart_echo_enabled){
		uart_putchar((char)c, NULL);
	}

	return (int)c;
}

// ISRs
ISR(USART_RX_vect){
	uint8_t data = UDR0;
	ring_buffer_write(&rx_buffer, data, UART_RX_BUFFER_SIZE, &uart_rx_overflow);
}

ISR(USART_UDRE_vect){
	uint8_t data;
	if(ring_buffer_read(&tx_buffer, &data, UART_TX_BUFFER_SIZE)){
		UDR0 = data;	
	}else{
		if(tx_buffer.count == 0) 
		UCSR0B &= ~(1 << UDRIE0);  // if empty -> close	
	}
}

// Public Functions ****************************************
// uart_init
void uart_init(uint32_t baud) {
	
#if USE_DOUBLE_SPEED
	UCSR0A |= (1 << U2X0);
#else
	UCSR0A &= ~(1 << U2X0);
#endif
	
	uint16_t ubrr = _BAUD(baud);
	UBRR0H = (ubrr >> 8);
	UBRR0L = ubrr;

	UCSR0B = (1 << RXEN0) | (1 << TXEN0) | (1 << RXCIE0);
	UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);

	ring_buffer_init(&rx_buffer);
	ring_buffer_init(&tx_buffer);

	uart_rx_overflow = false;
	uart_tx_overflow = false;
	uart_echo_enabled = false;

	sei();

	//connect with "fdevopen"
	fdevopen(uart_putchar, uart_getchar);
	
	//connection - another way
	//static FILE uart_stdio  = FDEV_SETUP_STREAM(uart_putchar, uart_getchar, _FDEV_SETUP_RW);
	//stdout = stdin = &uart_stdio;
	
}

inline bool uart_tx_busy(void) {
	return ring_buffer_is_full(&tx_buffer, UART_TX_BUFFER_SIZE);
}

inline bool uart_rx_available(void) {
	return !ring_buffer_is_empty(&rx_buffer);
}


uint8_t uart_get_buffer_usage(bool tx) {
	RingBuffer* rb = tx ? &tx_buffer : &rx_buffer;
	uint8_t size = tx ? UART_TX_BUFFER_SIZE : UART_RX_BUFFER_SIZE;
	return (rb->count * 100) / size;
}

uint8_t uart_get_rx_count(void) { return rx_buffer.count; }
uint8_t uart_get_tx_count(void) { return tx_buffer.count; }