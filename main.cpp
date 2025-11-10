#include <iostream>
#include "greedy_robot.h"
using namespace std;

int main(int argc, char* argv[]) {
    if (argc != 6) {
        cerr << "Usage: ./greedy_robot n x1 y1 x2 y2\n";
        return 1;
    }
    int n = atoi(argv[1]);
    int x1 = atoi(argv[2]);
    int y1 = atoi(argv[3]);
    int x2 = atoi(argv[4]);
    int y2 = atoi(argv[5]);
    GreedyRobot robot(n, x1, y1, x2, y2);
    robot.PrintTesting();
    return 0;
}