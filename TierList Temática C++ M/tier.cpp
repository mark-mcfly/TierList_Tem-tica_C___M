#include "tier.h"
#include <cctype>

// Normaliza texto removendo espacos nas pontas e convertendo letras para minusculo
static string normalizarTexto(const string& texto) {
    size_t inicio = texto.find_first_not_of(" \t\r\n");
    if (inicio == string::npos) {
        return "";
    }
    size_t fim = texto.find_last_not_of(" \t\r\n");
    string limpo = texto.substr(inicio, fim - inicio + 1);

    for (size_t i = 0; i < limpo.size(); ++i) {
        limpo[i] = static_cast<char>(tolower(static_cast<unsigned char>(limpo[i])));
    }
    return limpo;
}

// Construtor
Tier::Tier(string n, string desc, string c) {
    nome = n;
    descricao = desc;
    cor = c;
}

// Adiciona um livro ao vector
void Tier::adicionarLivro(const item& livro) {
    livros.push_back(livro);
}

// Lista os livros da categoria
void Tier::listarLivros() const {
    cout << "\n===== TIER " << nome << " =====\n";

    if (livros.empty()) {
        cout << "Nenhum livro nesta categoria.\n";
        return;
    }

    for (const item& livro : livros) {
        livro.exibir();
        cout << "------------------\n";
    }
}

bool Tier::removerLivro(int codigo, bool mostrarMensagem) {
    for (int i = 0; i < static_cast<int>(livros.size()); i++) {
        if (livros[i].getCodigo() == codigo) {
            if (mostrarMensagem) {
                cout << "===============\n";
                livros[i].exibirRemovido();
            }
            livros.erase(livros.begin() + i);
            return true;
        }
    }
    return false;
}

bool Tier::buscarLivro(int codigo, item& livroEncontrado) const {
    for (const item& livro : livros) {
        if (livro.getCodigo() == codigo) {
            livroEncontrado = livro;
            return true;
        }
    }
    return false;
}

bool Tier::editarLivro(int codigo, string novoTitulo, string novoAutor, string novaDescricao) {
    for (int i = 0; i < static_cast<int>(livros.size()); i++) {
        if (livros[i].getCodigo() == codigo) {
            livros[i].editarLivro(novoTitulo, novoAutor, novaDescricao);
            return true;
        }
    }
    return false;
}

void Tier::personalizar(string novoNome, string novaDescricao, string novaCor) {
    nome = novoNome;
    descricao = novaDescricao;
    cor = novaCor;
}

string Tier::getNome() const {
    return nome;
}

string Tier::getDescricao() const {
    return descricao;
}

string Tier::getCor() const {
    return cor;
}

bool Tier::tituloExiste(string titulo, int codigoIgnorado) const {
    string alvo = normalizarTexto(titulo);
    for (const item& livro : livros) {
        if (livro.getCodigo() != codigoIgnorado && normalizarTexto(livro.getTitulo()) == alvo) {
            return true;
        }
    }
    return false;
}

const vector<item>& Tier::getLivros() const {
    return livros;
}