// 24 - union e "uniões etiquetadas"
//
// Numa struct, cada campo tem seu espaço. Numa UNION, todos os campos
// dividem o MESMO espaço: só um deles vale por vez. O tamanho da union é o
// do maior campo.
// Sozinha, a union não sabe qual campo está em uso. O padrão clássico é a
// "união etiquetada": uma struct com um enum (a etiqueta, dizendo qual
// variante é) mais a union com os dados de cada variante. É assim que se
// representa em C "um valor que pode ser de vários tipos".
//
// A inicialização {.tipo = CIRCULO, ...} nomeia os campos ("designated
// initializers"). E repare em perto(): números de ponto flutuante acumulam
// erros de arredondamento, então não se compara double com ==.
//
// TAREFA: implemente area:
//   círculo: PI * raio * raio;  retângulo: largura * altura;
//   triângulo: base * altura / 2.
// DICA: switch (f->tipo) e, em cada case, leia os campos da variante certa: f->u.circulo.raio, f->u.retangulo.largura...
#include <assert.h>

#define PI 3.14159265358979

typedef enum { CIRCULO, RETANGULO, TRIANGULO } Tipo;

typedef struct {
    Tipo tipo;
    union {
        struct { double raio; } circulo;
        struct { double largura, altura; } retangulo;
        struct { double base, altura; } triangulo;
    } u;
} Forma;

double area(const Forma *f) {
    switch (f->tipo) {
    case CIRCULO:
        return PI * f->u.circulo.raio * f->u.circulo.raio;
    case RETANGULO:
        return f->u.retangulo.largura * f->u.retangulo.altura;
    case TRIANGULO:
        return f->u.triangulo.base * f->u.triangulo.altura / 2;
    }
    return 0;
}

static int perto(double a, double b) {
    double d = a - b;
    return d < 1e-9 && d > -1e-9;
}

int main(void) {
    Forma c = {.tipo = CIRCULO, .u.circulo = {2.0}};
    Forma r = {.tipo = RETANGULO, .u.retangulo = {3.0, 4.0}};
    Forma t = {.tipo = TRIANGULO, .u.triangulo = {6.0, 5.0}};

    assert(sizeof(c.u) == 2 * sizeof(double)); // o tamanho da maior variante

    assert(perto(area(&c), PI * 4.0));
    assert(perto(area(&r), 12.0));
    assert(perto(area(&t), 15.0));
    return 0;
}
