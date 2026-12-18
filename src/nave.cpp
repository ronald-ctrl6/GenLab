// =================================================================================
// VIDEOJUEGO DE NAVES DE CONSOLA
// =================================================================================
//
// Todo videojuego es un bucle que repite una serie de pasos muchas veces por segundo
// 1. Hay una etapa de preparación.
// 2. Bucle de juego.
// 3. Cierre.
//
// En juegos de consola: Una consola es una cuadrícula de celdas (x,y) con origen (0,0)
// arriba a la izquierda. La 'y' crece hacia abajo. printf escribe donde esté el cursor.
// De esta forma, para imprimir algo, primero se mueve el cursor, y luego se imprime el
// caracter
//
// ==================================================================================


#include <stdio.h> // Se usa este ya que es más fácil para imprimir caracteres ASCII. Para printf (imprimir con formato)
#include <windows.h>
#include <conio.h> // Para capturar las teclas
#include <stdlib.h> // Para la funcion rand
#include <list>
#include <time.h>

using namespace std;

// Estos valores son los numeros que usa el sistema para identificar las flechas del teclado.
#define ARRIBA 72
#define IZQUIERDA 75
#define DERECHA 77
#define ABAJO 80

void gotoxy(int x, int y)
{
    // Handle. Cada ventana se identifica con un heandle. En el fondo de Windows existe una tabla donde cada ventana tiene asignado este id.
    // Para poder usar esta funcion, hay que saber cual es el id de la ventana que quiero utilizar. En este caso es la ventana de consola.

    HANDLE hCon;
    hCon = GetStdHandle(STD_OUTPUT_HANDLE); // Recupera el ID de la ventana de la consola.

    // Coord. En la ventana necesito especificar cuales son las coordenadas que voy a usar para imprimir lo que quiero. Por ello, se crea
    // esta estructura de datos X,Y. que será ingresado en la siguiente funcion.

    COORD dwPos;
    dwPos.X = x;
    dwPos.Y = y;

    SetConsoleCursorPosition(hCon, dwPos);
}

void OcultarCursor()
{
    HANDLE hCon;
    hCon = GetStdHandle(STD_OUTPUT_HANDLE); // Recupera el ID de la ventana de la consola.

    CONSOLE_CURSOR_INFO cci;
    cci.dwSize = 2; // Estilo del cursor que quiero que se vea en pantalla
    cci.bVisible = FALSE;

    SetConsoleCursorInfo(hCon, &cci); // El cci se pasa como referencia
}

// Devuelve true si la tecla virtual 'vk' está presionada en este momento.
// 0x8000 es el bit que indica "presionada ahora" (el bit bajo significa
// "se presionó desde la última llamada", que no queremos).
inline bool presionada(int vk) {
    return (GetAsyncKeyState(vk) & 0x8000) != 0;
}


void pintarLimites(){
    for(int i = 2 ; i<78 ; i++){
        gotoxy(i,3);  printf("%c", 205);
        gotoxy(i,33); printf("%c", 205);
    }
    for(int i = 4 ; i<33 ; i++){
        gotoxy(2,i);  printf("%c", 186);
        gotoxy(77,i); printf("%c", 186);
    }
    gotoxy(2,3); printf("%c", 201);
    gotoxy(2,33); printf("%c", 200);
    gotoxy(77,3); printf("%c", 187);
    gotoxy(77,33); printf("%c", 188);
}


class NAVE
{
    int x, y; // Atributos privados
    int corazones;
    int vidas;

public:                   // interfaz (todo lo que vaya abajo de esto será accesible por fuera)
    
    NAVE(int _x, int _y, int _corazones, int _vidas): x(_x), y(_y), corazones(_corazones), vidas(_vidas){} // Constructor

    int X(){ return x; }
    int Y(){ return y; }
    int VID(){ return vidas; }

    void COR(){ if(corazones > 0) corazones--;}

    void pintar();
    void borrar();
    void mover();

    void pintarCorazones();
    void morir();
};

void NAVE::pintar()
{
    gotoxy(x, y);     printf("  %c", 30);
    gotoxy(x, y + 1); printf(" %c%c%c", 40, 207, 41);
    gotoxy(x, y + 2); printf("%c%c %c%c", 30, 190, 190, 30);
}

