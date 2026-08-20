#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ARQUIVO_DADOS "tarefas.bin"
#define MAX_TITULO 50
#define MAX_DESCRICAO 100

// Estrutura para representar uma Tarefa
typedef struct {
    int id;
    char titulo[MAX_TITULO];
    char descricao[MAX_DESCRICAO];
    int prioridade; // 1: Baixa, 2: Média, 3: Alta
    float custo;
    int concluida;  // 0: Pendente, 1: Concluída
} Tarefa;

// Protótipos das funções
void exibirMenu();
void adicionarTarefa();
void listarTarefas();
void concluirTarefa();
void excluirTarefa();
void salvarArquivo(const Tarefa *t);
int contarTarefas();

int main() {
    int opcao;

    do {
        exibirMenu();
        if (scanf("%d", &opcao) != 1) {
            printf("\n[Erro] Entrada invalida!\n");
            while (getchar() != '\n'); // Limpa o buffer
            continue;
        }
        while (getchar() != '\n'); // Limpa o buffer do enter

        switch (opcao) {
            case 1:
                adicionarTarefa();
                break;
            case 2:
                listarTarefas();
                break;
            case 3:
                concluirTarefa();
                break;
            case 4:
                excluirTarefa();
                break;
            case 0:
                printf("\nSaindo do TaskMaster... Ate logo!\n");
                break;
            default:
                printf("\n[Opcao invalida!] Tente novamente.\n");
        }
        printf("\nPressione ENTER para continuar...");
        getchar();
    } while (opcao != 0);

    return 0;
}

void exibirMenu() {
    system("cls || clear"); // Limpa a tela (Windows ou Linux)
    printf("=========================================\n");
    printf("         TASKMASTER SYSTEM - C           \n");
    printf("=========================================\n");
    printf("1. Adicionar Nova Tarefa\n");
    printf("2. Listar Todas as Tarefas\n");
    printf("3. Marcar Tarefa como Concluida\n");
    printf("4. Excluir Tarefa\n");
    printf("0. Sair\n");
    printf("=========================================\n");
    printf("Escolha uma opcao: ");
}

int contarTarefas() {
    FILE *file = fopen(ARQUIVO_DADOS, "rb");
    if (!file) return 0;
    
    fseek(file, 0, SEEK_END);
    long tamanho = ftell(file);
    fclose(file);
    
    return tamanho / sizeof(Tarefa);
}

void adicionarTarefa() {
    Tarefa nova;
    nova.id = contarTarefas() + 1;
    nova.concluida = 0;

    printf("\n--- Cadastrar Nova Tarefa ---\n");
    printf("Titulo da tarefa: ");
    fgets(nova.titulo, MAX_TITULO, stdin);
    nova.titulo[strcspn(nova.titulo, "\n")] = 0; // Remove o \n

    printf("Descricao curta: ");
    fgets(nova.descricao, MAX_DESCRICAO, stdin);
    nova.descricao[strcspn(nova.descricao, "\n")] = 0;

    printf("Prioridade (1-Baixa, 2-Media, 3-Alta): ");
    scanf("%d", &nova.prioridade);

    printf("Custo estimado (R$): ");
    scanf("%f", &nova.custo);
    while (getchar() != '\n');

    salvarArquivo(&nova);
    printf("\n[Sucesso] Tarefa cadastrada com ID %d!\n", nova.id);
}

void salvarArquivo(const Tarefa *t) {
    FILE *file = fopen(ARQUIVO_DADOS, "ab"); // Append binário
    if (!file) {
        printf("\n[Erro crítico] Nao foi possivel abrir o arquivo de dados!\n");
        return;
    }
    fwrite(t, sizeof(Tarefa), 1, file);
    fclose(file);
}

void listarTarefas() {
    FILE *file = fopen(ARQUIVO_DADOS, "rb");
    if (!file) {
        printf("\nNenhuma tarefa cadastrada ainda.\n");
        return;
    }

    Tarefa t;
    printf("\n=================================================================\n");
    printf("ID | STATUS    | PRIORIDADE | CUSTO    | TITULO E DESCRICAO\n");
    printf("=================================================================\n");
    
    while (fread(&t, sizeof(Tarefa), 1, file)) {
        char *status = t.concluida ? "[Concluida]" : "[Pendente]";
        char *prio;
        if (t.prioridade == 3) prio = "Alta";
        else if (t.prioridade == 2) prio = "Media";
        else prio = "Baixa";

        printf("%-2d | %-9s | %-10s | R$%-6.2f | %s (%s)\n", 
               t.id, status, prio, t.custo, t.titulo, t.descricao);
    }
    printf("=================================================================\n");
    fclose(file);
}

void concluirTarefa() {
    int idBusca;
    printf("\nDigite o ID da tarefa que deseja marcar como concluida: ");
    scanf("%d", &idBusca);
    while (getchar() != '\n');

    FILE *file = fopen(ARQUIVO_DOS_MODO_LEITURA_ESCRITA ? ARQUIVO_DADOS : ARQUIVO_DADOS, "rb+");
    if (!file) {
        printf("\nNenhuma tarefa encontrada.\n");
        return;
    }

    Tarefa t;
    int encontrado = 0;
    while (fread(&t, sizeof(Tarefa), 1, file)) {
        if (t.id == idBusca) {
            t.concluida = 1;
            fseek(file, -sizeof(Tarefa), SEEK_CUR); // Volta o ponteiro para reescrever o bloco
            fwrite(&t, sizeof(Tarefa), 1, file);
            encontrado = 1;
            break;
        }
    }
    fclose(file);

    if (encontrado)
        printf("\n[Sucesso] Tarefa %d marcada como concluida!\n", idBusca);
    else
        printf("\n[Erro] Tarefa com ID %d nao encontrada.\n", idBusca);
}

void excluirTarefa() {
    int idBusca;
    printf("\nDigite o ID da tarefa que deseja excluir: ");
    scanf("%d", &idBusca);
    while (getchar() != '\n');

    FILE *file = fopen(ARQUIVO_DADOS, "rb");
    if (!file) {
        printf("\nNenhuma tarefa cadastrada.\n");
        return;
    }

    FILE *temp = fopen("temp.bin", "wb");
    Tarefa t;
    int encontrado = 0;
    int novoId = 1;

    while (fread(&t, sizeof(Tarefa), 1, file)) {
        if (t.id != idBusca) {
            t.id = novoId++; // Reorganiza os IDs sequencialmente
            fwrite(&t, sizeof(Tarefa), 1, temp);
        } else {
            encontrado = 1;
        }
    }

    fclose(file);
    fclose(temp);

    remove(ARQUIVO_DADOS);
    rename("temp.bin", ARQUIVO_DADOS);

    if (encontrado)
        printf("\n[Sucesso] Tarefa excluida e IDs reorganizados!\n");
    else
        printf("\n[Erro] Tarefa nao encontrada.\n");
}
