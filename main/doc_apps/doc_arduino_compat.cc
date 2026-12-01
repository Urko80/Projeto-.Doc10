/*
 * DOC — Camada de compatibilidade com o Arduino (implementação).
 * Arquivo: main/doc_apps/doc_arduino_compat.cc
 */
#include "doc_arduino_compat.h"

namespace doc_apps::arduino {

DocCanvas*& TelaAtual() {
    static DocCanvas* tela = nullptr;
    return tela;
}

}  // namespace doc_apps::arduino
