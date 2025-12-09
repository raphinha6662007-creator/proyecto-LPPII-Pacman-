#include <iostream>
#include <conio.h>  
#include <windows.h>
#include <stdlib.h>  
#include <time.h>    
#include <string>    

using namespace std;


bool gameOver = false;
bool juegoGanado = false;
bool salirPrograma = false; 

int x, y;                 
int fantasmaX, fantasmaY; 
int nivelActual = 1;    
int velocidad = 150;      
int velocidadFantasma = 3; 


int filas = 10;
int columnas = 20;
int colorMuro = 9;
int colorFantasma = 12;


int mapa[30][50];


string listaGanadores[100]; 
int totalGanadores = 0;     


void gotoxy(int x, int y) {
    HANDLE hCon = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD dwPos; dwPos.X = x; dwPos.Y = y;
    SetConsoleCursorPosition(hCon, dwPos);
}

void ocultarCursor() {
    HANDLE hCon = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cci; cci.dwSize = 2; cci.bVisible = FALSE;
    SetConsoleCursorInfo(hCon, &cci);
}

void color(int c) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), c);
}


void animacionYouLose() {
    system("cls");
    for(int k=0; k < 10; k++) { 
        if (k % 2 == 0) color(12); 
        else color(15);            
        
        if (k < 5) {
            gotoxy(35, 12); cout << "YOU LOSE!";
        } else {
            
            gotoxy(33, 11); cout << " Y O U   L O S E ! ";
            gotoxy(33, 12); cout << "-------------------";
        }
        Sleep(200);
    }
    color(7);
}


void animacionNivelSuperado() {
    system("cls");
    for(int k=0; k < 15; k++) { 
        if (k % 2 == 0) color(10); 
        else color(15);            
        
        gotoxy(35, 12); 
        cout << "NIVEL " << nivelActual; 
        
        Sleep(200);
    }
    color(7);
}


void animacionVictoria() {
    system("cls");
    color(14); 
    gotoxy(35, 12); cout << "YOU WIN!";
    Sleep(2000);
}



void agregarGanador() {
    system("cls");
    color(11);
    cout << "vamos si pudiste pasar la mazmorra con el fantasama." << endl;
    cout << "Ingresa tu nombre para que entres en el clud de la fama: ";
    string nombre;
    cin >> nombre; 
    
    listaGanadores[totalGanadores] = nombre;
    totalGanadores++;
}

void ordenarAlfabetico() {
    
    for(int i=0; i < totalGanadores-1; i++) {
        for(int j=0; j < totalGanadores-1; j++) {
            if(listaGanadores[j] > listaGanadores[j+1]) {
                string aux = listaGanadores[j];
                listaGanadores[j] = listaGanadores[j+1];
                listaGanadores[j+1] = aux;
            }
        }
    }
}

void ordenarPorLongitud() {
    
    for(int i=0; i < totalGanadores-1; i++) {
        for(int j=0; j < totalGanadores-1; j++) {
            if(listaGanadores[j].length() < listaGanadores[j+1].length()) {
                string aux = listaGanadores[j];
                listaGanadores[j] = listaGanadores[j+1];
                listaGanadores[j+1] = aux;
            }
        }
    }
}

void mostrarRanking() {
    system("cls");
    color(7);
    if(totalGanadores == 0) {
        cout << "nadie a entrado a el salon de la fama." << endl;
        system("pause");
        return;
    }

    cout << "1. Orden Alfabetico" << endl;
    cout << "2. Orden por Longitud " << endl;
    cout << "Opcion: ";
    char op = _getch();

    if(op == '1') ordenarAlfabetico();
    else if(op == '2') ordenarPorLongitud();

    cout << "\n--- LISTA DE CAMPEONES ---\n";
    for(int i=0; i<totalGanadores; i++) {
        cout << i+1 << ". " << listaGanadores[i] << endl;
    }
    system("pause");
}


