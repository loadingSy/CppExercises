#include <iostream>
#include <string>
#include <unordered_map>

class Solution {
public:
    int romanToInt(std::string s) 
    {
        //map values to use O(1)
        std::unordered_map<char, int> romanNums = 
        {
            {'I',1},
            {'V',5},
            {'X',10},
            {'L',50},
            {'C',100},
            {'D',500},
            {'M',1000}

        }; 

        int total = {romanNums[s[s.size()-1]]};
        
        for(int i = s.size()-2; i >= 0; i--)
        {
            if(romanNums[s[i]] >= romanNums[s[i+1]])
            {
                total += romanNums[s[i]];
            }
            else {
                total -= romanNums[s[i]];
            }
        }


        return total;
    }
};

int main()
{
    Solution idk;
    std::cout << idk.romanToInt("XVI");
}