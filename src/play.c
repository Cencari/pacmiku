#include "play.h"
#include "load_map.h"
#include <raylib.h>
#include <stdio.h>
#include <ctype.h>
#include "error_codes.h"
#include "defines.h"

static unsigned short count_pellets(char* map, unsigned short* total_pellets);
static int find_ini_pos(char* map, pacman* p, ghost* g);
static void draw_stationary(char* map, map_objects* obj);
static void draw_score(unsigned int score);
static void draw_caption(map_objects obj, Font vocaloid, pacman* pacmiku);
static int menu_pause(char* map, resources* res, pacman* pacmiku, ghost* ghost_entity, map_objects* obj, unsigned int score);
static void draw_menu_pause(unsigned char selected, Rectangle* menu_button, resources* res, pacman* pacmiku, map_objects* obj, unsigned int score, char* map, ghost* ghost_entity);
static void draw_game(pacman* pacmiku, map_objects* obj, resources* res, char* map, unsigned int score, ghost* ghost_entity, float power_time);
static bool check_collision(Vector2 p1, Vector2 p2);
static void check_portal(Vector2* position, char* map);
<<<<<<< Updated upstream

int game(char* map, resources* res, pacman* pacmiku, ghost* ghost_entity, map_objects* obj){
=======
static void handle_ghost_collision(pacman* pacmiku, ghost* ghost_entity, float power_time, bool* game_over);
static int game(char* map, resources* res, pacman* pacmiku, ghost* ghost_entity, map_objects* obj, SAVE* data, RECORD* user, char* map_path);        //função em que roda o jogo pacman
static int check_next_map(char *map_path);

static int game(char* map, resources* res, pacman* pacmiku, ghost* ghost_entity, map_objects* obj, SAVE* data, RECORD* user, char* map_path){
>>>>>>> Stashed changes
    pacmiku->key = 0;                               //buffer que guarda a tecla do usuario
    pacmiku->hit_wall = true;                       //booleano que sinaliza se o pacman bateu em uma parede
    pacmiku->is_dead = false;
    unsigned short int total_pellets = 0;           //total de pellets do mapa
    unsigned int score = 0;
    float time_accumulator = 0.0f;
    float power_time = 0.0f;
    bool game_over = false;

    if(find_ini_pos(map, pacmiku, ghost_entity) == EFILEFORM){
        return EFILEFORM;
    }
    if(count_pellets(map, &total_pellets) == EFILEFORM){
        return EFILEFORM;
    }
    
    for(int i = 0; i < 4; i++){
        ghost_entity[i].key = 0;        //inicializa a movimentação dos fantasmas
    }
    while(!WindowShouldClose()){
        if(!pacmiku->is_dead && !game_over) { user_input(pacmiku, map); }
        time_accumulator += GetFrameTime();
        if (time_accumulator >= MOVE_INTERVAL && !pacmiku->is_dead)
        {
            if(pacmiku->hit_wall == false && !game_over) { user_key(pacmiku, map); }
<<<<<<< Updated upstream
            for (int i = 0; i < 4; i++) {
                if (check_collision(pacmiku->position, ghost_entity[i].position)) {
                        if (power_time > 0) {
                            score += 200;
                            ghost_entity[i].position = ghost_entity[i].ini_pos;
                        }
                        else if (pacmiku->lives > 0){
                        pacmiku->lives--;
                        pacmiku->position = pacmiku->ini_pos;
                        pacmiku->key = 0; 
                        for(int j = 0; j < 4; j++)
                            ghost_entity[j].position = ghost_entity[j].ini_pos;
                        pacmiku->is_dead = true;
                    } 
                    if (pacmiku->lives == 0)
                        game_over = true;
                    break;
                }
            }
            check_portal(&pacmiku->position, map);
=======
                handle_ghost_collision(pacmiku, ghost_entity, power_time, &game_over);
                check_portal(&pacmiku->position, map);
>>>>>>> Stashed changes
            if (power_time > 0.0f) {
                power_time -= MOVE_INTERVAL; 
                if (power_time < 0.0f)
                    power_time = 0.0f; 
            }
            eat_pellet(pacmiku, map, &score, &total_pellets, &power_time);
            if (total_pellets == 0)
                game_over = true;
            for(int i = 0; i < 4; i++)
            {
                if (!pacmiku->is_dead || !game_over) { ghost_mov(&ghost_entity[i], map); }
                check_portal(&ghost_entity[i].position, map);
            }
            time_accumulator -= MOVE_INTERVAL;
        }
        if(GetKeyPressed() == KEY_TAB && !pacmiku->is_dead){
            switch (menu_pause(map, res, pacmiku, ghost_entity, obj, score))
            {
            case 0:
                pacmiku->score = 0;
                pacmiku->lives = 3;
                pacmiku->is_dead = false;
                pacmiku->key = 0;
                pacmiku->hit_wall = true;
                game_over = false;
                total_pellets = 0;
                time_accumulator = 0.0f;
                power_time = 0.0f;
                
                unload_map(&map);
                load_map(map_path, &map);
                
                if(count_pellets(map, &total_pellets) == EFILEFORM){
                    return EFILEFORM;
                }
                if(find_ini_pos(map, pacmiku, ghost_entity) == EFILEFORM){
                    return EFILEFORM;
                }
                
                for(int i = 0; i < 4; i++){
                    ghost_entity[i].key = 0;
                }
                break;
            case 1:
                game_over = false;
                time_accumulator = 0.0f;
                power_time = 0.0f;
                pacmiku->position = pacmiku->ini_pos;
                pacmiku->key = 0;
                pacmiku->hit_wall = true;
                for(int i = 0; i < 4; i++){
                    ghost_entity[i].position = ghost_entity[i].ini_pos;
                    ghost_entity[i].key = 0;
                }
                break;
            case 2:
                break;
            case 3:
<<<<<<< Updated upstream
=======
                close_game(pacmiku, obj, ghost_entity);
                return 1;
>>>>>>> Stashed changes
                break;
            case 4:
                break;
            default:
                break;
            }
        }
        BeginDrawing();
            draw_game(pacmiku, obj, res, map, score, ghost_entity, power_time);
            if (pacmiku->is_dead && !game_over) {
                DrawRectangle(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT, (Color){0, 0, 0, 150}); // Sombra
                DrawTextEx(res->vocaloid, "OH NO!", (Vector2){600, 350}, 80, 2, RED);
                DrawTextEx(res->vocaloid, "Press ENTER to continue", (Vector2){500, 450}, 40, 2, WHITE);
            }
            if (game_over) {
                DrawRectangle(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT, (Color){0, 0, 0, 200});
                if (pacmiku->lives == 0)
                    DrawTextEx(res->vocaloid, "GAME OVER", (Vector2){450, 300}, 100, 2, RED);
                else
                    DrawTextEx(res->vocaloid, "YOU WIN!", (Vector2){500, 300}, 100, 2, HATSUNE_PINK);
                DrawTextEx(res->vocaloid, TextFormat("FINAL SCORE: %d", score), (Vector2){550, 450}, 40, 2, WHITE);
                DrawTextEx(res->vocaloid, "Press ENTER to exit", (Vector2){550, 520}, 40, 2, WHITE);
            }

        EndDrawing();       
        if (pacmiku->is_dead) {
            if (IsKeyPressed(KEY_ENTER))
                pacmiku->is_dead = false;
            time_accumulator = 0.0f;
        }
        
        if (game_over) {
            if (IsKeyPressed(KEY_ENTER)){
                if(user != NULL){
                    user->plays_count += 1;
                    user->wins_count += 1;
                }
                if(check_next_map(map_path)){
                    return 0;
                }
            }
        }
    }
    close_game(pacmiku, obj, ghost_entity);
    return 0;
}

<<<<<<< Updated upstream
=======
static void handle_ghost_collision(pacman* pacmiku, ghost* ghost_entity, float power_time, bool* game_over){
    for (int i = 0; i < 4; i++) {
        if (check_collision(pacmiku->position, ghost_entity[i].position)){
            if(power_time > 0){
                pacmiku->score += 100;
                ghost_entity[i].position = ghost_entity[i].ini_pos;
            }
            else if(pacmiku->lives > 0){
                pacmiku->lives--;
                if (pacmiku->score >= 200)
                    pacmiku->score -=200;
                else
                    pacmiku->score = 0;
                pacmiku->position = pacmiku->ini_pos;
                pacmiku->key = 0;
                for(int j = 0; j <4; j++)
                    ghost_entity[j].position = ghost_entity[j].ini_pos;
                pacmiku->is_dead = true;
            }
            if (pacmiku->lives == 0)
                *game_over = true;
            break;
        }
    }
}

>>>>>>> Stashed changes
void loadsprites(map_objects* obj){
    //caso dê erro o programa continua mas o sprite virá vazio
    obj->pellet = LoadTexture("sprites/ball.png");
    obj->scallion = LoadTexture("sprites/scallion.png");
    obj->power_pellet = LoadTexture("sprites/power_pellet.png");
    obj->portal = LoadTexture("sprites/portal.png");
}

void unloadsprites(map_objects* obj){
    UnloadTexture(obj->pellet);
    UnloadTexture(obj->scallion);
    UnloadTexture(obj->power_pellet);
    UnloadTexture(obj->portal);
}

static void draw_stationary(char* map, map_objects* obj){
    for(int i = 0; i < MAX_ROWS; i++){
        for(int j = 0; j < MAX_COLUMNS; j++){
            switch (*( map + (j) + MAX_COLUMNS * (i)))
            {
            case '.':
                DrawTexture(obj->pellet, MAX_COLUMNS * j, MAX_COLUMNS * i, GOLD);
                break;
            case '#':
                DrawRectangle(MAX_COLUMNS*j, MAX_COLUMNS* i, MAX_COLUMNS, MAX_COLUMNS, BLUE);
                break;
            case 'o':
                DrawTexture(obj->power_pellet, MAX_COLUMNS*j, MAX_COLUMNS * i, WHITE);
                break;
            case 'T':
                DrawRectangle(MAX_COLUMNS*j, MAX_COLUMNS* i, MAX_COLUMNS, MAX_COLUMNS, PINK);
                break;
            default:
                break;
            }
        }
    }
}

void draw_score(unsigned int score){
    char str_score[12];
    snprintf(str_score, sizeof(str_score), "%d", score % 100000);
    DrawText(str_score, 800, 800, 24, WHITE);
}

static void draw_caption(map_objects obj, Font vocaloid, pacman* pacmiku){
    for(int i = 0; i < pacmiku->lives; i++){
        DrawTexture(obj.scallion, MAX_ROWS + i*MAX_COLUMNS, 800, WHITE);
    }
    DrawTextEx(vocaloid, "level 1", (Vector2) {1000, 810}, MAX_ROWS, 2, WHITE);
    DrawTextEx(vocaloid, "pellet", (Vector2) {1200, 810}, MAX_ROWS, 2, WHITE);
    DrawTexture(obj.pellet, 1280, 800, WHITE);
    DrawTextEx(vocaloid, "power",(Vector2) {1320, 810}, MAX_ROWS, 2, WHITE);
    DrawTexture(obj.power_pellet, 1380, 800, WHITE);
    DrawTextEx(vocaloid, "portal",(Vector2) {1420, 810}, MAX_ROWS, 2, WHITE);
    DrawTexture(obj.portal, 1500, 800, WHITE);
}

static int find_ini_pos(char* map, pacman* p, ghost* g){
    int num = 0;
    int num1 = 0;
    for(int i = 0; i < MAX_ROWS; i++){
        for(int j = 0; j < MAX_COLUMNS; j++){
            if(*( map + (j) + MAX_COLUMNS * (i)) == 'P'){
                p->position = p->ini_pos = (Vector2) {(float)j,(float)i};
                num1++;
            }
            if(*( map + (j) + MAX_COLUMNS * (i)) == 'F'){
                g[num].position = g[num].ini_pos = (Vector2) {(float)j,(float)i};
                num++;
            }
        }
    }
    if(num == 0 || num1 == 0) {error_print(EFILEFORM); return EFILEFORM;}
    return 0;
}

static unsigned short count_pellets(char* map, unsigned short* total_pellets){
    for (int i = 0; i < MAX_ROWS; i++)
    {
        for (int j = 0; j < MAX_COLUMNS; j++)
        {
            if(*( map + (j) + MAX_COLUMNS * (i)) == '.') (*total_pellets)++;
        }
        
    }
    if(*total_pellets == 0){
        return EFILEFORM;
    }
    return 0;
}

void close_game(pacman* p, map_objects* obj, ghost* g){
    unload_ghost_sprites(g);
    unload_miku(p);
    unloadsprites(obj);
    CloseWindow();
    exit(1);
}

<<<<<<< Updated upstream
void game_while(char* map, resources* res, pacman* pacmiku, ghost* ghost_entity, map_objects* obj){
    int num = 0;
    while (num == 0)
    {
        num = game(map, res, pacmiku, ghost_entity, obj);
=======
void game_while(char* map, resources* res, pacman* pacmiku, ghost* ghost_entity, map_objects* obj, SAVE* data, RECORD* user, char* map_path){
    int num = 0;
    while (num == 0)
    {
        num = game(map, res, pacmiku, ghost_entity, obj, data, user, map_path);
>>>>>>> Stashed changes
        unload_map(&map);
        load_map(map_path,&map);
    }
    if(num == EFILEFORM){
        //to do
    }
}

static int menu_pause(char* map, resources* res, pacman* pacmiku, ghost* ghost_entity, map_objects* obj, unsigned int score){
    Rectangle menu_button[5];
    unsigned char selected = 5;

        for(int i = 0; i < 5; i++){
            menu_button[i].height = 80;
            menu_button[i].width = 480;
            menu_button[i].x = (WINDOW_WIDTH - menu_button[i].width)/2;
            menu_button[i].y = (float) ((int) (WINDOW_HEIGHT - menu_button[i].height)/5 * i);
        }
        
    while(!WindowShouldClose()){
        if(CheckCollisionPointRec(GetMousePosition(), menu_button[0])){
            selected = 0;
            if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
<<<<<<< Updated upstream
=======
                if(user != NULL){
                    user->current_score = 0;
                    user->life_count = 3;
                }
                pacmiku->score = 0;
                pacmiku->lives = 3;
                pacmiku->is_dead = false;
>>>>>>> Stashed changes
                return 0;
            }
        }
        else if(CheckCollisionPointRec(GetMousePosition(), menu_button[1])){
            selected = 1;
            if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
<<<<<<< Updated upstream
                SAVE* save_data;
                load_save_game(save_file, &save_data);
                //to do
                return 1;
=======
                if(user == NULL){
                    return 0;
                }
                bool check_name = 0;
                name_exist(data->list->head,user->player_name, &check_name);
                if(check_name){
                    retrive_data(data, user->player_name, user);
                    pacmiku->score = user->current_score;
                    pacmiku->lives = user->life_count;
                    pacmiku->is_dead = false;
                    return 1;
                }
                else{
                    while(!WindowShouldClose() && GetKeyPressed() != KEY_TAB){
                        BeginDrawing();
                        DrawRectangle(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT, (Color){0,0,0,10});
                        DrawRectangleRounded((Rectangle){(float)(WINDOW_WIDTH - MeasureText("You didn't save yet dummie", 56))/2 - 100, 360, 800, 100}, 10, 10, BLUE);
                        DrawTextEx(res->vocaloid, "You didn't save yet dummie", (Vector2) {(float)(WINDOW_WIDTH - MeasureText("You didn't save yet dummie", 56))/2, 380}, 56, 2, HATSUNE_PINK);
                        EndDrawing();
                    }
                }
                return 4;
>>>>>>> Stashed changes
            }
        }
        else if(CheckCollisionPointRec(GetMousePosition(), menu_button[2])){
            selected = 2;
            if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
<<<<<<< Updated upstream
                /*
                RECORD game_data;
                game_data.life_count = pacmiku->lives;
                game_data.max_score = score;
                SAVE* save_data;
                update_save(save_file, save_data, game_data); 
                unload_save_game(save_file, &save_data);
                */
                //to do
=======
                if(user != NULL){
                    user->life_count = pacmiku->lives;
                    if(user->max_score < pacmiku->score) { user->max_score = pacmiku->score;}
                    user->current_score = pacmiku->score;
                    user->plays_count;
                    user->wins_count;
                    update_save(save_file, data, *user);
                }
>>>>>>> Stashed changes
            }
        }
        else if(CheckCollisionPointRec(GetMousePosition(), menu_button[3])){
            selected = 3;
            if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT) || GetKeyPressed() == KEY_Q){
                unload_map(&map);
                return 3;
            }
            //to do
        }
        else if(CheckCollisionPointRec(GetMousePosition(), menu_button[4])){
            selected = 4;
            if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
            //to do
                return 4;
            }
        }
        else {
            selected = 5;
        }
        draw_menu_pause(selected, menu_button, res, pacmiku, obj, score, map, ghost_entity);
    }
    close_game(pacmiku, obj, ghost_entity);
    return 0;
}

