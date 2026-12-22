/*
 * item.cpp
 *
 * Created: 3.10.2023 09:19:24
 *  Author: Soner
 */ 

#include "item.h"
#include "menu.h"


Item::Item(){
	
}

Item::Item(const char* _displayName, Menu* _nextMenu){
	
}

Menu* Item::getNextMenu(){
	return nextMenu;
}

const char* Item::getDisplayName(){
	return displayName;
}
