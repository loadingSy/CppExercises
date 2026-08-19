#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>

std::string getInputSentence();
std::string getReversedSentenceByWords(std::string sentence);
std::string getReversedSentenceByLetters(std::string sentence);

int main(int, char**)
{
    std::string sentence;
    while (true) 
    {
        sentence = getInputSentence();
        std::cout << "Reversed By letters: " << getReversedSentenceByLetters(sentence) << '\n';
        std::cout << "Reversed By Words: " << getReversedSentenceByWords(sentence) << '\n';
    }
}

std::string getInputSentence()
{
    std::string input;

    while (true) 
    {
        std::cout << "Enter sentence: ";
        std::getline(std::cin, input);

        if(std::cin.eof()) throw std::runtime_error("User canceled input");

        if(input.empty())
        {
            std::cout << "Error: string is empty\n";
            continue;
        }

        size_t startS {input.find_first_not_of("\n\t\r")};
        if(startS == std::string::npos)
        {
            std::cout << "Error: String not valid\n";
            continue;
        }
        size_t endS {input.find_last_not_of("\t\r\n")};
        input = input.substr(startS, endS-startS+1);

        return input;
    }
}

std::string getReversedSentenceByLetters(std::string sentence)
{
    std::string newSentence = sentence;
    char* start = &newSentence[0];
    char* end = &newSentence[newSentence.length() - 1];

    for(int i = 0; i <= (newSentence.length() - 1)/2; i++)
    {
        std::swap(*start, *end);
        start++;
        end--;
    }
    return newSentence;
}

std::string getReversedSentenceByWords(std::string sentence)
{
    sentence = getReversedSentenceByLetters(sentence);
    char *start = &sentence[0];
    char *end = &sentence[sentence.length() - 1];

    for(int i = 0; i < sentence.length(); i++)
    {
        if(sentence[i] == ' ' || i == sentence.length()-1)
        {
            end = &sentence[i];
            while (end > start) 
            {
                std::swap(*end, *start);
                end--;
                start++;
            }
            start = &sentence[i+1];
        }
    }
    return sentence;
}