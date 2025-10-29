#include <ncurses.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <time.h>

//-----------------------1.level
#define vsetky_strely 20  //kolko najviac striel 
#define cas_striel 6  //jak často strely
#define wins_vyhra 5  //koľko musím zastreliť, aby som vyhrala
//-----------------------level 2
#define max_strely 20
//-----------------------level3
#define maximum_strely 5
#define all_strely 1
#define interval_striel 6 //jak často strely

//definícia pri automatických striel a nepriateľov------level 1
typedef struct {
    int x, y;
} Enemy;

typedef struct {
    int x, y;
} Bullet1;
//definícia pri automatických striel a nepriateľov------level 2
typedef struct {
    int x, y;
    int direction; //0 pre right a 1 pre left 
} Enemy2;

typedef struct {
    int x, y;
    bool active;
} Bullet;
//definícia pri automatických striel a nepriateľov------level 3
typedef struct {
    int x, y;
    int direction; //0 pre right a 1 pre left 
} Enemy3;

typedef struct {
    int x, y;
    bool active;
} Bullet2;

typedef struct {
    int x, y;
} Bullet3;


void logo();
void chooselvl();
//deklarácie na lod, strely, enemy, zrážky -----------1. level
void level1();
void draw_spaceship(int x, int y);
void draw_bullet(int x, int y);
void draw_enemy(int x, int y);
void winner_obrazok1();
int you_lost(int x1, int y1, int width1, int height1, int x2, int y2, int width2, int height2);
//deklarácie na lod, enemy, zrážky -----------2. level
void level2();
void draw_spaceship2(int x, int y, bool shield);
void draw_enemy2(int x, int y);
int kolizie(int x1, int y1, int width1, int height1, int x2, int y2, int width2, int height2);
void winner_obrazok();
//deklarácie na lod, strely, enemy, zrážky -----------3. level
void level3();
void draw_spaceship3(int x, int y);
void draw_enemy3(int x, int y);
int kolizie3(int x1, int y1, int width1, int height1, int x2, int y2, int width2, int height2);
void draw_bullet3(int x, int y);
int you_lost3(int x1, int y1, int width1, int height1, int x2, int y2, int width2, int height2);
void winner_obrazok3();


//----------------------------------------main----------------------------------

int main() {
    initscr();
    

    start_color();
    init_color(COLOR_BLUE, 0, 0, 250);
    init_color(COLOR_YELLOW, 800, 900, 0);
    init_color(COLOR_GREEN, 0, 1000, 0);
    init_color(COLOR_RED, 1000, 0, 0);

    init_pair(1, COLOR_WHITE, COLOR_BLUE);
    init_pair(2, COLOR_GREEN, COLOR_BLUE);
    init_pair(3, COLOR_RED, COLOR_BLUE);
    init_pair(4, COLOR_YELLOW, COLOR_BLUE);
    init_pair(5, COLOR_YELLOW, COLOR_RED);
    init_pair(6, COLOR_WHITE, COLOR_RED);
    init_pair(7, COLOR_MAGENTA, COLOR_BLUE);
    bkgd(COLOR_PAIR(1));

    cbreak();
    keypad(stdscr, TRUE);
    noecho();
    timeout(5);
    curs_set(0);
    //---------------------samotná_hra--------------------
    logo();
    while(getch() != '\n');
    clear();
    while(1){
        chooselvl();
        int ch = getch();
        switch (ch){
            case '1':
                clear();
                level1();
                break;
            case '2':
                clear();
                level2();
                break;
            case '3':
                clear();
                level3();
                break;
        }

    }
    

    endwin();
}
//-----------------------------logo-----------------------------------------

