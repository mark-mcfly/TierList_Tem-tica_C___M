#ifndef TIER_H
#define TIER_H

#include <iostream>
#include <vector>
#include <string>
#include "item.h"

using namespace std;

class Tier {
private:
    string nome;
    string descricao;
    string cor;
    vector<item> livros;

public:
    Tier(string n, string desc, string c);

    void adicionarLivro(const item& livro);
    void listarLivros() const;
    bool removerLivro(int codigo, bool mostrarMensagem = true);
    bool buscarLivro(int codigo, item& livroEncontrado) const;
    bool editarLivro(int codigo, string novoTitulo, string novoAutor, string novaDescricao);
    bool tituloExiste(string titulo, int codigoIgnorado = -1) const;

    // Metodos de personalizacao
    void personalizar(string novoNome, string novaDescricao, string novaCor);
    string getNome() const;
    string getDescricao() const;
    string getCor() const;
    const std::vector<item>& getLivros() const;
};

#endif