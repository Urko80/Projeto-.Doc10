/*
 * DOC — Gerente dos mini apps (implementação).
 * Arquivo: main/doc_apps/doc_app_manager.cc
 */
#include "doc_app_manager.h"

#include <algorithm>
#include <cctype>

#include <esp_log.h>
#include <esp_timer.h>

#include "application.h"
#include "display.h"
#include "display/doc_face.h"
#include "display/lcd_display.h"
#include "mcp_server.h"

#define TAG "DocApps"

namespace doc_apps {

namespace {

std::string Minusculas(std::string s) {
    for (auto& c : s) c = (char)std::tolower((unsigned char)c);
    return s;
}

std::string Aparar(const std::string& s) {
    size_t a = 0, b = s.size();
    while (a < b && std::isspace((unsigned char)s[a])) a++;
    while (b > a && std::isspace((unsigned char)s[b - 1])) b--;
    return s.substr(a, b - a);
}

// Procura por id ou apelido (sem diferenciar maiúsculas de minúsculas).
const Entrada* AcharApp(const std::string& nome) {
    const std::string alvo = Minusculas(Aparar(nome));
    if (alvo.empty()) return nullptr;
    for (const auto& e : ListaDeApps()) {
        if (alvo == e.info.id) return &e;
    }
    for (const auto& e : ListaDeApps()) {
        std::string resto = Minusculas(e.info.apelidos ? e.info.apelidos : "");
        size_t ini = 0;
        while (ini <= resto.size()) {
            size_t fim = resto.find(',', ini);
            if (fim == std::string::npos) fim = resto.size();
            if (Aparar(resto.substr(ini, fim - ini)) == alvo) return &e;
            ini = fim + 1;
        }
    }
    return nullptr;
}

std::string ListaDeIds() {
    std::string s;
    for (const auto& e : ListaDeApps()) {
        if (!s.empty()) s += ", ";
        s += e.info.id;
    }
    return s.empty() ? "(none)" : s;
}

uint32_t AgoraMs() { return (uint32_t)(esp_timer_get_time() / 1000); }

}  // namespace

bool ToquePressionado() {
    return DocAppManager::Get().Ativo() && DocAppManager::Get().ToqueBruto();
}

// ------------------------------------------------------------------ gerente
DocAppManager& DocAppManager::Get() {
    static DocAppManager instancia;
    return instancia;
}

void DocAppManager::Attach(Display* display, gpio_num_t touch_gpio, std::function<void()> fechar_camera) {
    display_ = display;
    touch_gpio_ = touch_gpio;
    fechar_camera_ = std::move(fechar_camera);
}

bool DocAppManager::BloquearConversaPorToque() const {
    return ativo_.load() || (esp_timer_get_time() - fechou_em_us_.load()) < 1000000;
}

bool DocAppManager::CriarObjetosLvgl() {
    DisplayLockGuard lock(display_);
    if (!lock) return false;
    lv_buf_ = lv_draw_buf_create(kAreaLargura, kAreaAltura, LV_COLOR_FORMAT_RGB565, 0);
    if (lv_buf_ == nullptr) return false;
    std::memset(lv_buf_->data, 0, (size_t)lv_buf_->header.stride * kAreaAltura);
    lv_canvas_ = lv_canvas_create(lv_screen_active());
    lv_canvas_set_draw_buf(lv_canvas_, lv_buf_);
    lv_obj_set_pos(lv_canvas_, 0, kAreaY);
    lv_obj_remove_flag(lv_canvas_, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_remove_flag(lv_canvas_, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_flag(lv_canvas_, LV_OBJ_FLAG_HIDDEN);  // só aparece depois dos olhos subirem

    // caixa de info (128x32) por cima da faixa dos olhos; escondida até o app pedir
    lv_topo_buf_ = lv_draw_buf_create(kAreaLargura, kTopoAltura, LV_COLOR_FORMAT_RGB565, 0);
    if (lv_topo_buf_ == nullptr) return false;
    std::memset(lv_topo_buf_->data, 0, (size_t)lv_topo_buf_->header.stride * kTopoAltura);
    lv_topo_ = lv_canvas_create(lv_screen_active());
    lv_canvas_set_draw_buf(lv_topo_, lv_topo_buf_);
    lv_obj_set_pos(lv_topo_, 0, 0);
    lv_obj_remove_flag(lv_topo_, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_remove_flag(lv_topo_, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_flag(lv_topo_, LV_OBJ_FLAG_HIDDEN);
    return true;
}

void DocAppManager::DestruirObjetosLvgl() {
    DisplayLockGuard lock(display_);
    if (lv_canvas_ != nullptr) {
        lv_obj_delete(lv_canvas_);
        lv_canvas_ = nullptr;
    }
    if (lv_buf_ != nullptr) {
        lv_draw_buf_destroy(lv_buf_);
        lv_buf_ = nullptr;
    }
    if (lv_topo_ != nullptr) {
        lv_obj_delete(lv_topo_);
        lv_topo_ = nullptr;
    }
    if (lv_topo_buf_ != nullptr) {
        lv_draw_buf_destroy(lv_topo_buf_);
        lv_topo_buf_ = nullptr;
    }
}

namespace {
// Copia linhas RGB565 para um buffer do LVGL, trocando vermelho/azul se a tela exigir.
void CopiarParaLvgl(const DocCanvas& origem, lv_draw_buf_t* destino, int largura, int altura) {
    const uint16_t* o = origem.data();
    for (int y = 0; y < altura; y++) {
        uint16_t* d = reinterpret_cast<uint16_t*>(static_cast<uint8_t*>(destino->data) +
                                                   (size_t)y * destino->header.stride);
        const uint16_t* linha = o + (size_t)y * largura;
#if DOC_APP_PANEL_RB_SWAPPED
        for (int x = 0; x < largura; x++) {
            const uint16_t c = linha[x];
            d[x] = (uint16_t)(((c & 0xF800) >> 11) | (c & 0x07E0) | ((c & 0x001F) << 11));
        }
#else
        std::memcpy(d, linha, largura * sizeof(uint16_t));
#endif
    }
}
}  // namespace

// Copia a tela do app para o LVGL, trocando vermelho/azul se a tela exigir.
void DocAppManager::Apresentar(bool forcar) {
    if (!tela_ || lv_buf_ == nullptr || lv_canvas_ == nullptr) return;
    if (!tela_->takeDirty() && !forcar) return;
    DisplayLockGuard lock(display_);
    if (!lock) {
        tela_->markDirty();  // tenta de novo no próximo quadro
        return;
    }
    CopiarParaLvgl(*tela_, lv_buf_, kAreaLargura, kAreaAltura);
    lv_obj_invalidate(lv_canvas_);
}

// Caixa de info: aparece no lugar dos olhos enquanto info_ate_ms_ não vence.
void DocAppManager::AtualizarInfo() {
    const uint32_t ate = info_ate_ms_.load();
    const bool deve = ate != 0 && (int32_t)(ate - AgoraMs()) > 0;
    if (deve != info_visivel_) {
        DisplayLockGuard lock(display_);
        if (!lock || lv_topo_ == nullptr) return;
        if (deve) {
            CopiarParaLvgl(*topo_, lv_topo_buf_, kAreaLargura, kTopoAltura);
            lv_obj_invalidate(lv_topo_);
            lv_obj_remove_flag(lv_topo_, LV_OBJ_FLAG_HIDDEN);
        } else {
            lv_obj_add_flag(lv_topo_, LV_OBJ_FLAG_HIDDEN);
            info_ate_ms_.store(0);
        }
        info_visivel_ = deve;
        return;
    }
    if (deve) ApresentarTopo(false);
}

void DocAppManager::ApresentarTopo(bool forcar) {
    if (!topo_ || lv_topo_buf_ == nullptr || lv_topo_ == nullptr) return;
    if (!topo_->takeDirty() && !forcar) return;
    DisplayLockGuard lock(display_);
    if (!lock) {
        topo_->markDirty();
        return;
    }
    CopiarParaLvgl(*topo_, lv_topo_buf_, kAreaLargura, kTopoAltura);
    lv_obj_invalidate(lv_topo_);
}

void DocAppManager::PedirFechamento() {
    Application::GetInstance().Schedule([]() { DocAppManager::Get().Fechar(); });
}

// Lê o TTP223, tira o "tremido" e entrega toque curto / longo ao app.
void DocAppManager::ProcessarToque() {
    const bool bruto = gpio_get_level(touch_gpio_) != 0;
    estavel_ = (bruto == leitura_anterior_) ? estavel_ + 1 : 0;
    leitura_anterior_ = bruto;
    const uint32_t agora = AgoraMs();

    if (estavel_ >= 1 && bruto != nivel_) {
        nivel_ = bruto;
        if (nivel_) {
            inicio_toque_ms_ = agora;
            longo_enviado_ = false;
        } else if (!longo_enviado_) {
            app_->tocar(Gesto::kToque);
        }
    }
    if (nivel_ && !longo_enviado_ && agora - inicio_toque_ms_ >= kToqueLongoMs) {
        longo_enviado_ = true;
        app_->tocar(Gesto::kToqueLongo);
    }
    if (nivel_ && !fechando_ && agora - inicio_toque_ms_ >= kToqueFecharMs) {
        fechando_ = true;
        ESP_LOGI(TAG, "Toque de 4 s: fechando o app");
        PedirFechamento();
    }
}

void DocAppManager::TarefaApp(void* arg) { static_cast<DocAppManager*>(arg)->CorpoDaTarefa(); }

void DocAppManager::CorpoDaTarefa() {
    // 1) espera os olhos subirem e a boca virar moldura (até 1,5 s)
    for (int i = 0; i < 75 && !parar_.load() && doc_face_app_progress() < 1.0f; i++) {
        vTaskDelay(pdMS_TO_TICKS(20));
    }

    bool iniciou = false;
    if (!parar_.load()) {
        std::lock_guard<std::mutex> g(app_mtx_);
        iniciou = app_->iniciar(*ctx_);
    }
    if (!iniciou && !parar_.load()) {
        ESP_LOGE(TAG, "O app '%s' não conseguiu iniciar", ativo_id_.c_str());
        PedirFechamento();
    }

    if (iniciou) {
        // se o dedo já estava no sensor ao abrir, espera soltar antes de contar toques
        leitura_anterior_ = nivel_ = gpio_get_level(touch_gpio_) != 0;
        longo_enviado_ = nivel_;
        fechando_ = false;
        estavel_ = 0;
        inicio_toque_ms_ = AgoraMs();

        Apresentar(true);
        {
            DisplayLockGuard lock(display_);
            if (lock && lv_canvas_ != nullptr) lv_obj_remove_flag(lv_canvas_, LV_OBJ_FLAG_HIDDEN);
        }

        const uint32_t periodo = std::max<uint32_t>(5, app_->periodo_ms());
        TickType_t acorda = xTaskGetTickCount();
        while (!parar_.load()) {
            {
                std::lock_guard<std::mutex> g(app_mtx_);
                ProcessarToque();
                app_->atualizar(AgoraMs());
            }
            Apresentar(false);
            AtualizarInfo();
            vTaskDelayUntil(&acorda, pdMS_TO_TICKS(periodo));
        }
        std::lock_guard<std::mutex> g(app_mtx_);
        app_->encerrar();
    }
    tarefa_viva_.store(false);
    vTaskDelete(nullptr);
}

std::expected<std::string, std::string> DocAppManager::Abrir(const std::string& nome) {
    std::lock_guard<std::mutex> lk(mtx_);
    if (display_ == nullptr) return std::unexpected("apps are not ready yet");

    const Entrada* e = AcharApp(nome);
    if (e == nullptr) {
        return std::unexpected("unknown app '" + nome + "'. Available apps: " + ListaDeIds());
    }
    if (ativo_.load() && ativo_id_ == e->info.id) {
        return std::string("{\"app\":\"") + e->info.id + "\",\"already_open\":true}";
    }

    FecharLocked();
    if (fechar_camera_) fechar_camera_();

    tela_ = std::make_unique<DocCanvas>(kAreaLargura, kAreaAltura);
    if (!tela_->ok()) {
        tela_.reset();
        return std::unexpected("not enough memory for the app screen");
    }
    app_ = e->fabrica();
    if (!app_) {
        tela_.reset();
        return std::unexpected("could not create the app");
    }
    topo_ = std::make_unique<DocCanvas>(kAreaLargura, kTopoAltura);
    if (!topo_->ok()) {
        topo_.reset();
        app_.reset();
        tela_.reset();
        return std::unexpected("not enough memory for the app info box");
    }
    info_ate_ms_.store(0);
    info_visivel_ = false;
    ctx_ = std::make_unique<AppContext>(AppContext{
        *tela_, *topo_, std::string("app_") + e->info.id,
        [this](uint32_t ms) { info_ate_ms_.store(AgoraMs() + ms); }});
    ativo_id_ = e->info.id;

    if (!CriarObjetosLvgl()) {
        DestruirObjetosLvgl();
        ctx_.reset();
        app_.reset();
        topo_.reset();
        tela_.reset();
        return std::unexpected("could not create the app area on the screen");
    }

    static_cast<LcdDisplay*>(display_)->SetAppMode(true);  // olhos sobem, boca vira moldura

    parar_.store(false);
    tarefa_viva_.store(true);
    if (xTaskCreate(TarefaApp, "doc_app", 12288, this, 2, &tarefa_) != pdPASS) {
        tarefa_viva_.store(false);
        static_cast<LcdDisplay*>(display_)->SetAppMode(false);
        DestruirObjetosLvgl();
        ctx_.reset();
        app_.reset();
        topo_.reset();
        tela_.reset();
        return std::unexpected("could not start the app task");
    }
    ativo_.store(true);
    ESP_LOGI(TAG, "App '%s' aberto", ativo_id_.c_str());
    return std::string("{\"app\":\"") + e->info.id + "\",\"opened\":true}";
}

void DocAppManager::FecharLocked() {
    if (!ativo_.load()) return;
    parar_.store(true);
    for (int i = 0; i < 300 && tarefa_viva_.load(); i++) vTaskDelay(pdMS_TO_TICKS(10));

    if (tarefa_viva_.load()) {
        // O app travou: não dá para liberar a memória com segurança. Vaza de propósito.
        ESP_LOGE(TAG, "O app '%s' não encerrou a tempo; memória não será liberada", ativo_id_.c_str());
        app_.release();
        tela_.release();
        topo_.release();
        ctx_.release();
    } else {
        DestruirObjetosLvgl();
        ctx_.reset();
        app_.reset();
        topo_.reset();
        tela_.reset();
    }
    static_cast<LcdDisplay*>(display_)->SetAppMode(false);  // olhos descem, moldura vira boca
    ativo_.store(false);
    fechou_em_us_.store(esp_timer_get_time());
    ESP_LOGI(TAG, "App '%s' fechado", ativo_id_.c_str());
    ativo_id_.clear();
}

void DocAppManager::Fechar() {
    std::lock_guard<std::mutex> lk(mtx_);
    FecharLocked();
}

std::expected<std::string, std::string> DocAppManager::Comando(const std::string& comando, const std::string& valor) {
    std::lock_guard<std::mutex> lk(mtx_);
    if (!ativo_.load() || !app_) return std::unexpected("no app is open");
    std::string resposta;
    bool ok;
    {
        std::lock_guard<std::mutex> g(app_mtx_);
        ok = app_->comando(comando, valor, resposta);
    }
    if (!ok) return std::unexpected(resposta.empty() ? "command not accepted" : resposta);
    return resposta.empty() ? std::string("{\"ok\":true}") : resposta;
}

// ------------------------------------------------------------------ voz (MCP)
void DocAppManager::RegisterMcpTools() {
    auto& mcp = McpServer::GetInstance();

    std::string lista;
    std::string comandos;
    for (const auto& e : ListaDeApps()) {
        lista += std::string("\n- ") + e.info.id + ": " + e.info.descricao + " (the user may call it: " +
                 e.info.apelidos + ")";
        if (e.info.comandos && e.info.comandos[0] != '\0') {
            comandos += std::string("\n- ") + e.info.id + ": " + e.info.comandos;
        }
    }
    if (lista.empty()) lista = "\n(no apps installed)";

    mcp.AddTool("self.app.open",
                "Open one of the DOC's mini apps on its screen. The app appears in the mouth area and the "
                "eyes move to the top. Only one app can be open at a time; opening another one replaces "
                "it (and closes the camera). Use it when the user asks to open, start or show one of "
                "these apps. Pass the app id. Available apps:" + lista,
                PropertyList({Property("name", kPropertyTypeString)}),
                [](const PropertyList& p) -> ToolResult {
                    auto r = DocAppManager::Get().Abrir(p["name"].value<std::string>());
                    if (!r) return std::unexpected(r.error());
                    return *r;
                });

    mcp.AddTool("self.app.close",
                "Close the mini app that is open and bring the DOC's normal face back. Use it when the "
                "user asks to close, leave or stop the app.",
                PropertyList(),
                [](const PropertyList&) -> ToolResult {
                    DocAppManager::Get().Fechar();
                    return std::string("{\"closed\":true}");
                });

    mcp.AddTool("self.app.command",
                "Send a command to the mini app that is currently open (for example start, pause or "
                "reset the stopwatch). It fails if no app is open. Commands accepted by each app:" +
                    (comandos.empty() ? std::string("\n(none)") : comandos),
                PropertyList({Property("command", kPropertyTypeString),
                              Property("value", kPropertyTypeString, std::string(""))}),
                [](const PropertyList& p) -> ToolResult {
                    auto r = DocAppManager::Get().Comando(p["command"].value<std::string>(),
                                                          p["value"].value<std::string>());
                    if (!r) return std::unexpected(r.error());
                    return *r;
                });

    ESP_LOGI(TAG, "%u app(s) registrado(s): %s", (unsigned)ListaDeApps().size(), ListaDeIds().c_str());
}

}  // namespace doc_apps
