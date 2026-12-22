#include <cstdint>
#include "mcal_reg.h"
#define F_CPU 16000000UL
#include <util/delay.h>

class channel
{

	public:
	typedef std::uint8_t port_type;
	typedef std::uint8_t bval_type;
	
	typedef enum
	{
		INPUT,
		OUTPUT
	}channel_type;

	channel(const port_type p,
	const bval_type b, channel_type t) : port(p), bval(b), ctype(t)
	{
		*reinterpret_cast<volatile port_type*>(port) &= static_cast<bval_type>(~bval);
		const port_type pdir = port-1U;
		
		switch(ctype)
		{
			case INPUT: 
				*reinterpret_cast<volatile port_type*>(pdir) &= static_cast<bval_type>(~bval);
				break;
			case OUTPUT:
				*reinterpret_cast<volatile port_type*>(pdir) |= static_cast<bval_type>(bval);
				break;
			default: break;
		}
		
	}
	
	auto set() const -> void
	{
		*reinterpret_cast<volatile port_type*>(port) |= static_cast<bval_type>(bval);
	}
	
	auto reset() const -> void
	{
		*reinterpret_cast<volatile port_type*>(port) &= static_cast<bval_type>(~bval);
	}

	auto toggle() const -> void
	{
		*reinterpret_cast<volatile port_type*>(port) ^= bval;
		
	}
	
	private:
	const port_type port;
	const bval_type bval;
	const channel_type ctype;
};


namespace
{

	const channel led_b5
	{
		mcal::reg::portb,
		mcal::reg::bval5, 
		channel::OUTPUT
	};
}

constexpr uint16_t delay { 500 };

auto main() -> int
{

	led_b5.set();
	_delay_ms(delay*2);
	
	led_b5.reset();
	_delay_ms(delay*2);
	
	while(1)
	{

		led_b5.toggle();
		_delay_ms(delay);
		
				
	}
	return 0;
}


