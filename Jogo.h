#ifndef Jogo_h
#define Jogo_h
#include "deck.h"
#include "Card.h"

bool esupertrunfo(const card &c);
bool grupoA(const card &c);

int compararatributo(const card &a, const card &b, int atributo);
int supertrunfo(const card &c1, const card &c2);
int rodada(fila &j1, fila &j2, int atributo);

void cartasvencedor(fila &vencedor, const card &c_oponente, const card &c_vencedor);
void loopdejogo(fila &j1, fila &j2);

#endif 