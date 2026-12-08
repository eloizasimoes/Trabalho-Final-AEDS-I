/*
 * Trabalho Pratico Final - Algoritmos e Estruturas de Dados I
 * Cadastro de pessoas (Professores e Alunos) em C++ orientado a objetos.
 *
 * Aluno: Eloiza Simões
 *
 * Conceitos aplicados:
 *  - Abstracao e encapsulamento: classes Data e Pessoa
 *  - Generalizacao (heranca): Aluno e Professor derivam de Pessoa
 *  - Polimorfismo: um unico vetor de Pessoa* guarda alunos e professores
 *  - Tratamento de excecoes: falta de memoria (bad_alloc), limite do vetor
 *    e falha de arquivo
 *  - Persistencia: o vetor e gravado em "pessoas.txt" ao sair e lido ao iniciar
 */

#include <iostream>
#include <string>
#include <fstream>
#include <new>        // bad_alloc
#include <stdexcept>  // runtime_error, logic_error
#include <cstdlib>    // exit
using namespace std;

// ======================= FUNCAO AUXILIAR DE ENTRADA =======================

/*
 * Le uma linha do teclado e a converte em inteiro.
 * Retorna -1 se o texto digitado nao for um numero.
 * Ler sempre linha a linha evita sobras de '\n' no buffer (problema de
 * misturar cin >> com getline).
 */
int lerInteiro() {
    string linha;
    int valor = -1;

    if (!getline(cin, linha)) {
        cout << "\nEntrada encerrada.\n";
        exit(0);
    }

    try {
        valor = stoi(linha);
    } catch (logic_error& e) {
        valor = -1;
    }

    return valor;
}

// ======================= CLASSE DATA =======================

class Data {
private:
    int dia;
    int mes;
    int ano;

public:
    Data();
    Data(int dia, int mes, int ano);

    bool setDia(int dia);
    bool setMes(int mes);
    void setAno(int ano);
    bool setData(int dia, int mes, int ano);

    int getDia();
    int getMes();
    int getAno();

    bool anoBissexto();
    bool dataValida();
    string mesExtenso();
    int diasMes();
    bool mesIgual(int mes);

    void escrevaData();
    void leiaData();
};

// ======================= IMPLEMENTACAO DATA =======================

Data::Data() {
    this->dia = 0;
    this->mes = 0;
    this->ano = 0;
}

Data::Data(int dia, int mes, int ano) {
    this->dia = 0;
    this->mes = 0;
    this->ano = 0;

    setData(dia, mes, ano);
}

bool Data::setDia(int dia) {
    bool valido = true;

    if (dia < 1 || dia > 31) {
        valido = false;
    } else {
        this->dia = dia;
    }

    return valido;
}

bool Data::setMes(int mes) {
    bool valido = true;

    if (mes < 1 || mes > 12) {
        valido = false;
    } else {
        this->mes = mes;
    }

    return valido;
}

void Data::setAno(int ano) {
    this->ano = ano;
}

bool Data::setData(int dia, int mes, int ano) {
    int diaAnterior = this->dia;
    int mesAnterior = this->mes;
    int anoAnterior = this->ano;

    bool diaValido = setDia(dia);
    bool mesValido = setMes(mes);

    setAno(ano);

    bool valido = false;

    if (diaValido && mesValido && dataValida()) {
        valido = true;
    } else {
        // Data invalida: restaura os valores anteriores
        this->dia = diaAnterior;
        this->mes = mesAnterior;
        this->ano = anoAnterior;
    }

    return valido;
}

int Data::getDia() {
    return this->dia;
}

int Data::getMes() {
    return this->mes;
}

int Data::getAno() {
    return this->ano;
}

bool Data::anoBissexto() {
    bool bissexto = false;

    if (this->ano % 400 == 0) {
        bissexto = true;
    } else if (this->ano % 4 == 0 && this->ano % 100 != 0) {
        bissexto = true;
    }

    return bissexto;
}

