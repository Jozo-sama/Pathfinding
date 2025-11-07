#ifndef GAME_H
#define GAME_H
#define WIDTH 600
#define HEIGHT 600
#include <SDL.h>
#include <SDL_image.h>
#include <SDL_ttf.h>
#include <SDL_mixer.h>
#include <iostream>
#include <vector>
#include <windows.h>
#include <math.h>
#include <cstdlib>
#include "Pathfinding.h"

class Game{

    public:
        Game();//le constructeur de la classe Game
        void render();//la méthode chargé du rendu
        void update();//la mise à jour des objects et des éléments du jeu
        void handleEvents();//la gestion des évènements
        void drawRayure();
        void moveSnake();
        void spawnNewApple();//pour repositionner la pomme si elle est mangé
        void checkCollision();//voir si le serpent est mort ou pas
        void updateGrille(); //mise à jour du statut du serpent et de la pomme sur la grille
        ~Game();//le deconstructeur de la classe
    private:
        SDL_Window *window = nullptr;
        SDL_Renderer *renderer = nullptr;
        int  actuelTimer = 0, afterGraphicTimer = 0, afterTimer = 0, fps = 33, moveFps = 200;
        bool running = true;
        SDL_Surface *icon = nullptr;
        SDL_Event event;

        std::vector <SDL_Rect> snakeBody;
        SDL_Rect appleRect = {120, 120, 40, 40};
        int pathCounter = 1; //pour pouvoir savoir quelle niveau de chemin ou on en est*/
        Pathfinding pathfinder;
        std::vector<struct Coordonnee> chemin;
        std::vector<struct Node> chemin2;
        std::vector<std::vector<int>> Grille = {  {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
                                {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
                                {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
                                {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
                                {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
                                {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
                                {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
                                {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
                                {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
                                {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
                                {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
                                {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
                                {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
                                {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
                                {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}};
};
#endif