void NAVE::borrar()
{
    gotoxy(x, y);     printf("        ");
    gotoxy(x, y + 1); printf("        ");
    gotoxy(x, y + 2); printf("        ");
}

void NAVE::mover()
{
    int dx = 0, dy = 0;
    if (presionada(VK_LEFT))  dx--;
    if (presionada(VK_RIGHT)) dx++;
    if (presionada(VK_UP))    dy--;
    if (presionada(VK_DOWN))  dy++;
    if (dx == 0 && dy == 0) return; // Caso que no hubo movimiento

    int nx = x + dx;
    int ny = y + dy;

    // Límites: 3 <= x <= 71  y  4 <= y <= 30
    if (nx < 3 || nx > 71) nx = x;
    if (ny < 4 || ny > 30) ny = y;

    if (nx != x || ny != y) {
        borrar();
        x = nx;
        y = ny;
        pintar();
        pintarCorazones();
    }
}

void NAVE::pintarCorazones(){
    gotoxy(50,2); printf("VIDAS %d", vidas);
    gotoxy(64,2); printf("Salud");
    gotoxy(70,2); printf("     ");
    for(int i=0; i<corazones; i++){
        gotoxy(70+i,2); printf("%c",3);
    }
}

void NAVE::morir(){
    if (corazones <= 0){
        borrar();

        gotoxy(x,y);   printf(" ** ");
        gotoxy(x,y+1); printf("****");
        gotoxy(x,y+2); printf(" ** ");
        Sleep(200);
        borrar();

        gotoxy(x,y);   printf("* ** *");
        gotoxy(x,y+1); printf(" **** ");
        gotoxy(x,y+2); printf("* ** *");
        Sleep(200);
        borrar();

        vidas--;
        corazones = 3;
        pintarCorazones();
        pintar();
    }
}

class AST{
    int x,y;
public:
    AST(int _x, int _y): x(_x), y(_y){}

    int X() { return x; }
    int Y() { return y; }

    void pintar();
    void mover();
    void choque(class NAVE &N);
};

void AST::pintar(){
    gotoxy(x,y); printf("%c", 184);
}

void AST::mover(){
    gotoxy(x,y); printf(" ");
    y++;
    if(y>32){
        x=rand()%71 + 4;//número random entre 4 y 75
        y = 4;
    }
    pintar();
}

void AST::choque(class NAVE &N) {
    if(x >= N.X() && x < N.X()+6 && y >= N.Y() && y < N.Y()+3) // Este rango es el tamaño de la nave
    {
        N.COR();
        N.borrar();
        N.pintar();
        N.pintarCorazones(); // Para actualizar la UI de la vida

        x=rand()%71 + 4;//número random entre 4 y 75
        y = 4;
    }
}


class BALA{
    int x,y;

public:
    BALA(int _x, int _y): x(_x), y(_y){}

    int X() { return x; }
    int Y() { return y; }

    void mover();
    bool fuera();
};

void BALA::mover(){
    if (y >= 4){ gotoxy(x,y); printf(" "); } // Borra solo dentro del área
    y--;
    if (y >= 4){ gotoxy(x,y); printf("*"); } // Dibuja solo dentro del área
}

bool BALA::fuera(){
    return y < 4; // Cualquier cosa arriba de la fila 4 está fuera
}


