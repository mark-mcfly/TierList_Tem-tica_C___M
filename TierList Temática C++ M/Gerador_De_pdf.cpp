#include "Gerador_De_pdf.h"
#include <fstream>
#include <cstdlib>
#include <cstdio>
#include <vector>
#include <string>
#include <cctype>

using namespace std;

// Escapa caracteres especiais para HTML
static string escaparHTML(const string& texto) {
    string out;
    for (char c : texto) {
        switch (c) {
            case '&':  out += "&amp;"; break;
            case '<':  out += "&lt;"; break;
            case '>':  out += "&gt;"; break;
            case '"':  out += "&quot;"; break;
            default:   out += c; break;
        }
    }
    return out;
}

// Valida estritamente o formato #RRGGBB
static bool corHexValidaPDF(const string& cor) {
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

// Verifica se a cor hexadecimal e clara para escolher texto escuro ou branco
static bool ehCorClara(const string& cor) {
    if (!corHexValidaPDF(cor)) {
        return false;
    }
    int r = stoi(cor.substr(1, 2), nullptr, 16);
    int g = stoi(cor.substr(3, 2), nullptr, 16);
    int b = stoi(cor.substr(5, 2), nullptr, 16);
    double luminancia = 0.299 * r + 0.587 * g + 0.114 * b;
    return luminancia > 160.0;
}

// Retorna a URL direta da imagem do meme correspondente a cada tier
static string obterUrlMeme(size_t indice) {
    switch (indice) {
        case 0: // Lendario - Arthur Morgan aprovou os melhores Livros
            return "https://i.pinimg.com/1200x/38/5b/a9/385ba9cf1ee85755a8403eb0e8e89d4d.jpg";
        case 1: // Bom - Achou scarlaite de or Fortnite item lendario
            return "https://i.pinimg.com/736x/bc/8c/8d/bc8c8d6866c1d6b80fb68e78da392152.jpg";
        case 2: // Ok - Ellie The last of Us careta
            return "https://i.pinimg.com/736x/55/cd/24/55cd2432cd591c7dcbc3ff8a881c992a.jpg";
        case 3: // Ruim - O robo la do Jogo Detroit become Human esqueci o nome dele
            return "https://i.pinimg.com/736x/6d/9c/ca/6d9cca9a5e34be38f03de9c076189cc5.jpg";
        default: // Pessimo - Cachorro Rodolfo tomando cafe!
            return "https://i.pinimg.com/736x/48/78/42/48784221141f10fd943ae11959786de1.jpg";
    }
}

bool GeradorPDF::gerar(const TierList& tierList, const string& nomeArquivoPDF) const {
    const string arquivoHTML = "tierlist_temp.html";
    ofstream html(arquivoHTML);
    if (!html.is_open()) {
        return false;
    }

    const auto& categorias = tierList.getCategorias();
    size_t totalLivros = 0;
    for (const auto& tier : categorias) {
        totalLivros += tier.getLivros().size();
    }

    html << "<!DOCTYPE html>\n"
         << "<html lang=\"pt-BR\">\n"
         << "<head>\n"
         << "<meta charset=\"UTF-8\">\n"
         << "<title>Tierlist Temática de Livros</title>\n"
         << "<link rel=\"preconnect\" href=\"https://fonts.googleapis.com\">\n"
         << "<link rel=\"preconnect\" href=\"https://fonts.gstatic.com\" crossorigin>\n"
         << "<link href=\"https://fonts.googleapis.com/css2?family=Inter:ital,wght@0,400;0,600;0,700;1,400&family=Outfit:wght@600;700;800&family=Poppins:ital,wght@0,400;0,600;0,700;0,800;1,400&display=swap\" rel=\"stylesheet\">\n"
         << "<style>\n"
         << "  @page { size: A4 landscape; margin: 5mm; }\n"
         << "  * { box-sizing: border-box; -webkit-print-color-adjust: exact; print-color-adjust: exact; }\n"
         << "  body {\n"
         << "    font-family: 'Poppins', 'Trebuchet MS', 'Segoe UI', sans-serif;\n"
         << "    background-color: #000000;\n"
         << "    color: #ffffff;\n"
         << "    margin: 0;\n"
         << "    padding: 8px 20px;\n"
         << "  }\n"
         << "  .topo {\n"
         << "    text-align: center;\n"
         << "    margin-bottom: 10px;\n"
         << "  }\n"
         << "  .topo h1 {\n"
         << "    font-family: 'Outfit', 'Poppins', sans-serif;\n"
         << "    color: #ffffff;\n"
         << "    font-size: 28px;\n"
         << "    font-weight: 700;\n"
         << "    margin: 0;\n"
         << "    letter-spacing: 0.8px;\n"
         << "    text-shadow: 0 2px 12px rgba(255, 255, 255, 0.16), 0 2px 4px rgba(0, 0, 0, 0.9);\n"
         << "  }\n"
         << "  .tier-linha {\n"
         << "    display: flex;\n"
         << "    align-items: stretch;\n"
         << "    gap: 12px;\n"
         << "    margin-bottom: 7px;\n"
         << "    page-break-inside: avoid;\n"
         << "  }\n"
         << "  .tier-etiqueta {\n"
         << "    width: 150px;\n"
         << "    min-height: 88px;\n"
         << "    border-radius: 10px;\n"
         << "    display: flex;\n"
         << "    flex-direction: column;\n"
         << "    justify-content: center;\n"
         << "    align-items: center;\n"
         << "    text-align: center;\n"
         << "    padding: 6px 10px;\n"
         << "    flex-shrink: 0;\n"
         << "  }\n"
         << "  .tier-nome {\n"
         << "    font-family: 'Poppins', 'Arial Black', 'Segoe UI Black', sans-serif;\n"
         << "    font-size: 32px;\n"
         << "    font-weight: 800;\n"
         << "    line-height: 1.05;\n"
         << "    letter-spacing: 1px;\n"
         << "  }\n"
         << "  .tier-sub {\n"
         << "    font-size: 10px;\n"
         << "    font-weight: 600;\n"
         << "    opacity: 0.92;\n"
         << "    margin-top: 4px;\n"
         << "    line-height: 1.15;\n"
         << "  }\n"
         << "  .tier-trilho {\n"
         << "    flex: 1;\n"
         << "    background-color: #1f1f1f;\n"
         << "    border-radius: 10px;\n"
         << "    padding: 5px 10px;\n"
         << "    display: flex;\n"
         << "    align-items: center;\n"
         << "    gap: 10px;\n"
         << "    flex-wrap: wrap;\n"
         << "  }\n"
         << "  .meme-img {\n"
         << "    width: 82px;\n"
         << "    height: 82px;\n"
         << "    border-radius: 8px;\n"
         << "    object-fit: cover;\n"
         << "    flex-shrink: 0;\n"
         << "    background-color: #2c2c2c;\n"
         << "  }\n"
         << "  .livro-card {\n"
         << "    font-family: 'Inter', 'Segoe UI', Arial, Helvetica, sans-serif;\n"
         << "    background-color: #2c2c2c;\n"
         << "    border: 1px solid #3d3d3d;\n"
         << "    border-radius: 8px;\n"
         << "    padding: 7px 10px;\n"
         << "    width: 192px;\n"
         << "    min-height: 76px;\n"
         << "    display: flex;\n"
         << "    flex-direction: column;\n"
         << "    justify-content: center;\n"
         << "  }\n"
         << "  .livro-titulo {\n"
         << "    font-size: 11.5px;\n"
         << "    font-weight: 700;\n"
         << "    color: #ffffff;\n"
         << "    margin-bottom: 2px;\n"
         << "    line-height: 1.2;\n"
         << "    letter-spacing: 0.1px;\n"
         << "  }\n"
         << "  .livro-id {\n"
         << "    color: #a370ff;\n"
         << "    margin-right: 4px;\n"
         << "  }\n"
         << "  .livro-autor {\n"
         << "    font-size: 10px;\n"
         << "    color: #dddddd;\n"
         << "    font-style: italic;\n"
         << "    margin-bottom: 2px;\n"
         << "  }\n"
         << "  .livro-desc {\n"
         << "    font-size: 9.5px;\n"
         << "    color: #b8b8b8;\n"
         << "    line-height: 1.2;\n"
         << "  }\n"
         << "  .vazio {\n"
         << "    color: #777777;\n"
         << "    font-size: 12px;\n"
         << "    font-style: italic;\n"
         << "    padding-left: 6px;\n"
         << "  }\n"
         << "  .rodape-container {\n"
         << "    display: flex;\n"
         << "    justify-content: flex-end;\n"
         << "    margin-top: 6px;\n"
         << "  }\n"
         << "  .contador-badge {\n"
         << "    background-color: #f50000;\n"
         << "    color: #ffffff;\n"
         << "    font-size: 13px;\n"
         << "    font-weight: 600;\n"
         << "    padding: 6px 22px;\n"
         << "    border-radius: 8px;\n"
         << "    letter-spacing: 0.3px;\n"
         << "  }\n"
         << "</style>\n"
         << "</head>\n"
         << "<body>\n"
         << "  <div class=\"topo\">\n"
         << "    <h1>Tierlist Temática de Livros</h1>\n"
         << "  </div>\n";

    for (size_t i = 0; i < categorias.size(); ++i) {
        const auto& tier = categorias[i];
        string bgCor = corHexValidaPDF(tier.getCor()) ? tier.getCor() : "#444444";
        string txtCor = ehCorClara(bgCor) ? "#111111" : "#ffffff";

        html << "  <div class=\"tier-linha\">\n"
             << "    <div class=\"tier-etiqueta\" style=\"background-color: " << bgCor << "; color: " << txtCor << ";\">\n"
             << "      <div class=\"tier-nome\">" << escaparHTML(tier.getNome()) << "</div>\n"
             << "      <div class=\"tier-sub\">" << escaparHTML(tier.getDescricao()) << "</div>\n"
             << "    </div>\n"
             << "    <div class=\"tier-trilho\">\n"
             << "      <img class=\"meme-img\" src=\"" << obterUrlMeme(i) << "\" alt=\"Meme da categoria\">\n";

        const auto& itens = tier.getLivros();
        if (itens.empty()) {
            html << "      <span class=\"vazio\">Nenhum livro nesta categoria</span>\n";
        } else {
            for (const auto& livro : itens) {
                html << "      <div class=\"livro-card\">\n"
                     << "        <div class=\"livro-titulo\"><span class=\"livro-id\">#" << livro.getCodigo() << "</span>"
                     << escaparHTML(livro.getTitulo()) << "</div>\n"
                     << "        <div class=\"livro-autor\">" << escaparHTML(livro.getAutor()) << "</div>\n"
                     << "        <div class=\"livro-desc\">" << escaparHTML(livro.getDescricao()) << "</div>\n"
                     << "      </div>\n";
            }
        }

        html << "    </div>\n"
             << "  </div>\n";
    }

    html << "  <div class=\"rodape-container\">\n"
         << "    <div class=\"contador-badge\">" << totalLivros << (totalLivros == 1 ? " livro" : " livros") << "</div>\n"
         << "  </div>\n"
         << "</body>\n"
         << "</html>\n";

    html.close();

    remove(nomeArquivoPDF.c_str());

    string perfilArg;
    const char* tempDir = getenv("TEMP");
    if (tempDir != nullptr) {
        perfilArg = " --user-data-dir=\"" + string(tempDir) + "\\tierlist_pdf_profile\"";
    }

    string args = " --headless --disable-gpu" + perfilArg +
                  " --print-to-pdf=\"" + nomeArquivoPDF +
                  "\" --no-pdf-header-footer \"" + arquivoHTML + "\" >nul 2>&1";

    vector<string> navegadores = {
        "C:\\Program Files (x86)\\Microsoft\\Edge\\Application\\msedge.exe",
        "C:\\Program Files\\Microsoft\\Edge\\Application\\msedge.exe",
        "C:\\Program Files\\Google\\Chrome\\Application\\chrome.exe",
        "C:\\Program Files (x86)\\Google\\Chrome\\Application\\chrome.exe",
        "msedge",
        "chrome"
    };

    for (const string& nav : navegadores) {
        if (nav.find('\\') != string::npos) {
            ifstream existeNav(nav);
            if (!existeNav.is_open()) {
                continue;
            }
            string comando = "\"\"" + nav + "\"" + args + "\"";
            system(comando.c_str());
            return true;
        } else {
            string comando = nav + args;
            if (system(comando.c_str()) == 0) {
                return true;
            }
        }
    }

    return false;
}