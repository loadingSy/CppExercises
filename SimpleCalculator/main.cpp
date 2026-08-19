#include <cmath>
#include <cstddef>
#include <cstring>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
#include <cstdlib>

const size_t MAX_HISTORY = 10;

struct calcRes 
{
    bool success = true;
    double result;
    std::string message = "";
};


struct historyEntry
{
    double num1;
    double num2;
    char symbol;
    double result;
};

std::string getHistoryEntryStatement(const historyEntry &his);

void getSentenceInput(std::vector<historyEntry>& history);

void useCommand(std::vector<std::string> command, std::vector<historyEntry>& history);

calcRes calculateOutput(const double& no1, const double& no2, const char& symbol);

int main(int, char**){
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Simple Calculator\n";
    std::cout << "Enter calculations like: 10 + 5\n";
    std::cout << "Commands: history, clear, exit\n\n";
    std::vector<historyEntry> history;
    while (true) 
    {
        getSentenceInput(history);
    }
}

void getSentenceInput(std::vector<historyEntry>& history)
{
    std::string input;
    while(true)
    {
        std::cout << ">>" << "\t";
        std::getline(std::cin,input);
        
        size_t start {input.find_first_not_of("\t\n\r")};
        if(start == std::string::npos) continue;
        size_t end {input.find_last_not_of("\n\t\r")};

        if(input.empty())
        {
            std::cout << "Error: empty not allowed\n";
            continue;
        }

        input = input.substr(start, end - start + 1);

        if(std::cin.eof()) throw std::runtime_error("User canceled input");

        break;
    }

    std::vector<std::string> parts;

    std::istringstream ss(input);
    std::string curWord;

    bool isCommand = false;

    while (ss >> curWord) 
    {
        parts.push_back(curWord);
    }

    //paths seperated if stod() works on parts[0] then normal equation if not then command

    double num1, num2;
    try 
    {
        num1 = std::stod(parts[0]);
        if(parts.size() < 3)
        {
            std::cout << "Not Enough arguments\n";
            return;
        }

        num2 = std::stod(parts[2]);
    } 
    catch (std::invalid_argument& e) 
    {
        isCommand = true;
    }
    catch (std::out_of_range& e)
    {
        std::cout << "Warning number out of range!\n";
        return;
    }

    if(isCommand)
    {
        useCommand(parts, history);
    }
    else 
    {
        char symbol = parts[1][0];
        calcRes result = calculateOutput(num1, num2, symbol);
        if(result.success == false)
        {
            std::cout << result.message;
            return;
        }
        history.push_back(historyEntry{num1,num2,symbol, result.result});
        if(history.size() > MAX_HISTORY) history.erase(history.begin());
        std::cout << '\n' << num1 << symbol << num2 << '=' << result.result << '\n';
    }
}


calcRes calculateOutput(const double& no1, const double& no2, const char& symbol)
{
    switch (symbol) 
    {
        case '-':
            return {true,no1-no2};
        case '+':
            return {true,no1+no2};
        case '*':
            return {true,no1*no2};
        case '/':
            if(no2 == 0) return {false, -1, "Cannot divide by 0\n"};
            return {true,no1/no2};
        case '^':
            return {true, std::pow(no1,no2)};
        default:
            return {false, -1, "Symbol not recognized\n"};
        break;
    }
}

void useCommand(std::vector<std::string> command, std::vector<historyEntry>& history)
{
    std::string firstCommand = command[0];
    if(firstCommand == "history")
    {
        if(history.empty())
        {
            std::cout << "History is empty\n";
            return;
        }
        size_t count = 1;
        for(auto &historyEntry : history)
        {
            std::cout << count << ". " << getHistoryEntryStatement(historyEntry) << '\n';
            count++;
        }
        
    }
    else if(firstCommand == "clear")
    {
        history.clear();
        std::cout << "History cleared\n";
    }
    else if(firstCommand == "exit")
    {
        std::cout << "Bye\n";
        exit(0);
    }
    else 
    {
        std::cout << "Command isnt recognized\n";
    }
}

std::string getHistoryEntryStatement(const historyEntry &his)
{
    std::stringstream ss;
    ss << his.num1 << ' ' << his.symbol << ' ' << his.num2 << " = " << his.result;

    return ss.str();
}