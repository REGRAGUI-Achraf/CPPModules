#include <iostream>
#include <cctype>

int main(int argc, char **argv)
{
	if (argc > 1)
	{
		int i = 1;
		while (i < argc)
		{
			int j = 0;
			while (argv[i][j] != '\0')
			{
				argv[i][j] = (char)toupper(argv[i][j]);
				j++;
			}

			std::cout << argv[i];

			if (i + 1 < argc)
				std::cout << " ";

			i++;
		}
		std::cout << std::endl;
	}
	else
	{
		std::cout << "" << std::endl;
	}
	return 0;
}
