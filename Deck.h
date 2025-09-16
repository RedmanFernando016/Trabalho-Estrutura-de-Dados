#ifndef Deck_h
#define Deck_h
#include "Card.h"
#include <string>


typedef int entrada;

class fila{

    public: 

        fila();
        ~fila();
        
        void clear();
        void getfront(card &d);
        void getrear(card &d);
        void append(const card &d);
        void serve(card &d);
        void embaralhar();
        void distribuir(const card baralho[], int n, fila &j1, fila &j2);

        bool full();
        bool empty();
        
        int size();

    private: 

        static const int maximo = 32;
        card entry[maximo];
        int count;
        int head;
        int tail;

};

int  carregar_cartas_csv(const char* caminho, card buffer[], int cap);

#endif