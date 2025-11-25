#include "server.hpp"
#include <iostream>
#include <unistd.h>

int check(const char *port)
{
    for (const char *p = port; *p; ++p) 
    {
        if (!isdigit(*p)) 
        {
            std::cerr << "Port must be a number." << std::endl;
            return 1;
        }
    }
    return 0;
}

int main(int ac, char **av)
{
    if (ac == 3) 
    {
        try 
        {
            if (check(av[1]))
                return 1;
            Server server(std::atoi(av[1]), av[2]);
            server.start();
        } 
        catch (const std::exception& e) 
        {
            std::cerr << "Error: " << e.what() << std::endl;
            return 1;
        }
        return 0;
    }
    std::cerr << "Usage: " << av[0] << " <port> <password>" << std::endl;
    return 1;
}