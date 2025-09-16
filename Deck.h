#ifndef Deck_h
#define Deck_h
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

struct card{
    std::string nome;
    std::string grupo;
    int peso_bruto;
    int tamanho_motor;
    int potencia;
    float valor;
};

int  carregar_cartas_csv(const char* caminho, card buffer[], int cap);

#endif