int Data::diasMes() {
    int quantidadeDias;

    switch (this->mes) {
        case 4:
        case 6:
        case 9:
        case 11:
            quantidadeDias = 30;
            break;

        case 2:
            if (anoBissexto()) {
                quantidadeDias = 29;
            } else {
                quantidadeDias = 28;
            }
            break;

        default:
            quantidadeDias = 31;
    }

    return quantidadeDias;
}

bool Data::dataValida() {
    bool valido = true;

    if (this->ano < 1) {
        valido = false;
    } else if (this->mes < 1 || this->mes > 12) {
        valido = false;
    } else if (this->dia < 1 || this->dia > diasMes()) {
        valido = false;
    }

    return valido;
}

string Data::mesExtenso() {
    string meses[] = {
        "janeiro", "fevereiro", "marco", "abril",
        "maio", "junho", "julho", "agosto",
        "setembro", "outubro", "novembro", "dezembro"
    };

    string nomeMes = "";

    if (this->mes >= 1 && this->mes <= 12) {
        nomeMes = meses[this->mes - 1];
    }

    return nomeMes;
}

/*
 * Verifica se o mes desta data e igual ao mes recebido por parametro.
 * Retorna verdadeiro se forem iguais, falso caso contrario.
 */
bool Data::mesIgual(int mes) {
    return this->mes == mes;
}

void Data::escrevaData() {
    cout << this->dia << "/" << this->mes << "/" << this->ano;
}

void Data::leiaData() {
    int diaDigitado;
    int mesDigitado;
    int anoDigitado;
    bool entradaValida = false;

    do {
        cout << "Dia: ";
        diaDigitado = lerInteiro();

        cout << "Mes: ";
        mesDigitado = lerInteiro();

        cout << "Ano: ";
        anoDigitado = lerInteiro();

        entradaValida = setData(diaDigitado, mesDigitado, anoDigitado);

        if (!entradaValida) {
            cout << "Data invalida! Tente novamente.\n";
        }

    } while (!entradaValida);
}

// ======================= CLASSE PESSOA =======================

class Pessoa {
private:
    string nome;
    string cpf;
    Data nascimento;

public:
    Pessoa();
    Pessoa(string nome, string cpf, int dia, int mes, int ano);
    virtual ~Pessoa();

    void setNome(string nome);
    string getNome();

    bool cpfValido(string cpf);
    bool setCpf(string cpf);
    string getCpf();

    bool setNascimento(int dia, int mes, int ano);
    Data getNascimento();

    void leiaNome();
    void escrevaNome();
    void leiaCpf();
    void escrevaCpf();

    // Metodos polimorficos: cada classe derivada os especializa
    virtual void leiaPessoa();
    virtual void escrevaPessoa();
    virtual string getTipo();
    virtual string extraLinha();

    string paraLinha();
};

// ======================= IMPLEMENTACAO PESSOA =======================

Pessoa::Pessoa() {
    this->nome = "";
    this->cpf = "";
    this->nascimento = Data();
}

Pessoa::Pessoa(string nome, string cpf, int dia, int mes, int ano) {
    this->nome = "";
    this->cpf = "";
    this->nascimento = Data();

    setNome(nome);
    setCpf(cpf);
    setNascimento(dia, mes, ano);
}

Pessoa::~Pessoa() {
}

void Pessoa::setNome(string nome) {
    // O ponto e virgula e o separador do arquivo de persistencia
    for (char& c : nome) {
        if (c == ';') {
            c = ' ';
        }
    }
    this->nome = nome;
}

string Pessoa::getNome() {
    return this->nome;
}

bool Pessoa::cpfValido(string cpf) {
    bool valido = true;

    if (cpf.length() != 11) {
        valido = false;
    } else {
        for (char c : cpf) {
            if (c < '0' || c > '9') {
                valido = false;
            }
        }
    }

    return valido;
}

bool Pessoa::setCpf(string cpf) {
    bool valido = cpfValido(cpf);

    if (valido) {
        this->cpf = cpf;
    }

    return valido;
}

string Pessoa::getCpf() {
    return this->cpf;
}

bool Pessoa::setNascimento(int dia, int mes, int ano) {
    return this->nascimento.setData(dia, mes, ano);
}

Data Pessoa::getNascimento() {
    return this->nascimento;
}

