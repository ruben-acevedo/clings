// 39 - Limpeza em caso de erro (o goto que é do bem)
//
// Uma função que pega vários recursos (memória, arquivos...) precisa
// devolver TODOS, em TODOS os caminhos de saída, inclusive os de erro.
// Com um return em cada falha, é fácil esquecer algum free.
//
// O padrão usado em código C profissional (o kernel do Linux, por exemplo):
//   - inicialize todos os ponteiros com NULL;
//   - em cada falha, "goto fim;";
//   - no rótulo "fim:", libere tudo e devolva o resultado.
// Funciona porque free(NULL) é permitido e não faz nada. É o único uso de
// goto considerado boa prática: saltar para a frente, para a limpeza.
//
// aloca() abaixo é um malloc que podemos mandar falhar de propósito, para
// testar os caminhos de erro (na vida real quase ninguém os testa, e é
// neles que os bugs se escondem).
//
// TAREFA: processa vaza memória quando alguma alocação falha. Conserte.
// DICA: Declare int ret = -1; e char *a = NULL, *b = NULL, *c = NULL; no topo. Troque cada "return -1" por "goto fim".
// DICA: No sucesso, ret = 0. Depois, no rótulo fim: free(c); free(b); free(a); return ret;
#include <assert.h>
#include <stdlib.h>

static int falhar_na = 0; // qual chamada de aloca deve falhar (0 = nenhuma)
static int chamadas = 0;

void *aloca(size_t n) {
    if (++chamadas == falhar_na)
        return NULL;
    return malloc(n);
}

// Usa três buffers temporários. Devolve 0 se deu certo, -1 se faltou memória.
int processa(void) {
    int ret = -1;
    char *a = NULL, *b = NULL, *c = NULL;

    a = aloca(16);
    if (a == NULL)
        goto fim;
    b = aloca(32);
    if (b == NULL)
        goto fim;
    c = aloca(64);
    if (c == NULL)
        goto fim;

    a[0] = b[0] = c[0] = 'x'; // finge que trabalha
    ret = 0;

fim:
    free(c);
    free(b);
    free(a);
    return ret;
}

int main(void) {
    for (falhar_na = 0; falhar_na <= 3; falhar_na++) {
        chamadas = 0;
        int r = processa();
        assert(r == (falhar_na == 0 ? 0 : -1));
    }
    return 0;
}
