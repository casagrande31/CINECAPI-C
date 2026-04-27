#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILA  50
#define MAX_PILHA 30
#define NFILMES    3

//estruturas

typedef struct {
    char filme[100];
    int sala;
    char horario[10];
    float preco;
} Ingresso;

typedef struct {
    char nome[100];
    int idade;
    Ingresso ing;
} Cliente;

typedef struct {
    Ingresso dados[MAX_PILHA];
    int topo;
} Pilha;

typedef struct {
    Cliente dados[MAX_FILA];
    int ini, fim, tam;
} Fila;

//filmes

char *filmes[NFILMES]   = {"tropa de Elite 3", "A Volta Dos Que Nao Foram", "Miranha - Minha casa, Minha Vida"};
int   salas[NFILMES]    = {1, 2, 3};
char *horarios[NFILMES] = {"20:00", "16:00", "19:15"};
float precos[NFILMES]   = {28.0f, 30.0f, 35.5f};

Pilha estoque[NFILMES];
Fila  fila_compra;
Fila  sala[NFILMES];

//pilha

void p_init(Pilha *p) { p->topo = -1; }
int  p_vazia(Pilha *p) { return p->topo == -1; }
int  p_cheia(Pilha *p) { return p->topo == MAX_PILHA - 1; }

//func

int push(Pilha *p, Ingresso ing) {
    if (p_cheia(p)) return 0;
    p->dados[++p->topo] = ing;
    return 1;
}

int pop(Pilha *p, Ingresso *ing) {
    if (p_vazia(p)) return 0;
    *ing = p->dados[p->topo--];
    return 1;
}

//fila circular

void f_init(Fila *f) { f->ini = f->fim = f->tam = 0; }
int  f_vazia(Fila *f) { return f->tam == 0; }
int  f_cheia(Fila *f) { return f->tam == MAX_FILA; }

//func

int enfileira(Fila *f, Cliente c) {
    if (f_cheia(f)) return 0;
    f->dados[f->fim] = c;
    f->fim = (f->fim + 1) % MAX_FILA;
    f->tam++;
    return 1;
}


int desenfileira(Fila *f, Cliente *c) {
    if (f_vazia(f)) return 0;
    *c = f->dados[f->ini];
    f->ini = (f->ini + 1) % MAX_FILA;
    f->tam--;
    return 1;
}

//busca

int busca_fila(Fila *f, const char *nome) {
    for (int i = 0; i < f->tam; i++) {
        int idx = (f->ini + i) % MAX_FILA;
        if (strcmp(f->dados[idx].nome, nome) == 0) return idx;
    }
    return -1;
}

int busca_pilha(Pilha *p, const char *filme) {
    for (int i = p->topo; i >= 0; i--)
        if (strcmp(p->dados[i].filme, filme) == 0) return i;
    return -1;
}

//printar

void print_fila(Fila *f, const char *label) {
    printf("\n[%s]\n", label);
    if (f_vazia(f)) { puts("Fila Vazia!!"); return; }
    for (int i = 0; i < f->tam; i++) {
        int idx = (f->ini + i) % MAX_FILA;
        Cliente *c = &f->dados[idx];
        printf("  %d. %s, %d anos \n", i+1, c->nome, c->idade);
        if (strlen(c->ing.filme) > 0)
            printf(" | %s - sala %d - %s \n", c->ing.filme, c->ing.sala, c->ing.horario);
    }
}

void print_pilha(Pilha *p, const char *label) {
    printf("\n[%s]\n", label);
    if (p_vazia(p)) { puts("Ingressos Esgotados!!"); return; }
    for (int i = p->topo; i >= 0; i--)
        printf("  [%d] %s | sala %d | %s | R$%.2f\n",
            i + 1, p->dados[i].filme, p->dados[i].sala,
            p->dados[i].horario, p->dados[i].preco);
}







//----------------------------------------------------------------------------------------//


void preencher() {
    for (int f = 0; f < NFILMES; f++) {
        p_init(&estoque[f]);
        for (int i = 0; i < 10; i++) {
            Ingresso ing;
            strcpy(ing.filme, filmes[f]);
            ing.sala = salas[f];
            strcpy(ing.horario, horarios[f]);
            ing.preco = precos[f];
            push(&estoque[f], ing);
        }
    }

    f_init(&fila_compra);
    char *nomes[] = {
        "Luiz Baroni", "Arthur Ganzert", "Vitor Casagrande", "Neymar Junior",
        "Elon Musk", "Max Verstappen", "Memphis Depay", "Lucas Paqueta",
        "Carlo Ancelotti", "Darci Junior"
    };
    int idades[] = {25, 19, 19, 35, 44, 29, 33, 28, 61, 37};
    for (int i = 0; i < 10; i++) {
        Cliente c;
        strcpy(c.nome, nomes[i]);
        c.idade = idades[i];
        memset(&c.ing, 0, sizeof(Ingresso));
        enfileira(&fila_compra, c);
    }

    for (int i = 0; i < NFILMES; i++) f_init(&sala[i]);
    puts("\npreenchido automaticamente!");
}