void Pessoa::leiaNome() {
    string nomeDigitado;

    do {
        cout << "Nome: ";
        getline(cin, nomeDigitado);

        if (nomeDigitado == "") {
            cout << "O nome nao pode ficar vazio.\n";
        }
    } while (nomeDigitado == "");

    setNome(nomeDigitado);
}

void Pessoa::escrevaNome() {
    cout << this->nome;
}

void Pessoa::leiaCpf() {
    string cpfDigitado;
    bool entradaValida = false;

    do {
        cout << "CPF (11 digitos, so numeros): ";
        getline(cin, cpfDigitado);

        entradaValida = setCpf(cpfDigitado);

        if (!entradaValida) {
            cout << "CPF invalido! Tente novamente.\n";
        }

    } while (!entradaValida);
}

void Pessoa::escrevaCpf() {
    cout << this->cpf;
}

void Pessoa::leiaPessoa() {
    leiaNome();
    leiaCpf();

    cout << "Data de nascimento:\n";
    this->nascimento.leiaData();
}

// Nao imprime quebra de linha: as classes derivadas complementam a linha
void Pessoa::escrevaPessoa() {
    cout << "Nome: ";
    escrevaNome();

    cout << " | CPF: ";
    escrevaCpf();

    cout << " | Nascimento: ";
    this->nascimento.escrevaData();
}

string Pessoa::getTipo() {
    return "Pessoa";
}

string Pessoa::extraLinha() {
    return "";
}

/*
 * Gera a linha gravada no arquivo de persistencia:
 * tipo;nome;cpf;dia;mes;ano;dado-especifico
 */
string Pessoa::paraLinha() {
    return getTipo() + ";" + this->nome + ";" + this->cpf + ";" +
           to_string(this->nascimento.getDia()) + ";" +
           to_string(this->nascimento.getMes()) + ";" +
           to_string(this->nascimento.getAno()) + ";" +
           extraLinha();
}

// ======================= CLASSE ALUNO =======================

class Aluno : public Pessoa {
private:
    int matricula;

public:
    static int quantidade;  // numero de instancias de Aluno

    Aluno();
    Aluno(string nome, string cpf, int dia, int mes, int ano, int matricula);
    ~Aluno();

    bool setMatricula(int matricula);
    int getMatricula();

    bool nomeMaiorQue(int letras);
    void leiaNomeNascimento();

    // Operacoes sobre um vetor de ponteiros para 5 alunos
    static const int TURMA = 5;
    static void lerTurma(Aluno* (&turma)[TURMA]);
    static int contarNomesLongos(Aluno* (&turma)[TURMA]);

    void leiaPessoa();
    void escrevaPessoa();
    string getTipo();
    string extraLinha();
};

int Aluno::quantidade = 0;

Aluno::Aluno() : Pessoa() {
    this->matricula = 0;
    quantidade++;
}

Aluno::Aluno(string nome, string cpf, int dia, int mes, int ano, int matricula)
    : Pessoa(nome, cpf, dia, mes, ano) {
    this->matricula = 0;
    setMatricula(matricula);
    quantidade++;
}

Aluno::~Aluno() {
    quantidade--;
}

bool Aluno::setMatricula(int matricula) {
    bool valido = false;

    if (matricula > 0) {
        this->matricula = matricula;
        valido = true;
    }

    return valido;
}

int Aluno::getMatricula() {
    return this->matricula;
}

/*
 * Verifica se o nome do aluno tem mais de "letras" letras.
 * Espacos nao contam e acentos (UTF-8, 2 bytes) contam como uma letra.
 */
bool Aluno::nomeMaiorQue(int letras) {
    string nome = getNome();
    int contador = 0;

    for (char c : nome) {
        bool continuacaoUtf8 = (c & 0xC0) == 0x80;

        if (c != ' ' && !continuacaoUtf8) {
            contador++;
        }
    }

    return contador > letras;
}

// Le apenas o nome e a data de nascimento do aluno
void Aluno::leiaNomeNascimento() {
    leiaNome();

    cout << "Data de nascimento:\n";
    Data nascimento;
    nascimento.leiaData();
    setNascimento(nascimento.getDia(), nascimento.getMes(), nascimento.getAno());
}

