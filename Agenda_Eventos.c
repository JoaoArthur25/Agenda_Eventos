#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <locale.h>

#define ARQ_AGENDA "agenda.txt"

typedef struct {
    int dia, mes, ano;
} Data;

typedef struct {
    int hora, minuto;
} Horario;

typedef struct {
    Data data;
    Horario inicio;
    Horario fim;
    char descricao[51];
    char local[51];
} Evento;

int validarData(Data d);
int validarHorario(Horario h);
int comparaDataHora(const Evento *a, const Evento *b);
int horariosSobrepostos(const Evento *a, const Evento *b);
void carregarArquivo(Evento **agenda, int *qtd);
void salvarArquivo(Evento *agenda, int qtd);
void imprimirEvento(const Evento *e, int indice);
void listarEventos(Evento *agenda, int qtd);
void listarPorData(Evento *agenda, int qtd);
void listarPorDescricao(Evento *agenda, int qtd);
void cadastrarEvento(Evento **agenda, int *qtd);
void removerEvento(Evento **agenda, int *qtd);
int lerInt(const char *msg);
void lerString(const char *msg, char *dest, int tam);
int strcmpi_local(const char *s1, const char *s2);

/* ---------- FUNÇÕES AUXILIARES ---------- */

int validarData(Data d) {
    int diasNoMes;
    if (d.ano < 1900 || d.ano > 2100) return 0;
    if (d.mes < 1 || d.mes > 12) return 0;

    switch (d.mes) {
        case 1: case 3: case 5: case 7: case 8: case 10: case 12:
            diasNoMes = 31; break;
        case 4: case 6: case 9: case 11:
            diasNoMes = 30; break;
        case 2:
            if ((d.ano % 4 == 0 && d.ano % 100 != 0) || (d.ano % 400 == 0))
                diasNoMes = 29;
            else
                diasNoMes = 28;
            break;
        default:
            return 0;
    }
    return (d.dia >= 1 && d.dia <= diasNoMes);
}

int validarHorario(Horario h) {
    if (h.hora < 0 || h.hora > 23) return 0;
    if (h.minuto < 0 || h.minuto > 59) return 0;
    return 1;
}

int comparaDataHora(const Evento *a, const Evento *b) {
    if (a->data.ano != b->data.ano)
        return a->data.ano - b->data.ano;
    if (a->data.mes != b->data.mes)
        return a->data.mes - b->data.mes;
    if (a->data.dia != b->data.dia)
        return a->data.dia - b->data.dia;
    if (a->inicio.hora != b->inicio.hora)
        return a->inicio.hora - b->inicio.hora;
    return a->inicio.minuto - b->inicio.minuto;
}

int horariosSobrepostos(const Evento *a, const Evento *b) {
    int inicioA, fimA, inicioB, fimB;

    if (a->data.dia != b->data.dia ||
        a->data.mes != b->data.mes ||
        a->data.ano != b->data.ano) {
        return 0;
    }

    inicioA = a->inicio.hora * 60 + a->inicio.minuto;
    fimA    = a->fim.hora    * 60 + a->fim.minuto;
    inicioB = b->inicio.hora * 60 + b->inicio.minuto;
    fimB    = b->fim.hora    * 60 + b->fim.minuto;

    return (inicioA < fimB && inicioB < fimA);
}

int lerInt(const char *msg) {
    int valor;
    printf("%s", msg);
    while (scanf("%d", &valor) != 1) {
        while (getchar() != '\n');
        printf("Entrada invalida. Tente novamente: ");
    }
    return valor;
}

void lerString(const char *msg, char *dest, int tam) {
    printf("%s", msg);
    fgets(dest, tam, stdin);

    if (dest[0] == '\n') {
        fgets(dest, tam, stdin);
    }

    size_t len = strlen(dest);
    if (len > 0 && dest[len-1] == '\n')
        dest[len-1] = '\0';
}

int strcmpi_local(const char *s1, const char *s2) {
    unsigned char c1, c2;
    while (*s1 && *s2) {
        c1 = (unsigned char) tolower((unsigned char)*s1);
        c2 = (unsigned char) tolower((unsigned char)*s2);
        if (c1 != c2) return c1 - c2;
        s1++; s2++;
    }
    return (unsigned char)*s1 - (unsigned char)*s2;
}

