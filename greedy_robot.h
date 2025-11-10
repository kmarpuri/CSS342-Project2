#ifndef PROJECT_2_GREEDY_ROBOT_H
#define PROJECT_2_GREEDY_ROBOT_H

#include <iostream>
#include <string>
#include <vector>
using namespace std;

class GreedyRobot {

public:
    // Constructors
    GreedyRobot();
    GreedyRobot(int max_distance, int xi, int yi, int xf, int yf);

    // Getters
    int max_distance() const;
    int robot_x() const;
    int robot_y() const;
    int treasure_x() const;
    int treasure_y() const;
    vector<string> paths() const;
    string to_string() const;

    // Setters
    void set_max_distance(int max_distance);
    void set_robot_x(int xi);
    void set_robot_y(int yi);
    void set_treasure_x(int xf);
    void set_treasure_y(int yf);
    void set_paths();
    void set_to_string();

    // Path Methods
    void PathClear();
    void PathsPush(string path);
    void FindPath(int ix, int iy, string path = "");
    void OtherPaths(string path);
    bool ValidatePath(string path, int mx);
    void PrintPath();
    void PrintTesting() const;

    // IO Methods
    friend ostream& operator<<(ostream& os, const GreedyRobot& gr);
    friend istream& operator>>(istream& is, GreedyRobot& gr);

private:
    // Private Variables
    int max_distance_;
    int robot_x_;
    int robot_y_;
    int treasure_x_;
    int treasure_y_;
    vector<string> paths_;
    string to_string_;

};
#endif //PROJECT_2_GREEDY_ROBOT_H