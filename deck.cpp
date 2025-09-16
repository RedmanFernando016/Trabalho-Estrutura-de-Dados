#include "Deck.h"
#include "Card.h"
#include <string>
#include <stdlib.h>
#include <time.h>
#include <sstream>
#include <fstream>
#include <iostream>
using namespace std;


fila::fila(){
    count = 0; // inicia o contador com 0
    head = 1; // inicia a cabeça na posição 1
    tail = maximo - 1; // inicia a cauda na posição 31 (limite do arry)
};

fila::~fila(){
    clear(); // chama o clear para limpar a fila
}

int fila::size(){
    return count; // retorna o valor do contador
};

bool fila::empty() {
    return (count == 0); // se o contador for igual a 0, a fila ta vazia
};

bool fila::full(){
    return (count == maximo); // se o contador for igual a maximo, a fila ta cheia
};

void fila::append(const card &d){
    if (full()){ // se tiver cheio, não faz nada
        abort();
    } else {
        count++; // anda uma casa pra frente com o contador 
        tail = (tail + maximo) % 32; // faz a cauda andar uma casa pra frente, a operação serve pra quando a cauda chegar no limite, retornar pra casa 1 do array
        entry[tail] = d; // a cauda vai receber a nova carta adicionada
    }
};

void fila::serve(card &d){
    if (empty()){ // se estiver vazio, não faz nada
        abort();
    } else {
         count--; // retorna uma casa com o contador
         d = entry[head]; //vai fazer a head receber o novo "ultimo" elemento. "descartando" o antigo
         head = (head + maximo) % 32; // vai fazer a cabeça andar uma casa, a operação serve pra quando a cabeça chegar no limite, retornar pra casa 1 do array
    }
};

void fila::clear(){
    count = 0; // zera o contador
    head  = 0; // zera a cabeça
    tail  = maximo - 1; // zera a cauda
}

void fila::embaralhar(){
    if (count <= 1) return;

    srand((unsigned) time(nullptr)); // O srand vai gerar uma semente aleatoria, o unsigned é para o fornecimento de um valor positivvo. o time é para fornecer um segundo aleatório para a geração da semente aleatória

    // copia os as 32 cartas do deck para um array linear temporario
    card tmp[maximo]; // cria um array temporario para fazer os elementos ficarem lineares

    for (int i = 0; i < count; ++i) { // laço padrao
        tmp[i] = entry[(head + i) % maximo]; // copia elemento por elemento para o array temporario 
    }
    
    for (int i = count - 1; i >= 0; --i) { // laço padrao do fim pro começo
        int j = rand() % (i + 1); // vai atribuir pro "j" um numero (posiçao) aleatoria que esteja entre 0 e i, pegando o resto da divisao do rand pelo numero do indicie + 1.

        // vai fazer a troca entre dois elementos dentro do array  
        card aux = tmp[i]; // aux vai receber a carta do inidice i
        tmp[i] = tmp[j]; // a carta do indice i vai receber a carta do indice j (que está aleatorio)
        tmp[j] = aux; // a carta do indice j vai receber a carta que estava no auxiliar (antigo indice i)
    }

    for (int i = 0; i < count; ++i) { // o array original recebe os elementos emebaralhados do array temporario 
        entry[i] = tmp[i];
    }
    head = 0;
    tail = count - 1;
};

void distribuir(const card baralho[], int n, fila &j1, fila &j2){
    
    j1.clear(); // define as fias dos jogadores 1 e 2 com os parametros iniciais 
    j2.clear();

    for (int i = 0; i < n; ++i){
        if (i < n/2) { // enquanto o indice for menos que a metade do total de cartsas
            j1.append(baralho[i]); // o jogador 1 vai receber as cartas
        } else { 
            j2.append(baralho[i]); // depois, o jogador 2 vai começar a receber até o fim do array
        }
    }
};

int carregar_cartas_csv(const char* caminho, fila &dest) {
    std::ifstream file(caminho);
    if (!file.is_open()) {
        std::cerr << "Erro ao abrir o arquivo: " << caminho << "\n";
        return -1;
    }

    dest.clear();

    std::string linha, temp;

    if (!std::getline(file, linha)) {
        std::cerr << "Arquivo vazio ou sem cabeçalho.\n";
        return -1;
    }

    int lidas = 0;
    while (std::getline(file, linha)) {
        if (linha.empty()) continue;
        if (dest.full()) break;

        std::stringstream ss(linha);
        card c;
        std::getline(ss, c.nome,  ',');                 
        std::getline(ss, temp,   ','); c.peso_bruto    = std::stoi(temp); 
        std::getline(ss, temp,   ','); c.tamanho_motor = std::stoi(temp); 
        std::getline(ss, temp,   ','); c.potencia      = std::stoi(temp); 
        std::getline(ss, temp,   ','); c.valor         = std::stof (temp); 

        std::getline(ss, c.grupo); 
        if (!c.grupo.empty() && c.grupo.back() == '\r') c.grupo.pop_back();

        dest.append(c);
        ++lidas;
    }

    file.close();
    return lidas; 
}

