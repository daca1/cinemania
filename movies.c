
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "movies.h"

// Assinaturas auxiliares
void lerTexto(char *buffer, int size);
int lerInteiro();
int lerInteiroIntervalo(int min, int max);
float lerFloat();
float lerFloatIntervalo(float min, float max);

// Procura texto dentro de texto (case-insensitive)
static int contem(const char *origem, const char *busca){
    char s1[MAX_DESC], s2[MAX_DESC];
    strncpy(s1, origem, MAX_DESC); s1[MAX_DESC-1]='\0';
    strncpy(s2, busca , MAX_DESC); s2[MAX_DESC-1]='\0';
    for(int i=0; s1[i]; ++i) s1[i]=(char)tolower((unsigned char)s1[i]);
    for(int i=0; s2[i]; ++i) s2[i]=(char)tolower((unsigned char)s2[i]);
    return strstr(s1, s2)!=NULL;
}

// Tabela (todos os detalhes EXCETO descrição)
static void imprimirCabecalho(){
    printf("\n%-5s %-30s %-14s %-14s %-20s %-4s %-8s %-6s %-6s %-8s\n",
           "ID","TITULO","GENEROS","DIRETOR","ATORES","ANO","DUR(min)","RATE","FAVOR","RECEITA");
}
static void imprimirLinha(Filme f){
    printf("%-5d %-30s %-14s %-14s %-20s %-4d %-8d %-6.1f %-6d %-8.2f\n",
           f.codigo,f.titulo,f.generos,f.diretor,f.atores,f.ano,f.duracao,f.avaliacao,f.favorito,f.receita);
}

void inicializarColecao(ColecaoFilmes *cf){ cf->quantidade = 0; }

// [4] Adicionar
void adicionarFilme(ColecaoFilmes *cf){
    if (cf->quantidade >= MAX_MOVIES){ printf("\n ❌ Erro: Capacidade máxima atingida (%d títulos).\n", MAX_MOVIES); return; }

    Filme *f = &cf->lista[cf->quantidade];
    int codigoMax = 0;
    for(int i=0;i<cf->quantidade;i++) if(cf->lista[i].codigo>codigoMax) codigoMax=cf->lista[i].codigo;
    f->codigo = codigoMax + 1;

    printf("\n ─── ADICIONAR TÍTULO ───\n");
    printf(" [ID Auto: %d]\n", f->codigo);
    printf(" Nome: "); lerTexto(f->titulo, MAX_STR);
    printf(" Gênero(s): "); lerTexto(f->generos, MAX_STR);
    printf(" Descrição: "); lerTexto(f->descricao, MAX_DESC);
    printf(" Produtor/Realizador: "); lerTexto(f->diretor, MAX_STR);
    printf(" Elenco: "); lerTexto(f->atores, MAX_STR);
    printf(" Ano (1890-2035): "); f->ano = lerInteiroIntervalo(1890,2035);
    printf(" Duração (min): "); f->duracao = lerInteiro();
    printf(" Estrelas (0-10): "); f->avaliacao = lerFloatIntervalo(0.0f,10.0f);
    printf(" Favoritos: "); f->favorito = lerInteiro();
    printf(" Receita em Mi (M$): "); f->receita = lerFloat();

    if (f->duracao<=0 || f->favorito<0 || f->receita<0.0f){
        printf("\n ✗ Valores inválidos.\n"); return;
    }
    cf->quantidade++;
    printf("\n ✓ Título adicionado com sucesso!\n");
}

// [3] Consultar
void consultarPorCodigo(ColecaoFilmes *cf, int codigo){
    for(int i=0;i<cf->quantidade;i++){
        if(cf->lista[i].codigo == codigo){
            Filme f = cf->lista[i];
            printf("\n ╔═════════════════════════════════════╗\n");
            printf(" ║ INFO DETALHADA                     ║\n");
            printf(" ╠═════════════════════════════════════╣\n");
            printf(" ║ ID: %d\n", f.codigo);
            printf(" ║ Nome: %s\n", f.titulo);
            printf(" ║ Gênero(s): %s\n", f.generos);
            printf(" ║ Descrição: %s\n", f.descricao);
            printf(" ║ Produtor/Realizador: %s\n", f.diretor);
            printf(" ║ Elenco: %s\n", f.atores);
            printf(" ║ Ano: %d\n", f.ano);
            printf(" ║ Duração: %d min\n", f.duracao);
            printf(" ║ Estrelas: %.1f / 10\n", f.avaliacao);
            printf(" ║ Favoritos: %d\n", f.favorito);
            printf(" ║ Receita: $%.2f M\n", f.receita);
            printf(" ╚═════════════════════════════════════╝\n");
            return;
        }
    }
    printf("\n ✗ Título não localizado.\n");
}