void logo() {
    
    const char *text1 = " ________  ________  ________  _____ ______   ___  ________     \n"
                        "|\\   ____\\|\\   __  \\|\\   ____\\|\\   _ \\  _   \\|\\  \\|\\   ____\\    \n"
                        "\\ \\  \\___|\\ \\  \\|\\  \\ \\  \\___|\\ \\  \\\\\\__\\ \\  \\ \\  \\ \\  \\___|    \n"
                        " \\ \\  \\    \\ \\  \\\\  \\ \\_____  \\ \\  \\\\|__| \\  \\ \\  \\ \\  \\        \n"
                        "  \\ \\  \\____\\ \\  \\\\  \\|____|\\  \\ \\  \\    \\ \\  \\ \\  \\ \\  \\____   \n"
                        "   \\ \\_______\\ \\_______\\____\\_\\  \\ \\__\\    \\ \\__\\ \\__\\ \\_______\\ \n"
                        "    \\|_______|\\|_______|\\_________\\|__|     \\|__|\\|__|\\|_______| \n"
                        "                       \\|_________|                               "
                        "\n"
                         "\n"
                        "                 ________  ___       ________  ________  ___  ___     \n"
                        "                |\\   ____\\|\\  \\     |\\   __  \\|\\   ____\\|\\  \\|\\  \\    \n"
                        "                \\ \\  \\___|\\ \\  \\    \\ \\  \\|\\  \\ \\  \\___|\\ \\  \\\\\\  \\   \n"
                        "                 \\ \\  \\    \\ \\  \\    \\ \\   __  \\ \\_____  \\ \\   __  \\  \n"
                        "                  \\ \\  \\____\\ \\  \\____\\ \\  \\ \\  \\|____|\\  \\ \\  \\ \\  \\ \n"
                        "                   \\ \\_______\\ \\_______\\ \\__\\ \\__\\____\\_\\  \\ \\__\\ \\__\\\n"
                        "                    \\|_______|\\|_______|\\|__|\\|__|\\_________\\|__|\\|__|\n"
                        "                                                 \\|_________|           ";

    int length1 = strlen(text1);

    // Calculate the starting position to center the first animation
    int startRow1 = LINES/2 -12;
    int startCol1 = COLS/2- 35;

    for (int i = 0, row1 = startRow1, col1 = startCol1; i < length1; ++i) {
        attron(COLOR_PAIR(7));  
        //idem po znakoch a ukážem kurzor, ak nájdem \n pridám riadok
        if (i < length1) {
            move(row1, col1);
            printw("%c", text1[i]);
            refresh();
            if (text1[i] == '\n') {
                row1++;
                col1 = startCol1;
            } else {
                col1++;
            }
        }
         
        usleep(3000);
        
    }
    attroff(COLOR_PAIR(7)); 
    usleep(5000);
    attron(COLOR_PAIR(2) | A_BLINK);  
    mvprintw(startRow1+20, startCol1+30, "Press Enter to Play!");
    attroff(COLOR_PAIR(2) | A_BLINK);
    usleep(5000);
    
}

void chooselvl() {
    attron(COLOR_PAIR(7));
    box(stdscr, 0, 0);
    attron(COLOR_PAIR(7));
    attron(COLOR_PAIR(7));
    mvprintw(LINES/2 - 15, COLS/2 - 50, "+====================================+");
    mvprintw(LINES/2 - 14, COLS/2 - 50, "|    __    _____   ________      ___ |");
    mvprintw(LINES/2 - 13, COLS/2 - 50, "|   / /   / __/ | / / __/ /     <  / |");
    mvprintw(LINES/2 - 12, COLS/2 - 50, "|  / /__ / _/ | |/ / _// /__    / /  |");
    mvprintw(LINES/2 - 11, COLS/2 - 50, "| /____/___/  |___/___/____/   /_/   |");
    mvprintw(LINES/2 - 10, COLS/2 - 50, "|                                    |");
    mvprintw(LINES/2 - 9, COLS/2 - 50,  "+====================================+");

    mvprintw(LINES/2 - 5, COLS/2 - 50, "+====================================+");
    mvprintw(LINES/2 - 4, COLS/2 - 50, "|    __    _____   ________      ___ |");
    mvprintw(LINES/2 - 3, COLS/2 - 50, "|   / /   / __/ | / / __/ /     |_  ||");
    mvprintw(LINES/2 - 2, COLS/2 - 50, "|  / /__ / _/ | |/ / _// /__   / __/ |");
    mvprintw(LINES/2 - 1, COLS/2 - 50, "| /____/___/  |___/___/____/  /____/ |");
    mvprintw(LINES/2 - 0, COLS/2 - 50, "|                                    |");
    mvprintw(LINES/2 + 1, COLS/2 - 50, "+====================================+");

    mvprintw(LINES/2 + 5, COLS/2 - 50,   "+====================================+");
    mvprintw(LINES/2 + 6, COLS/2 - 50,   "|    __    _____   ________      ___ |");
    mvprintw(LINES/2 + 7, COLS/2 - 50,   "|   / /   / __/ | / / __/ /     |_  /|");
    mvprintw(LINES/2 + 8, COLS/2 - 50,   "|  / /__ / _/ | |/ / _// /__    /_ < |");
    mvprintw(LINES/2 + 9, COLS/2 - 50,   "| /____/___/  |___/___/____/  /____/ |");
    mvprintw(LINES/2 + 10, COLS/2 - 50,  "|                                    |");
    mvprintw(LINES/2 + 11, COLS/2 - 50,  "+====================================+");
    attroff(COLOR_PAIR(7));

    attron(COLOR_PAIR(2) | A_BLINK);
    mvprintw(LINES/2 - 12, COLS/2 + 5, "Press 1 to play LEVEL 1 !");
    mvprintw(LINES/2 - 2, COLS/2 + 5, "Press 2 to play LEVEL 2 !");
    mvprintw(LINES/2 + 8, COLS/2 + 5, "Press 3 to play LEVEL 3 !");
    attroff(COLOR_PAIR(2) | A_BLINK);


    getch();
}

