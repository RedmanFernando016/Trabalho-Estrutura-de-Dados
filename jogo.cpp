#include "Deck.h"
#include "Jogo.h"
#include <iostream>
using namespace std;

bool esupertrunfo(const card &c){ // vai verificar se a carta é super triunfo
    if (c.grupo == "1A"){
        return true;
    } else {
        return false;
    }
};

bool grupoA(const card &c){ // vai verificar se a carfta é do grupo A
    if (c.grupo == "A"){
        return true;
    } else {
        return false;
    }
};

int compararatributo(const card &a, const card &b, int atributo){
    switch (atributo){
        case 1: // determina quem vence na questao do peso bruto (menor vence)
            if (a.peso_bruto < b.peso_bruto) return +1; 
            if (a.peso_bruto > b.peso_bruto) return -1;
            return 0;

        case 2: // determina quem vence na questao do tamanho do mortor (maior vence)
            if (a.tamanho_motor > b.tamanho_motor) return +1;
            if (a.tamanho_motor < b.tamanho_motor) return -1;
            return 0;

        case 3: // determina quem vence na questao da potencia (maior vence)
            if (a.potencia > b.potencia) return +1;
            if (a.potencia < b.potencia) return -1;
            return 0;

        case 4: // determina quem vence na questao do valor (menor vence)
            if (a.valor < b.valor) return +1;
            if (a.valor > b.valor) return -1;
            return 0;
    }
};

void cartasvencedor(fila &vencedor, const card &c_oponente, const card &c_vencedor);{
    vencedor.append(c_vencedor); // o vencedor recebe a carta que ele jogou
    vencedor.append(c_oponente); // o vencedor recebe a carta do oponente
};

int supertrunfo(const card &c1, const card &c2){
    bool p1_st = esupertrunfo(c1);
    bool p2_st = esupertrunfo(c2);

    if (!p1_st && !p2_st) return 0; // vai acontecer quando nenhum dos dois for super trunf

    if (p1_st && !grupoA(c2)) return 1;
    if (p2_st && !grupoA(c1)) return 2;

    if (p1_st && grupoA(c2)) return 2; 
    if (p2_st && grupoA(c1)) return 1;
};

int rodada(fila &j1, fila &j2, int atributo, fila &mesa){
    int super_trunfo, comparar;
    card c1, c2;

    if( j1.empty() || j2.empty()) // verificação se alguma das filas ta sem cartas
        return 0;

    j1.serve(c1);
    j2.serve(c2);

    mesa.append(c1);
    mesa.append(c2);

    super_trunfo = supertrunfo(c1, c2);

    if (super_trunfo == 1){ 
        while (!mesa.empty()){
            card temp;
            mesa.serve(temp);
            j1.append(temp); 
            }
        return 1;
    }

    if (super_trunfo == 2){ 
        while (!mesa.empty()){
            card temp;
            mesa.serve(temp);
            j2.append(temp); 
            }
        return 2;
    }

    comparar = compararatributo(c1, c2, atributo);

    if (comparar > 0){ 
        while (!mesa.empty()){
            card temp;
            mesa.serve(temp);
            j1.append(temp);
        }
        return 1; 
    }

    if (comparar > 0){ 
        while (!mesa.empty()){
            card temp;
            mesa.serve(temp);
            j2.append(temp);
        }
        return 2;
    }
    return 0;

};

void loopdejogo(fila &j1, fila &j2) {
    int atributo;

    fila mesa;

    while (!j1.empty() && !j2.empty()) {
        cout << "\nEscolha o atributo:" << endl;
        cout << " 1) Peso bruto (menor vence)" << endl;
        cout << " 2) Tamanho do motor (maior vence)" << endl;
        cout << " 3) Potencia (maior vence)" << endl;
        cout << " 4) Valor (menor vence)" << endl;
        cin >> atributo;

        int resultado = 0;
        do {
            resultado = rodada(j1, j2, atributo, mesa);

            if (resultado == 0) {
                cout << "Empate! As cartas ficam na mesa, puxando a próxima...\n";
                if (j1.empty() || j2.empty()) {
                    break; 
                }
            }

        } while (resultado == 0);

        if (resultado == 1){
            cout << "P1 venceu a rodada! (P1:" << j1.size() << " | P2:" << j2.size() << ")\n";
        } else if (resultado == 2){
            cout << "P2 venceu a rodada! (P1:" << j1.size() << " | P2:" << j2.size() << ")\n";
        }
    }

    if (j1.empty() && j2.empty()){
        cout << "Empate geral!\n";
    } else if (j1.empty()){
        cout << "P2 venceu a partida!\n";
    } else {
        cout << "P1 venceu a partida!\n";
    }
}
