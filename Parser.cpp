#include "Parser.hpp"
#include <filesystem>
namespace fs = std::filesystem;

#include <iostream>
using std::cout;
using std::endl;
using std::cin;

Parser::Parser(int argc, char *argv[])
{
    int arg = 0;
    while (arg < argc - 1)
    {
        arg++;
        string tmp(argv[arg]);
        if (tmp == "-h")
        {
            cout << "-f [cowname] to change the cow source" << endl;
            cout << "-c [cloudname] to change the cloud source" << endl;
            cout << "-T [1 or 2 chars] to set a tongue" << endl;
            cout << "-e [1 or 2 chars] to set eyes (cow file must contain $e)" << endl;
            cout << "-s to change weather to snow" << endl;
            cout << "-r to change weather to rain" << endl;
	          cout << "-ks to see cringe sun" << endl;
            cout << "-m to change weather to money" << endl;
            cout << "-l to see list of all cows and clouds" << endl;
            exit(0);
        }
        if (tmp == "-f")
        {
            if (arg + 1 >= argc)
            {
                cout << "option -f requires an argument (see -h)" << endl;
                exit(1);
            }
            arg++;
            cowsource = argv[arg];
            flags.cowsource = true;
        }
        else if (tmp == "-c")
        {
            if (arg + 1 >= argc)
            {
                cout << "option -c requires an argument (see -h)" << endl;
                exit(1);
            }
            arg++;
            cloudsource = argv[arg];
            flags.cloudsource = true;
        }
        else if (tmp == "-T")
        {
            if (arg + 1 >= argc)
            {
                cout << "option -T requires an argument (see -h)" << endl;
                exit(1);
            }
            arg++;
            tongue = argv[arg];
            flags.tongue = true;
        }
        else if (tmp == "-e")
        {
            if (arg + 1 >= argc)
            {
                cout << "option -e requires an argument (see -h)" << endl;
                exit(1);
            }
            arg++;
            eyes = argv[arg];
            flags.eyes = true;
        }
        else if (tmp == "-s")
            flags.snow = true;
	else if (tmp == "-ks")
	{
            flags.ks = true;
	}
        else if (tmp == "-r")
            flags.rain = true;
            
        else if (tmp == "-b")
            flags.background = true;

        else if (tmp == "-m")
            flags.money = true;

        else if (tmp == "-l"){
            std::cout << "cows:" << std::endl;
            std::string path = "cows";
            for (const auto & entry : fs::directory_iterator(path))
                std::cout << entry.path() << std::endl;
            std::cout << "clouds:" << std::endl;
            path = "clouds";
            for (const auto & entry : fs::directory_iterator(path))
                std::cout << entry.path() << std::endl;
            exit(0);
        }
        else while (arg < argc)
        {
            string tmp(argv[arg]);
            message += tmp;
            message += ' ';
            arg++;
        }
    }
    if (message.size() == 0)
    {
        string tmp;
        while (cin >> tmp)
            message += tmp + " ";
    }
}

Parser::~Parser() {}

string Parser::getCow()
{
    if (flags.cowsource)
        return cowsource;
    else
        return "cow";
}

string Parser::getCloud()
{
    if (flags.cloudsource)
        return cloudsource;
    else
        return "cloud";
}

string Parser::getTongue()
{
    if (flags.tongue)
        return tongue.append(" ").substr(0, 2);
    else
        return "  ";
}

string Parser::getEyes()
{
    if (flags.eyes)
        return eyes.append("  ").substr(0, 2);
    else
        return "oo";
}

char Parser::getFill()
{
    if (flags.snow)
        return '*';
    
    else if (flags.rain)
        return '.';

    else if (flags.background)
        return '&';
        
    else if (flags.money)
        return '$';
    
    else
        return ' ';
}

char Parser::getSun()
{
    if (flags.ks)
    {
	return ')';
    }
    else 
	return ' ';
}

string Parser::getMessage()
{
    return message;
}