//-----------------------------level 1---------------------------------------

void level1() {
    
      //--------------------------------------------------
        //ovládam lod dole (vľavo a vpravo) a strielam do nepriateľov
        
        //počítala som stred dole pre loď
    int x = (COLS - 10) / 2;
    int y = LINES - 8;

    int pocetenemies = 2;
    Enemy enemies[pocetenemies];

    for (int i = 0; i < pocetenemies; i++) {
        enemies[i].x = rand() % (COLS - 10) + 1;
        enemies[i].y = rand() % (LINES - 5) + 1;
    }

    Bullet1 bullets[vsetky_strely];
    bool aktivna_strela[vsetky_strely] = {false};
    int kills = 0;  //pocítadlo kills 

    int vstup;
    int strelba = 0;  //pocitadlo na automatickú strelbu

    while ((vstup = getch()) != 'q') {
        attron(COLOR_PAIR(1));
        mvprintw(2, 3, "SCORE: %d", kills);  //vypíšem skóre(strelenych nepriateľov)
            //pohyb lode
        int novapozicia = x;
        switch (vstup) {
            case KEY_RIGHT:
                novapozicia=x+1;
                break;
            case KEY_LEFT:
                novapozicia=x-1;
                break;   
        }

        if (novapozicia >= 1 && novapozicia + 9 <= COLS - 1) {
        //ak nová pozícia x zostáva v pred okrajmi okkna, aktualizujem pozíciu x
        x = novapozicia;
    }

     //--------------------------------------------------
        //kolízie lode a strelbami s protivníkmi

        //lod a enemies
        for (int i = 0; i < pocetenemies; i++) {
            attron(COLOR_PAIR(7));
            box(stdscr, 0, 0);
            attron(COLOR_PAIR(7));
            if (you_lost(x, y, 8, 6, enemies[i].x, enemies[i].y, 5, 4)) {
                endwin();
                clear();
                attron(COLOR_PAIR(3));
                mvprintw(LINES / 2 - 1, (COLS - strlen("Game Over")) / 2, "Game Over");
                mvprintw(LINES / 2, (COLS - strlen("You scored: ")) / 2, "You scored: %d", kills);
                mvprintw(LINES / 2 + 1, (COLS - strlen("Press Enter to retry !")) / 2, "Press Enter to retry !");
                attroff(COLOR_PAIR(3));
                    int ch;
                        do {
                                ch = getch();
                                } while (ch != '\n');//znova začne
                                clear();
                                level1();
            }
        }

        //strelby 
        if (strelba % cas_striel == 0) {
            for (int i = 0; i < vsetky_strely; i++) {
                if (!aktivna_strela[i]) {
                    bullets[i].x = x + 4;
                    bullets[i].y = y + 0;
                    aktivna_strela[i] = true;
                    break;
                }
            }
        }
        strelba++;
        
            //aktualizujem strely, kolízie
        for (int i = 0; i < vsetky_strely; i++) {
            if (aktivna_strela[i]) {
                bullets[i].y--;//smeruje hore

                if (bullets[i].y <= 0) {
                    aktivna_strela[i] = false;//ak prekročila obrazovku
                } else {
                    for (int j = 0; j < pocetenemies; j++) {
                            //ak strelím nepriateľa
                        if (you_lost(bullets[i].x, bullets[i].y, 1, 1, enemies[j].x, enemies[j].y, 10, 5)) {
                            aktivna_strela[i] = false;
                                //zase sa resetuje nepriateľ
                            enemies[j].x = rand() % (COLS - 10) + 1;
                            enemies[j].y = 1;
                            kills++; //pripočítam ku pocítadlu 
     
                            if (kills >= wins_vyhra) {
                                clear();
                                attron(COLOR_PAIR(2) | A_BLINK | A_BOLD);
                                winner_obrazok1();
                                attroff(COLOR_PAIR(2)| A_BLINK | A_BOLD);
                                 int ch;
                            do {
                                ch = getch();
                                } while (ch != '\n');  // Clear the input buffer
                                clear();
                                level2();
                            }
                        }
                    }
                }
            }
        }

        erase();

        //vykreslím loď
        attron(COLOR_PAIR(2));
        draw_spaceship(x, y);
        attroff(COLOR_PAIR(2));

         //vykreslím strely
        for (int i = 0; i < vsetky_strely; i++) {
            if (aktivna_strela[i]) {
                draw_bullet(bullets[i].x, bullets[i].y);
            }
        }
         attroff(COLOR_PAIR(4));
        //vykreslím enemies
        attron(COLOR_PAIR(3));
        for (int i = 0; i < pocetenemies; i++) {
            draw_enemy(enemies[i].x, enemies[i].y);
        }
        attroff(COLOR_PAIR(3));
        //random posun nepriateľov
        for (int i = 0; i < pocetenemies; i++) {
            enemies[i].y++;

            if (enemies[i].y >= LINES - 1) {
                enemies[i].x = rand() % (COLS - 10) + 1;
                enemies[i].y = 1;
            }
        }
        attroff(COLOR_PAIR(1));
        
        attron(COLOR_PAIR(5) | A_BLINK);
        box(stdscr, 0, 0);
        attroff(COLOR_PAIR(5) | A_BLINK);
        //Score
        attron(COLOR_PAIR(6) | A_BOLD);
        mvprintw(2, 3, "SCORE: %d", kills);
        attroff(COLOR_PAIR(6) | A_BOLD);
        
        refresh();
        usleep(50000);

       
        
    }
}