/*static int game_win(){
    return 0;
}*/

static void draw_menu_pause(unsigned char selected, Rectangle* menu_button, resources* res, pacman* pacmiku, map_objects* obj, unsigned int score, char* map, ghost* ghost_entity){
    BeginDrawing();
            ClearBackground(BLACK);
            draw_game(pacmiku, obj, res, map, score, ghost_entity, 0.0f);
            DrawRectangle(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT, (Color){0, 0, 0, 128});
            for(int i = 0; i < 5; i++){
                if(i == selected) continue;
                DrawTextureV(res->menu_button, (Vector2) {menu_button[i].x, menu_button[i].y}, WHITE);
            }
            DrawTextEx(res->vocaloid,"NEW GAME", (Vector2) {menu_button[0].x + 90, menu_button[0].y + 14}, 56, 2, HATSUNE_PINK);
            DrawTextEx(res->vocaloid,"LOAD GAME", (Vector2) {menu_button[1].x + 64, menu_button[1].y + 14}, 56, 2, HATSUNE_PINK);
            DrawTextEx(res->vocaloid,"SAVE GAME", (Vector2) {menu_button[2].x + 64, menu_button[2].y + 14}, 56, 2, HATSUNE_PINK);
            DrawTextEx(res->vocaloid,"EXIT GAME", (Vector2) {menu_button[3].x + 66, menu_button[3].y + 14}, 56, 2, HATSUNE_PINK);
            DrawTextEx(res->vocaloid,"RETURN", (Vector2) {menu_button[4].x + 120, menu_button[4].y + 14}, 56, 2, HATSUNE_PINK);
            if(selected <=4)
                DrawTextureV(res->menu_button, (Vector2) {menu_button[selected].x, menu_button[selected].y}, GOLD); //to do
    EndDrawing();
}

