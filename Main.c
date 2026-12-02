#include <stdio.h>

#define MAX 100

struct Produto {
    int codigo;
    char nome[50];
    float preco;
    int quantidade;
};

struct Produto produtos[MAX];
int total = 0;

void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int buscar(int codigo) {
    int i;
    for (i = 0; i < total; i++) {
        if (produtos[i].codigo == codigo) {
            return i;
        }
    }
    return -1;
}

void cadastrar() {
    struct Produto p;

    if (total >= MAX) {
        printf("Limite de produtos atingido.\n");
        return;
    }

    printf("Codigo: ");
    if (scanf("%d", &p.codigo) != 1 || p.codigo <= 0) {
        limparBuffer();
        printf("Codigo invalido.\n");
        return;
    }
    if (buscar(p.codigo) != -1) {
        printf("Ja existe um produto com esse codigo.\n");
        return;
    }

    printf("Nome: ");
    scanf(" %49[^\n]", p.nome);
    limparBuffer();

    printf("Preco: ");
    while (scanf("%f", &p.preco) != 1 || p.preco < 0) {
        limparBuffer();
        printf("Preco invalido. Digite novamente: ");
    }

    printf("Quantidade: ");
    while (scanf("%d", &p.quantidade) != 1 || p.quantidade < 0) {
        limparBuffer();
        printf("Quantidade invalida. Digite novamente: ");
    }

    produtos[total] = p;
    total++;
    printf("Produto cadastrado com sucesso!\n");
}

void listar() {
    int i;

    if (total == 0) {
        printf("Nenhum produto cadastrado.\n");
        return;
    }

    for (i = 0; i < total; i++) {
        printf("Codigo: %d | Nome: %s | Preco: R$ %.2f | Quantidade: %d\n",
               produtos[i].codigo, produtos[i].nome,
               produtos[i].preco, produtos[i].quantidade);
    }
}

void consultar() {
    int codigo, i;

    printf("Codigo do produto: ");
    if (scanf("%d", &codigo) != 1) {
        limparBuffer();
        printf("Codigo invalido.\n");
        return;
    }

    i = buscar(codigo);
    if (i == -1) {
        printf("Produto nao encontrado.\n");
    } else {
        printf("Codigo: %d | Nome: %s | Preco: R$ %.2f | Quantidade: %d\n",
               produtos[i].codigo, produtos[i].nome,
               produtos[i].preco, produtos[i].quantidade);
    }
}

void remover() {
    int codigo, i;

    printf("Codigo do produto: ");
    if (scanf("%d", &codigo) != 1) {
        limparBuffer();
        printf("Codigo invalido.\n");
        return;
    }

    i = buscar(codigo);
    if (i == -1) {
        printf("Produto nao encontrado.\n");
        return;
    }

    for (; i < total - 1; i++) {
        produtos[i] = produtos[i + 1];
    }
    total--;
    printf("Produto removido com sucesso!\n");
}

int main() {
    int opcao, r;

    do {
        printf("\n--- SISTEMA DE FARMACIA ---\n");
        printf("1 - Cadastrar produto\n");
        printf("2 - Listar produtos\n");
        printf("3 - Consultar produto\n");
        printf("4 - Remover produto\n");
        printf("0 - Sair\n");
        printf("Opcao: ");

        r = scanf("%d", &opcao);
        if (r == EOF) {
            opcao = 0;
        } else if (r != 1) {
            limparBuffer();
            opcao = -1;
        }

        switch (opcao) {
            case 1: cadastrar(); break;
            case 2: listar(); break;
            case 3: consultar(); break;
            case 4: remover(); break;
            case 0: printf("Encerrando o sistema.\n"); break;
            default: printf("Opcao invalida.\n");
        }
    } while (opcao != 0);

    return 0;
}
