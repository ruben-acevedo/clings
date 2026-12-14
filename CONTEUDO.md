# O que o curso ensina

O clings tem 53 exercícios em 8 módulos. Esta página lista, exercício por
exercício, o que é ensinado e o que você faz. A explicação de cada assunto
está na mini-lição no topo do próprio arquivo do exercício.

Ao terminar, você terá escrito do zero: um vetor dinâmico, uma lista ligada,
um construtor de strings, uma tabela hash, uma árvore binária de busca, um
alocador de memória, um programa com threads e um interpretador de uma mini
linguagem com variáveis.

## Módulo 1: Fundamentos (01 a 11)

O básico da linguagem: como um programa C é montado e como ele decide e repete.

| Nº | Exercício | O que ensina | O que você faz |
|---|---|---|---|
| 01 | `ola_mundo` | `main`, `#include`, `printf`, ponto e vírgula, como ler um erro do gcc | Conserta dois erros de compilação |
| 02 | `variaveis` | Tipos (`int`, `double`, `char`), declaração, `assert` | Declara uma variável que faltava |
| 03 | `divisao` | Divisão inteira e real, cast, resto (`%`) | Corrige três contas |
| 04 | `funcoes` | Definição de função, protótipo, ordem de declaração | Escreve protótipos e uma função |
| 05 | `if_else` | Comparações, `&&`, `\|\|`, `!`, a armadilha `=` contra `==` | Implementa uma função e conserta outra |
| 06 | `char_ascii` | `char` como número, tabela ASCII, contas com caracteres | Converte minúscula em maiúscula e caractere em dígito |
| 07 | `switch` | `switch`, `case`, `break`, `default`, queda entre casos | Conserta um `switch` sem `break` |
| 08 | `lacos` | `for`, `while`, `do-while`, erro de "um a menos" | Conserta um laço e escreve dois (dígitos, primos) |
| 09 | `overflow` | Limites dos tipos, `INT_MAX`, `long long`, comportamento indefinido, `unsigned` | Evita dois estouros de inteiro |
| 10 | `recursao` | Caso base, passo recursivo, estouro de pilha | Fatorial, Fibonacci e MDC recursivos |
| 11 | `escopo_static` | Variável local, global, `static`, sombra de nomes | Conserta um contador e uma variável escondida |

## Módulo 2: Ponteiros, arrays e strings (12 a 20)

O coração de C: endereços de memória e tudo o que se constrói com eles.

| Nº | Exercício | O que ensina | O que você faz |
|---|---|---|---|
| 12 | `ponteiros` | Endereço (`&`), acesso ao valor apontado (`*`), `NULL` | Aponta ponteiros e altera variáveis através deles |
| 13 | `troca` | Passagem por valor, ponteiros como parâmetros, parâmetros de saída | Escreve `troca` e uma função com dois resultados |
| 14 | `arrays` | Arrays, índices, acesso fora dos limites, AddressSanitizer | Conserta um acesso inválido e acha o maior elemento |
| 15 | `decaimento` | `sizeof`, array que vira ponteiro ao ser passado para função | Passa o tamanho do array como parâmetro |
| 16 | `aritmetica_ponteiros` | `p + 1`, `v[i]` igual a `*(v + i)`, diferença de ponteiros, `const` | Busca num intervalo e inverte um array com dois ponteiros |
| 17 | `strings` | String como array de `char` terminado em `'\0'`, `size_t` | Escreve seu próprio `strlen` |
| 18 | `copia_string` | Cópia de strings, espaço do terminador, estouro de buffer | Escreve a cópia e corrige o tamanho de um buffer |
| 19 | `string_h` | `strlen`, `strcmp`, `strcpy`, `strcat`, `strchr`, `strstr`; por que `==` não compara strings | Usa a biblioteca em três funções |
| 20 | `matrizes` | Arrays de duas dimensões, `#define` para constantes | Soma a diagonal e conserta a transposição |

## Módulo 3: Tipos compostos (21 a 25)

Como criar seus próprios tipos para modelar dados.

| Nº | Exercício | O que ensina | O que você faz |
|---|---|---|---|
| 21 | `structs` | `struct`, acesso com `.` e `->`, cópia por valor | Conserta o acesso por ponteiro e devolve uma struct |
| 22 | `typedef` | `typedef`, arrays de structs, cópia contra ponteiro | Busca num array de structs e altera um elemento |
| 23 | `enum` | `enum`, `switch` sobre enum, aviso de caso faltando | Completa um `switch` e converte enum em texto |
| 24 | `union` | `union`, união etiquetada, inicialização por nome de campo, comparação de `double` | Calcula a área de formas de tipos diferentes |
| 25 | `bits` | `&`, `\|`, `^`, `~`, `<<`, `>>`, flags, `<stdint.h>`, `<stdbool.h>` | Liga, desliga, testa e conta bits |

## Módulo 4: Memória dinâmica (26 a 32)

Memória que você pede e devolve: o que torna C poderoso e perigoso.