/*
 * Le um vetor de ponteiros para 5 alunos (nome e data de nascimento).
 * for-each com referencia ao ponteiro (Aluno*&), para que o new
 * fique gravado no vetor. Em caso de falta de memoria, avisa e
 * as posicoes restantes ficam nullptr.
 */
void Aluno::lerTurma(Aluno* (&turma)[TURMA]) {
    for (Aluno*& a : turma) {
        a = nullptr;
    }

    int numero = 1;

    try {
        for (Aluno*& a : turma) {
            a = new Aluno();

            cout << "\n--- Aluno " << numero << " ---\n";
            a->leiaNomeNascimento();
            numero++;
        }
    } catch (bad_alloc& e) {
        cout << "\nMemoria insuficiente: limite de recursos atingido.\n";
    }
}

/*
 * Retorna quantos alunos do vetor tem nome com mais de 5 letras.
 * Percorre o vetor com for-each.
 */
int Aluno::contarNomesLongos(Aluno* (&turma)[TURMA]) {
    int quantos = 0;

    for (Aluno* a : turma) {
        if (a != nullptr && a->nomeMaiorQue(5)) {
            quantos++;
        }
    }

    return quantos;
}

void Aluno::leiaPessoa() {
    Pessoa::leiaPessoa();

    bool entradaValida = false;

    do {
        cout << "Matricula (numero positivo): ";
        entradaValida = setMatricula(lerInteiro());

        if (!entradaValida) {
            cout << "Matricula invalida! Tente novamente.\n";
        }

    } while (!entradaValida);
}

void Aluno::escrevaPessoa() {
    cout << "[Aluno] ";
    Pessoa::escrevaPessoa();
    cout << " | Matricula: " << this->matricula;
}

string Aluno::getTipo() {
    return "Aluno";
}

string Aluno::extraLinha() {
    return to_string(this->matricula);
}

// ======================= CLASSE PROFESSOR =======================

class Professor : public Pessoa {
private:
    string titulacao;  // "Especialista", "Mestre" ou "Doutor"

public:
    static int quantidade;  // numero de instancias de Professor

    Professor();
    Professor(string nome, string cpf, int dia, int mes, int ano, string titulacao);
    ~Professor();

    bool setTitulacao(string titulacao);
    string getTitulacao();

    void leiaPessoa();
    void escrevaPessoa();
    string getTipo();
    string extraLinha();
};

int Professor::quantidade = 0;

Professor::Professor() : Pessoa() {
    this->titulacao = "";
    quantidade++;
}

Professor::Professor(string nome, string cpf, int dia, int mes, int ano, string titulacao)
    : Pessoa(nome, cpf, dia, mes, ano) {
    this->titulacao = "";
    setTitulacao(titulacao);
    quantidade++;
}

Professor::~Professor() {
    quantidade--;
}

bool Professor::setTitulacao(string titulacao) {
    bool valido = false;

    if (titulacao == "Especialista" || titulacao == "Mestre" || titulacao == "Doutor") {
        this->titulacao = titulacao;
        valido = true;
    }

    return valido;
}

string Professor::getTitulacao() {
    return this->titulacao;
}

void Professor::leiaPessoa() {
    Pessoa::leiaPessoa();

    bool entradaValida = false;

    do {
        cout << "Titulacao (1-Especialista, 2-Mestre, 3-Doutor): ";
        int opcao = lerInteiro();

        switch (opcao) {
            case 1: entradaValida = setTitulacao("Especialista"); break;
            case 2: entradaValida = setTitulacao("Mestre"); break;
            case 3: entradaValida = setTitulacao("Doutor"); break;
            default: entradaValida = false;
        }

        if (!entradaValida) {
            cout << "Opcao invalida! Tente novamente.\n";
        }

    } while (!entradaValida);
}

void Professor::escrevaPessoa() {
    cout << "[Professor] ";
    Pessoa::escrevaPessoa();
    cout << " | Titulacao: " << this->titulacao;
}

string Professor::getTipo() {
    return "Professor";
}

string Professor::extraLinha() {
    return this->titulacao;
}

// ======================= VETOR UNICO DE PESSOAS =======================

