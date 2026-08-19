#include <array>
#include <cctype>
#include <cstddef>
#include <cstring>
#include <iomanip>
#include <ios>
#include <iostream>
#include <string>
#include "Helpers.h"
#include <vector>
#include "Menu.h"
#include <random>

// 2. Student Grade Manager (no file I/O)
// Store 5 students (name + 3 grades).

// Compute average, letter grade.

// Print class average.

// Sort by average (bubble sort manually).

//custom made now

void GetStudentsInfo();
void SetupStudentsInfo();
void Safety_SetupStudentsInfo();
void GetSortedByAverageStudents();
void FillArrayWithData();
void ShowClassStatistics();

struct student
{
    student(std::string cName, std::array<double, 3> cGrades) : name(cName), grades(cGrades){}
    student(){}
    std::string name;
    std::array<double, 3> grades;
};

double GetAverage(const student& stud);
char GetGrade(const student& stud);
char GetGrade(const double& avg);

student students[100] = {};

int main(int, char**)
{
    std::cout << std::setprecision(3);
    const std::vector<MenuTab> mainMenuTabs = 
    {
        MenuTab("Edit Students", Safety_SetupStudentsInfo),
        MenuTab("View Students",GetStudentsInfo),
        MenuTab("View Sorted By Average Students", GetSortedByAverageStudents),
        MenuTab("Fill array", FillArrayWithData),
        MenuTab("Show class stats", ShowClassStatistics)      
    };

const Menu mainMenu("Main Menu", mainMenuTabs);

    while (true) 
    {
        askTabs(mainMenu.mainTabs);
    }
}

void GetSortedByAverageStudents()
{
    size_t t = 0;
    for(auto &stud : students)
    {
        if(stud.name.empty()) break;
        t++;
    }
    
    double averages[t];
    std::string names[t];
    

    for(int i = 0; i < t; i++)
    {
        averages[i] = GetAverage(students[i]);
        names[i] = students[i].name;
        // std::cout << "Avg: " << averages[i] << '\n';
    }

    for(int i = 0; i < t ; i++)
    {   
        bool swap = true;
        int plusI = 0;
        while (swap) 
        {
            if(i + plusI < 0 || i+1+plusI >= t) break;
            if(averages[i+plusI] > averages[i+1+plusI])
            {
                double original = averages[i+plusI];
                averages[i+plusI] = averages[i+plusI+1];
                averages[i+plusI+1] = original; 
                std::string originalName = names[i+plusI];
                names[i+plusI] = names[i+plusI+1];
                names[i+plusI+1] = originalName; 
                plusI--;
                continue;
            }
            swap = false;
        }
    }

    std::cout << "Avg sorted:\n";

    std::cout << std::left << std::setw(3) << " #" << std::setw(3) << " |" << std::setw(10) << "   Name" << std::setw(3) << " |" << std::setw(5) << " Avg" << std::setw(3) << " |" << std::setw(5) << "Grade\n";
    int subtractedTie = 0;
    for(int i = t-1; i >= 0; i--)
    {
        std::cout << std::left << std::setw(3) << t-i-subtractedTie << std::setw(3) << " |" <<  std::setw(10) << names[i] << std::setw(3) << " |" << std::setw(5) << averages[i] << std::setw(3) << " |" << std::setw(5) << GetGrade(averages[i]) << '\n';
        if(i >= 1 && averages[i] == averages[i-1]) subtractedTie++;
        if(i >= 1 && averages[i] != averages[i-1]) subtractedTie = 0;
    }
}

inline double GetAverage(const student& stud)
{
    return (stud.grades[0] + stud.grades[1] + stud.grades[2]) / 3;
}
char GetGrade(const student& stud)
{
    double avg = GetAverage(stud);
    if(avg >= 90) return 'A';
    if(avg >= 80) return 'B';
    if(avg >= 70) return 'C';
    if(avg >= 60) return 'D';
    return 'F';
}
char GetGrade(const double& avg)
{
    if(avg >= 90) return 'A';
    if(avg >= 80) return 'B';
    if(avg >= 70) return 'C';
    if(avg >= 60) return 'D';
    return 'F';
}

