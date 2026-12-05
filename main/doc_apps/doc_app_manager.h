/*
 * DOC — Gerente dos mini apps: abre, fecha, desenha e entrega os toques.
 * Arquivo: main/doc_apps/doc_app_manager.h
 *
 * - Só um app aberto por vez. Abrir outro (ou a câmera) fecha o atual.
 * - Cada app roda na sua própria tarefa, desenha numa tela 128x128 na memória
 *   e a plataforma copia para a tela do DOC (olhos sobem para a faixa de cima).
 * - Voz: ferramentas MCP self.app.open / self.app.close / self.app.command.
 * - Fecha por voz, pelo botão BOOT ou com toque de 4 s.
 */
#pragma once

#include <atomic>
#include <expected>
#include <functional>
#include <memory>
#include <mutex>
#include <string>

#include <driver/gpio.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <lvgl.h>

#include "doc_app.h"

class Display;

namespace doc_apps {

class DocAppManager {
public:
    static DocAppManager& Get();

    // A placa chama uma vez, depois de criar o display.
    // fechar_camera: função que fecha a câmera se ela estiver aberta.
    void Attach(Display* display, gpio_num_t touch_gpio, std::function<void()> fechar_camera);

    // Registra as ferramentas de voz (depois que todos os apps já se registraram).
    void RegisterMcpTools();

    std::expected<std::string, std::string> Abrir(const std::string& nome);
    void Fechar();
    std::expected<std::string, std::string> Comando(const std::string& comando, const std::string& valor);

    bool Ativo() const { return ativo_.load(); }
    // Nível bruto do TTP223 (true = dedo no sensor).
    bool ToqueBruto() const { return touch_gpio_ != GPIO_NUM_NC && gpio_get_level(touch_gpio_) != 0; }
    // true enquanto um app está aberto e por 1 s depois de fechar: o toque não deve abrir a conversa.
    bool BloquearConversaPorToque() const;

private:
    DocAppManager() = default;

    static void TarefaApp(void* arg);
    void CorpoDaTarefa();
    bool CriarObjetosLvgl();
    void DestruirObjetosLvgl();
    void Apresentar(bool forcar);
    void ApresentarTopo(bool forcar);
    void AtualizarInfo();
    void ProcessarToque();
    void FecharLocked();
    void PedirFechamento();

    Display* display_ = nullptr;
    gpio_num_t touch_gpio_ = GPIO_NUM_NC;
    std::function<void()> fechar_camera_;

    std::mutex mtx_;      // abrir/fechar
    std::mutex app_mtx_;  // protege as chamadas ao app (tarefa x comandos de voz)
    std::atomic<bool> ativo_{false};
    std::atomic<bool> parar_{false};
    std::atomic<bool> tarefa_viva_{false};
    std::atomic<int64_t> fechou_em_us_{-10000000};
    TaskHandle_t tarefa_ = nullptr;

    std::string ativo_id_;
    std::unique_ptr<DocApp> app_;
    std::unique_ptr<DocCanvas> tela_;
    std::unique_ptr<DocCanvas> topo_;  // 128x32: caixa de info
    std::unique_ptr<AppContext> ctx_;

    lv_obj_t* lv_canvas_ = nullptr;
    lv_draw_buf_t* lv_buf_ = nullptr;
    lv_obj_t* lv_topo_ = nullptr;
    lv_draw_buf_t* lv_topo_buf_ = nullptr;
    std::atomic<uint32_t> info_ate_ms_{0};  // 0 = escondida
    bool info_visivel_ = false;

    // estado do toque (só usado pela tarefa do app)
    bool leitura_anterior_ = false, nivel_ = false, longo_enviado_ = false, fechando_ = false;
    int estavel_ = 0;
    uint32_t inicio_toque_ms_ = 0;
};

}  // namespace doc_apps
