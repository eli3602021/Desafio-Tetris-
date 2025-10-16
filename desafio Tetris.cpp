#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FILA 5
#define MAX_PILHA 3

// ==================== ESTRUTURA DA PEÇA ====================
typedef struct {
    char tipo;
    int id;
} Peca;

// ==================== FILA CIRCULAR ====================
typedef struct {
    Peca pecas[MAX_FILA];
    int inicio;
    int fim;
    int tamanho;
} Fila;

// ==================== PILHA ====================
typedef struct {
    Peca pecas[MAX_PILHA];
    int topo;
} Pilha;

// ==================== VARIÁVEIS GLOBAIS ====================
int contador = 0;

// ==================== GERAR PEÇA ====================
Peca gerarPeca() {
    char tipos[4] = {'I', 'O', 'T', 'L'};
    int indice = rand() % 4;
    Peca nova = {tipos[indice], contador++};
    return nova;
}

// ==================== FUNÇÕES FILA ====================
void inicializarFila(Fila *f) {
    f->inicio = 0;
    f->fim = 0;
    f->tamanho = 0;
}

int filaCheia(Fila *f) {
    return f->tamanho == MAX_FILA;
}

int filaVazia(Fila *f) {
    return f->tamanho == 0;
}

void enfileirar(Fila *f, Peca p) {
    if (filaCheia(f)) {
        printf("Fila cheia! Não é possível inserir.\n");
        return;
    }
    f->pecas[f->fim] = p;
    f->fim = (f->fim + 1) % MAX_FILA;
    f->tamanho++;
}

Peca desenfileirar(Fila *f) {
    Peca p = {'-', -1};
    if (filaVazia(f)) {
        printf("Fila vazia!\n");
        return p;
    }
    p = f->pecas[f->inicio];
    f->inicio = (f->inicio + 1) % MAX_FILA;
    f->tamanho--;
    return p;
}

void mostrarFila(Fila *f) {
    printf("Fila de peças\t");
    for (int i = 0; i < f->tamanho; i++) {
        int index = (f->inicio + i) % MAX_FILA;
        printf("[%c %d] ", f->pecas[index].tipo, f->pecas[index].id);
    }
    printf("\n");
}

// ==================== FUNÇÕES PILHA ====================
void inicializarPilha(Pilha *p) {
    p->topo = -1;
}

int pilhaCheia(Pilha *p) {
    return p->topo == MAX_PILHA - 1;
}

int pilhaVazia(Pilha *p) {
    return p->topo == -1;
}

void empilhar(Pilha *p, Peca nova) {
    if (pilhaCheia(p)) {
        printf("Pilha cheia! Não é possível empilhar.\n");
        return;
    }
    p->pecas[++p->topo] = nova;
}

Peca desempilhar(Pilha *p) {
    Peca peca = {'-', -1};
    if (pilhaVazia(p)) {
        printf("Pilha vazia!\n");
        return peca;
    }
    return p->pecas[p->topo--];
}

void mostrarPilha(Pilha *p) {
    printf("Pilha de reserva (Topo -> Base): ");
    for (int i = p->topo; i >= 0; i--) {
        printf("[%c %d] ", p->pecas[i].tipo, p->pecas[i].id);
    }
    printf("\n");
}

// ==================== FUNÇÕES DE AÇÃO ====================
void jogarPeca(Fila *f) {
    if (filaVazia(f)) {
        printf("Não há peças para jogar.\n");
        return;
    }
    Peca jogada = desenfileirar(f);
    printf("Jogando peça [%c %d]\n", jogada.tipo, jogada.id);
    Peca nova = gerarPeca();
    enfileirar(f, nova);
}

void reservarPeca(Fila *f, Pilha *p) {
    if (pilhaCheia(p)) {
        printf("Pilha de reserva cheia!\n");
        return;
    }
    if (filaVazia(f)) {
        printf("Fila vazia!\n");
        return;
    }
    Peca movida = desenfileirar(f);
    empilhar(p, movida);
    printf("Peça [%c %d] movida para a pilha.\n", movida.tipo, movida.id);
    enfileirar(f, gerarPeca());
}

void usarPecaReservada(Pilha *p) {
    if (pilhaVazia(p)) {
        printf("Nenhuma peça reservada para usar.\n");
        return;
    }
    Peca usada = desempilhar(p);
    printf("Usando peça reservada [%c %d]\n", usada.tipo, usada.id);
}

void trocarPecaAtual(Fila *f, Pilha *p) {
    if (pilhaVazia(p)) {
        printf("A pilha está vazia! Não há peça para trocar.\n");
        return;
    }
    if (filaVazia(f)) {
        printf("Fila vazia!\n");
        return;
    }

    int idx = f->inicio;
    Peca temp = f->pecas[idx];
    f->pecas[idx] = p->pecas[p->topo];
    p->pecas[p->topo] = temp;

    printf("Troca realizada entre a peça [%c %d] da fila e [%c %d] da pilha.\n",
           f->pecas[idx].tipo, f->pecas[idx].id,
           p->pecas[p->topo].tipo, p->pecas[p->topo].id);
}

void trocaMultipla(Fila *f, Pilha *p) {
    if (f->tamanho < 3 || p->topo < 2) {
        printf("Não há peças suficientes para troca múltipla!\n");
        return;
    }

    for (int i = 0; i < 3; i++) {
        int idx = (f->inicio + i) % MAX_FILA;
        Peca temp = f->pecas[idx];
        f->pecas[idx] = p->pecas[p->topo - i];
        p->pecas[p->topo - i] = temp;
    }

    printf("Troca múltipla realizada entre as 3 primeiras da fila e as 3 da pilha.\n");
}

// ==================== EXIBIÇÃO COMPLETA ====================
void mostrarEstado(Fila *f, Pilha *p) {
    printf("\n==============================\n");
    printf("Estado atual:\n");
    mostrarFila(f);
    mostrarPilha(p);
    printf("==============================\n");
}

// ==================== PROGRAMA PRINCIPAL ====================
int main() {
    srand(time(NULL));

    Fila fila;
    Pilha pilha;
    inicializarFila(&fila);
    inicializarPilha(&pilha);

    // Preenche a fila inicial com 5 peças
    for (int i = 0; i < MAX_FILA; i++) {
        enfileirar(&fila, gerarPeca());
    }

    int opcao;
    do {
        mostrarEstado(&fila, &pilha);
        printf("\n1 - Jogar peça da frente da fila");
        printf("\n2 - Enviar peça da fila para a pilha de reserva");
        printf("\n3 - Usar peça da pilha de reserva");
        printf("\n4 - Trocar peça da frente da fila com o topo da pilha");
        printf("\n5 - Trocar os 3 primeiros da fila com as 3 da pilha");
        printf("\n0 - Sair");
        printf("\nOpção: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1: jogarPeca(&fila); break;
            case 2: reservarPeca(&fila, &pilha); break;
            case 3: usarPecaReservada(&pilha); break;
            case 4: trocarPecaAtual(&fila, &pilha); break;
            case 5: trocaMultipla(&fila, &pilha); break;
            case 0: printf("\nEncerrando o programa...\n"); break;
            default: printf("\nOpção inválida!\n");
        }

    } while (opcao != 0);

    return 0;
}