void FillArrayWithData()
{
    std::string names[20] = {"Alice", "Ahmed", "Aura", "Bon", "Bear", "Conor", "Cypher", "Demon", "Draco", "Elin", "Eileen", "Fahd", "Faris", "Gerham", "Hisham", "Ismail", "Joker", "Kore", "Lana", "Maha"};
    
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> dis(0, 100);
    
    double grades[20][3];

    for (int i = 0; i < 20; i++) {
        for (int j = 0; j < 3; j++) {
            grades[i][j] = static_cast<double>(dis(gen));
        }
    }

    for(int i = 0; i < 20; i++)
    {
        student newStudent(names[i],{grades[i][0],grades[i][1],grades[i][2]});
        students[i] = newStudent;
    }
}

void Safety_SetupStudentsInfo()
{
    std::string input = getStringInput("By continuing all current students info will be cleared, continue? y/n", {1,1});
    if(tolower(input[0]) == 'y') SetupStudentsInfo();
    return;
}

void SetupStudentsInfo()
{
    memset(students, 0, sizeof(students));
    int studentsNo {getIntInput("Enter number of students", {3,20})};
    
    for(int i = 0; i < studentsNo; i++)
    {
        std::string name = getStringInput("Enter Student [" + std::to_string(i) + "] Name", {3, 20});
        student newStudent(name, std::array<double, 3> {getDoubleInput("Enter student grade no.1"),getDoubleInput("Enter student grade no.2"),getDoubleInput("Enter student grade no.3")});
        students[i] = newStudent;
    }
}

void GetStudentsInfo()
{
    
    std::cout << std::left << std::setw(10) << " Students " << std::setw(3) << " |" << std::left << std::setw(5) << " g.1 " << std::setw(3) << " |" << std::left << std::setw(5) << " g.2 " << std::setw(3) << " |" << std::left << std::setw(5) << " g.3 " << std::setw(3) << " |" << std::setw(5) << " avg " << std::setw(3) << " |" << std::setw(5) << "Grade" << '\n';
    std::cout << std::left << std::setw(10) << "----------" << std::setw(3) << " +" << std::left << std::setw(5) << "-----" << std::setw(3) << " +" << std::left << std::setw(5) << "-----" << std::setw(3) << " +" << std::left << std::setw(5) << "-----" << std::setw(3) << " +" << std::setw(5) << "-----" << std::setw(3) << " +" << std::setw(5) << "-----" << '\n';
    for(auto &stud : students)
    {
        if(stud.name.empty()) return;

        std::cout << std::left << std::setw(10) << stud.name ;
        for(auto &grade : stud.grades)
        {
            std::cout << std::left << std::setw(3) << " |" << std::setw(5) << grade;
        }
        std::cout << std::left << std::setw(3) << " |" << std::setw(5) << GetAverage(stud) << std::left << std::setw(3) << " |" << std::setw(5) << GetGrade(stud);
        std::cout << "\n";
    }
}

void ShowClassStatistics()
{
    size_t classSize = 0;
    for(int i = 0; i < 100; i++)
    {
        if(students[i].name.empty()) break;
        classSize++;
    }
    double classAvg = 0;
    student highestAvg;
    highestAvg.grades = {0,0,0};
    student lowestAvg;
    lowestAvg.grades = {100,100,100};
    int a{0},b{0},c{0},d{0},f{0};
    for(int i = 0; i < classSize; i++)
    {
        classAvg += GetAverage(students[i]);
        if(GetAverage(students[i]) > GetAverage(highestAvg))
        {
            highestAvg = students[i];
        }
        if(GetAverage(students[i]) < GetAverage(lowestAvg))
        {
            lowestAvg = students[i];
        }

        switch (GetGrade(students[i])) 
        {
            case 'A':
            a++;
            break;

            case 'B':
            b++;
            break;

            case 'C':
            c++;
            break;

            case 'D':
            d++;
            break;

            case 'F':
            f++;
            break;
        }
    }
    classAvg /= classSize;
    std::cout << std::right << std::setw(23) << "=== CLASS STATISTICS ===\n";
    std::cout << "Number of students: " << classSize << '\n';
    std::cout << "Class Average: " << classAvg << '\n';
    std::cout << "Highest: " << highestAvg.name << "\t(" << GetAverage(highestAvg) << ")\n";
    std::cout << "Lowest: " << lowestAvg.name << "\t(" << GetAverage(lowestAvg) << ")\n";

    std::cout << "Grade Distribution: \n";
    std::cout << "A: " << "(" << a << " student)" << '\n';
    std::cout << "B: " << "(" << b << " student)" << '\n';
    std::cout << "C: " << "(" << c << " student)" << '\n';
    std::cout << "D: " << "(" << d << " student)" << '\n';
    std::cout << "F: " << "(" << f << " student)" << '\n';
}