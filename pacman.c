#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <time.h>

#define ALTO 10
#define ANCHO 20
#define NUM_FANTASMAS 4

typedef struct {
    int x;
    int y;
    char simbolo;
    char casilla_debajo;
} Fantasma;

char mapa[ALTO][ANCHO + 1] = {
    "####################",
    "#........##........#",
    "#.##.###.##.###.##.#",
    "#..................#",
    "#.##.#.######.#.##.#",
    "#....#........#....#",
    "######.#.##.#.######",
    "#.................C#",
    "#.##.###.##.###.##.#",
    "####################"
};

int pacman_x = 17;
int pacman_y = 7;
int puntos = 0;
int juego_activo = 1;

Fantasma fantasmas[NUM_FANTASMAS] = {
    {9, 4, 'B', '.'},
    {10, 4, 'P', '.'},
    {9, 5, 'I', '.'},
    {10, 5, 'C', '.'}
};

struct termios terminal_original;

void activar_modo_juego() {
    struct termios new_termios;
    tcgetattr(STDIN_FILENO, &terminal_original);
    new_termios = terminal_original;
    new_termios.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &new_termios);
}

void restaurar_terminal() {
    tcsetattr(STDIN_FILENO, TCSANOW, &terminal_original);
}

void inicializar_fantasmas() {
    for (int i = 0; i < NUM_FANTASMAS; i++) {
        fantasmas[i].casilla_debajo = mapa[fantasmas[i].y][fantasmas[i].x];
        mapa[fantasmas[i].y][fantasmas[i].x] = fantasmas[i].simbolo; 
    }
}

void dibujar_mapa() {
    printf("\033[H\033[J");

    for (int i = 0; i < ALTO; i++) {
        printf("%s\n", mapa[i]);
    }
    printf("\nPuntos: %d\n", puntos);
    printf("Fantasmas: B (Blinky), P (Pinky), I (Inky), C (Clyde)\n");
    printf("Usa [WASD] o [FLECHAS] para moverte. Presiona [Q] para salir.\n");
    fflush(stdout);
}

void mover_fantasmas() {
    int dx[] = {0, 0, -1, 1};
    int dy[] = {-1, 1, 0, 0};

    for (int i = 0; i < NUM_FANTASMAS; i++) {
        int dir = rand() % 4;
        int nuevo_x = fantasmas[i].x + dx[dir];
        int nuevo_y = fantasmas[i].y + dy[dir];

        char destino = mapa[nuevo_y][nuevo_x];

        
        if (destino != '#' && destino != 'B' && destino != 'P' && destino != 'I' && destino != 'C') {
            mapa[fantasmas[i].y][fantasmas[i].x] = fantasmas[i].casilla_debajo;
            fantasmas[i].casilla_debajo = destino;

            fantasmas[i].x = nuevo_x;
            fantasmas[i].y = nuevo_y;
            mapa[fantasmas[i].y][fantasmas[i].x] = fantasmas[i].simbolo;
        }
    }
}

void mover_pacman(int dx, int dy) {
    int nuevo_x = pacman_x + dx;
    int nuevo_y = pacman_y + dy;

    if (mapa[nuevo_y][nuevo_x] != '#') {
        if (mapa[nuevo_y][nuevo_x] == '.') {
            puntos += 10;
        }
        mapa[pacman_y][pacman_x] = ' ';
        pacman_x = nuevo_x;
        pacman_y = nuevo_y;
        mapa[pacman_y][pacman_x] = 'O';
    }
}

void verificar_colision() {
    for (int i = 0; i < NUM_FANTASMAS; i++) {
        if (pacman_x == fantasmas[i].x && pacman_y == fantasmas[i].y) {
            juego_activo = 0;
            break;
        }
    }
}

int main() {
    srand(time(NULL));
    activar_modo_juego();
    
    mapa[pacman_y][pacman_x] = 'O';
    inicializar_fantasmas();

    char tecla = ' ';
    while (tecla != 'q' && tecla != 'Q' && juego_activo) {
        dibujar_mapa();

        tecla = getchar();

        if (tecla == '\033') {
            getchar();
            switch (getchar()) {
                case 'A': mover_pacman(0, -1); break;
                case 'B': mover_pacman(0, 1);  break;
                case 'C': mover_pacman(1, 0);  break;
                case 'D': mover_pacman(-1, 0); break;
            }
        } else {
            switch (tecla) {
                case 'w': case 'W': mover_pacman(0, -1); break;
                case 's': case 'S': mover_pacman(0, 1);  break;
                case 'a': case 'A': mover_pacman(-1, 0); break;
                case 'd': case 'D': mover_pacman(1, 0);  break;
            }
        }

        verificar_colision();
        if (!juego_activo) break;

        mover_fantasmas();
        verificar_colision();
    }

    restaurar_terminal();

    if (!juego_activo) {
        printf("\n💀 ¡GAME OVER! Te atrapó un fantasma.\n");
    }
    printf("Puntuación final: %d\n", puntos);

    return 0;
}
