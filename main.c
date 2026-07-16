
#include <stdio.h>
#include <stdlib.h>
#include "movies.h"

void Logo(){
    printf("\n");
    printf(" ╔════════════════════════════════════╗\n");
    printf(" ║              CineMania             ║\n");
    printf(" ╚════════════════════════════════════╝\n");
}
// Limpa a tela (Windows)
void apagarTela(){ system("cls"); }
// Aguarda ENTER
void pausa(){ printf("\n >>> Pressione ENTER para continuar..."); getchar(); }

int main(){
    ColecaoFilmes contentor; inicializarColecao(&contentor);
    int opcao = -1;
    while(opcao != 0){
        apagarTela(); Logo();
        printf("\n╔════════════════════════════════════╗\n");
        printf("  ║ OPÇÕES DISPONÍVEIS                 ║\n");
        printf("  ╠════════════════════════════════════╣\n");
        printf("  ║ [1] Visualizar Acervo              ║\n");
        printf("  ║ [2] Localizar Títulos              ║\n");
        printf("  ║ [3] Ver Informações Completas      ║\n");
        printf("  ║ [4] Incluir Novo Título            ║\n");
        printf("  ╠════════════════════════════════════╣\n");
        printf("  ║ [5] Modificar Dados                ║\n");
        printf("  ║ [6] Remover Título                 ║\n");
        printf("  ║ [7] Restaurar Base de Dados        ║\n");
        printf("  ║ [8] Carregar Arquivo (CSV)         ║\n");
        printf("  ║ [9] Salvar em Arquivo (CSV)        ║\n");
        printf("  ║ [0] Encerrar                       ║\n");
        printf("  ╚════════════════════════════════════╝\n");
        printf("\n Escolha uma opção: ");
        opcao = lerInteiroIntervalo(0,9);
        apagarTela(); Logo();
        switch(opcao){
            case 1: {
                printf("\n┌─ Ordenar Por ─────────────┐\n");
                printf("  │ [1] ID                    │\n");
                printf("  │ [2] Estrelas (Melhor)     │\n");
                printf("  │ [3] Título (A-Z)          │\n");
                printf("  └───────────────────────────┘\n");
                printf(" Escolha: ");
                int sub = lerInteiroIntervalo(1,3);
                listarFilmes(&contentor, sub);
                pausa(); break; }
            case 2: {
                char texto[MAX_STR];
                printf("\n┌─ Buscar Por ──────────────┐\n");
                printf("  │ [1] Nome do Título        │\n");
                printf("  │ [2] Categoria             │\n");
                printf("  │ [3] Produtor              │\n");
                printf("  │ [4] Elenco                │\n");
                printf("  └───────────────────────────┘\n");
                printf(" Escolha: ");
                int sub = lerInteiroIntervalo(1,4);
                printf(" Termo de busca: ");
                lerTexto(texto, MAX_STR);
                pesquisarFilmes(&contentor, sub, texto);
                pausa(); break; }
            case 3: {
                printf("\n [ID do Título]: ");
                consultarPorCodigo(&contentor, lerInteiro());
                pausa(); break; }
            case 4: adicionarFilme(&contentor); pausa(); break;
            case 5: atualizarFilme(&contentor); pausa(); break;
            case 6: removerFilme(&contentor); pausa(); break;
            case 7: limparFilmes(&contentor); pausa(); break;
            case 8: {
                char nome[128];
                printf("\n Nome do CSV para importar: ");
                lerTexto(nome,128);
                importarFilmes(&contentor, nome);
                pausa(); break; }
            case 9: {
                char nome[128];
                printf("\n Nome do CSV para exportar: ");
                lerTexto(nome,128);
                exportarFilmes(&contentor, nome);
                pausa(); break; }
            case 0: {
                char c;
                printf("\n Confirmar saída? (S/N): ");
                getchar();
                scanf("%c", &c);
                if(c=='S'||c=='s'){ printf("\n ✓ Sistema encerrado. Até logo!\n"); return 0; }
                break; }
        }
    }
    return 0;
}
