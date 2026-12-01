/*
 * DOC — MODELO de mini app. Copie esta pasta, troque o nome e edite.
 * Arquivo: main/apps/_modelo/modelo.cc
 *
 * COMO CRIAR UM APP NOVO
 *   1. Copie a pasta main/apps/_modelo para main/apps/meu_app  (sem "_" no começo!).
 *   2. Renomeie modelo.cc para meu_app.cc e troque ModeloApp pelo nome do seu app.
 *   3. Preencha kInfo (id curto, nomes que a pessoa pode falar, descrição em inglês).
 *   4. Grave o firmware. Pronto: "DOC, abre o meu app" já funciona.
 *
 * Pastas que começam com "_" são ignoradas pela compilação (por isso este modelo
 * não aparece no robô).
 */
#include <cstdio>
#include <memory>
#include <string>

#include "doc_apps/doc_app.h"

namespace {

using namespace doc_apps;

class ModeloApp : public DocApp {
public:
    static const AppInfo kInfo;

    const AppInfo& info() const override { return kInfo; }

    bool iniciar(AppContext& ctx) override {
        tela_ = &ctx.tela;
        toques_ = 0;
        desenhado_ = -1;
        tela_->fillScreen(0x0000);
        return true;  // false = não conseguiu iniciar (o app é fechado)
    }

    // ~30 vezes por segundo. Só desenhe quando algo mudou (economiza energia).
    void atualizar(uint32_t) override {
        if (desenhado_ == toques_) return;
        desenhado_ = toques_;
        tela_->fillScreen(0x0000);
        tela_->setTextColor(0xFFE0);  // amarelo
        tela_->setTextSize(2);
        tela_->setCursor(8, 20);
        tela_->print("MODELO");
        tela_->setTextColor(0xFFFF);
        tela_->setCursor(8, 60);
        tela_->printf("toques: %d", toques_);
    }

    void tocar(Gesto g) override {
        if (g == Gesto::kToque) toques_++;
        if (g == Gesto::kToqueLongo) toques_ = 0;
    }

    // Comandos de voz (opcional). Liste os nomes em kInfo.comandos.
    bool comando(const std::string& c, const std::string&, std::string& resposta) override {
        if (c == "reset") {
            toques_ = 0;
            resposta = "{\"ok\":true}";
            return true;
        }
        resposta = "unknown command; use reset";
        return false;
    }

    void encerrar() override { tela_ = nullptr; }  // libere aqui memória, áudio, etc.

private:
    DocCanvas* tela_ = nullptr;
    int toques_ = 0, desenhado_ = -1;
};

const AppInfo ModeloApp::kInfo = {
    "modelo",                          // id (até 11 letras: minúsculas, números e _)
    "Modelo",                          // nome bonito
    "modelo, exemplo, teste",          // como a pessoa pode chamar
    "Example app that counts touches.",  // descrição em inglês para a IA
    "reset",                           // comandos de voz
};

std::unique_ptr<DocApp> Criar() { return std::make_unique<ModeloApp>(); }

DOC_REGISTRAR_APP(ModeloApp::kInfo, Criar);

}  // namespace
