#include "Harl.hpp"

void Harl::debug() 
{
    std::cout << "[ DEBUG ]" << std::endl;
    std::cout << "I love having extra bacon for my 7XL-double-cheese-triple-pickle-specialketchup burger. I really do!" << std::endl;
}

void Harl::info() 
{
    std::cout << "[ INFO ]" << std::endl;
    std::cout << "I cannot believe adding extra bacon costs more money. You didn't put enough bacon in my burger! If you did I wouldn't be asking for more!" << std::endl;
}

void Harl::warning() 
{
    std::cout << "[ WARNING ]" << std::endl;
    std::cout << "I think I deserve to have some extra bacon for free. I've been coming for years whereas you started working here since last month." << std::endl;
}

void Harl::error() 
{
    std::cout << "[ ERROR ]" << std::endl;
    std::cout << "This is unacceptable! I want to speak to the manager now." << std::endl;
}

void Harl::complain(std::string level)
{
    int levelIndex = 0;
    if (level == "DEBUG")
        levelIndex = 0;
    else if (level == "INFO")
        levelIndex = 1;
    else if (level == "WARNING")
        levelIndex = 2;
    else if (level == "ERROR")
        levelIndex = 3;
    else
        levelIndex = -1;

    switch (levelIndex)
    {
        case 0:
            this->debug();
            std::cout << std::endl;
            // fall through
            
        case 1:
            this->info();
            std::cout << std::endl;
            // fall through
            
        case 2:
            this->warning();
            std::cout << std::endl;
            // fall through
            
        case 3:
            this->error();
            std::cout << std::endl;
            break;
            
        default:
            std::cout << "[ Probably complaining about insignificant problems ]" << std::endl;
    }
}
