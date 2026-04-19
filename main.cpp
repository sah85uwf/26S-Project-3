/*
Name: Sophia Herrmann
Course: COP4610
Project: Project 3
*/

#include "DiskScheduler.h"

int main() {
    DiskScheduler scheduler;

    scheduler.readInput("26S_COP4610_Project3_InputFile.txt");

    scheduler.printInput();

    scheduler.runUnoptimized();
    scheduler.runOptimized();

    return 0;
}