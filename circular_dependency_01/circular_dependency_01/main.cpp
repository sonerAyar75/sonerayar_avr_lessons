/*
 * circular_dependency_01.cpp
 *
 * Created: 3.10.2023 08:26:33
 * Author : Soner
 */ 

#include <avr/io.h>

#include "manager.h"



int main(void)
{
	
	
	Menu mainMenu(0);
	Menu tradeMenu(1);
	Menu hellaMenu(2);
	Menu siemensMenu(2);
	
	Item mainItems[1] = { Item("Wastegate", &mainMenu) };
	Item tradeItems[2] = {
		Item("Hella", &hellaMenu),
		Item("Siemens", &siemensMenu)
	};

	mainMenu.setItems(mainItems);
	tradeMenu.setItems(tradeItems);
   
   
    Manager manager;
	manager.setCurrenMenu(&mainMenu);
	manager.show();
	 
	 
	 
    while (1) 
    {
    }
}

