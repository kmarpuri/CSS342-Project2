#include "greedy_robot.h"
#include <algorithm>
#include <iostream>
#include <string>
#include <cmath>

using namespace std;

// Constructors
GreedyRobot::GreedyRobot() {
    set_max_distance(0);
    set_robot_x(0);
    set_robot_y(0);
    set_treasure_x(0);
    set_treasure_y(0);
    set_paths();
    set_to_string();
}
GreedyRobot::GreedyRobot(int max_distance, int xi, int yi, int xf, int yf) {
    set_max_distance(max_distance);
    set_robot_x(xi);
    set_robot_y(yi);
    set_treasure_x(xf);
    set_treasure_y(yf);
    set_paths();
    set_to_string();
}

// Getters
int GreedyRobot::max_distance() const {
    return max_distance_;
}
int GreedyRobot::robot_x() const {
    return robot_x_;
}
int GreedyRobot::robot_y() const {
    return robot_y_;
}
int GreedyRobot::treasure_x() const {
    return treasure_x_;
}
int GreedyRobot::treasure_y() const {
    return treasure_y_;
}
vector<string> GreedyRobot::paths() const {
    return paths_;
}
string GreedyRobot::to_string() const {
    return to_string_;
}

// Setters
void GreedyRobot::set_max_distance(int max_distance) {
    this -> max_distance_ = max_distance;
    this -> set_to_string();
}
void GreedyRobot::set_robot_x(int xi) {
    this -> robot_x_ = xi;
    this -> set_to_string();
}
void GreedyRobot::set_robot_y(int yi) {
    this -> robot_y_ = yi;
    this -> set_to_string();
}
void GreedyRobot::set_treasure_x(int xf) {
    this -> treasure_x_ = xf;
    this -> set_to_string();
}
void GreedyRobot::set_treasure_y(int yf) {
    this -> treasure_y_ = yf;
    this -> set_to_string();
}
void GreedyRobot::set_paths() {
    PathClear();
    if (max_distance() <= 0) {
        OtherPaths("~");
        return;
    }
    FindPath(robot_x(), robot_y());
}
void GreedyRobot::set_to_string() {
    string to_string;
    to_string += "Max Distance: " + std::to_string(max_distance()) + "\n";
    to_string += "Starting Position: (" + std::to_string(robot_x()) + ", " + std::to_string(robot_y()) + ")" + "\n";
    to_string += "Ending Position: (" + std::to_string(treasure_x()) + ", " + std::to_string(treasure_y()) + ")" + "\n";
    to_string += "Paths: \n";
    for (string i: paths()) {
        to_string += i + "\n";
    }
    to_string += "Number of Paths: " + std::to_string(paths().size());
    to_string_ = to_string;
}

