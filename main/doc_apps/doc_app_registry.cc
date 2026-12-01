/*
 * DOC — Lista de apps registrados.
 * Arquivo: main/doc_apps/doc_app_registry.cc
 */
#include "doc_app.h"

namespace doc_apps {

std::vector<Entrada>& ListaDeApps() {
    static std::vector<Entrada> lista;  // criada na primeira chamada (seguro antes do app_main)
    return lista;
}

Registrador::Registrador(const AppInfo& info, Fabrica fabrica) {
    if (info.id == nullptr || info.id[0] == '\0' || std::strlen(info.id) > 11) {
        std::printf("DocApps: id de app invalido (maximo 11 letras)\n");
        return;
    }
    ListaDeApps().push_back({info, fabrica});
}

}  // namespace doc_apps