// [2] Pesquisar
void pesquisarFilmes(ColecaoFilmes *cf, int tipoPesquisa, char *texto){
    if(cf->quantidade==0){ printf("\n ⚠ Base de dados vazia!\n"); return; }
    imprimirCabecalho();
    int encontrado = 0;
    for(int i=0;i<cf->quantidade;i++){
        int ok=0;
        if (tipoPesquisa==1) ok = contem(cf->lista[i].titulo , texto);
        else if (tipoPesquisa==2) ok = contem(cf->lista[i].generos, texto);
        else if (tipoPesquisa==3) ok = contem(cf->lista[i].diretor, texto);
        else if (tipoPesquisa==4) ok = contem(cf->lista[i].atores , texto);
        if(ok){ imprimirLinha(cf->lista[i]); encontrado=1; }
    }
    if(!encontrado) printf(" \n ✗ Nenhum resultado para sua busca.\n");
}

// [1] Listar
void listarFilmes(ColecaoFilmes *cf, int tipoOrdenacao){
    if(cf->quantidade==0){ printf("\n ⚠ Base de dados vazia!\n"); return; }
    for(int i=0;i<cf->quantidade-1;i++){
        for(int j=0;j<cf->quantidade-i-1;j++){
            int trocar=0; Filme a=cf->lista[j]; Filme b=cf->lista[j+1];
            if (tipoOrdenacao==1 && a.codigo   > b.codigo  ) trocar=1; // ID ↑
            else if (tipoOrdenacao==2 && a.avaliacao < b.avaliacao) trocar=1; // RATE ↓
            else if (tipoOrdenacao==3 && strcmp(a.titulo,b.titulo)>0) trocar=1; // Título A–Z
            if(trocar){ Filme t=cf->lista[j]; cf->lista[j]=cf->lista[j+1]; cf->lista[j+1]=t; }
        }
    }
    imprimirCabecalho();
    for(int i=0;i<cf->quantidade;i++) imprimirLinha(cf->lista[i]);
}

// [5] Alterar
void atualizarFilme(ColecaoFilmes *cf){
    printf("\n ID do título a modificar: ");
    int codigo = lerInteiro();
    for(int i=0;i<cf->quantidade;i++){
        if(cf->lista[i].codigo == codigo){
            Filme *m = &cf->lista[i];
            printf("\n O que deseja alterar?\n");
            printf(" [1] Nome\n [2] Gêneros\n [3] Ano\n [4] Duração\n [5] Estrelas\n [6] Favoritos\n [7] Receita\n Opção: ");
            int op = lerInteiroIntervalo(1,7);
            if(op==1){ printf(" Novo nome: "); lerTexto(m->titulo, MAX_STR); }
            if(op==2){ printf(" Novos gêneros: "); lerTexto(m->generos, MAX_STR); }
            if(op==3){ printf(" Novo ano: "); m->ano = lerInteiroIntervalo(1890,2035); }
            if(op==4){ printf(" Nova duração: "); m->duracao = lerInteiro(); if(m->duracao<=0){ printf(" ✗ inválido.\n"); return; } }
            if(op==5){ printf(" Novo rating: "); m->avaliacao = lerFloatIntervalo(0.0f,10.0f); }
            if(op==6){ printf(" Novo favoritos: "); m->favorito = lerInteiro(); if(m->favorito<0){ printf(" ✗ inválido.\n"); return; } }
            if(op==7){ printf(" Nova receita: "); m->receita = lerFloat(); if(m->receita<0.0f){ printf(" ✗ inválido.\n"); return; } }
            printf("\n ✓ Título atualizado!\n");
            return;
        }
    }
    printf("\n ✗ Não encontrado.\n");
}

// [6] Remover
void removerFilme(ColecaoFilmes *cf){
    printf("\n ID do título a remover: ");
    int codigo = lerInteiro();
    for(int i=0;i<cf->quantidade;i++) if(cf->lista[i].codigo==codigo){
        for(int j=i;j<cf->quantidade-1;j++) cf->lista[j]=cf->lista[j+1];
        cf->quantidade--; printf("\n ✓ Título removido do acervo!\n"); return; }
    printf("\n ✗ Não encontrado.\n");
}

// [7] Limpar
void limparFilmes(ColecaoFilmes *cf){
    printf("\n ⚠ Você tem certeza? Isso apagará TUDO! (1-Sim, 0-Não): ");
    if(lerInteiroIntervalo(0,1)==1){ cf->quantidade=0; printf("\n ✓ Base de dados restaurada com sucesso!\n"); }
}