void draw_spaceship(int x, int y) {
    mvprintw(y, x, "   /^\\");
    mvprintw(y + 1, x, "  /   \\");
    mvprintw(y + 2, x, " |     |");
    mvprintw(y + 3, x, " |  _  |");
    mvprintw(y + 4, x, " </___\\>");
    mvprintw(y + 5, x, "   ^^^  ");
}

void draw_bullet(int x, int y) {
    attron(COLOR_PAIR(4));
    mvprintw(y, x, "*");
    attroff(COLOR_PAIR(4));
}

void draw_enemy(int x, int y) {
    mvprintw(y, x, " ___ ");
    mvprintw(y + 1, x, "|   |");
    mvprintw(y + 2, x, "|. .|");
    mvprintw(y + 3, x, "|___|");
}

int you_lost(int x1, int y1, int width1, int height1, int x2, int y2, int width2, int height2) {
    int left_lost = x1 < x2 + width2;
    int right_lost = x1 + width1 > x2;
    int top_lost = y1 < y2 + height2;

    return left_lost && right_lost && top_lost;
}

void winner_obrazok1() {
    mvprintw(LINES / 2 - 4, (COLS - strlen("  \\ \\      / /| |  | \\   | |  \\   | |___|   --\\ ")) / 2," \\ \\      / /| |  | \\   | |  \\   | |___| | _ \\");
    mvprintw(LINES / 2 - 3, (COLS - strlen("   \\ \\ _  / / | |  |  \\  | |   \\  | |  -| | |_) |")) / 2,"   \\ \\ _  / / | |  |  \\  | |   \\  | |__   | _) |");
    mvprintw(LINES / 2 - 2, (COLS - strlen ("    \\ V  V  /  | |  | |\\  | | |\\   | |___| | |_ < ")) / 2,"    \\ V  V /  | |  | |\\  | | |\\   | |___  |   < ");
    mvprintw(LINES / 2 - 1, (COLS - strlen ("     \\_\\/_/   |_|  |_| \\_| |_| \\__| |___| |_| \\_\\")) / 2,"     \\_\\/_/   |_|  |_| \\_| |_| \\__| |___| |_| \\_\\");

    mvprintw(LINES / 2 + 2, (COLS - strlen ("Press Enter to next level !")) / 2,"Press Enter to next level !");
//vypočítala som stred obrazovky
}

