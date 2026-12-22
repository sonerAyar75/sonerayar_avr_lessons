/*
 * LedController.h
 *
 * Created: 14.06.2025 11:52:00
 *  Author: Soner
 */ 


#ifndef LEDCONTROLLER_H_
#define LEDCONTROLLER_H_

// LedController.hpp

template<typename Gpio>
class LedController {
	Gpio& gpio;

	public:
	LedController(Gpio& g) : gpio(g) {}

	void on()     { gpio.setHigh(); }
	void off()    { gpio.setLow();  }
	void blink()  { gpio.toggle();  }
};




#endif /* LEDCONTROLLER_H_ */