#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ncurses.h>
#include <unistd.h>




typedef struct{
    int x, y;
} Position;


#define WIDTH 40
#define HEIGHT 25


int main(){
    initscr();              // ncurses starten
    noecho();               // gedrückte Tasten nicht anzeigen
    curs_set(0);            // Cursor unsichtbar machen
    nodelay(stdscr, TRUE);  // getch() blockiert nicht -> Snake läuft "von selbst"
    

    int direction = 1; // 1 = rechts, 0 = unten, -1 = links, 2 = oben
    

    Position apple;

    srand(time(NULL));
    apple.x = rand() % (WIDTH - 2) + 1;
    apple.y = rand() % (HEIGHT - 2) + 1;
    Position snake[100];

    int laenge = 3;

    snake[0].x = WIDTH / 2;
    snake[0].y = HEIGHT / 2;

    while(1){
        clear();
        for (int i = 0; i < HEIGHT; i++){
            for (int j = 0; j < WIDTH; j++){
                if (i == 0 || i == HEIGHT -1 || j == 0 || j == WIDTH -1){
                    printw("#");
                } else {
                    printw(" ");
                }
            }
            printw("\n");
        }

        mvprintw(apple.y, apple.x, "a");

        if (apple.y == snake[0].y && apple.x == snake[0].x){
            laenge++;
            apple.x = rand() % (WIDTH - 2) + 1;
            apple.y = rand() % (HEIGHT - 2) + 1;
        }
        if (snake[0].x == 0 || snake[0].y == HEIGHT -1 || snake[0].y == 0 || snake[0].x == WIDTH -1){
            endwin();
            return 0;
        }

        for (int i = laenge - 1; i > 0; i--) {
            snake[i] = snake[i - 1];
        }

        for (int i = 0; i<laenge; i++){
            mvprintw(snake[i].y, snake[i].x, "o");
        }

        refresh();

        
        switch (getch()) {
            case 'l':
                if (direction != -1){
                    direction = 1;
                }
                break;
            case 'h':
                if (direction != 1){
                    direction = -1;
                }
                break;
            case 'k':
                if (direction != 0){
                    direction = 2;
                }
                break;
            case 'j':
                if (direction != 2){
                    direction = 0;
                }
                break;
            case 'q':
                endwin();
                return 0;
        }
        switch (direction){
            case 1:
                snake[0].x++;
                break;
            case -1:
                snake[0].x--;
                break;
            case 0:
                snake[0].y++;
                break;
            case 2:
                snake[0].y--;
                break;
        }



        usleep(100000);


    }
    endwin();
    return 0;
}
