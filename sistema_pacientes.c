/* ==========================================================
   Clinica Saude+ - Sistema de Cadastro e Controle de Pacientes
   Trabalho Final de Algoritmos
   Linguagem: C
   ========================================================== */

#include <stdio.h> 
#include <stdlib.h>  
#include <string.h>  
#include <ctype.h>  

#define MAX 100      

struct Paciente {
    int codigo;
    char nome[100];
    char cpf[100];
    char nascimento[100];
    char sexo[100];
    char telefone[100];
    char endereco[100];
    char tipoSanguineo[100];
    char convenio[100];
    char contatoNome[100];      
    char contatoTelefone[100];   
    char alergia[100];     
    int ativo;
};

struct Paciente pacientes[MAX];

int totalPacientes = 0;   /* quantos pacientes ja foram cadastrados no vetor */
int proximoCodigo = 1;    /* controla o codigo sequencial (nunca reutiliza) */

void lerTexto(char texto[], int tamanho) {
    fgets(texto, tamanho, stdin);

    for (int i = 0; texto[i] != '\0'; i++) {
        if (texto[i] == '\n') {
            texto[i] = '\0';
        }
    }
}

void limparTela() {
    system("cls");
}

void pausar() {
    printf("\nPressione ENTER para continuar...");
    getchar();
}

int somenteNumeros(char texto[]) {
    for (int i = 0; texto[i] != '\0'; i++) {
        if (texto[i] < '0' || texto[i] > '9') {
            return 0;
        }
    }
    return 1;
}

void formatarCpf(char cpf[], char saida[]) {
    sprintf(saida, "%c%c%c.%c%c%c.%c%c%c-%c%c",
            cpf[0], cpf[1], cpf[2],
            cpf[3], cpf[4], cpf[5],
            cpf[6], cpf[7], cpf[8],
            cpf[9], cpf[10]);
}

void formatarData(char data[], char saida[]) {
    sprintf(saida, "%c%c/%c%c/%c%c%c%c",
            data[0], data[1],
            data[2], data[3],
            data[4], data[5], data[6], data[7]);
}

void formatarTelefone(char tel[], char saida[]) {
    sprintf(saida, "(%c%c) %c%c%c%c%c-%c%c%c%c",
            tel[0], tel[1],
            tel[2], tel[3], tel[4], tel[5], tel[6],
            tel[7], tel[8], tel[9], tel[10]);
}

void lerSexo(char destino[]) {
    int opcaoSexo;
    printf("Sexo:\n");
    printf("  1 - Masculino\n");
    printf("  2 - Feminino\n");
    printf("  3 - Nao declarar\n");
    printf("Escolha: ");
    scanf("%d", &opcaoSexo);
    getchar();

    if (opcaoSexo == 1) {
        strcpy(destino, "Masculino");
    } else if (opcaoSexo == 2) {
        strcpy(destino, "Feminino");
    } else {
        strcpy(destino, "Nao declarado");
    }
}

void lerConvenio(char destino[]) {
    int opcaoConv;
    printf("Atendimento:\n");
    printf("  1 - Particular\n");
    printf("  2 - Convenio\n");
    printf("Escolha: ");
    scanf("%d", &opcaoConv);
    getchar(); /* limpa o ENTER que sobra */

    if (opcaoConv == 2) {
        printf("Nome do convenio: ");
        lerTexto(destino, 100);
    } else {
        strcpy(destino, "Particular");
    }
}

void lerAlergia(char destino[]) {
    char resposta;
    printf("Tem alergia a algum medicamento? (S/N): ");
    scanf(" %c", &resposta);
    getchar(); /* limpa o ENTER que sobra */

    if (resposta == 'S' || resposta == 's') {
        printf("Qual(is) medicamento(s)? ");
        lerTexto(destino, 100);
    } else {
        strcpy(destino, "Nenhuma");
    }
}

int buscarPorCodigo(int codigo) {
    for (int i = 0; i < totalPacientes; i++) {
        if (pacientes[i].codigo == codigo && pacientes[i].ativo == 1) {
            return i; /* achou, retorna a posicao */
        }
    }
    return -1; /* nao encontrou */
}

