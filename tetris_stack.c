#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TAM_FILA 5
#define TAM_PILHA 3

//pra rodar o codigo é necessario ter o compilador C instalado
// e colocar isso no terminal "gcc tetris_stack.c -o tetris" e depois "./tetris"

// Estrutura que representa uma peça do jogo
typedef struct {
    char nome; // Tipo da peça (I, O, T, L)
    int id;    // ID unico, gerado automaticamente
} Peca;

// Estruturas globais da fila e pilha
Peca fila[TAM_FILA];
Peca pilha[TAM_PILHA];
int frente = 0, tras = 0, qtdFila = 0;
int topo = -1;
int contadorID = 0;

// -------------------- Funcoes uteis --------------------

// Gera uma nova peça de forma aleatoria
Peca gerarPeca() {
    char tipos[] = {'I', 'O', 'T', 'L'};
    Peca nova;
    nova.nome = tipos[rand() % 4];
    nova.id = contadorID++;
    return nova;
}

// Mostra o estado atual das estruturas (fila e pilha)
void exibirEstado() {
    printf("\n================== ESTADO ATUAL ==================\n");
    printf("Fila de pecas:\t");
    for (int i = 0; i < qtdFila; i++) {
        int idx = (frente + i) % TAM_FILA;
        printf("[%c %d] ", fila[idx].nome, fila[idx].id);
    }
    if (qtdFila == 0) printf("(vazia)");
    
    printf("\nPilha de reserva (Topo -> base): ");
    if (topo == -1) printf("(vazia)");
    else {
        for (int i = topo; i >= 0; i--) {
            printf("[%c %d] ", pilha[i].nome, pilha[i].id);
        }
    }
    printf("\n==================================================\n");
}

// -------------------- FILA CIRCULAR --------------------

// Adiciona uma peça no final da fila
void enfileirar(Peca p) {
    if (qtdFila == TAM_FILA) return; // fila cheia, nao faz nada
    fila[tras] = p;
    tras = (tras + 1) % TAM_FILA;
    qtdFila++;
}

// Remove e retorna a peça da frente da fila
Peca desenfileirar() {
    Peca p = {'-', -1};
    if (qtdFila == 0) return p; // fila vazia
    p = fila[frente];
    frente = (frente + 1) % TAM_FILA;
    qtdFila--;
    return p;
}

// -------------------- PILHA --------------------

// Empilha uma peça no topo da pilha
void empilhar(Peca p) {
    if (topo == TAM_PILHA - 1) {
        printf("Pilha cheia! Nao da pra reservar mais pecas.\n");
        return;
    }
    pilha[++topo] = p;
}

// Remove e retorna a peça do topo da pilha
Peca desempilhar() {
    Peca p = {'-', -1};
    if (topo == -1) {
        printf("Pilha vazia! Nenhuma peca pra usar.\n");
        return p;
    }
    return pilha[topo--];
}

// -------------------- ACOES DO JOGADOR --------------------

// 1 - Jogar a peça da frente da fila
void jogarPeca() {
    if (qtdFila == 0) {
        printf("Fila vazia!\n");
        return;
    }
    Peca jogada = desenfileirar();
    printf("Peca [%c %d] jogada!\n", jogada.nome, jogada.id);
    enfileirar(gerarPeca());
}

// 2 - Reservar uma peça (tirar da fila e empilhar)
void reservarPeca() {
    if (qtdFila == 0) {
        printf("Fila vazia!\n");
        return;
    }
    if (topo == TAM_PILHA - 1) {
        printf("Pilha cheia! Nao da pra reservar mais.\n");
        return;
    }
    Peca p = desenfileirar();
    empilhar(p);
    printf("Peca [%c %d] movida pra pilha de reserva!\n", p.nome, p.id);
    enfileirar(gerarPeca());
}

// 3 - Usar a peça do topo da pilha
void usarReservada() {
    Peca usada = desempilhar();
    if (usada.id != -1)
        printf("Peca [%c %d] usada!\n", usada.nome, usada.id);
}

// 4 - Trocar a peça da frente da fila com o topo da pilha
void trocarAtual() {
    if (qtdFila == 0 || topo == -1) {
        printf("Operacao invalida! Fila ou pilha vazia.\n");
        return;
    }
    int idxFrente = frente;
    Peca temp = fila[idxFrente];
    fila[idxFrente] = pilha[topo];
    pilha[topo] = temp;
    printf("Troca feita entre a frente da fila e o topo da pilha!\n");
}

// 5 - Trocar as 3 primeiras da fila com as 3 da pilha
void trocarMultiplas() {
    if (qtdFila < 3 || topo < 2) {
        printf("Nao da pra trocar! Precisa ter pelo menos 3 pecas em cada estrutura.\n");
        return;
    }
    for (int i = 0; i < 3; i++) {
        int idx = (frente + i) % TAM_FILA;
        Peca temp = fila[idx];
        fila[idx] = pilha[topo - i];
        pilha[topo - i] = temp;
    }
    printf("Troca multipla feita com sucesso!\n");
}

// -------------------- MENU PRINCIPAL --------------------
int main() {
    srand(time(NULL)); // seed pro random

    // Ja comeca com a fila cheia de peças novas
    for (int i = 0; i < TAM_FILA; i++)
        enfileirar(gerarPeca());

    int opcao;
    do {
        exibirEstado();
        printf("\n1 - Jogar peca da frente da fila");
        printf("\n2 - Enviar peca da fila pra pilha de reserva");
        printf("\n3 - Usar peca da pilha de reserva");
        printf("\n4 - Trocar peca da frente da fila com o topo da pilha");
        printf("\n5 - Trocar as 3 primeiras da fila com as 3 da pilha");
        printf("\n0 - Sair\n> ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1: jogarPeca(); break;
            case 2: reservarPeca(); break;
            case 3: usarReservada(); break;
            case 4: trocarAtual(); break;
            case 5: trocarMultiplas(); break;
            case 0: printf("\nEncerrando o jogo...\n"); break;
            default: printf("Opcao invalida!\n");
        }
    } while (opcao != 0);

    return 0;
}
