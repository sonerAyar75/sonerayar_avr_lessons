/*
 * eventDriven-01.cpp
 *
 * Created: 7.03.2024 23:04:07
 * Author : Soner
 */ 

#include <avr/io.h>
#include "new.h"

class Page {
	public:
	void show(){
		//do
	}
};

class OnClickListener {
	public:
	virtual void onClick(Page page) = 0;
};

class RightButtonOnClickListener : public OnClickListener {
	public:
	void onClick(Page page) {
		page.show();
	}
};

class Button {
	public:
	OnClickListener* _onClickListener;
	void setOnClickListener(OnClickListener* onClickListener){
		_onClickListener = onClickListener;
	}
};

int main(void)
{
	Button rightButton;
	RightButtonOnClickListener rightButtonOnClickListener;
	Page page;
	
	rightButton.setOnClickListener(&rightButtonOnClickListener);
	
	rightButton._onClickListener->onClick(page);
	
	Button* b = new(Button);
	b->setOnClickListener(&rightButtonOnClickListener);
	b->_onClickListener->onClick(page);
		
    while (1) 
    {
    }
}