void mostrarPaciente(int i) {
    char cpfComMascara[20];
    char dataComMascara[20];
    char telComMascara[20];
    char contatoTelComMascara[20];

    /* monta os textos com mascara */
    formatarCpf(pacientes[i].cpf, cpfComMascara);
    formatarData(pacientes[i].nascimento, dataComMascara);
    formatarTelefone(pacientes[i].telefone, telComMascara);
    formatarTelefone(pacientes[i].contatoTelefone, contatoTelComMascara);

    printf("Codigo.............: %d\n", pacientes[i].codigo);
    printf("Nome..............: %s\n", pacientes[i].nome);
    printf("CPF...............: %s\n", cpfComMascara);
    printf("Nascimento........: %s\n", dataComMascara);
    printf("Sexo..............: %s\n", pacientes[i].sexo);
    printf("Telefone..........: %s\n", telComMascara);
    printf("Endereco..........: %s\n", pacientes[i].endereco);
    printf("Tipo Sanguineo....: %s\n", pacientes[i].tipoSanguineo);
    printf("Convenio..........: %s\n", pacientes[i].convenio);
    printf("Contato Emergencia: %s - %s\n", pacientes[i].contatoNome, contatoTelComMascara);
    printf("Alergia Medicamento: %s\n", pacientes[i].alergia);
    printf("----------------------------------------\n");
}

void cadastrarPaciente() {
    limparTela();
    printf("===== CADASTRAR NOVO PACIENTE =====\n\n");

    /* verifica se ainda ha espaco no vetor */
    if (totalPacientes >= MAX) {
        printf("Limite de pacientes atingido!\n");
        pausar();
        return;
    }

    struct Paciente novo;

    printf("Nome completo: ");
    lerTexto(novo.nome, 100);
    if (strlen(novo.nome) == 0) {
        printf("\nErro: o nome nao pode ficar vazio!\n");
        pausar();
        return;
    }

    printf("CPF (digite apenas os 11 numeros): ");
    lerTexto(novo.cpf, 100);
    if (strlen(novo.cpf) != 11 || somenteNumeros(novo.cpf) == 0) {
        printf("\nErro: o CPF deve ter exatamente 11 numeros!\n");
        pausar();
        return;
    }

    printf("Data de nascimento (digite 8 numeros, ex: 04072000): ");
    lerTexto(novo.nascimento, 100);
    if (strlen(novo.nascimento) != 8 || somenteNumeros(novo.nascimento) == 0) {
        printf("\nErro: a data deve ter 8 numeros (ddmmaaaa)!\n");
        pausar();
        return;
    }

    lerSexo(novo.sexo);

    printf("Telefone (digite apenas os 11 numeros com DDD): ");
    lerTexto(novo.telefone, 100);
    if (strlen(novo.telefone) != 11 || somenteNumeros(novo.telefone) == 0) {
        printf("\nErro: o telefone deve ter exatamente 11 numeros!\n");
        pausar();
        return;
    }

    printf("Endereco: ");
    lerTexto(novo.endereco, 100);
    if (strlen(novo.endereco) == 0) {
        printf("\nErro: o endereco nao pode ficar vazio!\n");
        pausar();
        return;
    }

    printf("Tipo sanguineo (ex: O+, A-, AB+): ");
    lerTexto(novo.tipoSanguineo, 100);
    if (strlen(novo.tipoSanguineo) == 0 || strlen(novo.tipoSanguineo) > 3) {
        printf("\nErro: o tipo sanguineo deve ter de 1 a 3 caracteres!\n");
        pausar();
        return;
    }

    lerConvenio(novo.convenio);

    printf("Contato de emergencia - Nome: ");
    lerTexto(novo.contatoNome, 100);
    if (strlen(novo.contatoNome) == 0) {
        printf("\nErro: o nome do contato nao pode ficar vazio!\n");
        pausar();
        return;
    }

    printf("Contato de emergencia - Telefone (11 numeros com DDD): ");
    lerTexto(novo.contatoTelefone, 100);
    if (strlen(novo.contatoTelefone) != 11 || somenteNumeros(novo.contatoTelefone) == 0) {
        printf("\nErro: o telefone do contato deve ter 11 numeros!\n");
        pausar();
        return;
    }

    lerAlergia(novo.alergia);

    novo.codigo = proximoCodigo;
    novo.ativo = 1;

    pacientes[totalPacientes] = novo;
    totalPacientes++;   
    proximoCodigo++;

    printf("\nPaciente cadastrado com sucesso! Codigo: %d\n", novo.codigo);
    pausar();
}

