#include "Game.h"

Game:: Game(){

    if(SDL_Init(SDL_INIT_VIDEO) >= 0){//on va initialiser les éléments dont la SDL a besoin
        //initialisation bien passée
        window = SDL_CreateWindow("Snake Robot", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WIDTH, HEIGHT, SDL_WINDOW_SHOWN);
        if(window == NULL){
            //on a pas pu créer la fenêtre du jeu donc on ne lance pas le jeu
            running =  false;
            std::cout<<"Echec creation de la fenetre\n";
        }
        else{//on a reussi à créer la fenetre du jeu on passe donc à la suite
            renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
            if(renderer == NULL){
                //on a pas reussi à creer le rendu de la fenetre pour l'affichage des différentes images du jeu
                running = false;//on ne lance donc pas le jeu
                std::cout<<"Echec creation du rendu de la fenetre\n";
            }
            else{//en fin de compte on a reussi à creer le rendu donc on peut continuer les autres initialisations
                icon = IMG_Load("Graphics/icon.jpg");
                if(icon != NULL){//chargement de l'icone du jeu parfaitement faite on continue les initialisations
                    SDL_SetWindowIcon(window,icon);
                    //les hostilités commencent ici
                    snakeBody.push_back({80, 240, 40, 40});//on créé la tête de notre serpent
                    spawnNewApple();//pour placer une nouvelle pomme
                    chemin = pathfinder.dijkstra(Grille,snakeBody[0].y/40,snakeBody[0].x/40,appleRect.y/40,appleRect.x/40);
                    //chemin2 = pathfinder.A_star(Grille,{snakeBody[0].y/40, snakeBody[0].x/40}, {appleRect.y/40,appleRect.x/40});
                    pathCounter = chemin.size() - 1;//on commence par la fin
                    //pathCounter = chemin2.size() - 1;
                } 
                else{//on a pas réussi à charger l'image de l'icone du jeu donc on arrête le jeu
                    running = false;
                    std::cout<<"Echec chargement de l'icone du jeu\n";
                }
            }
        }
    }
    else{
        running = false;//si l'initialisation c'est mal passée pas de lancement du jeu
        std::cout<<"Echec lors de l'initialisation\n";
    }
}

void Game:: render(){
    //drawRayure();
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 0);
    SDL_RenderClear(renderer);

    //on dessine le chemin le plus court vers la pomme
    SDL_SetRenderDrawColor(renderer, 68, 248, 139, 255);
    SDL_Rect rect;
    for(int i = pathCounter; i > -1; i--){
            rect = {chemin[i].y * 40, chemin[i].x * 40,  40, 40};
            SDL_RenderFillRect(renderer,&rect);
    }
    /*for(int i = pathCounter; i > -1; i--){
            rect = {chemin2[i].column * 40, chemin2[i].row * 40,  40, 40};
            SDL_RenderFillRect(renderer,&rect);
    }*/

    //on dessine la pomme
    SDL_SetRenderDrawColor(renderer, 255, 0, 0, 0);//couleur rouge 
    SDL_RenderFillRect(renderer, &appleRect);

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, SDL_ALPHA_OPAQUE);

    for(SDL_Rect snakeBodyPart : snakeBody){
        SDL_RenderFillRect(renderer, &snakeBodyPart);
    }
    
    //on va dessiner les rayures
    for(int i = 1; i <= 17; i++){
        SDL_RenderDrawLine(renderer, 40, i * 40, 560, i * 40);
        SDL_RenderDrawLine(renderer, i * 40, 40, i*40, 560);
    }
    SDL_RenderPresent(renderer);
    
}

void Game::handleEvents(){
    while(SDL_PollEvent(&event)){
        switch(event.type){
            case SDL_QUIT:
                running = false;
                break;
        }
    }
}

void Game:: update(){
    while(running){
        actuelTimer = SDL_GetTicks();
        if(actuelTimer-afterGraphicTimer >= fps){
            render();
            afterGraphicTimer = actuelTimer;
        } 
        if(actuelTimer - afterTimer >= moveFps){
            spawnNewApple();
            moveSnake();
            //checkCollision();
            afterTimer = actuelTimer;
            //std::cout<<"score: "<<snakeBody.size()<<"\n";
        }
        handleEvents();  
    }
}

Game:: ~Game(){
    SDL_DestroyWindow(window);
    SDL_DestroyRenderer(renderer);
    SDL_FreeSurface(icon);
    SDL_Quit();
}

void Game::moveSnake(){
    for(int i = snakeBody.size() - 1; i > 0; i--){
        snakeBody[i] = snakeBody[i - 1];//le mouvement du reste du corps
    }
    snakeBody[0].x = chemin[pathCounter].y * 40;
    snakeBody[0].y = chemin[pathCounter].x * 40;
    pathCounter--;
    /*snakeBody[0].x = chemin2[pathCounter].column * 40;
    snakeBody[0].y = chemin2[pathCounter].row * 40;
    pathCounter--;*/
}

void Game::spawnNewApple(){
    if(snakeBody[0].x == appleRect.x && snakeBody[0].y == appleRect.y){
        snakeBody.push_back(snakeBody.back());//on crée un nouveau corps en se basant sur la position de l'ancienne

        bool repeat;
        do{
            repeat = false;
            int min = 1, max = 13;
            appleRect.x = (min + rand() % (max - min + 1)) * 40;
            appleRect.y = (min + rand() %(max - min + 1)) * 40;

            for(SDL_Rect rect: snakeBody){
                if(rect.x == appleRect.x && rect.y == appleRect.y){
                    repeat = true;
                    break;
                }
            }
            
        }while(repeat); 
        updateGrille();//on met à jour la grille que si on a mangé une pomme
        //et un rechercher le nouveau chemin
        chemin = pathfinder.dijkstra(Grille,snakeBody[0].y/40,snakeBody[0].x/40,appleRect.y/40,appleRect.x/40);
        pathCounter = chemin.size() - 1; //on reintialise pathcounter
        //chemin2 = pathfinder.A_star(Grille,{snakeBody[0].y/40, snakeBody[0].x/40}, {appleRect.y/40,appleRect.x/40});
        //pathCounter = chemin2.size() - 1;
    }
}

void Game::checkCollision(){
    for(int i = 1; i < snakeBody.size(); i++){
        if(snakeBody[0].x == snakeBody[i].x && snakeBody[0].y == snakeBody[i].y){//check si le serpent a bouffé sa propre queue
            running = false;
        }
    }
    if(snakeBody[0].x > 520 || snakeBody[0].x < 40 || snakeBody[0].y > 520 || snakeBody[0].y < 40){//si le serpent a quitté l'aire du jeu 
        running = false;
    }
}

void Game::updateGrille(){
    //il faut d'abord reintialiser la grille
    for(int i = 1; i < 14; i++){//on exclute la première ligne et la dernière ligne
        for(int j = 1; j < 14; j++){//on exclut aussi la première colonne et la dernière colonne
            Grille[j][i] = 0;
        }
    }
    int x, y;
    for(SDL_Rect rect : snakeBody){
        x = (rect.x) / 40;
        y = (rect.y) / 40;
        Grille[y][x] = 2;
    }
    /*x = appleRect.x / 40;
    y = appleRect.y / 40;
    Grille[y][x] = 4;*/
}
