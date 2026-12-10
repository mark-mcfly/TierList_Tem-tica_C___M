#include "item.h"
#include <iostream>
using namespace std;

// Construtor da classe item
item::item(string t, string a, string d, int c) {
    titulo = t;
    autor = a;
    descricao = d;
    codigo = c;
}

// Exibe as informacoes do livro
void item::exibir() const {
    cout << "Titulo: " << titulo << endl;
    cout << "Autor: " << autor << endl;
    cout << "Descricao: " << descricao << endl;
    cout << "Codigo: " << codigo << endl;
}
void item::exibirRemovido() const {
    cout<< titulo <<endl;
    cout<<"Autor:"<< autor <<endl;
}
// Atualiza os dados do livro mantendo o codigo
void item::editarLivro(string novoTitulo, string novoAutor, string novaDescricao) {
    titulo = novoTitulo;
    autor = novoAutor;
    descricao = novaDescricao;
}

// Retorna o codigo do livro
int item::getCodigo() const {
    return codigo;
}
string item::getTitulo() const {
    return titulo;
}
string item::getAutor() const {
    return autor;
}

string item::getDescricao() const {
    return descricao;
}