#include <iostream>
#include <fstream>
#include <string>



int main(int argc, char **argv)
{
	if (argc != 4)
	{
		std::cerr << "nooooo" << std::endl;
		return 1;
	}

	std::string filename = argv[1];
	std::string s1 = argv[2];
	std::string s2 = argv[3];

	if (s1.empty())
	{
		std::cerr << "nooooooo" << std::endl;
		return 1;
	}

	std::ifstream inputFile(filename.c_str());
	
    if (!inputFile)
	{
		std::cerr << "Error: cannot open file '" << filename << "'" << std::endl;
		return 1;
	}

	std::string outputFilename = filename + ".replace";
	std::ofstream outputFile(outputFilename.c_str());
	if (!outputFile)
	{
		std::cerr << "Error: cannot create file '" << outputFilename << "'" << std::endl;
		inputFile.close();
		return 1;
	}
	std::string line;
	while (std::getline(inputFile, line))
	{
		std::string newLine;
		size_t pos = 0;
		while ((pos = line.find(s1, pos)) != std::string::npos)
		{
			line.erase(pos,s1.length()); // Supprimer la partie traitée
			newLine += line.insert(pos, s2);  // Ajouter la partie avant s1
		}
		outputFile << newLine << std::endl;
	}
	inputFile.close();
	outputFile.close();

	return 0;
}
