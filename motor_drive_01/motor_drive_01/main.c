
#define F_CPU 16000000UL

#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>
#include <stdlib.h>
#include <avr/pgmspace.h>

// PID variables
float Kp=0.5f, Ki=0.1f, Kd=0.05f;
float setpoint=0, output=0, error=0, prev_error=0, integral=0;
float dt=0.0001f;  // 10kHz
uint8_t pwm_out=0;

//feedback
uint32_t feedback_timer=0;  // 100ms counter

// Serial buffer for "F200\n"
char rx_buffer[5]; uint8_t rx_idx=0;

float constrain(float x, float a, float b) {
	return (x < a) ? a : (x > b) ? b : x;
}

void pid_update() {
	error = setpoint - 0;  // Open-loop; add encoder feedback later
	integral += error * dt; integral = constrain(integral, -100.0f, 100.0f);
	float derivative = (error - prev_error) / dt;
	output = Kp*error + Ki*integral + Kd*derivative;
	pwm_out = constrain(fabsf(output), 0, 255);
	prev_error = error;
}

void motor_forward(uint8_t pwm) { PORTD |= (1<<PD5); PORTD &= ~(1<<PD7); OCR0A = pwm; }
void motor_backward(uint8_t pwm) { PORTD &= ~(1<<PD5); PORTD |= (1<<PD7); OCR0A = pwm; }
void motor_stop() { PORTD &= ~((1<<PD5)|(1<<PD7)); OCR0A = 0; }

void Timer0_PWM_Init() {
	DDRD |= (1<<PD6);  // OC0A PWM pin
	TCCR0A = (1<<COM0A1)|(1<<WGM01)|(1<<WGM00);  // Fast PWM
	TCCR0B = (1<<CS01);  // /8 prescaler
}

void Timer1_PID_Init() {
	TCCR1A = 0;
	TCCR1B = (1<<WGM12)|(1<<CS10);  // CTC, no prescaler
	OCR1A = 1599;  // 10kHz
	TIMSK1 = (1<<OCIE1A);
}

void USART_Init() {
	UBRR0H = 0; UBRR0L = 3;  // 250000 baud, 0% error
	UCSR0B = (1<<RXEN0)|(1<<TXEN0)|(1<<RXCIE0);
	UCSR0C = (1<<UCSZ01)|(1<<UCSZ00);
}

// for feedback
void USART_SendChar(char c) {
	while (!(UCSR0A & (1<<UDRE0)));  // Wait for empty transmit buffer
	UDR0 = c;                        // Send character
}

// for feedback
void USART_SendString(char* str) {
	while(*str) USART_SendChar(*str++);
}

// For feedback numbers
void USART_SendNumber(uint8_t num) {
	char buf[4];
	itoa(num, buf, 10);
	USART_SendString(buf);
}


int main() {
	DDRD |= (1<<PD5)|(1<<PD6)|(1<<PD7);  // Motor outputs
	Timer0_PWM_Init();
	Timer1_PID_Init();
	USART_Init();
	sei();
	while(1) {}  // PID in interrupts
}

ISR(USART_RX_vect) {
	char c = UDR0;
	if (c == '\n' && rx_idx >= 2) {
		rx_buffer[rx_idx] = 0;
		char dir = rx_buffer[0];
		int pwm = atoi(rx_buffer+1);
		if (dir == 'F') setpoint = pwm;
		else if (dir == 'R') setpoint = -pwm;
		else if (dir == 'S') setpoint = 0;
		rx_idx = 0;
		} else if (rx_idx < 4) {
		rx_buffer[rx_idx++] = c;
	}
}

/* without feedback

ISR(TIMER1_COMPA_vect) {
	pid_update();
	if (output > 0) motor_forward(pwm_out);
	else if (output < 0) motor_backward(pwm_out);
	else motor_stop();
}

*/

ISR(TIMER1_COMPA_vect) {
	pid_update();
	if (output > 0) motor_forward(pwm_out);
	else if (output < 0) motor_backward(pwm_out);
	else motor_stop();
	
	if (++feedback_timer >= 1000) {  // 100ms @10kHz
		USART_SendString("FB:");
		USART_SendNumber(pwm_out);
		USART_SendString("\n");
		feedback_timer = 0;
	}
}

