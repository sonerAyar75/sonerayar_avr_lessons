
#ifndef IGPIO_H_
#define IGPIO_H_

template<typename Impl>
class GpioInterface {
	public:
	void setHigh()        { static_cast<Impl*>(this)->setHigh(); }
	void setLow()         { static_cast<Impl*>(this)->setLow(); }
	void toggle()         { static_cast<Impl*>(this)->toggle(); }
	bool read() const     { return static_cast<const Impl*>(this)->read(); }
};


#endif /* IGPIO_H_ */