#ifndef ITEM_H
#define ITEM_H

#include <string>
using namespace std;

class item {
private:
    string titulo;
    string autor;
    string descricao;
    int codigo;

public:
    // Construtor
    item(string t, string a, string d, int c);

    // Metodos
    void exibir() const;
    void exibirRemovido() const;
    int getCodigo() const;
    string getTitulo() const;
    void editarLivro(string novoTitulo, string novoAutor, string novaDescricao);
    std::string getAutor() const;
    std::string getDescricao() const;

    
};

#endif
