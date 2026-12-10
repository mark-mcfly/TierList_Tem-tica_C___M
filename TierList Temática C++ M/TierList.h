#ifndef TIERLIST_H
#define TIERLIST_H

#include <vector>
#include <string>
#include "tier.h"

using namespace std;

class TierList {
private:
    vector<Tier> categorias;

public:
    TierList();

    void listarTierList() const;
    bool removerLivro(int codigo);
    int moverLivro(int codigo, int novaCategoria);
    int editarLivro(int codigo, string novoTitulo, string novoAutor, string novaDescricao);
    bool personalizarTier(int indiceTier, string novoNome, string novoDescricao, string novaCor);
    bool codigoJaExiste(int codigo) const;
    bool tituloExiste(string titulo, int codigoIgnorado = -1) const;
    void adicionarLivro(int indiceTier, const item& livro, bool mostrarMensagem = true);
    const std::vector<Tier>& getCategorias() const;
};

#endif