void listarPacientes() {
    limparTela();
    printf("===== LISTA DE PACIENTES ATIVOS =====\n\n");

    int encontrou = 0;

    for (int i = 0; i < totalPacientes; i++) {
        if (pacientes[i].ativo == 1) {
            mostrarPaciente(i);
            encontrou = 1;
        }
    }

    if (encontrou == 0) {
        printf("Nenhum paciente cadastrado.\n");
    }

    pausar();
}

void consultarPorCodigo() {
    limparTela();
    printf("===== CONSULTA POR CODIGO =====\n\n");

    int codigo;
    printf("Digite o codigo: ");
    scanf("%d", &codigo);
    getchar();

    int pos = buscarPorCodigo(codigo);

    if (pos == -1) {
        printf("\nPaciente nao encontrado.\n");
    } else {
        printf("\n");
        mostrarPaciente(pos);
    }

    pausar();
}

void consultarPorNome() {
    limparTela();
    printf("===== CONSULTA POR NOME =====\n\n");

    char busca[100];
    printf("Digite parte do nome: ");
    lerTexto(busca, 100);

    char nomeMinusculo[100];
    char buscaMinusculo[100];
    int j;

    for (j = 0; busca[j] != '\0'; j++) {
        buscaMinusculo[j] = tolower(busca[j]);
    }
    buscaMinusculo[j] = '\0';

    int encontrou = 0;

    for (int i = 0; i < totalPacientes; i++) {
        if (pacientes[i].ativo == 1) {

            for (j = 0; pacientes[i].nome[j] != '\0'; j++) {
                nomeMinusculo[j] = tolower(pacientes[i].nome[j]);
            }
            nomeMinusculo[j] = '\0';

            if (strstr(nomeMinusculo, buscaMinusculo) != NULL) {
                mostrarPaciente(i);
                encontrou = 1;
            }
        }
    }

    if (encontrou == 0) {
        printf("Nenhum paciente encontrado com esse nome.\n");
    }

    pausar();
}


void consultarPorCpf() {
    limparTela();
    printf("===== CONSULTA POR CPF =====\n\n");

    char cpf[100];
    printf("Digite o CPF (apenas os 11 numeros): ");
    lerTexto(cpf, 100);

    int encontrou = 0;

    for (int i = 0; i < totalPacientes; i++) {
        if (pacientes[i].ativo == 1 && strcmp(pacientes[i].cpf, cpf) == 0) {
            mostrarPaciente(i);
            encontrou = 1;
        }
    }

    if (encontrou == 0) {
        printf("Paciente nao encontrado.\n");
    }

    pausar();
}