void carregarArquivo(Evento **agenda, int *qtd) {
    FILE *f = fopen(ARQ_AGENDA, "r");
    int capacidade = 0;
    char linha[256];

    if (!f) {
        *agenda = NULL;
        *qtd = 0;
        return; 
    }

    *agenda = NULL;
    *qtd = 0;

    while (fgets(linha, sizeof(linha), f)) {
        Evento e;
        int num;
        int d, m, a;
        int hi, mi, hf, mf;
        char desc[51];
        char loc[51];

        if (linha[0] == '\n' || linha[0] == '\r')
            continue;

        */
        if (sscanf(linha,
                   "Evento %d: Data: %d/%d/%d Hora Inicio: %d:%d Hora Fim: %d:%d",
                   &num, &d, &m, &a, &hi, &mi, &hf, &mf) != 8) {
            break;
        }

        e.data.dia  = d;
        e.data.mes  = m;
        e.data.ano  = a;
        e.inicio.hora   = hi;
        e.inicio.minuto = mi;
        e.fim.hora      = hf;
        e.fim.minuto    = mf;

        if (!fgets(linha, sizeof(linha), f)) break;
        if (sscanf(linha, "Descricao: %50[^\n]", desc) != 1) break;

        if (!fgets(linha, sizeof(linha), f)) break;
        if (sscanf(linha, "Local: %50[^\n]", loc) != 1) break;

        strncpy(e.descricao, desc, 50);
        e.descricao[50] = '\0';
        strncpy(e.local, loc, 50);
        e.local[50] = '\0';

        if (*qtd == capacidade) {
            Evento *novo;
            capacidade = (capacidade == 0 ? 4 : capacidade * 2);
            novo = (Evento *) realloc(*agenda, capacidade * sizeof(Evento));
            if (!novo) {
                printf("Erro de memoria ao carregar arquivo.\n");
                free(*agenda);
                fclose(f);
                exit(1);
            }
            *agenda = novo;
        }

        (*agenda)[(*qtd)++] = e;

    }

    fclose(f);
}

void salvarArquivo(Evento *agenda, int qtd) {
    FILE *f = fopen(ARQ_AGENDA, "w");
    int i;

    if (!f) {
        printf("Nao foi possivel salvar o arquivo '%s'.\n", ARQ_AGENDA);
        return;
    }

    for (i = 0; i < qtd; i++) {
        Evento *e = &agenda[i];

        fprintf(f,
                "Evento %d: Data: %02d/%02d/%04d Hora Inicio: %02d:%02d Hora Fim: %02d:%02d\n",
                i + 1,
                e->data.dia, e->data.mes, e->data.ano,
                e->inicio.hora, e->inicio.minuto,
                e->fim.hora, e->fim.minuto);

        fprintf(f, "Descricao: %s\n", e->descricao);
        fprintf(f, "Local: %s\n", e->local);

        if (i < qtd - 1)
            fprintf(f, "\n"); 
    }

    fclose(f);
}


void imprimirEvento(const Evento *e, int indice) {
    printf("[%d] %02d/%02d/%04d  %02d:%02d - %02d:%02d\n",
           indice,
           e->data.dia, e->data.mes, e->data.ano,
           e->inicio.hora, e->inicio.minuto,
           e->fim.hora, e->fim.minuto);
    printf("     Descricao: %s\n", e->descricao);
    printf("     Local    : %s\n\n", e->local);
}


void listarEventos(Evento *agenda, int qtd) {
    int i;
    if (qtd == 0) {
        printf("Agenda vazia.\n");
        return;
    }
    for (i = 0; i < qtd; i++)
        imprimirEvento(&agenda[i], i);
}

void listarPorData(Evento *agenda, int qtd) {
    Data d;
    int i;
    int encontrados = 0;

    if (qtd == 0) {
        printf("Agenda vazia.\n");
        return;
    }

    d.dia = lerInt("Dia: ");
    d.mes = lerInt("Mes: ");
    d.ano = lerInt("Ano: ");

    if (!validarData(d)) {
        printf("Data invalida.\n");
        return;
    }

    for (i = 0; i < qtd; i++) {
        if (agenda[i].data.dia == d.dia &&
            agenda[i].data.mes == d.mes &&
            agenda[i].data.ano == d.ano) {
            imprimirEvento(&agenda[i], i);
            encontrados++;
        }
    }
    if (!encontrados)
        printf("Nenhum evento encontrado para essa data.\n");
}

void listarPorDescricao(Evento *agenda, int qtd) {
    char busca[51];
    int i;
    int encontrados = 0;

    if (qtd == 0) {
        printf("Agenda vazia.\n");
        return;
    }

    lerString("Descricao (busca exata): ", busca, sizeof(busca));

    for (i = 0; i < qtd; i++) {
        if (strcmpi_local(agenda[i].descricao, busca) == 0) {
            imprimirEvento(&agenda[i], i);
            encontrados++;
        }
    }
    if (!encontrados)
        printf("Nenhum evento com essa descricao.\n");
}


