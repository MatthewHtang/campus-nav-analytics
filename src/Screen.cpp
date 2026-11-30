/*
 * @Author: @MatthewHtang
 * @Date: 2026-11-13 11:50:10 
 * @Last Modified time: 2026-11-13 11:50:10 
 * 
 * This is just an extra method for improving the user interferce 
 * it clears the screen everytime the user make a choice, that way
 * the user doesn't have to see home menu again and again.
 */
#include "Screen.h"

#include <iostream>
#include <string>
#include <stdlib.h>

using namespace std;

void clearScreen() {
    #ifdef _WIN32
    system("cls");

    #else
    system("clear");

    #endif
}

void pauseScreen() {
    cout <<"\033[32m" << "\nPress Enter to continue .....";
    string pause;
    getline(cin, pause);
}