//----------------------------level 2-------------------------------
void level2() {
    timeout(5);
    //---------------------------------------------------
    int x = (COLS - 10) / 2;
    int y = LINES - 8;

        //enemies
    int kolkoenemies = 2;
    Enemy2 enemies[kolkoenemies];

    for (int i = 0; i < kolkoenemies; i++) {
        enemies[i].x = rand() % (COLS - 10) + 1;
        enemies[i].y = 1;
    }

    //---------------------------------------------------
        //SHIELD
    int pocetshields = 0; //kolkokrát použil shield
    int timewon = 25;    //kolko casu ma

    int input;
    bool shieldactive = false;
    time_t shield_time = 0;

    //---------------------------------------------------
        //strely
    Bullet bullets[max_strely];
    for (int i = 0; i < max_strely; i++) {
        bullets[i].active = false;
    }

    //---------------------------------------------------
        //input a výpisy
    time_t start_time = time(NULL);

    while ((input = getch()) != 'q') {
        attron(COLOR_PAIR(1));
        
        mvprintw(3, 3, "TIME: %d", timewon);
        mvprintw(4, 3, "SHIELD USES: %d", pocetshields);

        int novapozicia = x;
        switch (input) {
            case KEY_RIGHT:
                novapozicia = x + 1;
                break;
            case KEY_LEFT:
                novapozicia = x - 1;
                break;
            case ' ':
                if (!shieldactive && pocetshields < 5) {
                    shieldactive = true;
                    time(&shield_time);
                    pocetshields++;
                 }
                break;
        }

        if (novapozicia >= 1 && novapozicia + 9 <= COLS - 1) {
            x = novapozicia;
        }
    //---------------------------------------------------
        // Kontrola shield a strely
        for (int i = 0; i < max_strely; i++) {
            if (bullets[i].active && kolizie(x, y, 8, 6, bullets[i].x, bullets[i].y, 1, 1)) {
                if (!shieldactive) {
                    endwin();
                    clear();
                    attron(COLOR_PAIR(4));
                    mvprintw(LINES / 2 - 1, (COLS - strlen("Game Over")) / 2, "Game Over");
                    mvprintw(LINES / 2 + 1, (COLS - strlen("Press Enter to retry !")) / 2, "Press Enter to retry !");
                    attroff(COLOR_PAIR(4));
                    int ch;
                        do {
                                ch = getch();
                                } while (ch != '\n');  // Clear the input buffer
                                clear();
                                level2();
                    
                } else {
                    bullets[i].active = false; //shield absorbuje strelu
                }
            }
        }
        clear();
        
        attron(COLOR_PAIR(2));
        draw_spaceship2(x, y, shieldactive);
        attroff(COLOR_PAIR(2));

    //---------------------------------------------------
        //vykreslím strely
        for (int i = 0; i < max_strely; i++) {
            attron(COLOR_PAIR(4));
            if (bullets[i].active) {
                mvprintw(bullets[i].y, bullets[i].x, "#");
            }
        }
        attroff(COLOR_PAIR(4));

        attron(COLOR_PAIR(3));
        for (int i = 0; i < kolkoenemies; i++) {
            draw_enemy2(enemies[i].x, enemies[i].y);
        }
        attroff(COLOR_PAIR(3));
        for (int i = 0; i < max_strely; i++) {
            if (bullets[i].active) {
                bullets[i].y++;
                if (bullets[i].y >= LINES - 1) {
                    bullets[i].active = false;
                }
            }
        
        }

        //vykreslím náhodné strely
        for (int i = 0; i < kolkoenemies; i++) {
            if (rand() % 5 == 0) {
                for (int j = 0; j < max_strely; j++) {
                    if (!bullets[j].active) {
                        bullets[j].active = true;
                        bullets[j].x = enemies[i].x + 2;
                        bullets[j].y = enemies[i].y + 4;
                        break;
                    }
                }
            }
        }


        //nepriatelia lietajú vlavo, vpavo
        for (int i = 0; i < kolkoenemies; i++) {
            if (enemies[i].direction == 0) {
                enemies[i].x++;
                if (enemies[i].x >= COLS - 4) {
                    enemies[i].direction = 1; //okraj->zmení smer naľavo
                }
            } else {
                enemies[i].x--;
                if (enemies[i].x <= 1) {
                    enemies[i].direction = 0; //okraj->zmení smer napravo
                }
            }
        }

        //---------------------------------------------------
            //vykreslím nápisy a rám
        attron(COLOR_PAIR(5) | A_BLINK);
        box(stdscr, 0, 0);
        attroff(COLOR_PAIR(5) | A_BLINK);

        attron(COLOR_PAIR(4) | A_BOLD);
       
        mvprintw(3, 3, "TIME: %d", timewon);
        mvprintw(4, 3, "SHIELD USES: %d", pocetshields);
        attroff(COLOR_PAIR(4) | A_BOLD);

        refresh();
        usleep(50000);

        //---------------------------------------------------
            // Resetuj štít po uplynutí 3 sekund
        if (shieldactive && difftime(time(NULL), shield_time) == 3) {
            shieldactive = false;
        }

            //odpočítavam čas
        time_t terajsi_cas = time(NULL);
        int uplynuty_cas = difftime(terajsi_cas, start_time);
        timewon = 25 - uplynuty_cas; //25 sekund minus uplynulý čas
        
            // Vyhodnocení vypršení času
        if (timewon == 0) {
            clear();
            endwin();
            attron(COLOR_PAIR(7));
            box(stdscr, 0, 0);
            attron(COLOR_PAIR(7));
            attron(COLOR_PAIR(4) | A_BLINK);
            mvprintw(LINES / 2 - 7, (COLS - strlen ("You're a")) / 2,"You're a");
            winner_obrazok();
            attroff(COLOR_PAIR(4) | A_BLINK);
            attron(COLOR_PAIR(3));
            mvprintw(LINES / 2 + 2, (COLS - strlen ("Press enter to the next level !")) / 2,"Press enter to the next level !");
           // mvprintw(LINES / 2 + 4, (COLS - strlen ("Press q to quit a game !")) / 2,"Press q to quit a game !");
            attroff(COLOR_PAIR(3));
            int ch;
                        do {
                                ch = getch();
                                } while (ch != '\n');  // Clear the input buffer
                                clear();
                                level3();
           
        }
    }
    

    endwin();
}