const int MAX = 100;
const string ARQUIVO = "pessoas.txt";

Pessoa* pessoas[MAX];  // professores e alunos no mesmo vetor (polimorfismo)
int TAM = 0;           // tamanho logico do vetor
int mesPesquisado = 0; // mes informado na opcao 3.1

// ======================= FUNCOES DO VETOR =======================

/*
 * Procura uma pessoa pelo CPF. Se tipo for informado ("Aluno" ou
 * "Professor"), considera apenas pessoas daquele tipo.
 * Retorna a posicao no vetor ou -1 se nao encontrar.
 */
int buscarIndice(string cpf, string tipo) {
    int indice = -1;
    int posicao = 0;

    for (Pessoa* p : pessoas) {
        if (p != nullptr && indice == -1 && p->getCpf() == cpf &&
            (tipo == "" || p->getTipo() == tipo)) {
            indice = posicao;
        }
        posicao++;
    }

    return indice;
}

/*
 * Cadastra um Professor ou um Aluno. Em caso de falta de memoria
 * (bad_alloc) ou de vetor cheio, avisa o usuario e retorna false,
 * para que o fluxo volte ao menu principal. Retorna true nos demais casos.
 */
bool cadastrarPessoa(string tipo) {
    Pessoa* nova = nullptr;
    bool semFalhaDeRecurso = true;

    try {
        if (TAM >= MAX) {
            throw runtime_error("Limite de cadastros atingido.");
        }

        if (tipo == "Professor") {
            nova = new Professor();
        } else {
            nova = new Aluno();
        }

        nova->leiaPessoa();

        if (buscarIndice(nova->getCpf(), "") != -1) {
            cout << "\nJa existe uma pessoa cadastrada com este CPF.\n";
            delete nova;
        } else {
            pessoas[TAM] = nova;
            TAM++;
            cout << "\n" << tipo << " cadastrado com sucesso!\n";
        }

    } catch (bad_alloc& e) {
        cout << "\nMemoria insuficiente: limite de recursos atingido. Cadastro cancelado.\n";
        semFalhaDeRecurso = false;
    } catch (runtime_error& e) {
        cout << "\n" << e.what() << " Retornando ao menu principal.\n";
        semFalhaDeRecurso = false;
    }

    return semFalhaDeRecurso;
}

/*
 * Lista as pessoas do vetor. Se tipo for vazio, lista todas;
 * senao, apenas as do tipo informado.
 */
void listar(string tipo) {
    bool achou = false;

    // for-each: varre todo o vetor; posicoes sem objeto sao nullptr
    for (Pessoa* p : pessoas) {
        if (p != nullptr && (tipo == "" || p->getTipo() == tipo)) {
            p->escrevaPessoa();  // polimorfismo: executa a versao do objeto real
            cout << "\n";
            achou = true;
        }
    }

    if (!achou) {
        cout << "\nNenhuma pessoa encontrada.\n";
    }
}

/*
 * Lista nome e dia/mes dos aniversariantes do mes informado.
 * Se tipo for vazio, lista professores e alunos juntos.
 */
void listarAniversariantes(int mes, string tipo) {
    bool achou = false;

    for (Pessoa* p : pessoas) {
        if (p != nullptr && (tipo == "" || p->getTipo() == tipo)) {
            Data nascimento = p->getNascimento();

            if (nascimento.mesIgual(mes)) {
                cout << p->getNome() << " - " << nascimento.getDia() << "/"
                     << nascimento.getMes() << " (" << p->getTipo() << ")\n";
                achou = true;
            }
        }
    }

    if (!achou) {
        cout << "\nNenhum aniversariante encontrado no mes " << mes << ".\n";
    }
}

// Pesquisa por trecho do nome (diferencia maiusculas de minusculas)
void pesquisarPorNome(string tipo) {
    string nome;
    bool achou = false;

    cout << "Nome (ou parte dele): ";
    getline(cin, nome);

    for (Pessoa* p : pessoas) {
        if (p != nullptr && p->getTipo() == tipo &&
            p->getNome().find(nome) != string::npos) {
            p->escrevaPessoa();
            cout << "\n";
            achou = true;
        }
    }

    if (!achou) {
        cout << "\nNenhum " << tipo << " encontrado com esse nome.\n";
    }
}

