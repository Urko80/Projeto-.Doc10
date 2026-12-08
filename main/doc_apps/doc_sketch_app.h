/*
 * DOC — App feito a partir de um sketch do Arduino (setup/loop).
 * Arquivo: main/doc_apps/doc_sketch_app.h
 *
 * Liga as funções do sketch ao contrato da plataforma:
 *   setup()  -> iniciar()      loop() -> atualizar()
 * O sketch lê o toque sozinho (digitalRead), como já fazia no Arduino.
 */
#pragma once

#include "doc_app.h"
#include "doc_arduino_compat.h"
#include "doc_arduino_shims.h"

namespace doc_apps {

class SketchApp : public DocApp {
public:
    using Fn = void (*)();
    using FnComando = bool (*)(const std::string&, const std::string&, std::string&);
    using FnToque = void (*)(Gesto);

    // preparar: roda antes do setup() (zera o que o sketch lembra do desenho anterior)
    // toque: recebe os toques da plataforma (opcional: o sketch pode ler o toque sozinho)
    // periodo: intervalo entre chamadas de loop() em ms (o sketch pode ter ritmo próprio)
    SketchApp(const AppInfo& info, Fn setup, Fn loop, Fn preparar = nullptr, FnComando comando = nullptr,
              FnToque toque = nullptr, uint32_t periodo = kQuadroMs)
        : info_(info), setup_(setup), loop_(loop), preparar_(preparar), comando_(comando), toque_(toque),
          periodo_(periodo) {}

    const AppInfo& info() const override { return info_; }

    bool iniciar(AppContext& ctx) override {
        arduino::TelaAtual() = &ctx.tela;
        arduino::TopoAtual() = &ctx.topo;
        arduino::InfoHook() = ctx.mostrar_info;
        if (preparar_) preparar_();  // zera o que o sketch guarda sobre o desenho anterior
        if (setup_) setup_();
        return true;
    }
    void atualizar(uint32_t) override { if (loop_) loop_(); }
    void tocar(Gesto g) override { if (toque_) toque_(g); }
    uint32_t periodo_ms() const override { return periodo_; }
    bool comando(const std::string& c, const std::string& v, std::string& r) override {
        if (!comando_) return DocApp::comando(c, v, r);
        return comando_(c, v, r);
    }
    void encerrar() override {
        arduino::PararServidores();  // fecha o painel web do app (se o sketch abriu um)
        arduino::TelaAtual() = nullptr;
        arduino::TopoAtual() = nullptr;
        arduino::InfoHook() = nullptr;
    }

private:
    AppInfo info_;
    Fn setup_, loop_, preparar_;
    FnComando comando_;
    FnToque toque_;
    uint32_t periodo_;
};

}  // namespace doc_apps
