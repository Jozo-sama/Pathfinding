#ifndef HAMILTONIEN_H
#define HAMILTONIEN_H
#include <vector>
#include <iostream>

struct Node{
    int row, column;
};

class Hamiltonien{
    public:
        bool checkIfAreNeighbour(int row1, int column1, int row2, int column2);//check et nous dit si 2 cases d'une grille sont adjacentes entre elles ou pas
        std::vector<struct Node> getHamiltonienCycle(int rowSize, int columnSize);//retourne un cycle hamiltonien
    private:
};
#endif