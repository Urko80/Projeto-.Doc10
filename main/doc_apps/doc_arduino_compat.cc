/*
 * DOC — Camada de compatibilidade com o Arduino (implementação).
 * Arquivo: main/doc_apps/doc_arduino_compat.cc
 */
#include "doc_arduino_compat.h"
#include "doc_arduino_shims.h"

#include <map>
#include <mutex>
#include <utility>

#ifndef DOC_HOST_TEST
#include <nvs.h>
#endif

namespace doc_apps::arduino {

DocCanvas*& TelaAtual() {
    static DocCanvas* tela = nullptr;
    return tela;
}

DocCanvas*& TopoAtual() {
    static DocCanvas* topo = nullptr;
    return topo;
}

std::function<void(uint32_t)>& InfoHook() {
    static std::function<void(uint32_t)> hook;
    return hook;
}

// ---------------------------------------------------------------- tarefa e fila "únicas"
#ifdef DOC_HOST_TEST
int TarefaUnica(void (*)(void*), const char*, uint32_t, void*, int, TaskHandle_t*, int) { return pdPASS; }
QueueHandle_t FilaUnica(int, int) { return (QueueHandle_t)1; }
#else
int TarefaUnica(void (*fn)(void*), const char* nome, uint32_t pilha, void* arg, int prio, TaskHandle_t* h, int nucleo) {
    static std::map<const void*, TaskHandle_t> feitas;
    static std::mutex m;
    std::lock_guard<std::mutex> g(m);
    auto it = feitas.find(reinterpret_cast<const void*>(fn));
    if (it != feitas.end()) {
        if (h) *h = it->second;
        return pdPASS;
    }
    TaskHandle_t t = nullptr;
    const int r = xTaskCreatePinnedToCore(fn, nome, pilha, arg, prio, &t, nucleo);
    if (r == pdPASS) feitas[reinterpret_cast<const void*>(fn)] = t;
    if (h) *h = t;
    return r;
}

QueueHandle_t FilaUnica(int tamanho, int item) {
    static std::map<std::pair<int, int>, QueueHandle_t> filas;
    static std::mutex m;
    std::lock_guard<std::mutex> g(m);
    auto it = filas.find({tamanho, item});
    if (it != filas.end()) {
        xQueueReset(it->second);
        return it->second;
    }
    QueueHandle_t q = xQueueCreate(tamanho, item);
    if (q) filas[{tamanho, item}] = q;
    return q;
}
#endif

// ---------------------------------------------------------------- tela virtual 128x160
void Adafruit_ST7735::fillScreen(uint16_t cor) {
    if (TopoAtual()) TopoAtual()->fillScreen(cor);
    if (TelaAtual()) TelaAtual()->fillScreen(cor);
}

void Adafruit_ST7735::writePixels(const uint16_t* px, uint32_t n, bool, bool) {
    constexpr int kTopoAltura = 32;  // linhas 0..31 = caixa de info; 32.. = área do app
    while (n > 0) {
        const uint32_t col = pos_ % jw_, linha = pos_ / jw_;
        uint32_t corte = jw_ - col;  // quantos pixels cabem nesta linha da janela
        if (corte > n) corte = n;
        const int x = jx_ + (int)col, y = jy_ + (int)linha;
        DocCanvas* alvo = (y < kTopoAltura) ? TopoAtual() : TelaAtual();
        const int yy = (y < kTopoAltura) ? y : y - kTopoAltura;
        if (alvo && yy >= 0 && yy < alvo->height() && x >= 0 && x < alvo->width()) {
            uint32_t cabe = (uint32_t)(alvo->width() - x);
            if (cabe > corte) cabe = corte;
            std::memcpy(alvo->getBuffer() + (size_t)yy * alvo->width() + x, px, cabe * sizeof(uint16_t));
        }
        px += corte;
        n -= corte;
        pos_ += corte;
    }
}

// ---------------------------------------------------------------- Preferences
#ifdef DOC_HOST_TEST
static std::map<std::string, std::string>& Falso() {
    static std::map<std::string, std::string> m;
    return m;
}
bool Preferences::begin(const char* nome, bool ro) { so_leitura_ = ro; aberto_ = true; (void)nome; return true; }
void Preferences::end() { aberto_ = false; }
bool Preferences::clear() { Falso().clear(); return true; }
uint8_t Preferences::getUChar(const char* k, uint8_t d) { auto i = Falso().find(k); return i == Falso().end() ? d : (uint8_t)std::atoi(i->second.c_str()); }
size_t Preferences::putUChar(const char* k, uint8_t v) { Falso()[k] = std::to_string(v); return 1; }
uint16_t Preferences::getUShort(const char* k, uint16_t d) { auto i = Falso().find(k); return i == Falso().end() ? d : (uint16_t)std::atoi(i->second.c_str()); }
size_t Preferences::putUShort(const char* k, uint16_t v) { Falso()[k] = std::to_string(v); return 2; }
String Preferences::getString(const char* k, const String& d) { auto i = Falso().find(k); return i == Falso().end() ? d : String(i->second); }
size_t Preferences::putString(const char* k, const String& v) { Falso()[k] = v.str(); return v.length(); }
#else
bool Preferences::begin(const char* nome, bool ro) {
    end();
    if (nvs_open(nome, ro ? NVS_READONLY : NVS_READWRITE, (nvs_handle_t*)&h_) != ESP_OK) return false;
    aberto_ = true;
    so_leitura_ = ro;
    return true;
}
void Preferences::end() {
    if (aberto_) nvs_close((nvs_handle_t)h_);
    aberto_ = false;
}
bool Preferences::clear() {
    if (!aberto_ || so_leitura_) return false;
    return nvs_erase_all((nvs_handle_t)h_) == ESP_OK && nvs_commit((nvs_handle_t)h_) == ESP_OK;
}
uint8_t Preferences::getUChar(const char* k, uint8_t d) {
    uint8_t v = d;
    if (aberto_ && nvs_get_u8((nvs_handle_t)h_, k, &v) != ESP_OK) v = d;
    return v;
}
size_t Preferences::putUChar(const char* k, uint8_t v) {
    if (!aberto_ || so_leitura_ || nvs_set_u8((nvs_handle_t)h_, k, v) != ESP_OK) return 0;
    nvs_commit((nvs_handle_t)h_);
    return 1;
}
uint16_t Preferences::getUShort(const char* k, uint16_t d) {
    uint16_t v = d;
    if (aberto_ && nvs_get_u16((nvs_handle_t)h_, k, &v) != ESP_OK) v = d;
    return v;
}
size_t Preferences::putUShort(const char* k, uint16_t v) {
    if (!aberto_ || so_leitura_ || nvs_set_u16((nvs_handle_t)h_, k, v) != ESP_OK) return 0;
    nvs_commit((nvs_handle_t)h_);
    return 2;
}
String Preferences::getString(const char* k, const String& d) {
    if (!aberto_) return d;
    size_t n = 0;
    if (nvs_get_str((nvs_handle_t)h_, k, nullptr, &n) != ESP_OK || n == 0) return d;
    std::string s(n, '\0');
    if (nvs_get_str((nvs_handle_t)h_, k, s.data(), &n) != ESP_OK) return d;
    while (!s.empty() && s.back() == '\0') s.pop_back();
    return String(s);
}
size_t Preferences::putString(const char* k, const String& v) {
    if (!aberto_ || so_leitura_ || nvs_set_str((nvs_handle_t)h_, k, v.c_str()) != ESP_OK) return 0;
    nvs_commit((nvs_handle_t)h_);
    return v.length();
}
#endif

}  // namespace doc_apps::arduino