void cadastrarEvento(Evento **agenda, int *qtd) {
    Evento novo;
    int i;

    printf("Cadastro de novo evento:\n");

    while (1) {
        novo.data.dia = lerInt("Dia: ");
        novo.data.mes = lerInt("Mes: ");
        novo.data.ano = lerInt("Ano: ");
        if (!validarData(novo.data)) {
            printf("Data invalida. Tente novamente.\n");
        } else break;
    }

    while (1) {
        int inicio, fim;

        novo.inicio.hora   = lerInt("Hora inicio (0-23): ");
        novo.inicio.minuto = lerInt("Minuto inicio (0-59): ");
        if (!validarHorario(novo.inicio)) {
            printf("Horario inicial invalido.\n");
            continue;
        }
        novo.fim.hora   = lerInt("Hora fim (0-23): ");
        novo.fim.minuto = lerInt("Minuto fim (0-59): ");
        if (!validarHorario(novo.fim)) {
            printf("Horario final invalido.\n");
            continue;
        }
        inicio = novo.inicio.hora * 60 + novo.inicio.minuto;
        fim    = novo.fim.hora    * 60 + novo.fim.minuto;
        if (fim <= inicio) {
            printf("Horario final deve ser apos o inicial.\n");
            continue;
        }
        break;
    }

    lerString("Descricao: ", novo.descricao, sizeof(novo.descricao));
    lerString("Local: ", novo.local, sizeof(novo.local));

    for (i = 0; i < *qtd; i++) {
        if (horariosSobrepostos(&novo, &(*agenda)[i])) {
            printf("ERRO: novo evento sobrepoe evento existente:\n");
            imprimirEvento(&(*agenda)[i], i);
            return;
        }
    }

    {
        Evento *novoVetor;
        novoVetor = (Evento *) realloc(*agenda, (*qtd + 1) * sizeof(Evento));
        if (!novoVetor) {
            printf("Erro de memoria ao cadastrar evento.\n");
            return;
        }
        *agenda = novoVetor;
    }

    (*agenda)[*qtd] = novo;
    i = *qtd;
    while (i > 0 && comparaDataHora(&(*agenda)[i], &(*agenda)[i-1]) < 0) {
        Evento temp = (*agenda)[i];
        (*agenda)[i] = (*agenda)[i-1];
        (*agenda)[i-1] = temp;
        i--;
    }
    (*qtd)++;

    printf("Evento cadastrado com sucesso!\n");
}

void removerEvento(Evento **agenda, int *qtd) {
    Evento chave;
    int i, idx;

    if (*qtd == 0) {
        printf("Agenda vazia.\n");
        return;
    }

    printf("Remocao de evento (data + horario inicial):\n");
    chave.data.dia = lerInt("Dia: ");
    chave.data.mes = lerInt("Mes: ");
    chave.data.ano = lerInt("Ano: ");

    if (!validarData(chave.data)) {
        printf("Data invalida.\n");
        return;
    }

    chave.inicio.hora   = lerInt("Hora inicio (0-23): ");
    chave.inicio.minuto = lerInt("Minuto inicio (0-59): ");

    if (!validarHorario(chave.inicio)) {
        printf("Horario invalido.\n");
        return;
    }

    idx = -1;
    for (i = 0; i < *qtd; i++) {
        if ((*agenda)[i].data.dia == chave.data.dia &&
            (*agenda)[i].data.mes == chave.data.mes &&
            (*agenda)[i].data.ano == chave.data.ano &&
            (*agenda)[i].inicio.hora == chave.inicio.hora &&
            (*agenda)[i].inicio.minuto == chave.inicio.minuto) {
            idx = i;
            break;
        }
    }

    if (idx == -1) {
        printf("Evento nao encontrado.\n");
        return;
    }

    printf("Removendo o evento:\n");
    imprimirEvento(&(*agenda)[idx], idx);

    if (idx < *qtd - 1) {
        memmove(&(*agenda)[idx],
                &(*agenda)[idx + 1],
                (*qtd - idx - 1) * sizeof(Evento));
    }

    (*qtd)--;

    if (*qtd == 0) {
        free(*agenda);
        *agenda = NULL;
    } else {
        Evento *novoVetor;
        novoVetor = (Evento *) realloc(*agenda, (*qtd) * sizeof(Evento));
        if (novoVetor) {
            *agenda = novoVetor;
        }
    }

    printf("Evento removido com sucesso.\n");
}

/* ---------- MAIN ---------- */

int main(void) {
    Evento *agenda = NULL;
    int qtd = 0;
    int opcao;

    setlocale(LC_ALL, "Portuguese");

    carregarArquivo(&agenda, &qtd);

    do {
        printf("\n==== AGENDA DE EVENTOS ====\n");
        printf("1 - Cadastrar novo evento\n");
        printf("2 - Mostrar todos os eventos\n");
        printf("3 - Mostrar eventos de uma data\n");
        printf("4 - Buscar eventos por descricao\n");
        printf("5 - Remover evento (data + hora inicial)\n");
        printf("6 - Sair\n");
        printf("===========================\n");
        opcao = lerInt("Opcao: ");

        switch (opcao) {
            case 1:
                cadastrarEvento(&agenda, &qtd);
                break;
            case 2:
                listarEventos(agenda, qtd);
                break;
            case 3:
                listarPorData(agenda, qtd);
                break;
            case 4:
                listarPorDescricao(agenda, qtd);
                break;
            case 5:
                removerEvento(&agenda, &qtd);
                break;
            case 6:
                salvarArquivo(agenda, qtd);
                printf("Agenda salva em '%s'. Encerrando...\n", ARQ_AGENDA);
                break;
            default:
                printf("Opcao invalida.\n");
        }
    } while (opcao != 6);

    free(agenda);
    return 0;
}

