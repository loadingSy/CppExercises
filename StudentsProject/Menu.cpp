#include "Menu.h"
#include <functional>
#include <iostream>
#include <stdexcept>
#include <vector>
#include "Helpers.h"

void askTabs(std::vector<MenuTab> tabs)
{
    for(int i = 0; i < tabs.size(); i++)
    {
        std::cout << '\n' << i+1 << ". " << tabs[i].name;
    }
    int selectedTab = getIntInput("Select Tab",{1,tabs.size()});
    selectedTab--;

    if(tabs[selectedTab].childrens.index() == 0)
    {
        std::function<void()> func = std::get<0>(tabs[selectedTab].childrens);
        func();
    }
    else if (tabs[selectedTab].childrens.index() == 1) 
    {
        askTabs(std::get<1>(tabs[selectedTab].childrens));
    }
    else {
        throw std::runtime_error("Empty tabs");
    }
}