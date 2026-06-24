//
// Created by wenoysd on 01/06/2026.
//

#include "Utilities.h"
#include <iostream>


char* Utilities::getCharInput()
{
    char* temp = new char[65];
    std::cin >> temp;
    return temp;
}
