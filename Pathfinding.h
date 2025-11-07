#ifndef PATHFINDING_H
#define PATHFINDING_H
#include <vector>
#include <iostream>
#include <math.h>
#include <queue>
#include <map>

    /*----------------------------------------------------------------------------------------------------------------------------------------------------------
    L'algorithme de dijkstra fonctionne avec des sommets. Vu que dans le jeu vidéo, nous utilisons des grilles, chaque case de notre grille
    sera dans notre cas tout simplement notre sommet. Le poids entre 2 cases adjacentes c'est à dire sur la même ligne ou la même colonne est de 1
    .Le poids entre 2 cases en diagonales est de 1.5 ( cela pour que dans le jeu on privilégie les chemins droit pour plus de beauté)

    Pour débuter on a besoin d'une méthode d'initialisation qui va créer un tableau de 2 dimenensions de même taille que notre grille. Ce tableau va lui
    contenir les distances entre le sommet de chaque case et le sommet d'origine ou on comme la recherche de chemin
    --------------------------------------------------------------------------------------------------------------------------------------------------------------------*/
    struct Coordonnee{
        int x;//ici le x correspond à la ligne
        int y;//ici le y correspond à la colonne
    };

    struct Node {
        int row;
        int column;
        float f_score; 
        bool operator>(const Node& other) const {
            return f_score > other.f_score; // Trie par ordre croissant de f_score
        }
    };
    class Pathfinding{
        public:
            void initialiseDijkstra(std::vector<std::vector<int>> grille);//pour cette fonction j'ai besoin juste en paramètre de taille de notre grille de départ
            struct Coordonnee foundMin();//cette méthode retourne la ligne et la colonne de la case de grille avec la plus petite distance
            void updateDistance(std::vector<std::vector<int>> grille,int x1, int y1, int x2, int y2);//cette méthode met à jour la distance entre 2 sommets
            float foundWeight(std::vector<std::vector<int>> grille,int x1, int y1, int x2, int y2);//cette méthode retourne le poids entre 2 cases
            std::vector<struct Coordonnee> dijkstra(std::vector<std::vector<int>> grille,int xBegin, int yBegin, int xEnd, int yEnd);//l'algorithme maintenant
            bool allCaseWasVisited(); //permet de vérifier si toutes les cases ont été visités

            /*ici on commence la partie des méthodes pour l'agorithme A**/
            std::vector<struct Node> A_star(std::vector<std::vector<int>> grille,struct Node beginNode, struct Node endNode);//l'algorithme A*
            float astar_h(struct Node endNode,int nodeRow, int NodeColumn);
        private:
            std::vector<std::vector<float>> grilleDistance;
            std::vector<std::vector<bool>> grilleWasVisited;
            std::vector<std::vector<struct Coordonnee>> precedent;
            //
            std::vector<std::vector<float>> g_n;//distance entre un noeud n et le noeud de depart
            std::vector<std::vector<struct Node>> precedentNode;
            std::vector<struct Node> openList;//qui contient les noeuds prioritaire
    };
#endif
/* Le chemin qui est retourné, il faut toujours l'inversé pour pouvoir bien l'afficher dans le jeu
*/