# Sistema de Cadastro de Alunos e Professores

Projeto desenvolvido como trabalho prático final da disciplina de **Algoritmos e Estruturas de Dados I (AEDS I)**, utilizando a linguagem C++.

O programa permite cadastrar e gerenciar informações de alunos e professores, aplicando conceitos de Programação Orientada a Objetos.

## Funcionalidades

- Cadastro de alunos e professores;
- Listagem de pessoas cadastradas;
- Consulta de aniversariantes por mês;
- Busca por nome ou CPF;
- Exclusão de pessoas individualmente;
- Exclusão de todos os alunos ou professores;
- Contagem de alunos com nomes maiores que cinco letras;
- Armazenamento e recuperação dos dados em arquivo;
- Validação de informações e tratamento de exceções.

## Conceitos de POO utilizados

| Conceito | Aplicação no projeto |
|---|---|
| Classes e objetos | Organização dos dados e comportamentos |
| Herança | `Aluno` e `Professor` herdam de `Pessoa` |
| Composição | `Pessoa` possui um objeto da classe `Data` |
| Polimorfismo | Utilização de métodos virtuais |
| Encapsulamento | Organização e proteção dos atributos |
| Vetor de ponteiros | Armazenamento de diferentes tipos de pessoas |

## Estrutura das classes

- **Data:** representa a data de nascimento.
- **Pessoa:** classe base com informações comuns, como nome, CPF e data de nascimento.
- **Aluno:** classe derivada de `Pessoa`, com informações específicas do aluno, como matrícula.
- **Professor:** classe derivada de `Pessoa`, com informações específicas do professor, como titulação.

## Diagrama de Classes

O diagrama abaixo representa a estrutura do sistema e o relacionamento entre as classes `Data`, `Pessoa`, `Aluno` e `Professor`.

![Diagrama de Classes](Diagrama%20de%20Classes/diagrama.png)

[Visualizar ou baixar o diagrama em PDF](Diagrama%20de%20Classes/diagrama.pdf)

## Tecnologias utilizadas

- C++
- Programação Orientada a Objetos
- Manipulação de arquivos
- Estruturas de dados

## Armazenamento de dados

O sistema utiliza o arquivo `pessoas.txt` para armazenar os registros, permitindo recuperar os dados em execuções futuras.

## Objetivo acadêmico

Aplicar na prática os conceitos estudados em AEDS I, desenvolvendo um sistema em C++ que utiliza orientação a objetos para organizar e gerenciar cadastros de alunos e professores.

## Autoria

**- Eloiza Simões**

Trabalho prático desenvolvido para a disciplina de Algoritmos e Estruturas de Dados I (AEDS I).
