#pragma once
#include <functional>
#include <variant>
#include <string>
#include <vector>

struct MenuTab
{
    std::variant<std::function<void()>, std::vector<MenuTab>> childrens;
    std::string name;

    MenuTab(std::string tabName, std::variant<std::function<void()>, std::vector<MenuTab>> actionOrChildren)
        : name(tabName), childrens(actionOrChildren) {}
};

struct Menu
{
    std::string name;
    std::vector<MenuTab> mainTabs;
    Menu(std::string cName, std::vector<MenuTab> tabs) : name(cName), mainTabs(tabs){}
};

void askTabs(std::vector<MenuTab> tabs);