void generarNivel(int n) {
    
    for(int i=0; i<30; i++) for(int j=0; j<50; j++) mapa[i][j]=0;
    
    
    velocidad = 150 - (n * 20); 
    if(velocidad < 20) velocidad = 20; 
    
    
    int cols[] = {12, 15, 10, 14, 6}; 
    colorFantasma = cols[rand()%5];  

    
    if (n == 1) {
        filas = 10; columnas = 20; colorMuro = 9; 
        
        for(int i=0; i<filas; i++) for(int j=0; j<columnas; j++) 
            if(i==0||i==filas-1||j==0||j==columnas-1) mapa[i][j]=1;
        
        mapa[5][10]=1; mapa[5][11]=1; 
        mapa[8][18]=2; 
        x=1; y=1; fantasmaX=15; fantasmaY=5;
    }
    else if (n == 2) {
        filas = 12; columnas = 25; colorMuro = 11; 
        for(int i=0; i<filas; i++) for(int j=0; j<columnas; j++) 
            if(i==0||i==filas-1||j==0||j==columnas-1||j==12) mapa[i][j]=1;
        mapa[6][12]=0; 
        mapa[10][23]=2; 
        x=1; y=1; fantasmaX=20; fantasmaY=10;
    }
    else if (n == 3) {
        filas = 15; columnas = 30; colorMuro = 13; 
        for(int i=0; i<filas; i++) for(int j=0; j<columnas; j++) 
            if(i==0||i==filas-1||j==0||j==columnas-1||(i%2==0 && j%2==0)) mapa[i][j]=1;
        mapa[13][28]=2; 
        x=1; y=1; fantasmaX=25; fantasmaY=13;
    }
    else if (n == 4) {
        filas = 18; columnas = 35; colorMuro = 14; 
        for(int i=0; i<filas; i++) for(int j=0; j<columnas; j++) 
            if(i==0||i==filas-1||j==0||j==columnas-1) mapa[i][j]=1;
        for(int i=2; i<filas-2; i+=2) for(int j=2; j<columnas-2; j++) mapa[i][j]=1;
        mapa[16][33]=2; 
        x=1; y=1; fantasmaX=30; fantasmaY=15;
    }
    else if (n == 5) {
        
        filas = 20; columnas = 40; colorMuro = 4; 
        
        
        for(int i=0; i<filas; i++) for(int j=0; j<columnas; j++) 
            if(i==0||i==filas-1||j==0||j==columnas-1) mapa[i][j]=1;
            
        
        for(int k=0; k<50; k++) {
            
            int rF = rand()%(filas-2)+1;
            int rC = rand()%(columnas-2)+1;
            mapa[rF][rC] = 1;
        }
        
        
        mapa[1][1] = 0; 
        mapa[filas-2][columnas-2]=2; 
        
        
        
        fantasmaX = columnas - 5; 
        fantasmaY = filas - 5;    
        
        
        mapa[fantasmaY][fantasmaX] = 0; 
        
        x=1; y=1; 
    }
}

void dibujarJuego() {
    gotoxy(0,0);
    for(int i=0; i<filas; i++) {
        for(int j=0; j<columnas; j++) {
            if(mapa[i][j]==1) { color(colorMuro); cout << (char)219; }
            else if(mapa[i][j]==2) { color(10); cout << "X"; }
            else cout << " ";
        }
        cout << endl;
    }
    
    color(7);
    cout << "Nivel: " << nivelActual << " | ";
    cout << "Fantasma: ";
    
    if(colorFantasma==12) cout << "Rojo";
    else if(colorFantasma==15) cout << "Blanco";
    else if(colorFantasma==10) cout << "Verde";
    else if(colorFantasma==14) cout << "Amarillo";
    else cout << "Naranja";
    cout << "      " << endl; 
}

void loopJuego() {
    gameOver = false;
    juegoGanado = false;
    nivelActual = 1; 
    
    generarNivel(nivelActual);
    system("cls");
    dibujarJuego();

    int cicloFantasma = 0;

    while(!gameOver && !juegoGanado) {
        
        gotoxy(x,y); cout << " ";
        gotoxy(fantasmaX, fantasmaY); cout << " ";

    
        if(_kbhit()) {
            char t = _getch();
            int nx=x, ny=y;
            if(t==72) ny--; else if(t==80) ny++;
            else if(t==75) nx--; else if(t==77) nx++;
            else if(t==27) gameOver=true; 

            
            if(mapa[ny][nx]==1) { 
                animacionYouLose();
                gameOver=true;
            } else if(mapa[ny][nx]==2) {
                if(nivelActual < 5) {
                    animacionNivelSuperado();
                    nivelActual++;
                    generarNivel(nivelActual);
                    system("cls");
                    dibujarJuego();
                } else {
                    
                    animacionVictoria();
                    agregarGanador();
                    juegoGanado=true;
                }
            } else {
                x=nx; y=ny;
            }
        }

        
        cicloFantasma++;
        if(cicloFantasma > velocidadFantasma) {
            int tx = fantasmaX, ty = fantasmaY;
            
            
            if(fantasmaX < x) tx++; else if(fantasmaX > x) tx--;
            
            if(mapa[ty][tx]!=1) fantasmaX=tx; 
            else {
                
                if(fantasmaY < y) ty++; else if(fantasmaY > y) ty--;
                if(mapa[ty][fantasmaX]!=1) fantasmaY=ty;
            }
            cicloFantasma=0;
        }

        
        gotoxy(x,y); color(14); cout << "C";
        gotoxy(fantasmaX, fantasmaY); color(colorFantasma); cout << "&";

        
        if(x==fantasmaX && y==fantasmaY) {
            animacionYouLose();
            gameOver=true;
        }

        Sleep(velocidad);
    }
}

int main() {
    srand(time(NULL));
    ocultarCursor();

    while(!salirPrograma) {
        system("cls");
        color(11);
        cout << "=== PACMAN LABERINTO ===" << endl;
        cout << "1. comenzar la aventura" << endl;
        cout << "2. Ver el salon de la fama" << endl;
        cout << "3. Salir" << endl;
        cout << "Opcion: ";
        
        char op = _getch();
        if(op == '1') loopJuego();
        else if(op == '2') mostrarRanking();
        else if(op == '3') salirPrograma = true;
    }

    return 0;
}
