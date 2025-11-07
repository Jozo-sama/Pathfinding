#include "Pathfinding.h"

void Pathfinding::initialiseDijkstra(std::vector<std::vector<int>> grille){
    grilleDistance = std::vector<std::vector<float>>(grille.size(), std::vector<float>(grille[0].size(),99999));//on crée une grille de dimension numrow * numColumn qu'on initlialise à 99999 pour symbolisé l'infini
    grilleWasVisited = std::vector<std::vector<bool>>(grille.size(), std::vector<bool>(grille[0].size(),false));//même principe on initialise cette fois à false
    //on initialiser aussi les précédents
    precedent = std::vector<std::vector<struct Coordonnee>>(grille.size(),std::vector<struct Coordonnee>(grille[0].size()));
}

struct Coordonnee Pathfinding::foundMin(){
    struct Coordonnee caseWithMinDistance = {-1, -1};//par défaut on a aucune case avec une distance minimale
    int minimalDistance = 99999;
    for(int i = 0; i < grilleDistance.size(); i++){
        for(int j = 0; j < grilleDistance[0].size(); j++){
            if(!grilleWasVisited[i][j]){//on ne parcourt que les cases qui ne l'ont pas encore été
                if(grilleDistance[i][j] < minimalDistance){
                    minimalDistance = grilleDistance[i][j];
                    caseWithMinDistance.x = i;
                    caseWithMinDistance.y = j;
                }
            }
        }
    }
    return caseWithMinDistance;//on retourne la case avec la plus petite distance
}

float Pathfinding::foundWeight(std::vector<std::vector<int>> grille,int x1, int y1, int x2, int y2){
    if(grille[x2][y2] != 0){//pour le moment on va se simplifier la vie et se dire que si la case n'a pas 0
        return 99999;
    }
    else{//dans le cas contraire
        if(x1 == x2 || y1 == y2){//on dira que ce sont des cellules adjacentes
            return 1;
        }
        else{
            //return 1.5;
            return 99999;
        }
    }
}

void Pathfinding::updateDistance(std::vector<std::vector<int>> grille,int x1, int y1, int x2, int y2){
    if(grilleDistance[x2][y2] > grilleDistance[x1][y1] + foundWeight(grille,x1, y1, x2, y2)){//en fait on met jour: exemple pour que tu comprenne
        //au debut la distance de depart de la case de depart est 0 et pour les autres cases de 99999 si tu fais la condition tu vois que c'est
        //superieur non, il nous faut donc faire la mise à jour pour que par exemple la case adjacente à la case de depart deviennent tous 1 ou 1.5
        grilleDistance[x2][y2] = grilleDistance[x1][y1] + foundWeight(grille,x1, y1, x2, y2);
        precedent[x2][y2] = {x1, y1};//le precedent de la case x2,y2 c'est la case x1,y1
    }
}

bool Pathfinding::allCaseWasVisited(){
    for(int i = 0; i < grilleWasVisited.size(); i++){
        for(int j = 0; j < grilleWasVisited[0].size(); j++){
            if(!grilleWasVisited[i][j]){//si on trouve une seule grille qui n'a pas encore été visité c'est bon
                return false;//il y a au moins une case qui n'a pas encore été visité
            }
        }
    }
    return true;//sinon on a fini de visiter toutes les cases hein
}

std::vector<struct Coordonnee> Pathfinding::dijkstra(std::vector<std::vector<int>> grille,int xBegin, int yBegin, int xEnd, int yEnd){
    
    initialiseDijkstra(grille);//on initialise toutes les données dont a besoin l'algorithme de dijkstra pour fonctionnee
    grilleDistance[xBegin][yBegin] = 0;//la distance de la case de départ est toujours égale à 0
    struct Coordonnee minCase;//ça sera la case avec la plus petite distance hein
    while(!allCaseWasVisited()){//tant que toutes les cases n'ont pas été visité, on poursuit l'execution du programme
        minCase = foundMin();
        if(minCase.x == -1){
            break;//on va arreter l'execution
        }
        grilleWasVisited[minCase.x][minCase.y] = true;//cette case a donc déjà été parcouru donc plus la peine de revenir sur cette case
        for(int i = -1; i <= 1; i++){
            for(int j = -1; j <= 1; j++){//on parcourt toutes les 8 cases qui entourent la case
                if(minCase.x + i <= 0 || minCase.x + i > grille.size() || minCase.y + j <= 0 || minCase.y + j > grille[0].size()){
                    continue;//on execute pas parce qu'on risque de sortir hors du tableau ou de faire planter le programme
                }
                if(i == 0 && j == 0){//c'est pour éviter de réaliser l'opération sur la meme case
                    continue;
                }
                updateDistance(grille,minCase.x, minCase.y, minCase.x + i, minCase.y + j);//on met a jour la distance des autres éléments
            }
        }
    }
    
    int count = 0;
    //on va maintenant reconstituer le plus court chemin
    std::vector<struct Coordonnee> path;//le chemin le plus court ainsi donc trouver
    struct Coordonnee actual = {xEnd, yEnd};//on initialise avec la position d'arrivée
    while(actual.x != xBegin || actual.y != yBegin){//tant qu'on ne sera pas arrivé à la position de départ
        path.push_back({actual.x,actual.y});//on ajoute cette case à la liste
        actual = precedent[actual.x][actual.y];
        count++;
        if(count > grille.size()*grille[0].size()){//c'est pour éviter les boucles infinies
            std::cout<<"le chemin complet n'a pas été trouvé\n";
            break;
        }
    }
    //on ajoute à la toute fin la case de départ
    path.push_back({xBegin, yBegin});
    return path;//on peut maintenant retourner le chemin
}
/*Algorithme A**/

