// 21 - Structs
//
// Uma struct agrupa várias variáveis ("campos") num tipo novo:
//   struct ponto { int x, y; };
//   struct ponto p = {1, 2};
//   p.x = 10;                  // acesso com ponto
// Structs são copiadas por valor: atribuir, passar para função ou devolver
// de função copia todos os campos.
// Com um PONTEIRO para struct, o acesso é com seta: ptr->x, que é um
// atalho para (*ptr).x.
//
// TAREFA: 1) conserte move (o acesso aos campos está errado);
//         2) implemente soma, que devolve um novo ponto com as coordenadas somadas.
// DICA: p é ponteiro: use p->x e p->y.
// DICA: soma: crie um struct ponto r, preencha r.x e r.y e dê return r;
#include <assert.h>

struct ponto {
    int x, y;
};

void move(struct ponto *p, int dx, int dy) {
    p->x += dx;
    p->y += dy;
}

struct ponto soma(struct ponto a, struct ponto b) {
    struct ponto r = {a.x + b.x, a.y + b.y};
    return r;
}

int main(void) {
    struct ponto p = {1, 1};
    move(&p, 2, 3);
    assert(p.x == 3 && p.y == 4);

    struct ponto copia = p; // cópia independente
    copia.x = 100;
    assert(p.x == 3);

    struct ponto s = soma(p, copia);
    assert(s.x == 103 && s.y == 8);
    return 0;
}