void pesquisarPorCpf(string tipo) {
    string cpf;

    cout << "CPF: ";
    getline(cin, cpf);

    int indice = buscarIndice(cpf, tipo);

    if (indice == -1) {
        cout << "\nNenhum " << tipo << " encontrado com esse CPF.\n";
    } else {
        pessoas[indice]->escrevaPessoa();
        cout << "\n";
    }
}

/*
 * Exclui uma pessoa pelo CPF. Os elementos seguintes sao deslocados
 * uma posicao para a esquerda (shift -1) e o tamanho logico diminui.
 */
void excluirPorCpf(string tipo) {
    string cpf;

    cout << "CPF: ";
    getline(cin, cpf);

    int indice = buscarIndice(cpf, tipo);

    if (indice == -1) {
        cout << "\nNenhum " << tipo << " encontrado com esse CPF.\n";
    } else {
        delete pessoas[indice];

        for (int i = indice; i < TAM - 1; i++) {
            pessoas[i] = pessoas[i + 1];
        }

        pessoas[TAM - 1] = nullptr;
        TAM--;

        cout << "\n" << tipo << " excluido com sucesso.\n";
    }
}

/*
 * Exclui todas as pessoas de um tipo, compactando o vetor.
 */
void excluirTodos(string tipo) {
    int destino = 0;
    int excluidos = 0;

    for (Pessoa*& p : pessoas) {
        if (p != nullptr) {
            Pessoa* atual = p;
            p = nullptr;  // esvazia a posicao; quem fica e regravado em "destino"

            if (atual->getTipo() == tipo) {
                delete atual;
                excluidos++;
            } else {
                pessoas[destino] = atual;
                destino++;
            }
        }
    }

    TAM = destino;

    cout << "\n" << excluidos << " registro(s) de " << tipo << " excluido(s).\n";
}

// Libera toda a memoria alocada com new
void liberarMemoria() {
    for (Pessoa*& p : pessoas) {
        delete p;
        p = nullptr;
    }
    TAM = 0;
}

// ======================= PERSISTENCIA =======================

/*
 * Grava o vetor em arquivo texto, uma pessoa por linha.
 * Lanca runtime_error se o arquivo nao puder ser aberto.
 */
void salvarArquivo() {
    ofstream arquivo(ARQUIVO);

    if (!arquivo.is_open()) {
        throw runtime_error("Nao foi possivel gravar o arquivo " + ARQUIVO);
    }

    for (Pessoa* p : pessoas) {
        if (p != nullptr) {
            arquivo << p->paraLinha() << "\n";
        }
    }

    arquivo.close();
}

/*
 * Cria um Aluno ou Professor a partir de uma linha do arquivo.
 * Retorna nullptr se a linha estiver mal formada.
 */
Pessoa* criarDeLinha(string linha) {
    string campos[7];
    int quantidadeCampos = 0;
    size_t inicio = 0;

    while (quantidadeCampos < 7) {
        size_t posicao = linha.find(';', inicio);

        if (posicao == string::npos) {
            campos[quantidadeCampos] = linha.substr(inicio);
            quantidadeCampos++;
            break;
        }

        campos[quantidadeCampos] = linha.substr(inicio, posicao - inicio);
        quantidadeCampos++;
        inicio = posicao + 1;
    }

    Pessoa* pessoa = nullptr;

    if (quantidadeCampos == 7) {
        try {
            int dia = stoi(campos[3]);
            int mes = stoi(campos[4]);
            int ano = stoi(campos[5]);

            if (campos[0] == "Aluno") {
                int matricula = stoi(campos[6]);
                pessoa = new Aluno(campos[1], campos[2], dia, mes, ano, matricula);
            } else if (campos[0] == "Professor") {
                pessoa = new Professor(campos[1], campos[2], dia, mes, ano, campos[6]);
            }
        } catch (logic_error& e) {
            pessoa = nullptr;  // numero invalido na linha: ignora o registro
        }

        // Descarta registros que nao passaram na validacao
        if (pessoa != nullptr && pessoa->getCpf() == "") {
            delete pessoa;
            pessoa = nullptr;
        }
    }

    return pessoa;
}

