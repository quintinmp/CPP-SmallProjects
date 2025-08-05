#include <iostream>
#include <fstream>
#include <sstream>
#include <memory>
#include <vector>
#include "circle.h"
#include "square.h"
#include "rectangle.h"

using namespace std;
using namespace colliders;

//helpers
template<typename T>
void handleNewShape(vector<unique_ptr<Colliders>>& shapes, unique_ptr<T>& new_shape) {
    if (shapes.empty()) {
        shapes.push_back(move(new_shape));
    } else {
        bool collision = false;
        for (const auto& old_shape : shapes) {
            if (new_shape->Collides(*old_shape)) {
                collision = true;
                break;
            }
        }
        if (!collision) {
            shapes.push_back(move(new_shape));
        }
    }
}
void printShapes(const vector<unique_ptr<Colliders>>& shapes) {
    for (const auto& shape : shapes) {
        cout << *shape << endl;
    }
}
void printMessage(const char* program_name) {
    cerr << "Usage: " << program_name << "<input_file>" << endl;
}

int main(int argc, char* argv[]) {
    // wrong args check
    if (argc != 2) {
        printMessage(argv[0]);
        return -1;
    }
    // issue opening file check
    ifstream input_file(argv[1]);
    if (!input_file) {
        cerr << "Error: " << argv[0] << " file cannot be opened - " << argv[1] << endl;
        return -1;
    }

    string line;
    vector<unique_ptr<Colliders>> shapes;
    while (getline(input_file, line)) {
        string shape;
        istringstream iss(line);
        iss >> shape;

        //shape check
        if (shape != "Circle" && shape != "Square" && shape != "Rectangle") {
            cerr << "Error: " <<argv[0] << " this shape is invalid - " << line << endl;
            return -1;
        }

        int x;
        int y;
        double width;
        double height;

        if (shape == "Circle") {
            double radius;
            if (!(iss >> x >> y >> radius) || radius <= 0) {
                cerr << "Error: " << argv[0] << " this circle data is invalid - " << line << endl;
                return -1;
            } else { 
                auto new_circle = make_unique<Circle>(x, y, radius);
                handleNewShape(shapes, new_circle);
            }
        }
        else if (shape == "Square") {
            if (!(iss >> x >> y >> width) || width <= 0) {
                cerr << "Error: " << argv[0] << " this square data is invalid - " << line << endl;
                return -1;
            } else { 
                auto new_square = make_unique<Square>(x, y, width);
                handleNewShape(shapes, new_square);
            }
        }
        else if (shape == "Rectangle") {
            if (!(iss >> x >> y >> width >> height) || width <= 0 || height <= 0) {
                cerr << "Error: " << argv[0] << " this rectangle data is invalid - " << line << endl;
                return -1;
            } else { 
                auto new_rectangle = make_unique<Rectangle>(x, y, width, height);
                handleNewShape(shapes, new_rectangle);
            }
        }
    }

    if (shapes.empty()) {
        cerr << "Error: no shapes were added." << endl;
        return -1;
    }

    printShapes(shapes);

    return 0;
}