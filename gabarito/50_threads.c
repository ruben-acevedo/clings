// 50 - Threads
//
// Uma thread é uma linha de execução. Com várias, o programa faz coisas ao
// mesmo tempo, usando todos os núcleos do processador. Com <pthread.h>:
//   pthread_t t;
//   pthread_create(&t, NULL, funcao, argumento);   // começa a rodar funcao(argumento)
//   pthread_join(t, NULL);                         // espera ela terminar
// A função da thread tem sempre o formato  void *funcao(void *arg): o
// argumento chega como void *, e você converte para o tipo real.
//
// Todas as threads enxergam a MESMA memória. Se duas alteram a mesma
// variável ao mesmo tempo, dá "condição de corrida": contador++ são três
// passos (ler, somar, gravar), e duas threads intercaladas perdem
// incrementos. O resultado muda a cada execução, o pior tipo de bug.
// Duas saídas:
//   a) não compartilhar: cada thread trabalha só nos seus próprios dados
//      (parte 1: cada uma soma a sua fatia e guarda o resultado na sua Tarefa);
//   b) proteger o dado com um MUTEX: só uma thread por vez entre o lock e o unlock
//      (parte 2):  pthread_mutex_lock(&trava); ... pthread_mutex_unlock(&trava);
//
// TAREFA: 1) soma_fatia: soma v[inicio..fim) e guarda em t->soma;
//         2) soma_paralela: divide o array em nthreads fatias, cria uma
//            thread para cada, espera todas e soma os resultados;
//         3) incrementa: proteja o contador com o mutex.
// DICA: soma_fatia: Tarefa *t = arg; faça o for e grave t->soma; devolva NULL.
// DICA: soma_paralela: arrays pthread_t th[MAX_THREADS] e Tarefa ts[MAX_THREADS]. A fatia i vai de (long)i * n / nthreads até (long)(i + 1) * n / nthreads. Um for cria todas; OUTRO for dá join e acumula ts[i].soma.
// DICA: Não dê join dentro do mesmo for do create: as threads rodariam uma de cada vez.
#include <assert.h>
#include <pthread.h>
#include <stdlib.h>

enum { MAX_THREADS = 16 };

typedef struct {
    const int *v;
    int inicio, fim; // a fatia [inicio, fim)
    long soma;       // resultado desta thread
} Tarefa;

void *soma_fatia(void *arg) {
    Tarefa *t = arg;
    long soma = 0;
    for (int i = t->inicio; i < t->fim; i++)
        soma += t->v[i];
    t->soma = soma;
    return NULL;
}

// Soma os n elementos de v usando nthreads threads (1 <= nthreads <= MAX_THREADS).
long soma_paralela(const int *v, int n, int nthreads) {
    pthread_t th[MAX_THREADS];
    Tarefa ts[MAX_THREADS];
    for (int i = 0; i < nthreads; i++) {
        ts[i].v = v;
        ts[i].inicio = (int)((long)i * n / nthreads);
        ts[i].fim = (int)((long)(i + 1) * n / nthreads);
        ts[i].soma = 0;
        int rc = pthread_create(&th[i], NULL, soma_fatia, &ts[i]);
        assert(rc == 0);
    }
    long total = 0;
    for (int i = 0; i < nthreads; i++) {
        pthread_join(th[i], NULL);
        total += ts[i].soma;
    }
    return total;
}

static long contador = 0;
static pthread_mutex_t trava = PTHREAD_MUTEX_INITIALIZER;

void *incrementa(void *arg) {
    (void)arg;
    for (int i = 0; i < 100000; i++) {
        pthread_mutex_lock(&trava);
        contador++;
        pthread_mutex_unlock(&trava);
    }
    return NULL;
}

int main(void) {
    enum { N = 1000000 };
    int *v = malloc(N * sizeof *v);
    assert(v != NULL);
    for (int i = 0; i < N; i++)
        v[i] = i % 10;

    assert(soma_paralela(v, N, 1) == 4500000);
    assert(soma_paralela(v, N, 4) == 4500000);
    assert(soma_paralela(v, N, 7) == 4500000); // fatias de tamanhos diferentes
    free(v);

    pthread_t th[4];
    for (int i = 0; i < 4; i++)
        assert(pthread_create(&th[i], NULL, incrementa, NULL) == 0);
    for (int i = 0; i < 4; i++)
        pthread_join(th[i], NULL);
    assert(contador == 400000);
    return 0;
}