| Nº | Exercício | O que ensina | O que você faz |
|---|---|---|---|
| 26 | `malloc` | Pilha contra heap, `malloc`, `free`, vazamento de memória | Conserta um vazamento |
| 27 | `ponteiro_pendurado` | Devolver endereço de variável local, uso depois do `free` | Conserta os dois bugs |
| 28 | `strdup` | Strings no heap, quem é o dono da memória | Duplica e concatena strings em memória nova |
| 29 | `realloc` | `realloc`, capacidade contra tamanho, crescimento em dobro | Escreve um **vetor dinâmico** |
| 30 | `matriz_dinamica` | `int **`, `calloc`, ordem de liberação | Cria e libera uma matriz de tamanho variável |
| 31 | `lista_ligada` | Nós, struct que aponta para si mesma, percorrer e liberar | Escreve uma **lista ligada** |
| 32 | `ponteiro_para_ponteiro` | `**` para alterar o ponteiro de quem chamou, remoção sem casos especiais | Insere no fim e remove de qualquer posição da lista |

## Módulo 5: Funções avançadas e pré-processador (33 a 37)

Ferramentas para escrever código flexível e reutilizável.

| Nº | Exercício | O que ensina | O que você faz |
|---|---|---|---|
| 33 | `ponteiro_de_funcao` | Ponteiros de função, `typedef` de função, callbacks | Aplica e filtra com funções passadas como parâmetro |
| 34 | `qsort` | `qsort`, `void *`, comparadores, armadilha do `x - y` | Ordena inteiros e structs com dois critérios |
| 35 | `void_generico` | Código que serve para qualquer tipo, trabalho em bytes, `memcpy` | Escreve troca e busca genéricas |
| 36 | `macros` | `#define`, macros com parâmetros e seus perigos, `#ifdef` | Conserta duas macros e cria uma |
| 37 | `variadicas` | `...`, `va_list`, `va_start`, `va_arg`, `va_end` | Soma e média com número variável de argumentos |

## Módulo 6: Erros e arquivos (38 a 42)

Como um programa de verdade lida com o que dá errado e com o disco.

| Nº | Exercício | O que ensina | O que você faz |
|---|---|---|---|
| 38 | `codigos_de_erro` | Códigos de retorno, `errno`, `strtol` e seus casos de erro | Converte texto em número validando tudo |
| 39 | `goto_cleanup` | Liberar recursos em todos os caminhos de erro, `goto fim` | Conserta vazamentos nos caminhos de falha |
| 40 | `snprintf` | Formatação de strings, por que não usar `sprintf`, truncamento | Troca uma formatação insegura por uma segura |
| 41 | `arquivo_texto` | `FILE *`, `fopen`, `fprintf`, `fgets`, `fgetc`, `fscanf`, `stdin`/`stdout` | Grava e lê números num arquivo de texto |
| 42 | `arquivo_binario` | `fwrite`, `fread`, `fseek`, registros de tamanho fixo | Salva structs e altera um registro no meio do arquivo |

## Módulo 7: Organização de código (43 e 44)

Como dividir um programa grande em partes.

| Nº | Exercício | O que ensina | O que você faz |
|---|---|---|---|
| 43 | `modulos` | Vários arquivos, cabeçalho (`.h`) e implementação (`.c`), guarda de inclusão, `static` | Completa um módulo de pilha dividido em arquivos |
| 44 | `tipo_opaco` | Esconder os campos de uma struct, criar e destruir objetos, regras garantidas pelo módulo | Implementa um módulo de conta bancária |

## Módulo 8: Estruturas de dados e projeto final (45 a 53)

Exercícios maiores, em que você junta tudo para construir peças de programas reais.

| Nº | Exercício | O que ensina | O que você faz |
|---|---|---|---|
| 45 | `fila_circular` | Fila, buffer circular, índices com `%` | Escreve uma **fila circular** |
| 46 | `string_builder` | Texto que cresce, invariantes de uma struct, `vsnprintf`, `va_copy` | Escreve um **construtor de strings** com formato |
| 47 | `hashmap` | Função hash, baldes, colisões, cópia das chaves | Escreve uma **tabela hash** de texto para inteiro |
| 48 | `arvore_binaria` | Árvore binária de busca, recursão sobre árvores, percurso em ordem | Escreve inserção, busca, altura, percurso e liberação |
| 49 | `arena` | Alocador próprio, alinhamento de memória, liberar tudo de uma vez | Escreve um **alocador arena** |
| 50 | `threads` | `pthread_create`, `pthread_join`, condição de corrida, mutex | Soma um array em paralelo e protege um contador |
| 51 | `tokenizador` | Análise léxica, tokens, cursor com ponteiro para ponteiro, `strtod` | Transforma texto em tokens |
| 52 | `calculadora` | Gramática, precedência de operadores, parser descendente recursivo | Escreve uma **calculadora** de expressões |
| 53 | `interpretador` | Projeto livre: tabela de variáveis, atribuição, erros sem efeito colateral | Escreve um **interpretador** com variáveis, sem esqueleto pronto |

## O que fica de fora

O curso cobre a linguagem C e a biblioteca padrão. Não cobre: sistemas de
build (Makefile, CMake), depuradores (gdb), rede (sockets), chamadas de
sistema específicas de um sistema operacional e interfaces gráficas.
