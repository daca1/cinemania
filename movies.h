
#ifndef MOVIES_H
#define MOVIES_H
// Constantes
#define MAX_MOVIES 2000
#define MAX_STR 100
#define MAX_DESC 500
#define MAX_LINE 2048
// Estruturas
typedef struct {
    int codigo;
    char titulo[MAX_STR];
    char generos[MAX_STR];
    char descricao[MAX_DESC];
    char diretor[MAX_STR];
    char atores[MAX_STR];
    int ano;
    int duracao;
    float avaliacao;
    int favorito;
    float receita;
} Filme;

typedef struct {
    Filme lista[MAX_MOVIES];
    int quantidade;
} ColecaoFilmes;

// Inicializa a coleção
void inicializarColecao(ColecaoFilmes *cf);

// Funcionalidades principais
void adicionarFilme(ColecaoFilmes *cf);
void listarFilmes(ColecaoFilmes *cf, int tipoOrdenacao);
void pesquisarFilmes(ColecaoFilmes *cf, int tipoPesquisa, char *texto);
void consultarPorCodigo(ColecaoFilmes *cf, int codigo);

// Funcionalidades
void atualizarFilme(ColecaoFilmes *cf);
void removerFilme(ColecaoFilmes *cf);
void limparFilmes(ColecaoFilmes *cf);
void importarFilmes(ColecaoFilmes *cf, char *nomeArquivo);
void exportarFilmes(ColecaoFilmes *cf, char *nomeArquivo);

// Funções Auxiliares
void lerTexto(char *buffer, int size);
int lerInteiro();
int lerInteiroIntervalo(int min, int max);
float lerFloat();
float lerFloatIntervalo(float min, float max);

#endif
