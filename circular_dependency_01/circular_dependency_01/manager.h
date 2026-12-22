/*
 * manager.h
 *
 * Created: 3.10.2023 09:28:02
 *  Author: Soner
 */ 


#ifndef MANAGER_H_
#define MANAGER_H_

#include "item.h"
#include "menu.h"




class Manager{
	Menu* currentMenu;
	Item currentItem;
	
	public:
	void show(){
		currentItem = currentMenu->getCurrentItem();
		currentMenu = currentItem.getNextMenu();
		
		currentMenu->getCurrentItem().getDisplayName();
	}
	
	void setCurrenMenu(Menu* _currentMenu){
		currentMenu = _currentMenu;
	}
	
	
};




#endif /* MANAGER_H_ */