/*
 * menu.h
 *
 * Created: 3.10.2023 09:20:27
 *  Author: Soner
 */ 


#ifndef MENU_H_
#define MENU_H_
#include <stdint.h>
#include "item.h"

class Menu{
	Item currentItem;
	Item* items;
	uint8_t menuLevel;
	
	public: 
	Menu();
	Menu(uint8_t _menuLevel);
	void setItems(Item* _items);
	Item getCurrentItem();

};





#endif /* MENU_H_ */