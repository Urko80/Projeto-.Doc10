/*
 * DOC — Peças "de verdade" da camada Arduino: som (I2S), rede (WiFi) e painel web (WebServer).
 * Arquivo: main/doc_apps/doc_arduino_plataforma.cc
 *
 * Som:   o sketch escreve PCM 16-bit mono no "I2S"; aqui ele é reamostrado para a saída do DOC
 *        e entregue à fila de reprodução do AudioService (a mesma da voz da IA). Enquanto a IA
 *        fala, os sons do app são descartados para não atropelar.
 * Rede:  WiFi só LÊ o estado da rede do DOC (IP, sinal). Quem conecta é o DOC.
 * Web:   WebServer abre o painel do sketch na porta 8080 (a 80 é do painel de controle do DOC).
 *        Os handlers do sketch rodam dentro de handleClient(), na tarefa do app.
 */
#include "doc_arduino_shims.h"

#include <algorithm>
#include <cctype>
#include <chrono>
#include <cmath>
#include <cstring>

#ifdef DOC_HOST_TEST
#include <thread>
#else
#include <esp_http_server.h>
#include <esp_log.h>
#include <esp_netif.h>
#include <esp_wifi.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>

#include "application.h"
#include "audio_codec.h"
#include "board.h"
#endif

namespace doc_apps::arduino {

#ifdef DOC_HOST_TEST
std::vector<int16_t>& HostPcmSaida() {  // só nos testes: o que "foi para o alto-falante"
    static std::vector<int16_t> v;
    return v;
}
std::mutex& HostPcmMutex() {
    static std::mutex m;
    return m;
}
#endif

// ======================================================================= SOM
namespace {

constexpr size_t kBloco = 960;      // 40 ms a 24 kHz: tamanho de cada entrega ao AudioService
constexpr size_t kMaxBuffer = 4800;  // 200 ms: acima disso o sketch espera

struct Anel {
    std::mutex m;
    std::condition_variable cv_dados, cv_espaco;
    std::deque<int16_t> buf;
    bool iniciado = false;
};
Anel& A() {
    static Anel a;
    return a;
}

uint32_t TaxaSaida() {
#ifdef DOC_HOST_TEST
    return 24000;
#else
    auto* codec = Board::GetInstance().GetAudioCodec();
    return codec ? (uint32_t)codec->output_sample_rate() : 24000u;
#endif
}

bool AssistenteFalando() {
#ifdef DOC_HOST_TEST
    return false;
#else
    const auto s = Application::GetInstance().GetDeviceState();
    return s == kDeviceStateSpeaking || s == kDeviceStateNotifying;
#endif
}

void EnviarAoDoc(std::vector<int16_t>&& pcm) {
#ifdef DOC_HOST_TEST
    std::lock_guard<std::mutex> g(HostPcmMutex());
    HostPcmSaida().insert(HostPcmSaida().end(), pcm.begin(), pcm.end());
#else
    Application::GetInstance().GetAudioService().PlayPcm(std::move(pcm));
#endif
}

// Entrega o som ao DOC em blocos de 40 ms. Também entrega a "ponta" final (menos de 40 ms).
void LacoEntrega() {
    Anel& a = A();
    for (;;) {
        std::vector<int16_t> saida;
        {
            std::unique_lock<std::mutex> lk(a.m);
            a.cv_dados.wait(lk, [&] { return !a.buf.empty(); });
            a.cv_dados.wait_for(lk, std::chrono::milliseconds(8), [&] { return a.buf.size() >= kBloco; });
            const size_t n = std::min(a.buf.size(), kBloco);
            saida.assign(a.buf.begin(), a.buf.begin() + n);
            a.buf.erase(a.buf.begin(), a.buf.begin() + n);
            a.cv_espaco.notify_all();
        }
        EnviarAoDoc(std::move(saida));  // pode esperar: a fila de reprodução do DOC é curta
    }
}

void IniciarEntrega() {
    Anel& a = A();
    {
        std::lock_guard<std::mutex> g(a.m);
        if (a.iniciado) return;
        a.iniciado = true;
    }
#ifdef DOC_HOST_TEST
    std::thread(LacoEntrega).detach();
#else
    xTaskCreate([](void*) { LacoEntrega(); }, "doc_som", 4096, nullptr, 3, nullptr);
#endif
}

}  // namespace

bool I2SClass::begin(int, uint32_t taxa, int, int) {
    taxa_ = taxa ? taxa : 22050;
    pos_ = 0;
    ultimo_ = 0;
    ativo_ = true;
    IniciarEntrega();
    return true;
}

size_t I2SClass::write(const uint8_t* dados, size_t bytes) {
    const size_t n = bytes / 2;
    if (!ativo_ || n == 0) return bytes;
    if (AssistenteFalando()) {  // a voz da IA tem prioridade
        pos_ = 0;
        return bytes;
    }
    std::vector<int16_t> in(n);
    std::memcpy(in.data(), dados, n * sizeof(int16_t));

    // reamostragem linear taxa_ -> taxa de saída do DOC
    const double passo = (double)taxa_ / (double)TaxaSaida();
    std::vector<int16_t> saida;
    saida.reserve((size_t)((double)n / passo) + 2);
    while (pos_ < (double)(n - 1)) {
        const int i = (int)std::floor(pos_);
        const double f = pos_ - i;
        const double a = (i < 0) ? (double)ultimo_ : (double)in[i];
        const double b = (double)in[i + 1];
        saida.push_back((int16_t)std::lround(a + (b - a) * f));
        pos_ += passo;
    }
    pos_ -= (double)n;
    ultimo_ = in[n - 1];

    Anel& an = A();
    std::unique_lock<std::mutex> lk(an.m);
    an.cv_espaco.wait_for(lk, std::chrono::milliseconds(500),
                          [&] { return an.buf.size() + saida.size() <= kMaxBuffer; });
    if (an.buf.size() + saida.size() > 2 * kMaxBuffer) return bytes;  // entrega travada: descarta
    an.buf.insert(an.buf.end(), saida.begin(), saida.end());
    an.cv_dados.notify_one();
    return bytes;
}

// ======================================================================= REDE
wl_status_t WiFiClass::status() {
#ifdef DOC_HOST_TEST
    return WL_DISCONNECTED;
#else
    esp_netif_t* n = esp_netif_get_handle_from_ifkey("WIFI_STA_DEF");
    esp_netif_ip_info_t ip;
    if (n && esp_netif_get_ip_info(n, &ip) == ESP_OK && ip.ip.addr != 0) return WL_CONNECTED;
    return WL_DISCONNECTED;
#endif
}

IPAddress WiFiClass::localIP() {
    IPAddress r;
#ifndef DOC_HOST_TEST
    esp_netif_t* n = esp_netif_get_handle_from_ifkey("WIFI_STA_DEF");
    esp_netif_ip_info_t ip;
    if (n && esp_netif_get_ip_info(n, &ip) == ESP_OK) r.v = ip.ip.addr;
#endif
    r.porta = kPortaPainel;
    return r;
}

int WiFiClass::RSSI() {
#ifndef DOC_HOST_TEST
    wifi_ap_record_t ap;
    if (esp_wifi_sta_get_ap_info(&ap) == ESP_OK) return ap.rssi;
#endif
    return 0;
}

// ======================================================================= PAINEL WEB
namespace {

std::mutex& MutexInstancias() {
    static std::mutex m;
    return m;
}
std::vector<WebServer*>& Instancias() {
    static std::vector<WebServer*> v;
    return v;
}

std::string Base64(const std::string& s) {
    static const char* t = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    std::string r;
    size_t i = 0;
    for (; i + 2 < s.size(); i += 3) {
        const uint32_t v = ((uint8_t)s[i] << 16) | ((uint8_t)s[i + 1] << 8) | (uint8_t)s[i + 2];
        r += t[(v >> 18) & 63]; r += t[(v >> 12) & 63]; r += t[(v >> 6) & 63]; r += t[v & 63];
    }
    if (i + 1 == s.size()) {
        const uint32_t v = ((uint8_t)s[i] << 16);
        r += t[(v >> 18) & 63]; r += t[(v >> 12) & 63]; r += "==";
    } else if (i + 2 == s.size()) {
        const uint32_t v = ((uint8_t)s[i] << 16) | ((uint8_t)s[i + 1] << 8);
        r += t[(v >> 18) & 63]; r += t[(v >> 12) & 63]; r += t[(v >> 6) & 63]; r += '=';
    }
    return r;
}

}  // namespace

WebServer::WebServer(int) {
    std::lock_guard<std::mutex> g(MutexInstancias());
    Instancias().push_back(this);
}

WebServer::~WebServer() {
    stop();
    std::lock_guard<std::mutex> g(MutexInstancias());
    auto& v = Instancias();
    v.erase(std::remove(v.begin(), v.end(), this), v.end());
}

void WebServer::PararTodos() {
    std::vector<WebServer*> copia;
    {
        std::lock_guard<std::mutex> g(MutexInstancias());
        copia = Instancias();
    }
    for (auto* s : copia) s->stop();
}

void PararServidores() { WebServer::PararTodos(); }

void WebServer::Registrar(const String& uri, HTTPMethod m, THandlerFunction fn) {
    for (auto& r : rotas_) {  // o sketch registra de novo a cada abertura: troca em vez de repetir
        if (r.uri == uri.str() && r.metodo == (int)m) {
            r.fn = fn;
            return;
        }
    }
    rotas_.push_back({uri.str(), (int)m, fn});
}

void WebServer::Executar(Pedido& p) {
    atual_ = &p;
    const Rota* achada = nullptr;
    for (const auto& r : rotas_) {
        if (r.uri == p.uri && (r.metodo == HTTP_ANY || r.metodo == (int)p.metodo)) {
            achada = &r;
            break;
        }
    }
    if (achada) {
        achada->fn();
    } else if (naoachou_) {
        naoachou_();
    } else {
        p.codigo = 404;
        p.corpo = "Not found";
    }
    atual_ = nullptr;
}

void WebServer::handleClient() {
    for (;;) {
        Pedido* p;
        {
            std::lock_guard<std::mutex> g(mtx_);
            if (fila_.empty()) return;
            p = fila_.front();
            fila_.pop_front();
            p->estado = Pedido::kExecutando;
        }
        Executar(*p);
        {
            std::lock_guard<std::mutex> g(mtx_);
            p->estado = Pedido::kPronto;
            cv_.notify_all();
        }
    }
}

void WebServer::Servir(Pedido& p) {
    std::unique_lock<std::mutex> lk(mtx_);
    if (!rodando_ || parando_) {
        p.codigo = 503;
        p.corpo = "app closed";
        return;
    }
    p.estado = Pedido::kFila;
    fila_.push_back(&p);
    cv_.wait_for(lk, std::chrono::seconds(5), [&] { return p.estado == Pedido::kPronto || parando_; });
    if (p.estado == Pedido::kFila) {  // ninguém atendeu a tempo
        fila_.erase(std::remove(fila_.begin(), fila_.end(), &p), fila_.end());
        p.codigo = 503;
        p.tipo = "text/plain";
        p.corpo = "app busy";
        return;
    }
    cv_.wait(lk, [&] { return p.estado == Pedido::kPronto; });  // já está rodando: espera acabar
}

String WebServer::arg(const String& nome) {
    if (!atual_) return String();
    auto it = atual_->args.find(nome.str());
    return it == atual_->args.end() ? String() : String(it->second);
}

bool WebServer::hasArg(const String& nome) { return atual_ && atual_->args.count(nome.str()) > 0; }

bool WebServer::authenticate(const char* usuario, const char* senha) {
    if (!atual_) return false;
    const std::string esperado = "Basic " + Base64(std::string(usuario) + ":" + senha);
    return atual_->autorizacao == esperado;
}

void WebServer::requestAuthentication() {
    if (!atual_) return;
    atual_->codigo = 401;
    atual_->cabecalhos.push_back({"WWW-Authenticate", "Basic realm=\"DOC\""});
    atual_->tipo = "text/plain";
    atual_->corpo = "Authentication required";
}

void WebServer::sendHeader(const String& k, const String& v, bool) {
    if (atual_) atual_->cabecalhos.push_back({k.str(), v.str()});
}

void WebServer::send(int codigo, const char* tipo, const String& corpo) {
    if (!atual_) return;
    atual_->codigo = codigo;
    atual_->tipo = tipo ? tipo : "text/plain";
    atual_->corpo = corpo.str();
}

#ifndef DOC_HOST_TEST
namespace {

std::string Decodificar(const std::string& s) {
    std::string r;
    for (size_t i = 0; i < s.size(); i++) {
        if (s[i] == '+') {
            r += ' ';
        } else if (s[i] == '%' && i + 2 < s.size() + 0 && std::isxdigit((unsigned char)s[i + 1]) &&
                   std::isxdigit((unsigned char)s[i + 2])) {
            r += (char)std::strtol(s.substr(i + 1, 2).c_str(), nullptr, 16);
            i += 2;
        } else {
            r += s[i];
        }
    }
    return r;
}

void LerFormulario(const std::string& s, std::map<std::string, std::string>& args) {
    size_t ini = 0;
    while (ini <= s.size()) {
        size_t fim = s.find('&', ini);
        if (fim == std::string::npos) fim = s.size();
        const std::string par = s.substr(ini, fim - ini);
        const size_t ig = par.find('=');
        if (ig != std::string::npos) args[Decodificar(par.substr(0, ig))] = Decodificar(par.substr(ig + 1));
        else if (!par.empty()) args[Decodificar(par)] = "";
        ini = fim + 1;
    }
}

const char* Frase(int c) {
    switch (c) {
        case 200: return "OK";
        case 204: return "No Content";
        case 302: return "Found";
        case 400: return "Bad Request";
        case 401: return "Unauthorized";
        case 403: return "Forbidden";
        case 404: return "Not Found";
        case 500: return "Internal Server Error";
        case 503: return "Service Unavailable";
        default: return "Status";
    }
}

// Recebe QUALQUER GET/POST do servidor da porta 8080 e entrega ao sketch (via handleClient).
esp_err_t Manipulador(httpd_req_t* req) {
    auto* srv = static_cast<WebServer*>(req->user_ctx);
    WebServer::Pedido p;
    p.metodo = (req->method == ::HTTP_POST) ? HTTP_POST : HTTP_GET;
    const std::string completa = req->uri;
    const size_t q = completa.find('?');
    p.uri = completa.substr(0, q);
    if (q != std::string::npos) LerFormulario(completa.substr(q + 1), p.args);

    const size_t na = httpd_req_get_hdr_value_len(req, "Authorization");
    if (na > 0 && na < 256) {
        std::string v(na + 1, '\0');
        if (httpd_req_get_hdr_value_str(req, "Authorization", v.data(), na + 1) == ESP_OK) {
            v.resize(na);
            p.autorizacao = v;
        }
    }
    if (req->content_len > 0 && req->content_len <= 4096) {
        std::string b(req->content_len, '\0');
        size_t lidos = 0;
        while (lidos < b.size()) {
            const int r = httpd_req_recv(req, b.data() + lidos, b.size() - lidos);
            if (r <= 0) break;
            lidos += (size_t)r;
        }
        b.resize(lidos);
        LerFormulario(b, p.args);
    }

    srv->Servir(p);

    const std::string status = std::to_string(p.codigo) + " " + Frase(p.codigo);
    httpd_resp_set_status(req, status.c_str());
    httpd_resp_set_type(req, p.tipo.c_str());
    for (const auto& h : p.cabecalhos) httpd_resp_set_hdr(req, h.first.c_str(), h.second.c_str());
    return httpd_resp_send(req, p.corpo.data(), p.corpo.size());
}

}  // namespace
#endif

void WebServer::begin() {
    {
        std::lock_guard<std::mutex> g(mtx_);
        if (rodando_) return;
    }
#ifndef DOC_HOST_TEST
    httpd_config_t cfg = HTTPD_DEFAULT_CONFIG();
    cfg.server_port = kPortaPainel;
    cfg.ctrl_port = 32769;  // o servidor do painel de controle usa a porta de controle padrão (32768)
    cfg.stack_size = 8192;
    cfg.max_open_sockets = 3;
    cfg.max_uri_handlers = 4;
    cfg.lru_purge_enable = true;
    cfg.uri_match_fn = httpd_uri_match_wildcard;
    httpd_handle_t h = nullptr;
    if (httpd_start(&h, &cfg) != ESP_OK) {
        ESP_LOGE("DocWeb", "Não foi possível abrir o painel na porta %d", (int)kPortaPainel);
        return;
    }
    httpd_uri_t u = {};
    u.uri = "/*";
    u.handler = Manipulador;
    u.user_ctx = this;
    u.method = ::HTTP_GET;
    httpd_register_uri_handler(h, &u);
    u.method = ::HTTP_POST;
    httpd_register_uri_handler(h, &u);
    httpd_ = h;
    ESP_LOGI("DocWeb", "Painel do app na porta %d", (int)kPortaPainel);
#endif
    std::lock_guard<std::mutex> g(mtx_);
    rodando_ = true;
    parando_ = false;
}

void WebServer::stop() {
    {
        std::lock_guard<std::mutex> g(mtx_);
        if (!rodando_) return;
        parando_ = true;
        cv_.notify_all();  // solta quem estiver esperando resposta
    }
#ifndef DOC_HOST_TEST
    if (httpd_) {
        httpd_stop(static_cast<httpd_handle_t>(httpd_));
        httpd_ = nullptr;
    }
#endif
    std::lock_guard<std::mutex> g(mtx_);
    rodando_ = false;
    parando_ = false;
}

}  // namespace doc_apps::arduino
