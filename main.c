#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_mixer.h>
#include <stdio.h>
#include <stdbool.h>

#define LARGEUR_FENETRE 300
#define HAUTEUR_FENETRE 300

typedef struct
{
    int x;
    int y;
    int width;
    int gap_y;
    int gap_height;
    int vitesse_deffilement;
} Pipe;

typedef struct
{
    int x;
    int y;
    int width;
    int height;
    double vitesse;
    double gravite;
    double puissance_saut;
} Bird;

Bird bird = {10 , 10 , 40 , 30 , 0 , 0.5 , -9};
Pipe pipe = {LARGEUR_FENETRE, 0, 100 , 80 , 130 , 2};

void appliquer_gravite()
{
    bird.vitesse += bird.gravite;
    bird.y += bird.vitesse;
}

void sauter()
{
    bird.vitesse = bird.puissance_saut;
}

void reset_pipe()
{
    pipe.gap_y = rand() % (HAUTEUR_FENETRE - pipe.gap_height - 100) + 50;
}

void deffiler_pipe()
{
    pipe.x -= pipe.vitesse_deffilement;
    if(pipe.x + pipe.width < 0)
    {
        pipe.x = LARGEUR_FENETRE;
        reset_pipe();
    }
}

bool check_collision(bool *running , int *score)
{
    if(bird.x + bird.width >= pipe.x && bird.x <= pipe.x + pipe.width)
    {
        if(bird.y <= pipe.gap_y || bird.y + bird.height >= pipe.gap_y + pipe.gap_height)
        {
            *running = false;
            printf("Game Over! Votre score est de: %d\n" ,*score);
            return false;
        }
        else if(bird.x >= pipe.x + pipe.width && bird.y > pipe.gap_y && bird.y + bird.height < pipe.gap_y + pipe.gap_height)
        {
            *score += 1;
        }
    }
    else if(bird.y + bird.height < 0 || bird.y > HAUTEUR_FENETRE)
    {
        *running = false;
        printf("Game Over! Votre score est de: %d\n" ,*score);
        return false;
    }
    return true;
}

int main(int argc , char * argv[])
{
    if(SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) != 0)
    {
        printf("Erreur d'initialisation de SDL: %s\n" , SDL_GetError());
        SDL_Quit();
        return 1;
    }
    IMG_Init(IMG_INIT_PNG);

    if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) < 0) {
        printf("Erreur SDL_mixer : %s\n", Mix_GetError());
        SDL_Quit();
        return 1;
    }

    Mix_Chunk* jump_sound = Mix_LoadWAV("son/jump.wav");
    if (jump_sound == NULL) {
        printf("Erreur chargement son: %s\n", Mix_GetError());
        SDL_Quit();
        return 1;
    }

    Mix_Chunk* success = Mix_LoadWAV("son/success.wav");
    if (success == NULL) {
        printf("Erreur chargement son: %s\n", Mix_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_Window * window = SDL_CreateWindow(
        "Flappy bird SDL",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        LARGEUR_FENETRE,
        HAUTEUR_FENETRE,
        SDL_WINDOW_SHOWN
    );

    if(window == NULL)
    {
        printf("Erreur lors de la creation de la fenetre: %s\n" , SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_Renderer *renderer = SDL_CreateRenderer(window , -1 , SDL_RENDERER_ACCELERATED);

    SDL_Texture* bird_texture = IMG_LoadTexture(renderer, "images/bird.png");
    if (bird_texture == NULL) {
        printf("Erreur chargement image: %s\n", SDL_GetError());
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    SDL_Texture* fond_texture = IMG_LoadTexture(renderer, "images/fond.png");
    if (fond_texture == NULL) {
        printf("Erreur chargement image: %s\n", SDL_GetError());
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    SDL_Texture* pipe_haut_texture = IMG_LoadTexture(renderer, "images/pipe_haut.png");
    if (pipe_haut_texture == NULL) {
        printf("Erreur chargement image des tuyaux: %s\n", SDL_GetError());
        SDL_DestroyTexture(bird_texture);
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    SDL_Texture* pipe_bas_texture = IMG_LoadTexture(renderer, "images/pipe_bas.png");
    if (pipe_bas_texture == NULL) {
        printf("Erreur chargement image des tuyaux: %s\n", SDL_GetError());
        SDL_DestroyTexture(bird_texture);
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    bool running = true;
    int score = 0;
    SDL_Event event;
    while(running)
    {
        while(SDL_PollEvent(&event))
        {
            if(event.type == SDL_QUIT)
            {
                running = false;
            }
            else if(event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_SPACE)
            {
                sauter();
                Mix_PlayChannel(-1 , jump_sound , 0);
            }
        }

        appliquer_gravite();
        deffiler_pipe();

        int ancien_score = score;
        check_collision(&running , &score);
        if(score > ancien_score)
        {
            Mix_PlayChannel(-1 , success , 0);
        }

        SDL_Rect fond = {0 , 0 , LARGEUR_FENETRE , HAUTEUR_FENETRE};
        SDL_RenderCopy(renderer, fond_texture, NULL, &fond);

        SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
        SDL_Rect pipe_haut = {pipe.x , pipe.y , pipe.width , pipe.gap_y};
        SDL_RenderCopy(renderer , pipe_haut_texture , NULL , &pipe_haut);

        SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
        SDL_Rect pipe_bas = {pipe.x , pipe.gap_y + pipe.gap_height , pipe.width , LARGEUR_FENETRE - (pipe.gap_y + pipe.gap_height)};
        SDL_RenderCopy(renderer , pipe_bas_texture , NULL , &pipe_bas);

        SDL_Rect oiseau = {bird.x , bird.y , bird.width , bird.height};
        SDL_RenderCopy(renderer, bird_texture, NULL, &oiseau);

        SDL_RenderPresent(renderer);
        SDL_Delay(20);
    }

    Mix_FreeChunk(jump_sound);
    Mix_FreeChunk(success);
    Mix_CloseAudio();
    SDL_DestroyTexture(bird_texture);
    SDL_DestroyTexture(pipe_bas_texture);
    SDL_DestroyTexture(pipe_haut_texture);
    SDL_DestroyTexture(fond_texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}
