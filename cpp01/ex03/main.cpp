#include "HumanA.hpp"
#include "HumanB.hpp"
#include "Weapon.hpp"

// int main ()
// {
//     Weapon s;
//     Weapon d;
//     std :: string d = "ok";
//     s.setType(d);
//     HumanA a = HumanA("", s);
//     a.attack();
//     HumanB b("dd");
//     b.attack();
//     std :: string  x = "ko";
//     d.setType(x);
//     b.setWeapon(d);
//     b.attack();
// 

int main()
{
    {
        Weapon club = Weapon("crude spiked club");
        HumanA bob("Bob", club);
        bob.attack();
        club.setType("some other type of club");
        bob.attack();
    }
    
    {
        Weapon club = Weapon("crude spiked club");
        HumanB jim("Jim");
        jim.setWeapon(club);
        jim.attack();
        club.setType("some other type of club");
        jim.attack();
    }

    return 0;
}