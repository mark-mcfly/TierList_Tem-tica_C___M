#include "Gerador_De_pdf.h"
#include <iostream>
#include <limits>
#include <string>
#include <cctype>
#include "TierList.h"

using namespace std;

// Le uma linha obrigatoria removendo espacos no inicio e no fim
bool lerTextoObrigatorio(const string& mensagem, string& destino) {
    string texto;
    while (true) {
        cout << mensagem;
        if (!getline(cin, texto)) {
            return false;
        }
        size_t inicio = texto.find_first_not_of(" \t\r\n");
        if (inicio != string::npos) {
            size_t fim = texto.find_last_not_of(" \t\r\n");
            destino = texto.substr(inicio, fim - inicio + 1);
            return true;
        }
        cout << "Erro: o campo nao pode ficar vazio!\n";
    }
}

// Le um numero inteiro rejeitando lixo no final da linha (ex: "12abc")
bool lerInteiroSeguro(const string& mensagem, int& valor) {
    cout << mensagem;
    if (!(cin >> valor)) {
        if (cin.eof()) {
            return false;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return false;
    }

    while (cin.peek() == ' ' || cin.peek() == '\t') {
        cin.get();
    }

    if (cin.peek() != '\n' && cin.peek() != EOF) {
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return false;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return true;
}

// Valida estritamente o formato hexadecimal #RRGGBB (ex: #FFD700)
bool corHexValida(const string& cor) {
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

// Exibe os tiers com seus nomes atuais
void mostrarOpcoesTiers(const TierList& lista) {
    const auto& categorias = lista.getCategorias();
    cout << "\n";
    for (size_t i = 0; i < categorias.size(); ++i) {
        cout << i << " - Tier " << categorias[i].getNome()
             << " (" << categorias[i].getDescricao() << ")\n";
    }
}

void carregarLivrosIniciais(TierList& lista) {
    // Tier S (0) - Obras-primas
    lista.adicionarLivro(0, item("O Hobbit", "J.R.R. Tolkien", "Aventura fantastica classica e envolvente", 1), false);
    lista.adicionarLivro(0, item("1984", "George Orwell", "Distopia brilhante sobre vigilancia e poder", 2), false);
    lista.adicionarLivro(0, item("O Senhor dos Aneis", "J.R.R. Tolkien", "Epico definitivo da fantasia moderna", 3), false);
    lista.adicionarLivro(0, item("Dom Casmurro", "Machado de Assis", "Classico brasileiro com narrador inesquecivel", 4), false);

    // Tier A (1) - Excelentes leituras
    lista.adicionarLivro(1, item("Coraline", "Neil Gaiman", "Fantasia sombria criativa e cativante", 5), false);
    lista.adicionarLivro(1, item("Duna", "Frank Herbert", "Ficcao cientifica rica em politica e ecologia", 6), false);
    lista.adicionarLivro(1, item("O Pequeno Principe", "Antoine de Saint-Exupery", "Fabula filosofica sensivel e atemporal", 7), false);
    lista.adicionarLivro(1, item("A Revolucao dos Bichos", "George Orwell", "Satira politica direta e impactante", 8), false);

    // Tier B (2) - Bons livros
    lista.adicionarLivro(2, item("Harry Potter e a Pedra Filosofal", "J.K. Rowling", "Inicio carismatico de um mundo magico", 9), false);
    lista.adicionarLivro(2, item("O Codigo Da Vinci", "Dan Brown", "Suspense agil cheio de enigmas historicos", 10), false);
    lista.adicionarLivro(2, item("Percy Jackson e o Ladrao de Raios", "Rick Riordan", "Aventura divertida com mitologia grega", 11), false);
    lista.adicionarLivro(2, item("O Alquimista", "Paulo Coelho", "Jornada simbolica sobre sonhos e destino", 12), false);

    // Tier C (3) - Leitura mediana
    lista.adicionarLivro(3, item("Crepusculo", "Stephenie Meyer", "Romance adolescente com ritmo irregular", 13), false);
    lista.adicionarLivro(3, item("A Culpa e das Estrelas", "John Green", "Drama emocional bem escrito mas previsivel", 14), false);
    lista.adicionarLivro(3, item("Maze Runner", "James Dashner", "Premissa boa com desenvolvimento mediano", 15), false);
    lista.adicionarLivro(3, item("Divergente", "Veronica Roth", "Distopia jovem com ideias interessantes", 16), false);

    // Tier D (4) - Nao recomendados
    lista.adicionarLivro(4, item("Cinquenta Tons de Cinza", "E.L. James", "Enredo repetitivo e dialogos fracos", 17), false);
    lista.adicionarLivro(4, item("After", "Anna Todd", "Conflitos forcados e pouco desenvolvimento", 18), false);
    lista.adicionarLivro(4, item("A Selecao", "Kiera Cass", "Construcao de mundo superficial", 19), false);
    lista.adicionarLivro(4, item("Diario de um Banana 10", "Jeff Kinney", "Formula ja desgastada na serie", 20), false);
}

int main() {
    TierList minhaTierList;
    carregarLivrosIniciais(minhaTierList);

    int opcao = -1;

    do {
        cout << "\n===== TIERLIST DE LIVROS =====\n";
        cout << "1 - Visualizar TierList\n";
        cout << "2 - Adicionar livro\n";
        cout << "3 - Remover livro\n";
        cout << "4 - Mover livro\n";
        cout << "5 - Editar livro\n";
        cout << "6 - Personalizar tier\n";
        cout << "7 - Gerar PDF\n";
        cout << "0 - Sair\n";

        if (!lerInteiroSeguro("Escolha: ", opcao)) {
            if (cin.eof()) {
                cout << "\nEntrada encerrada. Saindo...\n";
                break;
            }
            cout << "Opcao invalida! Digite apenas o numero da opcao.\n";
            continue;
        }

        switch (opcao) {
            case 1:
                minhaTierList.listarTierList();
                break;

            case 2: {
                string titulo, autor, descricao;
                int codigo, categoria;

                if (!lerTextoObrigatorio("Titulo: ", titulo)) break;
                if (minhaTierList.tituloExiste(titulo)) {
                    cout << "Erro: o livro \"" << titulo << "\" ja esta cadastrado na TierList!\n";
                    break;
                }

                if (!lerTextoObrigatorio("Autor: ", autor)) break;
                if (!lerTextoObrigatorio("Descricao: ", descricao)) break;

                if (!lerInteiroSeguro("Codigo (numero positivo): ", codigo) || codigo <= 0) {
                    cout << "Codigo invalido! Digite um numero inteiro maior que zero.\n";
                    break;
                }

                if (minhaTierList.codigoJaExiste(codigo)) {
                    cout << "Erro: ja existe um livro com o codigo " << codigo << "!\n";
                    break;
                }

                mostrarOpcoesTiers(minhaTierList);
                if (!lerInteiroSeguro("Escolha a categoria: ", categoria)) {
                    cout << "Categoria invalida!\n";
                    break;
                }

                int totalTiers = static_cast<int>(minhaTierList.getCategorias().size());
                if (categoria < 0 || categoria >= totalTiers) {
                    cout << "Categoria invalida!\n";
                    break;
                }

                item novoLivro(titulo, autor, descricao, codigo);
                minhaTierList.adicionarLivro(categoria, novoLivro);
                break;
            }

            case 3: {
                int codigo;
                if (!lerInteiroSeguro("Digite o codigo do livro: ", codigo) || codigo <= 0) {
                    cout << "Codigo invalido!\n";
                    break;
                }

                if (minhaTierList.removerLivro(codigo)) {
                    cout << "Livro removido com sucesso!\n";
                } else {
                    cout << "Livro nao encontrado!\n";
                }
                break;
            }

            case 4: {
                int codigo, novaCategoria;
                if (!lerInteiroSeguro("Digite o codigo do livro: ", codigo) || codigo <= 0) {
                    cout << "Codigo invalido!\n";
                    break;
                }

                if (!minhaTierList.codigoJaExiste(codigo)) {
                    cout << "Livro nao encontrado!\n";
                    break;
                }

                mostrarOpcoesTiers(minhaTierList);
                if (!lerInteiroSeguro("Escolha a nova categoria: ", novaCategoria)) {
                    cout << "Categoria invalida!\n";
                    break;
                }

                int resultado = minhaTierList.moverLivro(codigo, novaCategoria);
                if (resultado == 0) {
                    cout << "Livro movido com sucesso!\n";
                } else if (resultado == 1) {
                    cout << "Categoria invalida!\n";
                } else if (resultado == 3) {
                    cout << "O livro ja pertence a essa categoria!\n";
                } else {
                    cout << "Livro nao encontrado!\n";
                }
                break;
            }

            case 5: {
                int codigo;
                string novoTitulo, novoAutor, novaDescricao;

                if (!lerInteiroSeguro("Digite o codigo do livro que deseja editar: ", codigo) || codigo <= 0) {
                    cout << "Codigo invalido!\n";
                    break;
                }

                if (!minhaTierList.codigoJaExiste(codigo)) {
                    cout << "Livro nao encontrado!\n";
                    break;
                }

                if (!lerTextoObrigatorio("Novo titulo: ", novoTitulo)) break;
                if (!lerTextoObrigatorio("Novo autor: ", novoAutor)) break;
                if (!lerTextoObrigatorio("Nova descricao: ", novaDescricao)) break;

                int resultado = minhaTierList.editarLivro(codigo, novoTitulo, novoAutor, novaDescricao);
                if (resultado == 0) {
                    cout << "Livro editado com sucesso!\n";
                } else if (resultado == 2) {
                    cout << "Erro: ja existe outro livro cadastrado com esse titulo!\n";
                } else {
                    cout << "Nao foi possivel editar o livro.\n";
                }
                break;
            }

            case 6: {
                int indiceTier;
                string novoNome, novaDescricao, novaCor;

                mostrarOpcoesTiers(minhaTierList);
                if (!lerInteiroSeguro("Escolha o tier que deseja personalizar: ", indiceTier)) {
                    cout << "Indice invalido!\n";
                    break;
                }

                int totalTiers = static_cast<int>(minhaTierList.getCategorias().size());
                if (indiceTier < 0 || indiceTier >= totalTiers) {
                    cout << "Tier invalido!\n";
                    break;
                }

                if (!lerTextoObrigatorio("Novo nome do tier (ex: S+, Favoritos): ", novoNome)) break;
                if (!lerTextoObrigatorio("Nova descricao do tier: ", novaDescricao)) break;

                while (true) {
                    if (!lerTextoObrigatorio("Nova cor em hexadecimal (ex: #FFD700): ", novaCor)) {
                        novaCor = "";
                        break;
                    }
                    if (corHexValida(novaCor)) {
                        break;
                    }
                    cout << "Cor invalida! Use o formato #RRGGBB com 6 digitos hexadecimais (ex: #FFD700).\n";
                }

                if (novaCor.empty()) break;

                if (minhaTierList.personalizarTier(indiceTier, novoNome, novaDescricao, novaCor)) {
                    cout << "Tier personalizado com sucesso!\n";
                } else {
                    cout << "Nao foi possivel personalizar o tier.\n";
                }
                break;
            }

            case 7: {
                GeradorPDF gerador;
                gerador.gerar(minhaTierList, "TierList_Livros.pdf");
                cout << "PDF gerado com sucesso: TierList_Livros.pdf\n";
                break;
            }

            case 0:
                cout << "Saindo do programa...\n";
                break;

            default:
                cout << "Opcao invalida!\n";
        }

    } while (opcao != 0);

    return 0;
}