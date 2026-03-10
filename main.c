/*
 * ============================================================
 *  LISTA ENCADEADA SIMPLES EM C
 *  Operacoes: inserir e pesquisar nos
 * ============================================================
 */

#include <stdio.h>
#include <stdlib.h>

/* ----------------------------------------------------------
 * ESTRUTURA DO NO
 * Cada no armazena:
 *   - codigo : identificador inteiro do registro
 *   - nome   : nome com ate 19 caracteres + '\0'
 *   - next   : ponteiro para o proximo no (NULL se for o ultimo)
 * ---------------------------------------------------------- */
typedef struct no
{
    int   codigo;
    char  nome[20];
    struct no *next;   /* encadeamento para o proximo no */

} no;

/* ----------------------------------------------------------
 * VARIAVEIS GLOBAIS DE CONTROLE DA LISTA
 *
 *  inicio   -> aponta para o PRIMEIRO no da lista
 *              (sentinela: NULL quando a lista esta vazia)
 *
 *  auxiliar -> rastreia sempre o ULTIMO no inserido,
 *              permitindo encadear o proximo sem percorrer
 *              toda a lista
 *
 *  corrente -> no que esta sendo criado/manipulado no momento
 * ---------------------------------------------------------- */
struct no *inicio    = NULL;
struct no *auxiliar  = NULL;
struct no *corrente  = NULL;

/* ----------------------------------------------------------
 * ENTIDADE
 * Responsabilidade: ler os dados do usuario e armazena-los
 * no no apontado por 'corrente'.
 * Chamada sempre apos alocar memoria para o novo no.
 * ---------------------------------------------------------- */
void Entidade()
{
    printf("Informe o codigo: ");
    scanf("%d", &corrente->codigo);

    printf("Informe o nome: ");
    scanf("%s", corrente->nome);   /* sem '&' pois nome ja e ponteiro */
}

/* ----------------------------------------------------------
 * INSERT
 * Insere um novo no no FINAL da lista.
 *
 * Caso 1 - lista vazia (inicio == NULL):
 *   - aloca o primeiro no
 *   - inicio, auxiliar e corrente apontam para ele
 *   - next = NULL (nao ha proximo)
 *
 * Caso 2 - lista ja tem nos (else):
 *   - aloca novo no
 *   - encadeia: auxiliar->next aponta para o novo no
 *   - avanca auxiliar para o novo no (ele passa a ser o ultimo)
 *   - next = NULL (continua sendo o ultimo)
 * ---------------------------------------------------------- */
void insert()
{
    if (inicio == NULL)
    {
        /* --- primeiro no da lista --- */
        corrente        = (no*) malloc(sizeof(no));
        auxiliar        = corrente;   /* auxiliar marca o ultimo */
        inicio          = corrente;   /* inicio aponta para o primeiro */
        corrente->next  = NULL;       /* lista de um elemento, sem proximo */
        Entidade();
    }
    else
    {
        /* --- demais insercoes (ao final) --- */
        corrente           = (no*) malloc(sizeof(no));
        auxiliar->next     = corrente;  /* encadeia: ultimo->next = novo */
        auxiliar           = corrente;  /* auxiliar avanca para o novo ultimo */
        corrente->next     = NULL;      /* novo no nao tem proximo ainda */
        Entidade();
    }
}

/* ----------------------------------------------------------
 * PESQUISA
 * Percorre a lista a partir de 'inicio' buscando um no cujo
 * 'codigo' seja igual ao valor digitado pelo usuario.
 *
 * Algoritmo (busca sequencial):
 *   p = inicio          -> comeca no primeiro no
 *   while (p != NULL)   -> enquanto nao chegar ao fim
 *       se p->codigo == cod -> achou, exibe e retorna
 *       p = p->next         -> avanca para o proximo no
 *   saiu do while sem achar -> registro nao existe
 * ---------------------------------------------------------- */
void pesquisa()
{
    int  cod;
    no  *p;   /* ponteiro de percurso, nao altera a lista */

    printf("Informe o codigo a pesquisar: ");
    scanf("%d", &cod);

    p = inicio;   /* inicia a varredura pelo primeiro no */

    while (p != NULL)
    {
        if (p->codigo == cod)
        {
            printf("\n--- Registro encontrado! ---\n");
            printf("Codigo : %d\n", p->codigo);
            printf("Nome   : %s\n", p->nome);
            return;   /* encerra a funcao apos encontrar */
        }
        p = p->next;   /* avanca para o proximo no */
    }

    /* chegou aqui sem retornar: codigo nao esta na lista */
    printf("\nRegistro nao encontrado.\n");
}

/* ----------------------------------------------------------
 * MAIN
 * Menu simples para demonstrar as operacoes.
 * ---------------------------------------------------------- */
int main()
{
    int opcao;

    do
    {
        printf("\n===== MENU =====\n");
        printf("1 - Inserir\n");
        printf("2 - Pesquisar\n");
        printf("0 - Sair\n");
        printf("Opcao: ");
        scanf("%d", &opcao);

        switch (opcao)
        {
            case 1: insert();   break;
            case 2: pesquisa(); break;
            case 0: printf("Encerrando...\n"); break;
            default: printf("Opcao invalida.\n");
        }

    } while (opcao != 0);

    return 0;
}