// Path Methods
void GreedyRobot::PathClear() {
    paths_.clear();
}
void GreedyRobot::PathsPush(string path) {
    paths_.push_back(path);
}
void GreedyRobot::FindPath(int ix, int iy, string path) {
    if (iy < treasure_y() && ix < treasure_x()) {
        vector<char> chars;
        bool invalid = true;
        if (path.length() >= max_distance()) {
            for (int i = path.length() - max_distance(); i < path.length(); i++) {
                chars.push_back(path[i]);
            }
            for (int i = 1; i < chars.size(); i++) {
                if (chars[i] != chars[i - 1]) {
                    invalid = false;
                    break;
                }
            }
            if (invalid) {
                if (chars[0] == 'E') {
                    FindPath(ix, iy + 1, path + "N");
                    return;
                }
                FindPath(ix + 1, iy, path + "E");
                return;
            }
        }
        if (abs(treasure_x() - ix - 1) + abs(treasure_y() - iy) < abs(treasure_x() - ix) + abs(treasure_y() - iy - 1)){
            FindPath(ix + 1, iy, path + "E");
            return;
        }
        if (abs(treasure_x() - ix - 1) + abs(treasure_y() - iy) > abs(treasure_x() - ix) + abs(treasure_y() - iy - 1)) {
            FindPath(ix, iy + 1, path + "N");
            return;
        }
        double slopeN = abs((static_cast<double>(treasure_y()) - static_cast<double>(iy + 1)) / (static_cast<double>(treasure_x()) - static_cast<double>(ix)));
        double slopeE = abs((static_cast<double>(treasure_y()) - static_cast<double>(iy)) / (static_cast<double>(treasure_x()) - static_cast<double>(ix + 1)));
        if (slopeN < slopeE && slopeN >= 1) {
            FindPath(ix, iy + 1, path + "N");
            return;
        }
        if (slopeE < slopeN && slopeE >= 1) {
            FindPath(ix + 1, iy, path + "E");
            return;
        }
        if (slopeN > slopeE && slopeN <= 1) {
            FindPath(ix, iy + 1, path + "N");
            return;
        }
        FindPath(ix + 1, iy, path + "E");
        return;
    }
    if (iy > treasure_y() && ix < treasure_x()) {
        vector<char> chars;
        bool invalid = true;
        if (path.length() >= max_distance()) {
            for (int i = path.length() - max_distance(); i < path.length(); i++) {
                chars.push_back(path[i]);
            }
            for (int i = 1; i < chars.size(); i++) {
                if (chars[i] != chars[i - 1]) {
                    invalid = false;
                    break;
                }
            }
            if (invalid) {
                if (chars[0] == 'E') {
                    FindPath(ix, iy - 1, path + "S");
                    return;
                }
                FindPath(ix + 1, iy, path + "E");
                return;
            }
        }
        if (abs(treasure_x() - ix - 1) + abs(treasure_y() - iy) < abs(treasure_x() - ix) + abs(treasure_y() - iy + 1)){
            FindPath(ix + 1, iy, path + "E");
            return;
        }
        if (abs(treasure_x() - ix - 1) + abs(treasure_y() - iy) > abs(treasure_x() - ix) + abs(treasure_y() - iy + 1)) {
            FindPath(ix, iy - 1, path + "S");
            return;
        }
        double slopeS = abs((static_cast<double>(treasure_y()) - static_cast<double>(iy - 1)) / (static_cast<double>(treasure_x()) - static_cast<double>(ix)));
        double slopeE = abs((static_cast<double>(treasure_y()) - static_cast<double>(iy)) / (static_cast<double>(treasure_x()) - static_cast<double>(ix + 1)));
        if (slopeS < slopeE && slopeS >= 1) {
            FindPath(ix, iy - 1, path + "S");
            return;
        }
        if (slopeE < slopeS && slopeE >= 1) {
            FindPath(ix + 1, iy, path + "E");
            return;
        }
        if (slopeS > slopeE && slopeS <= 1) {
            FindPath(ix, iy - 1, path + "S");
            return;
        }
        FindPath(ix + 1, iy, path + "E");
        return;
    }
    if (iy < treasure_y() && ix > treasure_x()) {
        vector<char> chars;
        bool invalid = true;
        if (path.length() >= max_distance()) {
            for (int i = path.length() - max_distance(); i < path.length(); i++) {
                chars.push_back(path[i]);
            }
            for (int i = 1; i < chars.size(); i++) {
                if (chars[i] != chars[i - 1]) {
                    invalid = false;
                    break;
                }
            }
            if (invalid) {
                if (chars[0] == 'W') {
                    FindPath(ix, iy + 1, path + "N");
                    return;
                }
                FindPath(ix - 1, iy, path + "W");
                return;
            }
        }
        if (abs(treasure_x() - ix + 1) + abs(treasure_y() - iy) < abs(treasure_x() - ix) + abs(treasure_y() - iy - 1)){
            FindPath(ix - 1, iy, path + "W");
            return;
        }
        if (abs(treasure_x() - ix + 1) + abs(treasure_y() - iy) > abs(treasure_x() - ix) + abs(treasure_y() - iy - 1)) {
            FindPath(ix, iy + 1, path + "N");
            return;
        }
        double slopeN = abs((static_cast<double>(treasure_y()) - static_cast<double>(iy + 1)) / (static_cast<double>(treasure_x()) - static_cast<double>(ix)));
        double slopeW = abs((static_cast<double>(treasure_y()) - static_cast<double>(iy)) / (static_cast<double>(treasure_x()) - static_cast<double>(ix - 1)));
        if (slopeN < slopeW && slopeN >= 1) {
            FindPath(ix, iy + 1, path + "N");
            return;
        }
        if (slopeW < slopeN && slopeW >= 1) {
            FindPath(ix - 1, iy, path + "W");
            return;
        }
        if (slopeN > slopeW && slopeN <= 1) {
            FindPath(ix, iy + 1, path + "N");
            return;
        }
        FindPath(ix - 1, iy, path + "W");
        return;
    }
    if (iy > treasure_y() && ix > treasure_x()) {
        vector<char> chars;
        bool invalid = true;
        if (path.length() >= max_distance()) {
            for (int i = path.length() - max_distance(); i < path.length(); i++) {
                chars.push_back(path[i]);
            }
            for (int i = 1; i < chars.size(); i++) {
                if (chars[i] != chars[i - 1]) {
                    invalid = false;
                    break;
                }
            }
            if (invalid) {
                if (chars[0] == 'W') {
                    FindPath(ix, iy - 1, path + "S");
                    return;
                }
                FindPath(ix - 1, iy, path + "W");
                return;
            }
        }
        if (abs(treasure_x() - ix + 1) + abs(treasure_y() - iy) < abs(treasure_x() - ix) + abs(treasure_y() - iy + 1)) {
            FindPath(ix - 1, iy, path + "W");
            return;
        }
        if (abs(treasure_x() - ix + 1) + abs(treasure_y() - iy) > abs(treasure_x() - ix) + abs(treasure_y() - iy + 1)) {
            FindPath(ix, iy - 1, path + "S");
            return;
        }
        double slopeS = abs((static_cast<double>(treasure_y()) - static_cast<double>(iy - 1)) / (static_cast<double>(treasure_x()) - static_cast<double>(ix)));
        double slopeW = abs((static_cast<double>(treasure_y()) - static_cast<double>(iy)) / (static_cast<double>(treasure_x()) - static_cast<double>(ix - 1)));
        if (slopeS < slopeW && slopeS >= 1) {
            FindPath(ix, iy - 1, path + "S");
            return;
        }
        if (slopeW < slopeS && slopeW >= 1) {
            FindPath(ix - 1, iy, path + "W");
            return;
        }
        if (slopeS > slopeW && slopeS <= 1) {
            FindPath(ix, iy - 1, path + "S");
            return;
        }
        FindPath(ix - 1, iy, path + "W");
        return;
    }
    if (ix == treasure_x() && iy < treasure_y()) {
        if (abs(treasure_y() - iy) > max_distance()) {
            PathsPush("~");
            return;
        }
        FindPath(ix, iy + 1, path + "N");
        return;
    }
    if (ix == treasure_x() && iy > treasure_y()) {
        if (abs(treasure_y() - iy) > max_distance()) {
            PathsPush("~");
            return;
        }
        FindPath(ix, iy - 1, path + "S");
        return;
    }
    if (ix < treasure_x() && iy == treasure_y()) {
        if (abs(treasure_x() - ix) > max_distance()) {
            PathsPush("~");
            return;
        }
        FindPath(ix + 1, iy, path + "E");
        return;
    }
    if (ix > treasure_x() && iy == treasure_y()) {
        if (abs(treasure_x() - ix) > max_distance()) {
            PathsPush("~");
            return;
        }
        FindPath(ix - 1, iy, path + "W");
        return;
    }
    OtherPaths(path);
}
void GreedyRobot::PrintPath() {
    for (string path : paths()) {
        cout << path << endl;
    }
    cout << "Number of Paths: " << paths().size() << endl;
}
void GreedyRobot::OtherPaths(string path) {
    std::sort(path.begin(), path.end());
    do {
        if (ValidatePath(path, max_distance())) {
            PathsPush(path);
        }
    } while (std::next_permutation(path.begin(), path.end()));
}
bool GreedyRobot::ValidatePath(string path, int max) {
    if (path.length() < max) {
        return true;
    }
    int count = 1;
    for (int i = 1; i < path.length(); i++) {
        if (path[i] == path[i-1]) {
            count++;
            if (count > max) {
                return false;
            }
        }
        else {
            count = 1;
        }
    }
    return true;
}
void GreedyRobot::PrintTesting() const {
    if (paths().size() == 0 || paths()[0] == "~") cout << "(NP, 0)" << endl;
    else if (robot_x() == treasure_x() && robot_y() == treasure_y()) cout << "(Already there)" << endl;
    else cout << "(" + std::to_string(paths()[0].size()) + ", " + std::to_string(paths().size()) + ")" << endl;
}

// IO Methods
ostream& operator<<(ostream& os, const GreedyRobot& gr) {
    if (gr.paths().size() == 0 || gr.paths()[0] == "~") {
        os << "(NP, 0)" << endl;
        return os;
    }
    if (gr.robot_x() == gr.treasure_x() && gr.robot_y() == gr.treasure_y()) {
        os << "(Already there)" << endl;
        return os;
    }
    os << "(" + std::to_string(gr.paths()[0].size()) + ", " + std::to_string(gr.paths().size()) + ")" << endl;
    os << "Paths: " << endl;
    for (string path : gr.paths()) {
        os << path << endl;
    }
    return os;
}
istream& operator>>(istream& is, GreedyRobot& gr) {
    int max, xi, yi, xf, yf;
    is >> max >> xi >> yi >> xf >> yf;
    gr = GreedyRobot(max, xi, yi, xf, yf);
    return is;
}