void editarPaciente() {
    limparTela();
    printf("===== EDITAR PACIENTE =====\n\n");

    int codigo;
    printf("Digite o codigo do paciente: ");
    scanf("%d", &codigo);
    getchar(); /* limpa o ENTER que sobra */

    int pos = buscarPorCodigo(codigo);

    if (pos == -1) {
        printf("\nPaciente nao encontrado.\n");
        pausar();
        return;
    }

    printf("\nDados atuais:\n");
    mostrarPaciente(pos);

    printf("\nDigite os novos dados:\n\n");

    char nome[100];
    printf("Nome completo: ");
    lerTexto(nome, 100);
    if (strlen(nome) == 0) {
        printf("\nErro: o nome nao pode ficar vazio!\n");
        pausar();
        return;
    }

    char cpf[100];
    printf("CPF (digite apenas os 11 numeros): ");
    lerTexto(cpf, 100);
    if (strlen(cpf) != 11 || somenteNumeros(cpf) == 0) {
        printf("\nErro: o CPF deve ter exatamente 11 numeros!\n");
        pausar();
        return;
    }

    char nascimento[100];
    printf("Data de nascimento (digite 8 numeros, ex: 04072000): ");
    lerTexto(nascimento, 100);
    if (strlen(nascimento) != 8 || somenteNumeros(nascimento) == 0) {
        printf("\nErro: a data deve ter 8 numeros (ddmmaaaa)!\n");
        pausar();
        return;
    }

    char sexo[100];
    lerSexo(sexo);

    char telefone[100];
    printf("Telefone (digite apenas os 11 numeros com DDD): ");
    lerTexto(telefone, 100);
    if (strlen(telefone) != 11 || somenteNumeros(telefone) == 0) {
        printf("\nErro: o telefone deve ter exatamente 11 numeros!\n");
        pausar();
        return;
    }

    char endereco[100];
    printf("Endereco: ");
    lerTexto(endereco, 100);
    if (strlen(endereco) == 0) {
        printf("\nErro: o endereco nao pode ficar vazio!\n");
        pausar();
        return;
    }

    char tipoSanguineo[100];
    printf("Tipo sanguineo (ex: O+, A-, AB+): ");
    lerTexto(tipoSanguineo, 100);
    if (strlen(tipoSanguineo) == 0 || strlen(tipoSanguineo) > 3) {
        printf("\nErro: o tipo sanguineo deve ter de 1 a 3 caracteres!\n");
        pausar();
        return;
    }

    char convenio[100];
    lerConvenio(convenio);

    char contatoNome[100];
    printf("Contato de emergencia - Nome: ");
    lerTexto(contatoNome, 100);
    if (strlen(contatoNome) == 0) {
        printf("\nErro: o nome do contato nao pode ficar vazio!\n");
        pausar();
        return;
    }

    char contatoTelefone[100];
    printf("Contato de emergencia - Telefone (11 numeros com DDD): ");
    lerTexto(contatoTelefone, 100);
    if (strlen(contatoTelefone) != 11 || somenteNumeros(contatoTelefone) == 0) {
        printf("\nErro: o telefone do contato deve ter 11 numeros!\n");
        pausar();
        return;
    }

    char alergia[100];
    lerAlergia(alergia);

    strcpy(pacientes[pos].nome, nome);
    strcpy(pacientes[pos].cpf, cpf);
    strcpy(pacientes[pos].nascimento, nascimento);
    strcpy(pacientes[pos].sexo, sexo);
    strcpy(pacientes[pos].telefone, telefone);
    strcpy(pacientes[pos].endereco, endereco);
    strcpy(pacientes[pos].tipoSanguineo, tipoSanguineo);
    strcpy(pacientes[pos].convenio, convenio);
    strcpy(pacientes[pos].contatoNome, contatoNome);
    strcpy(pacientes[pos].contatoTelefone, contatoTelefone);
    strcpy(pacientes[pos].alergia, alergia);

    printf("\nDados atualizados com sucesso!\n");
    pausar();
}

void excluirPaciente() {
    limparTela();
    printf("===== EXCLUIR PACIENTE =====\n\n");

    int codigo;
    printf("Digite o codigo do paciente: ");
    scanf("%d", &codigo);
    getchar();

    int pos = buscarPorCodigo(codigo);

    if (pos == -1) {
        printf("\nPaciente nao encontrado.\n");
        pausar();
        return;
    }

    printf("\n");
    mostrarPaciente(pos);

    char confirma;
    printf("Tem certeza que deseja excluir? (S/N): ");
    scanf(" %c", &confirma);
    getchar();

    if (confirma == 'S' || confirma == 's') {
        pacientes[pos].ativo = 0;
        printf("\nPaciente excluido com sucesso.\n");
    } else {
        printf("\nExclusao cancelada.\n");
    }

    pausar();
}

int main() {
    int opcao;

    do {
        limparTela();
        printf("========================================\n");
        printf("     CLINICA SAUDE+ - PACIENTES\n");
        printf("========================================\n");
        printf("1 - Cadastrar novo paciente\n");
        printf("2 - Editar paciente\n");
        printf("3 - Excluir paciente\n");
        printf("4 - Consultar por codigo\n");
        printf("5 - Consultar por nome\n");
        printf("6 - Consultar por CPF\n");
        printf("7 - Listar todos os pacientes\n");
        printf("0 - Sair\n");
        printf("========================================\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);
        getchar();

        switch (opcao) {
            case 1:
                cadastrarPaciente();
                break;
            case 2:
                editarPaciente();
                break;
            case 3:
                excluirPaciente();
                break;
            case 4:
                consultarPorCodigo();
                break;
            case 5:
                consultarPorNome();
                break;
            case 6:
                consultarPorCpf();
                break;
            case 7:
                listarPacientes();
                break;
            case 0:
                printf("\nEncerrando o sistema... Ate logo!\n");
                break;
            default:
                printf("\nOpcao invalida! Tente novamente.\n");
                pausar();
        }

    } while (opcao != 0);

    return 0;
}