void draw_spaceship2(int x, int y, bool shield) {
    mvprintw(y, x, "   /^\\");
    mvprintw(y + 1, x, "  /   \\");
    mvprintw(y + 2, x, " |     |");
    mvprintw(y + 3, x, " |  _  |");
     mvprintw(y + 4, x, " </___\\>");
    mvprintw(y + 5, x, "   ^^^  ");

    // Zobraz štít, pokud je aktivní
    if (shield) {
        attron(COLOR_PAIR(6) | A_BOLD);
        mvprintw(y - 1, x + 1, "=======");
        attroff(COLOR_PAIR(6) | A_BOLD);
    }

}

void draw_enemy2(int x, int y) {
    mvprintw(y, x, " ___ ");
    mvprintw(y + 1, x, "|   |");
    mvprintw(y + 2, x, "|. .|");
    mvprintw(y + 3, x, "|___|");
}

int kolizie(int x1, int y1, int width1, int height1, int x2, int y2, int width2, int height2) {
    int left_lost1 = x1 < x2 + width2;
    int right_lost2 = x1 + width1 > x2;
    int top_lost3 = y1 < y2 + height2;

    return left_lost1 && right_lost2 && top_lost3;
}

void winner_obrazok() {
    //mvprintw(LINES / 2 -7, (COLS - strlen ("You're an ultimate ")) / 2,"You're an ultimate ");
    mvprintw(LINES / 2 - 4, (COLS - strlen("  \\ \\      / /| |  | \\   | |  \\   | |___|   --\\ ")) / 2," \\ \\      / /| |  | \\   | |  \\   | |___| | _ \\");
    mvprintw(LINES / 2 - 3, (COLS - strlen("   \\ \\ _  / / | |  |  \\  | |   \\  | |  -| | |_) |")) / 2,"   \\ \\ _  / / | |  |  \\  | |   \\  | |__   | _) |");
    mvprintw(LINES / 2 - 2, (COLS - strlen ("    \\ V  V  /  | |  | |\\  | | |\\   | |___| | |_ < ")) / 2,"    \\ V  V /  | |  | |\\  | | |\\   | |___  |   < ");
    mvprintw(LINES / 2 - 1, (COLS - strlen ("     \\_\\/_/   |_|  |_| \\_| |_| \\__| |___| |_| \\_\\")) / 2,"     \\_\\/_/   |_|  |_| \\_| |_| \\__| |___| |_| \\_\\");
//vypočítala som stred obrazovky
}

//------------------------------level3----------------------------------


