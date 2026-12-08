#include"Text_to_bin.hyd"
#include<fstream>
#include<sstream>
#include<iostream>
bool converter::write(std::filesystem::path in, std::filesystem::path out)
{
	std::ifstream file(in);
	std::ofstream outfile(out, std::ios::binary);
	std::stringstream buffer;
	if (file.is_open()
|| outfile.is_open())
	{
	}
	else
	{
		std::cerr << "Failed to open input or output file." << std::endl;
		return false;
	}
	buffer << file.rdbuf();
	
	char c;
	int h = 0;
	std::string line="";
	while (buffer.get(c))
	{
		bool d=false;
		if (c != '\n')
		{
			line+=c;
		}
		else
		{
			h++;
			d = true;
		}
		//line += '\0';
		if (h == 1 && line == "HYD Version 0.1" &&d==true)
		{
			
		}
	}
	return true;
}
