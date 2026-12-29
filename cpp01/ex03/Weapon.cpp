#include "Weapon.hpp"

std::string Weapon::getType() const 
{
    return type;
}
void Weapon::setType(const std::string& type)
{
    this->type = type;
}
Weapon::Weapon(std::string a)
{
    this->type = a;
}
