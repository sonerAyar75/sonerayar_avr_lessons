/*
 * ExternTest.cpp
 *
 * Created: 3.03.2024 10:30:18
 * Author : Soner
 */ 

#include <avr/io.h>
#include <string.h>

class Menu;

class Item{
	public: 
	char* displayName;
	Menu* nextMenu;
	Item() {}
	
};

class Menu{
	public:
	Item* items;
	Menu() {}
};


int main(void)
{
	Item s01;
	Item s02;
	s01.displayName = "Soner";
	s02.displayName = "Ayar";
	
	Item items[] = {s01, s02};
		
	Menu menu;
	menu.items = items;
    
    while (1) 
    {
    }
}