void level3() {

    //---------------------------------------------------
    int x = (COLS - 10) / 2;
    int y = LINES - 8;

        //enemies
    int kolkoenemies = 4;
    Enemy3 enemies[kolkoenemies];

    for (int i = 0; i < kolkoenemies; i++) {
        enemies[i].x = rand() % (COLS - 2) + 1;
        enemies[i].y = 1;
    }

    //---------------------------------------------------
    int timewon = 50;    //kolko casu ma
    int input;
    
    //---------------------------------------------------
        //strely
    Bullet2 bullets[maximum_strely];
    for (int i = 0; i < maximum_strely; i++) {
        bullets[i].active = false;
    }

    //---------------------------------------------------
        //input a výpisy
    time_t start_time = time(NULL);

    Bullet3 bullets1[all_strely];
    bool aktivna_strela[all_strely] = {false};
    int kills = 0;  //pocítadlo kills 

    int vstup;
    int strelba = 0;  //pocitadlo na automatickú strelbu

    while ((input = getch()) != 'q') {
        attron(COLOR_PAIR(1));
        mvprintw(3, 3, "TIME: %d", timewon);
       
        int novapozicia = x;
        switch (input) {
            case KEY_RIGHT:
                novapozicia = x + 1;
                break;
            case KEY_LEFT:
                novapozicia = x - 1;
                break;
        }

        if (novapozicia >= 1 && novapozicia + 9 <= COLS - 1) {
            x = novapozicia;
        }
        //strelby 
        if (strelba % interval_striel == 0) {
            for (int i = 0; i < all_strely; i++) {
                if (!aktivna_strela[i]) {
                    bullets1[i].x = x + 4;
                    bullets1[i].y = y + 0;
                    aktivna_strela[i] = true;
                    break;
                }
            }
        }
        strelba++;
        
            //aktualizujem strely, kolízie
        for (int i = 0; i < all_strely; i++) {
            if (aktivna_strela[i]) {
                bullets1[i].y--;

                if (bullets1[i].y <= 0) {
                    aktivna_strela[i] = false;
                } else {
                    for (int j = 0; j < kolkoenemies; j++) {
                            //ak strelím nepriateľa
                        if (you_lost3(bullets1[i].x, bullets1[i].y, 1, 1, enemies[j].x, enemies[j].y, 10, 5)) {
                            aktivna_strela[i] = false;
                             //pripočítam ku pocítadlu 
                            enemies[j].y = -10;
                            kills++;
                            
                            
                        }
                    }
                }
            }
        }

        erase();

         // vykreslím nepriateľov
        attron(COLOR_PAIR(3));
            bool anyActiveEnemies = false; 
        for (int i = 0; i < kolkoenemies; i++) {
            //či je aktivny nepriatel(y >= 0)
        if (enemies[i].y >= 0) {
        draw_enemy3(enemies[i].x, enemies[i].y);
        anyActiveEnemies = true; //ak je aktivny nejaky davam true
        
        }
        }
        attroff(COLOR_PAIR(3));
        


        //ak nie je ziaden aktivny --> vyhra
        if (!anyActiveEnemies) {
            clear();
            attron(COLOR_PAIR(2) | A_BLINK | A_BOLD);
            //mvprintw(LINES / 2 -7, (COLS - strlen ("You're an ultimate ")) / 2,"You're an ultimate ");
            winner_obrazok3();
            attroff(COLOR_PAIR(2) | A_BLINK | A_BOLD);
            int ch;
                    do {
                        ch = getch();
                    } while (ch != '\n');  // Clear the input buffer
                    endwin();
                    exit(0);
        }

    //---------------------------------------------------
        //kontrola kolizie so strelami
        for (int i = 0; i < maximum_strely; i++) {
            attron(COLOR_PAIR(7));
            box(stdscr, 0, 0);
            attron(COLOR_PAIR(7));
            if (bullets[i].active && kolizie3(x, y, 8, 6, bullets[i].x, bullets[i].y, 1, 1)) {
                    clear();
                    attron(COLOR_PAIR(4));
                    mvprintw(LINES / 2 - 1, (COLS - strlen("Game Over")) / 2, "Game Over");
                    mvprintw(LINES / 2 + 1, (COLS - strlen("Press Enter to retry !")) / 2, "Press Enter to retry !");
                    attroff(COLOR_PAIR(4));
                    int ch;
                        do {
                                ch = getch();
                                } while (ch != '\n');  // Clear the input buffer
                                clear();
                                level3();
                }
            }
        
        clear();
        
        attron(COLOR_PAIR(7));
        draw_spaceship3(x, y);
        attroff(COLOR_PAIR(7));

    //---------------------------------------------------
       
        for (int i = 0; i < all_strely; i++) {
            if (aktivna_strela[i]) {
                draw_bullet3(bullets1[i].x, bullets1[i].y);
            }
        }
       
        //vykreslím strely
        for (int i = 0; i < maximum_strely; i++) {
            attron(COLOR_PAIR(3));
            if (bullets[i].active && bullets[i].y >= 0 && bullets[i].y < LINES){
            mvprintw(bullets[i].y, bullets[i].x, "#");
            } 
                
            
        }
        attroff(COLOR_PAIR(3));

        attron(COLOR_PAIR(2));
        for (int i = 0; i < kolkoenemies; i++) {
            draw_enemy3(enemies[i].x, enemies[i].y);
        }
        attroff(COLOR_PAIR(2));
        for (int i = 0; i < maximum_strely; i++) {
            if (bullets[i].active) {
                bullets[i].y++;
                if (bullets[i].y >= LINES - 1) {
                    bullets[i].active = false;
                }
            }
        
        }

        //vykreslím náhodné strely
        for (int i = 0; i < kolkoenemies; i++) {
            if (rand() % 10 == 0 && enemies[i].y >=0) {
                for (int j = 0; j < maximum_strely; j++) {
                    if (!bullets[j].active) {
                        bullets[j].active = true;
                        bullets[j].x = enemies[i].x + 2;
                        bullets[j].y = enemies[i].y + 4;
                        break;
                    }
                }
            }
        }


        //nepriatelia lietajú vlavo, vpavo
        for (int i = 0; i < kolkoenemies; i++) {
            if (enemies[i].direction == 0) {
                enemies[i].x++;
                if (enemies[i].x >= COLS - 4) {
                    enemies[i].direction = 1; //okraj->zmení smer naľavo
                }
            } else {
                enemies[i].x--;
                if (enemies[i].x <= 1) {
                    enemies[i].direction = 0; //okraj->zmení smer napravo
                }
            }
        }

        //---------------------------------------------------
            //vykreslím nápisy a rám
        attron(COLOR_PAIR(5) | A_BLINK);
        box(stdscr, 0, 0);
        attroff(COLOR_PAIR(5) | A_BLINK);

        attron(COLOR_PAIR(4) | A_BOLD);
        mvprintw(7, 3, "KILLS: %d z 4", kills);  // vypíšem skóre (strelených nepriateľov)
        mvprintw(8, 3, "TIME: %d", timewon);
        attroff(COLOR_PAIR(4) | A_BOLD);

        refresh();
        usleep(50000);

        //---------------------------------------------------
    

            //odpočítavam čas
        time_t terajsi_cas = time(NULL);
        int uplynuty_cas = difftime(terajsi_cas, start_time);
        timewon = 30 - uplynuty_cas; //30 sekund minus uplynulý čas
        
            //ked vyprší čas
        if (timewon == 0) {
            attron(COLOR_PAIR(7));
            box(stdscr, 0, 0);
            attron(COLOR_PAIR(7));
            attron(COLOR_PAIR(4));
            mvprintw(LINES / 2 + 2, (COLS - strlen("Time's up! You're an ultimate winner!")) / 2,
                     "Time's up! You're an ultimate winner!");

                     int ch;
                        do {
                                ch = getch();
                                } while (ch != '\n');  // Clear the input buffer
                                endwin();
                                exit(0);
        }
    }
    attron(COLOR_PAIR(4));
}

