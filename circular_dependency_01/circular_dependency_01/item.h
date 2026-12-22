/*
 * item.h
 *
 * Created: 3.10.2023 08:26:58
 *  Author: Soner
 */ 


#ifndef ITEM_H_
#define ITEM_H_

class Menu;

class Item{

const char* displayName;
Menu* nextMenu;

public: 
Item();
Item(const char* _displayName, Menu* _nextMenu);
Menu* getNextMenu();
const char* getDisplayName();



};


#endif /* ITEM_H_ */