#include <iostream>
#include <limits>
#include <cstdlib>
#include <ctime>
using namespace std;

/*
    Juego del Gato (Tic Tac Toe)
    Hecho por mí :)
    Este programa permite jugar entre dos personas o contra la CPU.
*/

void inicializarTablero(char t[3][3]);
void mostrarTablero(const char t[3][3]);
bool posicionValida(const char t[3][3], int pos);
void aplicarJugada(char t[3][3], int pos, char ficha);
bool hayGanador(const char t[3][3], char ficha);
bool tableroLleno(const char t[3][3]);
int  pedirPosicionUsuario(const char t[3][3], char ficha);
int  obtenerJugadaCPU(const char t[3][3], char cpu, char humano);
int  menuPrincipal();
void jugarPartida(bool vsCPU);

// Inicializa el tablero vacío
void inicializarTablero(char t[3][3]){
    for(int i=0; i<3; i++)
        for(int j=0; j<3; j++)
            t[i][j] = ' ';
}

// Muestra el tablero actual
void mostrarTablero(const char t[3][3]){
    auto label = [&](int i, int j)->char{
        if(t[i][j] == ' ') {
            int num = i*3 + j + 1; // posiciones del 1 al 9
            return '0' + num;
        }
        return t[i][j];
    };
    cout << "\n";
    cout << " " << label(0,0) << " | " << label(0,1) << " | " << label(0,2) << "\n";
    cout << "---+---+---\n";
    cout << " " << label(1,0) << " | " << label(1,1) << " | " << label(1,2) << "\n";
    cout << "---+---+---\n";
    cout << " " << label(2,0) << " | " << label(2,1) << " | " << label(2,2) << "\n\n";
}

// Revisa si la posición elegida es válida
bool posicionValida(const char t[3][3], int pos){
    if(pos < 1 || pos > 9) return false;
    int r = (pos - 1) / 3;
    int c = (pos - 1) % 3;
    return t[r][c] == ' ';
}

// Aplica la jugada (pone X o O)
void aplicarJugada(char t[3][3], int pos, char ficha){
    int r = (pos - 1) / 3;
    int c = (pos - 1) % 3;
    t[r][c] = ficha;
}

// Comprueba si hay ganador
bool hayGanador(const char t[3][3], char ficha){
    for(int i=0; i<3; i++)
        if(t[i][0]==ficha && t[i][1]==ficha && t[i][2]==ficha) return true; // filas
    for(int j=0; j<3; j++)
        if(t[0][j]==ficha && t[1][j]==ficha && t[2][j]==ficha) return true; // columnas
    if(t[0][0]==ficha && t[1][1]==ficha && t[2][2]==ficha) return true;     // diagonal principal
    if(t[0][2]==ficha && t[1][1]==ficha && t[2][0]==ficha) return true;     // diagonal secundaria
    return false;
}

// Checa si el tablero ya está lleno
bool tableroLleno(const char t[3][3]){
    for(int i=0; i<3; i++)
        for(int j=0; j<3; j++)
            if(t[i][j]==' ') return false;
    return true;
}

// Pide al jugador que elija posición y valida entrada
int pedirPosicionUsuario(const char t[3][3], char ficha){
    while(true){
        cout << "Turno de [" << ficha << "]. Elige una posición (1-9): " << flush;
        int pos;
        cin >> pos;
        if(cin.fail()){
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Por favor ingresa un número válido.\n";
            continue;
        }
        if(!posicionValida(t, pos)){
            cout << "Esa posición no está disponible, elige otra.\n";
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return pos;
    }
}

// Aquí hago que la CPU piense un poquito antes de jugar
int obtenerJugadaCPU(const char t[3][3], char cpu, char humano){
    auto probar = [&](char quien)->int{
        for(int pos=1; pos<=9; ++pos){
            if(!posicionValida(t, pos)) continue;
            char copia[3][3];
            for(int i=0;i<3;i++)
                for(int j=0;j<3;j++)
                    copia[i][j] = t[i][j];
            int r=(pos-1)/3, c=(pos-1)%3;
            copia[r][c] = quien;
            if(hayGanador(copia, quien)) return pos;
        }
        return 0;
    };
    int p = probar(cpu); if(p) return p;        // si puede ganar, gana
    p = probar(humano); if(p) return p;         // si el humano puede ganar, lo bloquea
    if(posicionValida(t, 5)) return 5;          // si puede, toma el centro
    int esquinas[4] = {1,3,7,9};
    for(int i=0;i<4;i++) if(posicionValida(t, esquinas[i])) return esquinas[i];
    int laterales[4] = {2,4,6,8};
    for(int i=0;i<4;i++) if(posicionValida(t, laterales[i])) return laterales[i];
    for(int pos=1; pos<=9; ++pos) if(posicionValida(t, pos)) return pos;
    return 1;
}

// Menú principal con opciones
int menuPrincipal(){
    cout << "=====================================\n";
    cout << "            TIC TAC TOE (Gato)       \n";
    cout << "=====================================\n";
    cout << "1) Jugar 1 vs 1\n";
    cout << "2) Jugar vs CPU\n";
    cout << "3) Salir\n";
    cout << "Elige una opcion: " << flush;
    int op;
    if(!(cin >> op)){
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return 0;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return op;
}

// Esta función controla toda la partida
void jugarPartida(bool vsCPU){
    char t[3][3];
    inicializarTablero(t);
    char actual = 'X';
    char cpu = 'O';
    char humano = 'X';

    while(true){
        mostrarTablero(t);
        int posElegida = 0;

        if(vsCPU && actual == cpu){
            posElegida = obtenerJugadaCPU(t, cpu, humano);
            cout << "CPU [" << cpu << "] juega en " << posElegida << "\n";
        } else {
            posElegida = pedirPosicionUsuario(t, actual);
        }

        aplicarJugada(t, posElegida, actual);

        if(hayGanador(t, actual)){
            mostrarTablero(t);
            cout << "Gana [" << actual << "]!\n\n";
            break;
        }

        if(tableroLleno(t)){
            mostrarTablero(t);
            cout << "Empate :)\n\n";
            break;
        }

        actual = (actual == 'X') ? 'O' : 'X'; // cambia turno
    }
}

// Programa principal
int main(){
    srand((unsigned)time(nullptr));
    while(true){
        int op = menuPrincipal();
        if(op == 1)      jugarPartida(false);
        else if(op == 2) jugarPartida(true);
        else if(op == 3){ cout << "Gracias por jugar :)\n"; break; }
        else             cout << "Opcion inválida.\n";
    }
    return 0;
}