void draw_spaceship3(int x, int y) {
    mvprintw(y, x, "   /^\\");
    mvprintw(y + 1, x, "  /   \\");
    mvprintw(y + 2, x, " |     |");
    mvprintw(y + 3, x, " |  _  |");
    mvprintw(y + 4, x, " </___\\>");
    mvprintw(y + 5, x, "   ^^^  ");

}

void draw_enemy3(int x, int y) {
    mvprintw(y, x, " ___ ");
    mvprintw(y + 1, x, "|   |");
    mvprintw(y + 2, x, "|. .|");
    mvprintw(y + 3, x, "|___|");
}

int kolizie3(int x1, int y1, int width1, int height1, int x2, int y2, int width2, int height2) {
    int left_lost2 = x1 < x2 + width2;
    int right_lost2 = x1 + width1 > x2;
    int top_lost2 = y1 < y2 + height2;
    int down_lost2 = y1 + height1 > y2;

    return left_lost2 && right_lost2 && top_lost2 && down_lost2;
}

int you_lost3(int x1, int y1, int width1, int height1, int x2, int y2, int width2, int height2) {
    int left_lost = x1 < x2 + width2;
    int right_lost = x1 + width1 > x2;
    int top_lost = y1 < y2 + height2;
    int down_lost = y1 + height1 > y2;
    

    return left_lost && right_lost && top_lost && down_lost;
}

void draw_bullet3(int x, int y) {
    attron(COLOR_PAIR(4));
    mvprintw(y, x, "*");
    attroff(COLOR_PAIR(4));
}

void winner_obrazok3() {
    mvprintw(LINES / 2 - 4, (COLS - strlen("  \\ \\      / /| |  | \\   | |  \\   | |___|   --\\ ")) / 2," \\ \\      / /| |  | \\   | |  \\   | |___| | _ \\");
    mvprintw(LINES / 2 - 3, (COLS - strlen("   \\ \\ _  / / | |  |  \\  | |   \\  | |  -| | |_) |")) / 2,"   \\ \\ _  / / | |  |  \\  | |   \\  | |__   | _) |");
    mvprintw(LINES / 2 - 2, (COLS - strlen ("    \\ V  V  /  | |  | |\\  | | |\\   | |___| | |_ < ")) / 2,"    \\ V  V /  | |  | |\\  | | |\\   | |___  |   < ");
    mvprintw(LINES / 2 - 1, (COLS - strlen ("     \\_\\/_/   |_|  |_| \\_| |_| \\__| |___| |_| \\_\\")) / 2,"     \\_\\/_/   |_|  |_| \\_| |_| \\__| |___| |_| \\_\\");
//vypočítala som stred obrazovky
}

//-------------------------------------------------------------------------------------------------------------------------