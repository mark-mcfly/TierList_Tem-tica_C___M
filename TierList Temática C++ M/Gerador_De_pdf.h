#ifndef GERADOR_DE_PDF_H
#define GERADOR_DE_PDF_H

#include <string>
#include "TierList.h"

class GeradorPDF {
public:
    bool gerar(const TierList& tierList, const std::string& nomeArquivoPDF) const;
};

#endif