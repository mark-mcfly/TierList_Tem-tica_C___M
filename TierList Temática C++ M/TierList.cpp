#include "TierList.h"
#include <iostream>
#include <cctype>

using namespace std;

static bool ehHexValido(const string& cor) {
    if (cor.size() != 7 || cor[0] != '#') {
        return false;
    }
    for (size_t i = 1; i < cor.size(); ++i) {
        if (!isxdigit(static_cast<unsigned char>(cor[i]))) {
            return false;
        }
    }
    return true;
}

static bool temConteudo(const string& texto) {
    return texto.find_first_not_of(" \t\r\n") != string::npos;
}

// Construtor da TierList
TierList::TierList() {
    categorias.emplace_back("S", "Obras-primas indispensaveis", "#f50000");
    categorias.emplace_back("A", "Excelentes leituras", "#f25c19");
    categorias.emplace_back("B", "Bons livros", "#f5e01d");
    categorias.emplace_back("C", "Leitura mediana", "#0c8a0c");
    categorias.emplace_back("D", "Nao recomendados", "#2896ad");
}

// Exibe todas as categorias
void TierList::listarTierList() const {
    cout << "\n===== TIERLIST DE LIVROS =====\n";

    for (const Tier& categoria : categorias) {
        categoria.listarLivros();
    }
}

void TierList::adicionarLivro(int indiceTier, const item& livro, bool mostrarMensagem) {
    if (livro.getCodigo() <= 0) {
        cout << "Erro: o codigo do livro deve ser maior que zero!\n";
        return;
    }

    if (!temConteudo(livro.getTitulo()) || !temConteudo(livro.getAutor()) || !temConteudo(livro.getDescricao())) {
        cout << "Erro: titulo, autor e descricao nao podem ficar vazios!\n";
        return;
    }

    if (codigoJaExiste(livro.getCodigo())) {
        cout << "Erro: ja existe um livro com o codigo " << livro.getCodigo() << "!\n";
        return;
    }

    if (tituloExiste(livro.getTitulo())) {
        cout << "Erro: o livro \"" << livro.getTitulo() << "\" ja esta cadastrado na TierList!\n";
        return;
    }

    if (indiceTier >= 0 && indiceTier < static_cast<int>(categorias.size())) {
        categorias[indiceTier].adicionarLivro(livro);
        if (mostrarMensagem) {
            cout << "Livro adicionado com sucesso!\n";
        }
    } else {
        cout << "Categoria invalida!\n";
    }
}

bool TierList::removerLivro(int codigo) {
    for (Tier& categoria : categorias) {
        if (categoria.removerLivro(codigo, true)) {
            return true;
        }
    }
    return false;
}

// Retornos: 0 = sucesso | 1 = categoria invalida | 2 = livro nao encontrado | 3 = ja esta nesse tier
int TierList::moverLivro(int codigo, int novaCategoria) {
    if (novaCategoria < 0 || novaCategoria >= static_cast<int>(categorias.size())) {
        return 1;
    }

    item livroEncontrado("", "", "", 0);

    for (int i = 0; i < static_cast<int>(categorias.size()); i++) {
        if (categorias[i].buscarLivro(codigo, livroEncontrado)) {
            if (i == novaCategoria) {
                return 3;
            }

            categorias[i].removerLivro(codigo, false);
            categorias[novaCategoria].adicionarLivro(livroEncontrado);
            return 0;
        }
    }

    return 2;
}

// Retornos: 0 = sucesso | 1 = livro nao encontrado | 2 = titulo ja pertence a outro livro | 3 = campo vazio
int TierList::editarLivro(int codigo, string novoTitulo, string novoAutor, string novaDescricao) {
    if (!temConteudo(novoTitulo) || !temConteudo(novoAutor) || !temConteudo(novaDescricao)) {
        return 3;
    }

    if (!codigoJaExiste(codigo)) {
        return 1;
    }

    if (tituloExiste(novoTitulo, codigo)) {
        return 2;
    }

    for (Tier& categoria : categorias) {
        if (categoria.editarLivro(codigo, novoTitulo, novoAutor, novaDescricao)) {
            return 0;
        }
    }

    return 1;
}

bool TierList::personalizarTier(int indiceTier, string novoNome, string novaDescricao, string novaCor) {
    if (indiceTier < 0 || indiceTier >= static_cast<int>(categorias.size())) {
        return false;
    }

    if (!temConteudo(novoNome) || !temConteudo(novaDescricao) || !ehHexValido(novaCor)) {
        return false;
    }

    categorias[indiceTier].personalizar(novoNome, novaDescricao, novaCor);
    return true;
}

bool TierList::tituloExiste(string titulo, int codigoIgnorado) const {
    for (const Tier& categoria : categorias) {
        if (categoria.tituloExiste(titulo, codigoIgnorado)) {
            return true;
        }
    }
    return false;
}

bool TierList::codigoJaExiste(int codigo) const {
    item temp("", "", "", 0);

    for (const Tier& categoria : categorias) {
        if (categoria.buscarLivro(codigo, temp)) {
            return true;
        }
    }

    return false;
}

const vector<Tier>& TierList::getCategorias() const {
    return categorias;
}