float Pathfinding::astar_h(struct Node endNode, int nodeRow, int nodeColumn){
    return sqrt(pow(abs(endNode.row - nodeRow), 2) + pow(abs(endNode.column - nodeColumn),2)); //on calcule la distance grâce au théorème de pythagore
}

std::vector<struct Node> Pathfinding::A_star(std::vector<std::vector<int>> grille, struct Node beginNode, struct Node endNode) {
    // initialiseA_Star doit initialiser g_n pour qu'il contienne FLT_MAX partout, sauf pour le début.
    // Il doit aussi initialiser grilleWasVisited à false partout.
    g_n = std::vector<std::vector<float>>(grille.size(), std::vector<float>(grille[0].size(),99999));//initialisation des distances entre les noeuds n et le noeud de départ
    precedentNode = std::vector<std::vector<struct Node>>(grille.size(), std::vector<struct Node>(grille[0].size()));
    grilleWasVisited = std::vector<std::vector<bool>>(grille.size(), std::vector<bool>(grille[0].size(),false));
    int count = 0;
    
    std::vector<struct Node> path;
    
    // Utilisation de std::priority_queue comme file de priorité (min-heap)
    std::priority_queue<Node, std::vector<Node>, std::greater<Node>> openList;
    
    g_n[beginNode.row][beginNode.column] = 0.0f; // S'assurer que c'est un float
    beginNode.f_score = astar_h(endNode, beginNode.row, beginNode.column);
    openList.push(beginNode);

    // Le compteur de sécurité n'est plus nécessaire si l'algorithme est correct, mais on le garde pour l'exemple
    // int count = 0; 

    while (!openList.empty()) {
        struct Node currentNode = openList.top();
        openList.pop();

        // --- Correction de la logique de la liste fermée ---
        // Si on a déjà traité ce nœud, on l'ignore (utile pour gérer les doublons dans la PQ)
        if (grilleWasVisited[currentNode.row][currentNode.column]) {
            continue;
        }
        // On le marque maintenant comme visité (ajout à la "closeList")
        grilleWasVisited[currentNode.row][currentNode.column] = true;

        
        // Pas besoin de vérifier currentNode.row != -1 car on l'extrait de openList

        if (currentNode.row == endNode.row && currentNode.column == endNode.column) {
            // --- Reconstruction du chemin ---
            struct Node pathNode = endNode;
            // Correction de la condition de boucle de reconstruction (utiliser OR pour les coordonnées)
            while (pathNode.row != beginNode.row || pathNode.column != beginNode.column) {
                path.push_back(pathNode);
                pathNode = precedentNode[pathNode.row][pathNode.column];
                // Compteur de sécurité si precedentNode est mal géré:
                if(++count > grille.size() * grille[0].size()) break; 
            }
            path.push_back(beginNode);
            break; // Quitter la boucle principale while(!openList.empty())
        }
            
        // Parcourir tous les voisins
        for (int i = -1; i <= 1; i++) {
            for (int j = -1; j <= 1; j++) {
                if (i == 0 && j == 0) continue;

                int nextRow = currentNode.row + i;
                int nextCol = currentNode.column + j;
                
                // --- Correction des limites de la grille (opérateur >= et taille correcte) ---
                if (nextRow <= 0 || nextRow > grille.size() || nextCol <= 0 || nextCol > grille[0].size()) {
                    continue;
                }
                
                // --- Correction de l'indexation de grilleWasVisited ---
                if (grilleWasVisited[nextRow][nextCol]) {
                    continue; // Si déjà dans la closeList, on passe
                }

                // (Optionnel: Vérifier si c'est un mur, e.g., if (grill[nextRow][nextCol] == 1) continue;)

                float new_g = g_n[currentNode.row][currentNode.column] + foundWeight(grille,currentNode.row, currentNode.column, nextRow, nextCol);
                
                // Si le nouveau chemin est meilleur que le précédent chemin enregistré vers ce voisin
                if (new_g < g_n[nextRow][nextCol]) {
                    precedentNode[nextRow][nextCol] = currentNode;
                    g_n[nextRow][nextCol] = new_g;
                    
                    float h_val = astar_h(endNode, nextRow, nextCol);
                    float f_val = new_g + h_val;
                    
                    // On pousse simplement le nouveau nœud (avec le meilleur f_score) dans la PQ
                    // Note: on n'a plus besoin de la variable grilleWasVisited pour l'openList
                    openList.push({nextRow, nextCol, f_val});
                }
            }
        }
        
        // Supprimez le bloc 'count' ici, il était mal placé et redondant avec la gestion de la fin de la boucle
    }
    return path;
}