int naves()
{
    srand((unsigned)time(NULL)); // semilla = hora actual, distinta cada vez para la aleatoriedad de asteroides

    OcultarCursor();
    pintarLimites();

    NAVE N(37,30,3,3); // Posicion x, Posicion y, cantidad corazones, cantidad de vidas
    N.pintar();
    N.pintarCorazones();

    list<AST*> A;
    list<AST*>::iterator itA;
    for(int i=0; i<5; i++)
    {
        A.push_back(new AST(rand()%75 + 3, rand()%5 + 4));
    }

    list<BALA*> B; // Se van a guardar los punteros de las balas en memoria
    list<BALA*>::iterator it;// Este es un iterador que sirve para recorrer la lista de punteros

    bool gameOver = false;
    int puntos = 0;
    int cooldown = 0;

    while (!gameOver)
    {

        gotoxy(4,2); printf("Puntos %d", puntos);
        // -----------------------------------------
        // CODIGO PARA CAPTURAR LA TECLA QUE DISPARA
        if (cooldown > 0) cooldown--;

        if (presionada(VK_SPACE) && cooldown == 0) {
            B.push_back(new BALA(N.X()+2, N.Y()-1));
            cooldown = 5;     // 5 frames x 30 ms = 150 ms entre disparos
        }
        // ------------------------------------------
        // CODIGO PARA CONTROLAR LAS BALAS
        // Este for es para recorrer toda lista, para saber saber donde hay un elemento tipo BALA en cada espacio de memoria. 
        // Si hay BALA, el elemento se mueve
        for(it = B.begin(); it != B.end(); ) // Desde el inicio de la lista BEGIN hasta END
        {
            (*it) -> mover(); // Se desreferencia el puntero para acceder a los métodos de la bala
            
            if((*it) -> fuera()){
                delete(*it); // Para eliminar el elemento de la lista cuando salga
                // Cuando se elemina un elemento de la lista, ese espacio queda en blanco, y si no se corrije, el iterador se pierde y no sabrá cual es el elemento que sigue
                it = B.erase(it); // Esto devuelve el siguiente en la lista
            } else {
                ++it; // solo avanza si no borra
            }
        }
        // -------------------------------------------
        // CPDIGO DE MOVIMIENTO Y CHOQUE DE ASTEROIDES
        for(itA = A.begin(); itA != A.end(); itA++)
        {
            (*itA) -> mover();
            (*itA) -> choque(N);
        }
        // -------------------------------------------
        // CODIGO DE CONTROL DE IMPACTO BALA-AST
        for(itA = A.begin(); itA != A.end();) // Este recorre los asteroides
        {
            bool impacto = false;

            for(it = B.begin(); it != B.end();) // Este recorre las balas
            {
                // Son dos condiciones, cuando la BALA y el AST coinciden en una celda, y cuando la BALA supera el AST en 1.
                if( (*itA)->X() == (*it)->X() && 
                    ( (*itA)->Y()+1 == (*it)->Y() || (*itA)->Y() == (*it)->Y() ) )
                {
                    // Para borrar la BALA que colisiona
                    gotoxy((*it)->X(), (*it)->Y()); printf(" ");
                    delete(*it);
                    it = B.erase(it);

                    impacto = true; 
                    break; // Como se genera el impacto, se detiene el recorrido de las balas en memoria
                    
                } else {
                    ++it; // Si no hay impacto, se va a la siguiente bala en memoria
                }
            }

            if (impacto) // Si impacto es TRUE
            {
                // Para los AST
                // En este caso, hay un número de asteriores. Si los destruimos, puede llegar el momento en que el juego se queda sin.
                // Por ello, hay que crear uno nuevo.
                A.push_back(new AST(rand() %74 + 3, 4)); // Reemplaza el asteroide eliminado
                gotoxy((*itA)->X(), (*itA)->Y()); printf(" ");
                delete(*itA);
                itA = A.erase(itA);

                // Cuando hay una colision, se suma 1 punto
                puntos+=1;
            } else {
                ++itA;
            }
        }

        if(N.VID()==0) gameOver = true;

        N.morir();
        N.mover();
        Sleep(30); // La ejecucion del programa se detiene después de 30ms para reducir las iteraciones que se hacen
    }

    // Liberar lo que quede en las listas
    for (it = B.begin(); it != B.end(); ++it)    delete *it;
    B.clear();
    for (itA = A.begin(); itA != A.end(); ++itA) delete *itA;
    A.clear();

    // Pantalla final
    gotoxy(30, 17); printf("*** GAME OVER ***");
    gotoxy(28, 19); printf("Puntos finales: %d", puntos);
    Sleep(500);                                           // evita saltarse el mensaje
    FlushConsoleInputBuffer(GetStdHandle(STD_INPUT_HANDLE)); // vacía teclas acumuladas
    gotoxy(26, 21); printf("Presiona una tecla para salir...");
    _getch();

    return 0;
}