// Carrega o vetor a partir do arquivo (se ele existir)
void carregarArquivo() {
    ifstream arquivo(ARQUIVO);

    // Primeira execucao: se o arquivo ainda nao existe, nada a carregar
    if (arquivo.is_open()) {
        string linha;

        try {
            while (getline(arquivo, linha) && TAM < MAX) {
                if (linha != "") {
                    Pessoa* pessoa = criarDeLinha(linha);

                    if (pessoa != nullptr) {
                        pessoas[TAM] = pessoa;
                        TAM++;
                    }
                }
            }
        } catch (bad_alloc& e) {
            cout << "Memoria insuficiente ao carregar o arquivo. "
                 << "Continuando com " << TAM << " registro(s).\n";
        }

        arquivo.close();
    }
}

// ======================= MENUS =======================

void menuCadastrar() {
    int opcao;

    do {
        cout << "\n--- 1 - CADASTRAR UMA PESSOA ---\n";
        cout << "0 - Voltar ao menu anterior\n";
        cout << "1 - Cadastrar Professor\n";
        cout << "2 - Cadastrar Aluno\n";
        cout << "Opcao: ";
        opcao = lerInteiro();

        switch (opcao) {
            case 0: break;
            case 1:
                if (!cadastrarPessoa("Professor")) {
                    opcao = 0;  // falha de recurso: volta ao menu principal
                }
                break;
            case 2:
                if (!cadastrarPessoa("Aluno")) {
                    opcao = 0;
                }
                break;
            default: cout << "Opcao invalida!\n";
        }
    } while (opcao != 0);
}

void menuListar() {
    int opcao;

    do {
        cout << "\n--- 2 - LISTAR TODAS AS PESSOAS ---\n";
        cout << "0 - Voltar ao menu anterior\n";
        cout << "1 - Listar Professores\n";
        cout << "2 - Listar Alunos\n";
        cout << "3 - Listar todos (Professores e Alunos)\n";
        cout << "Opcao: ";
        opcao = lerInteiro();

        switch (opcao) {
            case 0: break;
            case 1: listar("Professor"); break;
            case 2: listar("Aluno"); break;
            case 3: listar(""); break;
            default: cout << "Opcao invalida!\n";
        }
    } while (opcao != 0);
}

// Pede o mes ao usuario (1..12) ate receber um valor valido
void informarMes() {
    int mes;

    do {
        cout << "Mes a ser pesquisado (1..12): ";
        mes = lerInteiro();

        if (mes < 1 || mes > 12) {
            cout << "Mes invalido!\n";
        }
    } while (mes < 1 || mes > 12);

    mesPesquisado = mes;
}

void menuAniversariantes() {
    int opcao;

    do {
        cout << "\n--- 3 - ANIVERSARIANTES DO MES ---\n";
        cout << "0 - Voltar ao menu anterior\n";
        cout << "1 - Informar o mes a ser pesquisado";
        if (mesPesquisado != 0) {
            cout << " (atual: " << mesPesquisado << ")";
        }
        cout << "\n";
        cout << "2 - Listar os aniversariantes do mes (Professores e Alunos)\n";
        cout << "3 - Listar os Professores aniversariantes do mes\n";
        cout << "4 - Listar os Alunos aniversariantes do mes\n";
        cout << "Opcao: ";
        opcao = lerInteiro();

        if (opcao >= 2 && opcao <= 4 && mesPesquisado == 0) {
            informarMes();
        }

        switch (opcao) {
            case 0: break;
            case 1: informarMes(); break;
            case 2: listarAniversariantes(mesPesquisado, ""); break;
            case 3: listarAniversariantes(mesPesquisado, "Professor"); break;
            case 4: listarAniversariantes(mesPesquisado, "Aluno"); break;
            default: cout << "Opcao invalida!\n";
        }
    } while (opcao != 0);
}