// [9] Exportar – pedir nome no main; aqui só não sobrescrever
void exportarFilmes(ColecaoFilmes *cf, char *nomeArquivo){
    FILE *chk=fopen(nomeArquivo,"r");
    if(chk){ fclose(chk); printf("\n ✗ Arquivo já existe. Exportação cancelada.\n"); return; }
    FILE *f=fopen(nomeArquivo,"w");
    if(!f){ printf("\n ✗ Erro ao salvar arquivo!\n"); return; }
    fprintf(f,"code;title;genres;description;director;actors;year;duration;rating;favorite;revenue\n");
    for(int i=0;i<cf->quantidade;i++){
        Filme x=cf->lista[i];
        fprintf(f,"%d;%s;%s;%s;%s;%s;%d;%d;%.1f;%d;%.2f\n",
            x.codigo,x.titulo,x.generos,x.descricao,x.diretor,x.atores,
            x.ano,x.duracao,x.avaliacao,x.favorito,x.receita);
    }
    fclose(f);
    printf("\n ✓ Arquivo '%s' salvo com sucesso!\n", nomeArquivo);
}

// [8] Importar – ignora duplicados e contabiliza novos
void importarFilmes(ColecaoFilmes *cf, char *nomeArquivo){
    FILE *f=fopen(nomeArquivo,"r");
    if(!f){ printf("\n ✗ Arquivo '%s' não encontrado!\n", nomeArquivo); return; }
    char linha[MAX_LINE];
    int inseridos=0;
    fgets(linha, MAX_LINE, f); // cabeçalho
    while(fgets(linha, MAX_LINE, f) && cf->quantidade<MAX_MOVIES){
        Filme t; memset(&t,0,sizeof t);
        char *token=strtok(linha,";"); if(!token) continue; t.codigo=atoi(token);
        token=strtok(NULL,";"); if(!token) continue; strncpy(t.titulo, token, MAX_STR-1);
        token=strtok(NULL,";"); if(!token) continue; strncpy(t.generos, token, MAX_STR-1);
        token=strtok(NULL,";"); if(!token) continue; strncpy(t.descricao, token, MAX_DESC-1);
        token=strtok(NULL,";"); if(!token) continue; strncpy(t.diretor, token, MAX_STR-1);
        token=strtok(NULL,";"); if(!token) continue; strncpy(t.atores, token, MAX_STR-1);
        token=strtok(NULL,";"); if(!token) continue; t.ano=atoi(token);
        token=strtok(NULL,";"); if(!token) continue; t.duracao=atoi(token);
        token=strtok(NULL,";"); if(!token) continue; for(int k=0; token[k]; ++k) if(token[k]==',') token[k]='.'; t.avaliacao=(float)atof(token);
        token=strtok(NULL,";"); if(!token) continue; t.favorito=atoi(token);
        token=strtok(NULL,";\r\n"); if(!token) continue; for(int k=0; token[k]; ++k) if(token[k]==',') token[k]='.'; t.receita=(float)atof(token);
        // dup check
        int dup=0; for(int i=0;i<cf->quantidade;i++) if(cf->lista[i].codigo==t.codigo){ dup=1; break; }
        if(!dup){ cf->lista[cf->quantidade++]=t; inseridos++; }
    }
    fclose(f);
    printf("\n ✓ %d títulos importados (novos).\n", inseridos);
}

// Entradas robustas
void lerTexto(char *buffer, int size){
    while(1){
        if(!fgets(buffer,size,stdin)) { buffer[0]='\0'; return; }
        size_t len=strlen(buffer);
        if(len>0 && (buffer[len-1]=='\n' || buffer[len-1]=='\r')) buffer[--len]='\0';
        if(len>0) return;
        printf(" ❌ Campo obrigatório! Tente novamente: ");
    }
}
int lerInteiro(){ int v; char b[128]; while(1){ if(!fgets(b,128,stdin)) return 0; if(sscanf(b,"%d",&v)==1) return v; printf(" ❌ Número inválido! Digite novamente: "); } }
int lerInteiroIntervalo(int min,int max){ int v; char b[128]; while(1){ if(!fgets(b,128,stdin)) return min; if(sscanf(b,"%d",&v)==1 && v>=min && v<=max) return v; printf(" ❌ Válido entre %d e %d: ",min,max);} }
float lerFloat(){ float v; char b[128]; while(1){ if(!fgets(b,128,stdin)) return 0.0f; if(sscanf(b,"%f",&v)==1) return v; printf(" ❌ Número inválido! Digite novamente: "); } }
float lerFloatIntervalo(float min,float max){ float v; char b[128]; while(1){ if(!fgets(b,128,stdin)) return min; if(sscanf(b,"%f",&v)==1 && v>=min && v<=max) return v; printf(" ❌ Válido entre %.1f e %.1f: ",min,max);} }
