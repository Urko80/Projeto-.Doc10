/*
 * DOC — Plataforma de mini apps: o "contrato" que todo app segue.
 * Arquivo: main/doc_apps/doc_app.h
 *
 * Um app é uma pasta em main/apps/<nome>/ com um arquivo .cc que define uma
 * classe derivada de DocApp e a registra com DOC_REGISTRAR_APP. Não é preciso
 * mexer em mais nada: o CMake encontra a pasta sozinho e a voz ("abre o
 * cronômetro") passa a conhecer o app.
 *
 * Funções do app (chamadas pela plataforma, sempre uma por vez):
 *   iniciar(ctx)     -> prepara o app. Devolva false se não conseguir.
 *   atualizar(agora) -> chamada ~30 vezes por segundo. Desenhe em ctx.tela.
 *   tocar(gesto)     -> toque curto ou longo no sensor TTP223.
 *   comando(c, v)    -> comando de voz extra (ex.: "pause"). Opcional.
 *   encerrar()       -> libera tudo (memória, áudio...).
 *
 * Regra da casa: um toque MUITO longo (4 s) ou o botão BOOT sempre fecham o
 * app; o app não consegue bloquear isso.
 */
#pragma once

#include <cstdint>
#include <cstdio>
#include <cstring>
#include <functional>
#include <memory>
#include <string>
#include <vector>

#include "doc_canvas.h"

// A tela do DOC mostra vermelho e azul trocados (veja DOC_PANEL_RB_SWAPPED em
// display/custom_eyes.c). Os apps desenham com cores normais; a plataforma troca
// ao copiar para a tela. Se um dia a tela for trocada, mude aqui para 0.
#ifndef DOC_APP_PANEL_RB_SWAPPED
#define DOC_APP_PANEL_RB_SWAPPED 1
#endif

namespace doc_apps {

// Área do app: 128x128, logo abaixo da faixa dos olhos (y = 32).
constexpr int kAreaLargura = 128;
constexpr int kAreaAltura = 128;
constexpr int kAreaY = 32;
constexpr int kTopoAltura = 32;  // faixa dos olhos / caixa de info

constexpr uint32_t kQuadroMs = 33;         // ~30 quadros por segundo
constexpr uint32_t kToqueLongoMs = 1500;   // toque longo entregue ao app
constexpr uint32_t kToqueFecharMs = 4000;  // toque muito longo: fecha o app

enum class Gesto : uint8_t { kToque, kToqueLongo };

struct AppInfo {
    const char* id;         // curto: minúsculas, números e _ (máx. 11 letras). Ex.: "cronometro"
    const char* nome;       // nome bonito. Ex.: "Cronômetro"
    const char* apelidos;   // como a pessoa pode chamar, separados por vírgula
    const char* descricao;  // em inglês, para a IA entender o que o app faz
    const char* comandos;   // comandos de voz aceitos, separados por vírgula ("" se não tem)
};

// O que a plataforma empresta ao app enquanto ele está aberto.
struct AppContext {
    DocCanvas& tela;         // 128x128, cores RGB565 normais
    DocCanvas& topo;         // 128x32: caixa de info (só aparece quando o app pede)
    std::string ajustes_ns;  // nome para usar com Settings (memória permanente): "app_<id>"
    // Mostra a caixa de info (no lugar dos olhos) por "ms" milissegundos; depois os olhos voltam.
    std::function<void(uint32_t)> mostrar_info;
};

// Nível bruto do sensor de toque (true = dedo no sensor). Implementada pela plataforma.
bool ToquePressionado();

class DocApp {
public:
    virtual ~DocApp() = default;
    virtual const AppInfo& info() const = 0;
    virtual bool iniciar(AppContext& ctx) = 0;
    virtual void atualizar(uint32_t agora_ms) = 0;
    virtual void tocar(Gesto) {}
    // Intervalo entre chamadas de atualizar(). Apps que cuidam do próprio ritmo podem diminuir.
    virtual uint32_t periodo_ms() const { return kQuadroMs; }
    virtual bool comando(const std::string&, const std::string&, std::string& resposta) {
        resposta = "this app has no commands";
        return false;
    }
    virtual void encerrar() = 0;
};

using Fabrica = std::unique_ptr<DocApp> (*)();

struct Entrada {
    AppInfo info;
    Fabrica fabrica;
};

// Lista de apps registrados (preenchida antes do app_main, pelos registradores).
std::vector<Entrada>& ListaDeApps();

struct Registrador {
    Registrador(const AppInfo& info, Fabrica fabrica);
};

}  // namespace doc_apps

#define DOC_APP_JUNTAR2(a, b) a##b
#define DOC_APP_JUNTAR(a, b) DOC_APP_JUNTAR2(a, b)
// Use uma vez no final do .cc do app:  DOC_REGISTRAR_APP(kInfo, CriarApp)
#define DOC_REGISTRAR_APP(info, fabrica) \
    static ::doc_apps::Registrador DOC_APP_JUNTAR(doc_registrador_, __LINE__)((info), (fabrica))