void menuPesquisarNome() {
    int opcao;

    do {
        cout << "\n--- 4 - PESQUISAR POR NOME ---\n";
        cout << "0 - Voltar ao menu anterior\n";
        cout << "1 - Pesquisar Professores por nome\n";
        cout << "2 - Pesquisar Alunos por nome\n";
        cout << "Opcao: ";
        opcao = lerInteiro();

        switch (opcao) {
            case 0: break;
            case 1: pesquisarPorNome("Professor"); break;
            case 2: pesquisarPorNome("Aluno"); break;
            default: cout << "Opcao invalida!\n";
        }
    } while (opcao != 0);
}

void menuPesquisarCpf() {
    int opcao;

    do {
        cout << "\n--- 5 - PESQUISAR POR CPF ---\n";
        cout << "0 - Voltar ao menu anterior\n";
        cout << "1 - Pesquisar Professores por CPF\n";
        cout << "2 - Pesquisar Alunos por CPF\n";
        cout << "Opcao: ";
        opcao = lerInteiro();

        switch (opcao) {
            case 0: break;
            case 1: pesquisarPorCpf("Professor"); break;
            case 2: pesquisarPorCpf("Aluno"); break;
            default: cout << "Opcao invalida!\n";
        }
    } while (opcao != 0);
}

void menuExcluir() {
    int opcao;

    do {
        cout << "\n--- 6 - EXCLUIR PESSOA ---\n";
        cout << "0 - Voltar ao menu anterior\n";
        cout << "1 - Excluir Professor (pelo CPF)\n";
        cout << "2 - Excluir Aluno (pelo CPF)\n";
        cout << "Opcao: ";
        opcao = lerInteiro();

        switch (opcao) {
            case 0: break;
            case 1: excluirPorCpf("Professor"); break;
            case 2: excluirPorCpf("Aluno"); break;
            default: cout << "Opcao invalida!\n";
        }
    } while (opcao != 0);
}

void menuApagarTodos() {
    int opcao;

    do {
        cout << "\n--- 7 - APAGAR TODAS AS PESSOAS CADASTRADAS ---\n";
        cout << "0 - Voltar ao menu anterior\n";
        cout << "1 - Excluir todos os Professores\n";
        cout << "2 - Excluir todos os Alunos\n";
        cout << "Opcao: ";
        opcao = lerInteiro();

        switch (opcao) {
            case 0: break;
            case 1: excluirTodos("Professor"); break;
            case 2: excluirTodos("Aluno"); break;
            default: cout << "Opcao invalida!\n";
        }
    } while (opcao != 0);
}

void menuPrincipal() {
    int opcao;

    do {
        cout << "\n=========== MENU PRINCIPAL ===========\n";
        cout << "Cadastrados: " << TAM << " (Professores: " << Professor::quantidade
             << ", Alunos: " << Aluno::quantidade << ")\n";
        cout << "0 - Sair do programa\n";
        cout << "1 - Cadastrar uma pessoa\n";
        cout << "2 - Listar todas as pessoas\n";
        cout << "3 - Aniversariantes do mes\n";
        cout << "4 - Pesquisar por nome\n";
        cout << "5 - Pesquisar por CPF\n";
        cout << "6 - Excluir pessoa\n";
        cout << "7 - Apagar todas as pessoas cadastradas\n";
        cout << "Opcao: ";
        opcao = lerInteiro();

        switch (opcao) {
            case 0: break;
            case 1: menuCadastrar(); break;
            case 2: menuListar(); break;
            case 3: menuAniversariantes(); break;
            case 4: menuPesquisarNome(); break;
            case 5: menuPesquisarCpf(); break;
            case 6: menuExcluir(); break;
            case 7: menuApagarTodos(); break;
            default: cout << "Opcao invalida!\n";
        }
    } while (opcao != 0);

    // Ao sair: grava os dados em arquivo
    try {
        salvarArquivo();
        cout << "\nDados gravados em " << ARQUIVO << ".\n";
    } catch (runtime_error& e) {
        cout << "\n" << e.what() << "\n";
    }
}

// ======================= PROGRAMA PRINCIPAL =======================

int main() {
    carregarArquivo();  // ao iniciar: carrega os dados gravados
    menuPrincipal();
    liberarMemoria();

    cout << "Programa encerrado.\n";
    return 0;
}
