
#define F_CPU 16000000UL

#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>
#include <stdlib.h>
#include <math.h>
#include <avr/pgmspace.h>
#include <util/atomic.h>

// 0: no encoder -> open loop, PWM = commanded value (F200 -> PWM 200)
// 1: PID. Needs an encoder: write the measured speed (0-255 scale) into "measured"
#define CLOSED_LOOP 0

// PID variables
float Kp=0.5f, Ki=0.1f, Kd=0.05f;
volatile float setpoint=0;  // written in RX ISR
float output=0, error=0, prev_error=0, integral=0;
// Float PID math takes longer than 100us on this MCU, so 10kHz is too fast.
#define PID_HZ 1000UL
float dt=1.0f/PID_HZ;
volatile uint8_t pid_tick=0;  // set in timer ISR, PID runs in main loop
volatile float measured=0;  // encoder feedback, used only when CLOSED_LOOP is 1
volatile uint8_t pwm_out=0;

//feedback
uint16_t feedback_timer=0;  // 100ms counter
volatile uint8_t feedback_ready=0;  // set in timer ISR, sent from main loop

// Serial buffer for "F200\n"
char rx_buffer[5]; uint8_t rx_idx=0; uint8_t rx_too_long=0;

float constrain(float x, float a, float b) {
	return (x < a) ? a : (x > b) ? b : x;
}

// Forget old errors, otherwise the integral keeps the motor running after stop
void pid_reset() {
	integral = 0; prev_error = 0;
}

void pid_update() {
	static float last_target = 0;
	float target;
	ATOMIC_BLOCK(ATOMIC_RESTORESTATE) { target = setpoint; }
	if (target != last_target) { pid_reset(); last_target = target; }
	
#if CLOSED_LOOP
	error = target - measured;
	integral += error * dt; integral = constrain(integral, -100.0f, 100.0f);
	float derivative = (error - prev_error) / dt;
	output = (target == 0) ? 0 : Kp*error + Ki*integral + Kd*derivative;
	prev_error = error;
#else
	output = target;
#endif
	pwm_out = constrain(fabsf(output), 0, 255);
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
	OCR1A = F_CPU / PID_HZ - 1;  // 1kHz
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

// one PID step + motor outputs
void motor_task() {
	pid_update();
	if (output > 0) motor_forward(pwm_out);
	else if (output < 0) motor_backward(pwm_out);
	else motor_stop();
}

int main() {
	DDRD |= (1<<PD5)|(1<<PD6)|(1<<PD7);  // Motor outputs
	Timer0_PWM_Init();
	Timer1_PID_Init();
	USART_Init();
	sei();
	while(1) {
		// The timer ISR only sets flags. Long work stays here, so the RX
		// interrupt is never blocked and no command byte is lost.
		if (pid_tick) {
			pid_tick = 0;
			motor_task();
		}
		if (feedback_ready) {
			feedback_ready = 0;
			USART_SendString("FB:");
			USART_SendNumber(pwm_out);
			USART_SendString("\n");
		}
	}
}

// Commands: "F200\n" forward, "R200\n" reverse, "S\n" stop
void parse_command() {
	char dir = rx_buffer[0];
	int pwm = constrain(atoi(rx_buffer+1), 0, 255);
	if (dir == 'F') setpoint = pwm;
	else if (dir == 'R') setpoint = -pwm;
	else if (dir == 'S') setpoint = 0;
}

ISR(USART_RX_vect) {
	char c = UDR0;
	if (c == '\r') return;
	if (c == '\n') {
		rx_buffer[rx_idx] = 0;
		if (rx_idx > 0 && !rx_too_long) parse_command();
		rx_idx = 0; rx_too_long = 0;
	} else if (rx_idx < sizeof(rx_buffer)-1) {
		rx_buffer[rx_idx++] = c;
	} else {
		rx_too_long = 1;  // not a valid command, ignore it until '\n'
	}
}

ISR(TIMER1_COMPA_vect) {
	pid_tick = 1;
	if (++feedback_timer >= PID_HZ / 10) {  // 100ms
		feedback_ready = 1;
		feedback_timer = 0;
	}
}