void vender_um() {
    if (f_vazia(&fila_compra)) { puts("\nFila vazia."); return; }

    printf("\nFilme:\n");
    for (int i = 0; i < NFILMES; i++)
        printf("  %d - %s (sala %d, %s) R$%.2f\n", i+1, filmes[i], salas[i], horarios[i], precos[i]);
    printf("-> ");

    int op; scanf("%d", &op); op--;
    if (op < 0 || op >= NFILMES) { puts("invalido"); return; }
    if (p_vazia(&estoque[op]))   { puts("sem ingressos"); return; }

    Cliente c; Ingresso ing;
    desenfileira(&fila_compra, &c);
    pop(&estoque[op], &ing);
    c.ing = ing;

    printf("\nvenda: %s -> %s | sala %d | %s | R$%.2f\n",
           c.nome, ing.filme, ing.sala, ing.horario, ing.preco);

    enfileira(&sala[op], c);
}

void vender_todos() {
    if (f_vazia(&fila_compra)) { puts("\nFila vazia."); return; }

    printf("\nFilme:\n");
    for (int i = 0; i < NFILMES; i++) printf("  %d - %s\n", i+1, filmes[i]);
    printf("-> ");
    int op; scanf("%d", &op); op--;
    if (op < 0 || op >= NFILMES) { puts("invalido"); return; }

    while (!f_vazia(&fila_compra) && !p_vazia(&estoque[op])) {
        Cliente c; Ingresso ing;
        desenfileira(&fila_compra, &c);
        pop(&estoque[op], &ing);
        c.ing = ing;
        printf("  %s -> %s\n", c.nome, ing.filme);
        enfileira(&sala[op], c);
    }

    if (!f_vazia(&fila_compra)) puts("ingressos esgotaram antes dos clientes");
    else puts("todos atendidos");
}

void buscar() {
    int op;
    printf("\n1 - cliente (nome)\n2 - ingresso (filme)\n-> ");
    scanf("%d", &op);


    if (op == 1) {
        char nome[100];
        printf("nome: ");
        scanf(" %[^\n]", nome);

        
        int idx = busca_fila(&fila_compra, nome);
        
        if (idx >= 0) {
            Cliente *c = &fila_compra.dados[idx];
            printf("encontrado: %s, %d anos\n", c->nome, c->idade);
            return;
        }

        else if (idx < 0)  {

            for(int x = 0; x <= NFILMES; x++) {
                int idx2 = busca_fila(&sala[x], nome);

                if (idx2 >= 0) {
                    Cliente *c = &sala[x].dados[idx2];
                    printf("encontrado na sala %d: %s, %d anos\n", salas[x], c->nome, c->idade);
                    return; 
                }
            } 

            puts("cliente nao encontrado");
            return;
        }

        
    }
        
    


    
    if (op == 2) {
        for (int i = 0; i < NFILMES; i++) printf("  %d - %s\n", i+1, filmes[i]);
        printf("-> ");
        int f; scanf("%d", &f); f--;
        if (f < 0 || f >= NFILMES) { puts("invalido"); return; }
        int idx = busca_pilha(&estoque[f], filmes[f]);
        if (idx < 0) puts("nenhum ingresso disponivel");
        else printf("Existem %d Ingressos para '%s'\n", idx + 1, filmes[f]);
    }
    
}

void imprimir() {
    int op;
    printf("\n1-fila compra  2-filas sala  3-ingressos  4-tudo\n-> ");
    scanf("%d", &op);

    if (op == 1 || op == 4)
        print_fila(&fila_compra, "fila de compra");

    if (op == 2 || op == 4)
        for (int i = 0; i < NFILMES; i++) {
            char buf[60];
            sprintf(buf, "sala %d - %s", salas[i], filmes[i]);
            print_fila(&sala[i], buf);
        }

    if (op == 3 || op == 4)
        for (int i = 0; i < NFILMES; i++)
            print_pilha(&estoque[i], filmes[i]);
}



//----------------------------------------------------------------------------------------//



int main() {
    for (int i = 0; i < NFILMES; i++) {
        p_init(&estoque[i]);
        f_init(&sala[i]);
    }
    f_init(&fila_compra);

    int op;
    do {
        printf("\n \n-------- CineCapi --------\n \n");
        printf("1 preencher automaticamente\n");
        printf("------------------------\n");
        printf("2 vender um\n");
        printf("3 vender todos\n");
        printf("------------------------\n");
        printf("4 buscar\n");
        printf("5 imprimir\n");
        printf("0 sair\n");
        printf("-> \n ");

        scanf("%d", &op);
        switch (op) {
            case 1: preencher();      break;
            case 2: vender_um();    break;
            case 3: vender_todos(); break;
            case 4: buscar();       break;
            case 5: imprimir();     break;
            case 0: printf("saindo...\n"); break;
            default: puts("?");
        }
    } while (op != 0);

    return 0;
}