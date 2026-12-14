// 19 - A biblioteca <string.h>
//
// Na prática usamos as funções prontas:
//   strlen(s)        tamanho (sem contar o '\0')
//   strcmp(a, b)     compara: devolve 0 se IGUAIS, <0 se a vem antes, >0 se depois
//   strcpy(d, o)     copia o para d (d precisa ter espaço!)
//   strcat(d, o)     acrescenta o ao fim de d (idem)
//   strchr(s, c)     ponteiro para a primeira ocorrência do caractere c, ou NULL
//   strstr(s, sub)   ponteiro para a primeira ocorrência de sub, ou NULL
//
// Armadilha: a == b entre strings compara ENDEREÇOS, não o conteúdo.
// Duas strings iguais em lugares diferentes da memória dão falso.
//
// TAREFA: 1) conserte eh_admin;
//         2) implemente formata_nome: grava "Sobrenome, Nome" em destino;
//         3) implemente termina_com: 1 se s termina com sufixo.
// DICA: eh_admin: strcmp(usuario, "admin") == 0
// DICA: formata_nome: strcpy do sobrenome, depois strcat de ", " e do nome.
// DICA: termina_com: se o sufixo é maior que s, não termina. Senão compare o sufixo com s + strlen(s) - strlen(sufixo).
#include <assert.h>
#include <string.h>

int eh_admin(const char *usuario) {
    return strcmp(usuario, "admin") == 0;
}

// destino tem espaço suficiente.
void formata_nome(char *destino, const char *nome, const char *sobrenome) {
    strcpy(destino, sobrenome);
    strcat(destino, ", ");
    strcat(destino, nome);
}

int termina_com(const char *s, const char *sufixo) {
    size_t n = strlen(s), m = strlen(sufixo);
    return m <= n && strcmp(s + n - m, sufixo) == 0;
}

int main(void) {
    char usuario[] = "admin"; // uma cópia, em outro endereço
    assert(eh_admin(usuario));
    assert(!eh_admin("root"));

    char buf[64];
    formata_nome(buf, "Ada", "Lovelace");
    assert(strcmp(buf, "Lovelace, Ada") == 0);

    assert(termina_com("foto.png", ".png"));
    assert(!termina_com("foto.png", ".jpg"));
    assert(!termina_com("a", ".png"));
    return 0;
}
