#include "Zombie.hpp"

int main() 
{
	int N = 4;
	if(N <= 0)
	{
		std::cout << " Invalid number "<< std::endl;
		return 1;
	}
	Zombie* horde = zombieHorde(N, "Foo");
	
	for (int i = 0; i < N; i++) 
	{
		horde[i].announce();
	}
	
	delete[] horde;
	
	return 0;
}