static void draw_game(pacman* pacmiku, map_objects* obj, resources* res, char* map, unsigned int score, ghost* ghost_entity, float power_time){
    ClearBackground(BLACK);
    draw_stationary(map, obj);
    draw_pacman(pacmiku);
    for (int i = 0; i < 4; i++)
     draw_ghost(&ghost_entity[i], power_time);   
    draw_score(score);
    draw_caption(*obj, res->vocaloid, pacmiku);
}

bool check_collision(Vector2 p1, Vector2 p2){
    if ( (int) p1.x == (int) p2.x && (int) p1.y == (int) p2.y)
        return true;
    return false;
}

void check_portal(Vector2* position, char* map) {
    int x = (int)(position->x + 0.5f);
    int y = (int)(position->y + 0.5f);

    if (x < 0 || x >= MAX_COLUMNS || y < 0 || y >= MAX_ROWS)
        return;
    if (map[y * MAX_COLUMNS + x] == 'T') {
        for (int r = 0; r < MAX_ROWS; r++) {
            for (int c = 0; c < MAX_COLUMNS; c++) {
                if (map[r * MAX_COLUMNS + c] == 'T' && (r != y || c != x) && (r == y || c == x)) {
                    if (r == y) {
                        if (c > x)
                            position->x = (float)c - 1.0f; 
                        else
                            position->x = (float)c + 1.0f; 
                        position->y = (float)r;
                    } 
                    else if (c == x) {
                        if (r > y)
                            position->y = (float)r - 1.0f; 
                        else 
                            position->y = (float)r + 1.0f; 
                        position->x = (float)c;
                    }
                    return;
                }
            }
        }
    }
}

static int check_next_map(char *map_path) {
    char temp_path[256];
    strncpy(temp_path, map_path, sizeof(temp_path) - 1);
    temp_path[sizeof(temp_path) - 1] = '\0';
    char *dot = strrchr(temp_path, '.');
    if (dot != NULL) {
        *dot = '\0';
    }
    int len = (int) strlen(temp_path);
    int num_start = len - 1;
    while (num_start >= 0 && isdigit(temp_path[num_start])) {
        num_start--;
    }
    num_start++;
    if (num_start >= len) {
        return 0;
    }
    int current_num = atoi(&temp_path[num_start]);
    int next_num = current_num + 1;
    temp_path[num_start] = '\0';
    char new_path[256];
    snprintf(new_path, sizeof(new_path), "%s%d.txt", temp_path, next_num);
    if (FileExists(new_path)) {
        strncpy(map_path, new_path, 256);
        return 1;
    }
    return 0;
}