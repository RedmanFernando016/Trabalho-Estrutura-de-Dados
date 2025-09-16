#include <iostream>
#include <stdlib.h>
#include <string>
#include <fstream>
#include "Deck.h"
using namespace std;



int main(){

    int escolha;
    char descarte;

    do{
    cout << "\n\n ---- JOGO MASSA DMS ---- \n" << endl;
    cout << " [1] regras do jogo " << endl;
    cout << " [2] iniciar jogo " << endl;
    cout << " [3] Cartas do jogo " << endl;
    cout << " [4] Créditos " << endl;
    cout << " [5] sair " << endl;
    cin >> escolha;

    switch(escolha) {
        case 1: {
            cout << "\nRegras do jogo: \n" << endl;
            cout << "......." << endl;
            break;
            
        }

        case 2:{
            deck baralho, jogador1, jogador2;
            int lidas = carregar_cartas_csv("cards.csv", baralho);
                if (lidas <= 0) {
                    cout << "Erro: nenhuma carta carregada.\n";
                    break;
                }

            cout << "Iniciando jogo..." << endl;
            cout << "Aperte qualquer tecla para embaralhar e sortear as cartas..." << endl;
            cin >> descarte;
            embaralhar(baralho);
            
        }

    }
 } while (escolha !=5);
       

    


    return 0;
}