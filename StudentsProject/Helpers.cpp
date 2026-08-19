#include "Helpers.h"
#include <cstring>
#include <string>
#include <iostream>
#include <utility>

int getIntInput(std::string question, std::pair<int, int> range)
{
    while (true) 
    {
        std::string input;
        int valInput;
        std::cout << question << ":\t";
        std::getline(std::cin,input);

        if(std::cin.eof()) throw std::runtime_error("User canceled input");

        try 
        {
            size_t endPos;
            valInput = std::stoi(input, &endPos);
            if(endPos != input.length())
            {
                std::cout << "Error: please dont follow number with characters\n";
                continue;
            }
        } catch (std::invalid_argument &e ) 
        {
            std::cout << "Error: please output a number\n";
            continue;
        }   

        if(valInput >= range.first && valInput <= range.second)
        {
            return valInput;
        }

        std::cout << "Out of range " << range.first << '-' << range.second << '\n';

    }
}

double getDoubleInput(std::string question, std::pair<double, double> range)
{
    while (true) 
    {
        std::string input;
        double valInput;
        std::cout << question << ":\t";
        std::getline(std::cin,input);

        if(std::cin.eof()) throw std::runtime_error("User canceled input");

        try 
        {
            size_t endPos;
            valInput = std::stod(input, &endPos);
            if(endPos != input.length())
            {
                std::cout << "Error: please dont follow number with characters\n";
                continue;
            }
        } catch (std::invalid_argument &e ) 
        {
            std::cout << "Error: please output a number\n";
            continue;
        }   

        if(valInput >= range.first && valInput <= range.second)
        {
            return valInput;
        }

        std::cout << "Out of range " << range.first << '-' << range.second << '\n';

    }
}

std::string getStringInput(std::string question, std::pair<int, int> length, bool acceptSpaces, bool acceptEmpty)
{
    std::string input;
    while(true)
    {
        std::cout << question << ":\t";
        std::getline(std::cin,input);
        
        size_t start {input.find_first_not_of("\t\n\r")};
        size_t end {input.find_last_not_of("\n\t\r")};

        if(!acceptEmpty && input.empty())
        {
            std::cout << "Error: empty not allowed\n";
            continue;
        }

        input = input.substr(start, end - start + 1);

        if(std::cin.eof()) throw std::runtime_error("User canceled input");

        if(!acceptSpaces && input.find(' ') != input.length())
        {
            std::cout << "Error: spaces not allowed\n";
            continue;
        }

        size_t slength = input.length();
        if(slength < length.first || slength > length.second)
        {
            std::cout << "Out of range " << length.first << '-' << length.second << '\n';
            continue;
        }

        if(strspn(input.c_str(), "1234567890") == input.length())
        {
            std::cout << "Error: string cant be numbers only\n";
            continue;
        }

        return input;
    }
}