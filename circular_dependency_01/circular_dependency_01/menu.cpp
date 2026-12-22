/*
 * menu.cpp
 *
 * Created: 3.10.2023 09:23:20
 *  Author: Soner
 */ 
#include "menu.h"

Menu::Menu(){
	
}

Menu::Menu(uint8_t _menuLevel){
	menuLevel = _menuLevel;
}

void Menu::setItems(Item* _items){
	items = _items;
}

Item Menu::getCurrentItem(){
	return currentItem;
}