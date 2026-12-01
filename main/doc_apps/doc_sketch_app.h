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

namespace doc_apps {

class SketchApp : public DocApp {
public:
    using Fn = void (*)();
    using FnComando = bool (*)(const std::string&, const std::string&, std::string&);

    SketchApp(const AppInfo& info, Fn setup, Fn loop, Fn preparar = nullptr, FnComando comando = nullptr)
        : info_(info), setup_(setup), loop_(loop), preparar_(preparar), comando_(comando) {}

    const AppInfo& info() const override { return info_; }

    bool iniciar(AppContext& ctx) override {
        arduino::TelaAtual() = &ctx.tela;
        if (preparar_) preparar_();  // zera o que o sketch guarda sobre o desenho anterior
        if (setup_) setup_();
        return true;
    }
    void atualizar(uint32_t) override { if (loop_) loop_(); }
    bool comando(const std::string& c, const std::string& v, std::string& r) override {
        if (!comando_) return DocApp::comando(c, v, r);
        return comando_(c, v, r);
    }
    void encerrar() override { arduino::TelaAtual() = nullptr; }

private:
    AppInfo info_;
    Fn setup_, loop_, preparar_;
    FnComando comando_;
};

}  // namespace doc_apps
