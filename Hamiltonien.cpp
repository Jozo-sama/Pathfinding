#include "Hamiltonien.h"

bool Hamiltonien::checkIfAreNeighbour(int row1, int column1, int row2, int column2){
    if(row1 + 1 == row2 || row1 - 1 == row2 || column1 + 1 == column2 || column1 - 1 == column2){
        return true;//les 2 cases de la grille sont adjacentes
    }
    else{
        return false;//ces 2 cases ne sont pas adjacentes
    }
}

std::vector<struct Node> Hamiltonien::getHamiltonienCycle(int rowSize, int columnSize){
    std::vector<struct Node> hamiltonienCycle;//le cycle hamiltonien que va suivre le serpent
}