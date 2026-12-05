/*
 * DOC — Peças do Arduino que os sketches pedem (String, WiFi, WebServer, I2S...).
 * Arquivo: main/doc_apps/doc_arduino_shims.h
 *
 * FASE A (esta): String e Preferences são de verdade (Preferences grava na memória
 * permanente do DOC). Todo o resto é INERTE: existe só para o sketch compilar
 * sem mudanças, e não faz nada (WiFi/WebServer/ESPmDNS/Update/I2S/Wire/VL53L0X).
 * Quando uma dessas peças ganhar vida (áudio, painel web, sensor), ela será
 * implementada aqui, sem tocar no sketch.
 *
 * Os arquivos de a pasta arduino_compat (WiFi.h, WebServer.h...) só
 * apontam para este, assim os "#include <WiFi.h>" do sketch continuam valendo.
 */
#pragma once

#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <functional>
#include <string>

#include "doc_arduino_compat.h"

namespace doc_apps::arduino {

// ============================================================ String
class String {
public:
    String() {}
    String(const char* c) : s_(c ? c : "") {}
    String(char c) : s_(1, c) {}
    String(const std::string& s) : s_(s) {}
    String(int v) { s_ = std::to_string(v); }
    String(unsigned v) { s_ = std::to_string(v); }
    String(long v) { s_ = std::to_string(v); }
    String(unsigned long v) { s_ = std::to_string(v); }
    String(float v, unsigned casas = 2) { fmt(v, casas); }
    String(double v, unsigned casas = 2) { fmt(v, casas); }

    const char* c_str() const { return s_.c_str(); }
    unsigned length() const { return (unsigned)s_.size(); }
    bool isEmpty() const { return s_.empty(); }
    bool reserve(unsigned n) { s_.reserve(n); return true; }
    char charAt(unsigned i) const { return i < s_.size() ? s_[i] : 0; }
    char operator[](unsigned i) const { return charAt(i); }
    char& operator[](unsigned i) { return s_[i]; }

    String& operator+=(const String& o) { s_ += o.s_; return *this; }
    String& operator+=(const char* c) { if (c) s_ += c; return *this; }
    String& operator+=(char c) { s_ += c; return *this; }
    String& operator+=(int v) { s_ += std::to_string(v); return *this; }
    String& operator+=(unsigned v) { s_ += std::to_string(v); return *this; }
    String& operator+=(long v) { s_ += std::to_string(v); return *this; }
    String& operator+=(unsigned long v) { s_ += std::to_string(v); return *this; }
    String& operator+=(float v) { String t(v); s_ += t.s_; return *this; }
    String& operator+=(double v) { String t(v); s_ += t.s_; return *this; }
    bool concat(const String& o) { s_ += o.s_; return true; }
    bool concat(const char* c) { if (c) s_ += c; return true; }
    bool concat(char c) { s_ += c; return true; }

    bool operator==(const String& o) const { return s_ == o.s_; }
    bool operator==(const char* c) const { return s_ == (c ? c : ""); }
    bool operator!=(const String& o) const { return s_ != o.s_; }
    bool operator!=(const char* c) const { return !(*this == c); }
    bool operator<(const String& o) const { return s_ < o.s_; }
    bool equals(const String& o) const { return s_ == o.s_; }
    bool equals(const char* c) const { return *this == c; }
    bool equalsIgnoreCase(const String& o) const {
        if (s_.size() != o.s_.size()) return false;
        for (size_t i = 0; i < s_.size(); i++)
            if (std::tolower((unsigned char)s_[i]) != std::tolower((unsigned char)o.s_[i])) return false;
        return true;
    }

    String substring(unsigned de) const { return de >= s_.size() ? String() : String(s_.substr(de)); }
    String substring(unsigned de, unsigned ate) const {
        if (de >= s_.size() || ate <= de) return String();
        return String(s_.substr(de, ate - de));
    }
    int indexOf(char c, unsigned de = 0) const { auto p = s_.find(c, de); return p == std::string::npos ? -1 : (int)p; }
    int indexOf(const String& o, unsigned de = 0) const { auto p = s_.find(o.s_, de); return p == std::string::npos ? -1 : (int)p; }
    int lastIndexOf(char c) const { auto p = s_.rfind(c); return p == std::string::npos ? -1 : (int)p; }
    bool startsWith(const String& o) const { return s_.rfind(o.s_, 0) == 0; }
    bool endsWith(const String& o) const {
        return s_.size() >= o.s_.size() && s_.compare(s_.size() - o.s_.size(), o.s_.size(), o.s_) == 0;
    }
    long toInt() const { return std::strtol(s_.c_str(), nullptr, 10); }
    float toFloat() const { return std::strtof(s_.c_str(), nullptr); }
    double toDouble() const { return std::strtod(s_.c_str(), nullptr); }
    void toLowerCase() { for (auto& c : s_) c = (char)std::tolower((unsigned char)c); }
    void toUpperCase() { for (auto& c : s_) c = (char)std::toupper((unsigned char)c); }
    void trim() {
        size_t a = 0, b = s_.size();
        while (a < b && std::isspace((unsigned char)s_[a])) a++;
        while (b > a && std::isspace((unsigned char)s_[b - 1])) b--;
        s_ = s_.substr(a, b - a);
    }
    void replace(const String& de, const String& para) {
        if (de.s_.empty()) return;
        size_t p = 0;
        while ((p = s_.find(de.s_, p)) != std::string::npos) { s_.replace(p, de.s_.size(), para.s_); p += para.s_.size(); }
    }
    void remove(unsigned idx, unsigned n = 0xFFFFFFFF) { if (idx < s_.size()) s_.erase(idx, n); }
    const std::string& str() const { return s_; }

private:
    void fmt(double v, unsigned casas) { char b[48]; std::snprintf(b, sizeof(b), "%.*f", (int)casas, v); s_ = b; }
    std::string s_;
};

inline String operator+(const String& a, const String& b) { String r(a); r += b; return r; }
inline String operator+(const String& a, const char* b) { String r(a); r += b; return r; }
inline String operator+(const char* a, const String& b) { String r(a); r += b; return r; }
inline String operator+(const String& a, char b) { String r(a); r += b; return r; }
inline String operator+(const String& a, int b) { String r(a); r += b; return r; }
inline String operator+(const String& a, unsigned b) { String r(a); r += b; return r; }
inline String operator+(const String& a, long b) { String r(a); r += b; return r; }
inline String operator+(const String& a, unsigned long b) { String r(a); r += b; return r; }

// ============================================================ caracteres
inline bool isDigit(int c) { return c >= '0' && c <= '9'; }
inline bool isAlpha(int c) { return std::isalpha(c) != 0; }
inline bool isAlphaNumeric(int c) { return std::isalnum(c) != 0; }
inline bool isSpace(int c) { return std::isspace(c) != 0; }
inline bool isUpperCase(int c) { return std::isupper(c) != 0; }
inline bool isLowerCase(int c) { return std::islower(c) != 0; }

constexpr float PI = 3.1415926535897932384626433832795f;
constexpr float DEG_TO_RAD = 0.017453292519943295769236907684886f;
constexpr float RAD_TO_DEG = 57.295779513082320876798154814105f;
using byte = uint8_t;
constexpr int DEC = 10, HEX = 16;

// ============================================================ rede (INERTE)
struct IPAddress {
    uint32_t v = 0;
    IPAddress() {}
    IPAddress(uint8_t a, uint8_t b, uint8_t c, uint8_t d) : v((uint32_t)a | ((uint32_t)b << 8) | ((uint32_t)c << 16) | ((uint32_t)d << 24)) {}
    String toString() const {
        char b[20];
        std::snprintf(b, sizeof(b), "%u.%u.%u.%u", (unsigned)(v & 255), (unsigned)((v >> 8) & 255), (unsigned)((v >> 16) & 255), (unsigned)((v >> 24) & 255));
        return String(b);
    }
};

enum wl_status_t { WL_IDLE_STATUS = 0, WL_NO_SSID_AVAIL = 1, WL_CONNECTED = 3, WL_CONNECT_FAILED = 4, WL_DISCONNECTED = 6 };
enum WiFiMode_t { WIFI_OFF = 0, WIFI_STA = 1, WIFI_AP = 2, WIFI_AP_STA = 3 };

struct WiFiClass {
    wl_status_t status() { return WL_DISCONNECTED; }
    IPAddress localIP() { return IPAddress(); }
    IPAddress softAPIP() { return IPAddress(); }
    bool mode(WiFiMode_t) { return true; }
    void begin(const char*, const char* = nullptr) {}
    bool softAP(const char*, const char* = nullptr) { return false; }
    bool softAPdisconnect(bool = false) { return true; }
    bool setHostname(const char*) { return true; }
    void setAutoReconnect(bool) {}
    void persistent(bool) {}
    bool disconnect(bool = false, bool = false) { return true; }
    int RSSI() { return 0; }
};
inline WiFiClass WiFi;

struct MDNSResponder {
    bool begin(const char*) { return false; }
    void addService(const char*, const char*, uint16_t) {}
};
inline MDNSResponder MDNS;

struct UpdateClass {
    bool begin(size_t = 0xFFFFFFFF) { return false; }
    size_t write(uint8_t*, size_t) { return 0; }
    bool end(bool = false) { return false; }
    bool hasError() { return true; }
    void printError(void*) {}
};
inline UpdateClass Update;
constexpr size_t UPDATE_SIZE_UNKNOWN = 0xFFFFFFFF;

struct EspClass {
    void restart() { std::printf("ESP.restart() ignorado dentro de um app do DOC\n"); }
};
inline EspClass ESP;

inline void configTime(long, int, const char*, const char* = nullptr, const char* = nullptr) {}

// ---- servidor web (inerte: não abre porta nenhuma) ----
enum HTTPMethod { HTTP_ANY = 0, HTTP_GET = 1, HTTP_POST = 2, HTTP_PUT = 3, HTTP_DELETE = 4 };
enum HTTPUploadStatus { UPLOAD_FILE_START, UPLOAD_FILE_WRITE, UPLOAD_FILE_END, UPLOAD_FILE_ABORTED };
struct HTTPUpload {
    HTTPUploadStatus status = UPLOAD_FILE_ABORTED;
    String filename, name, type;
    size_t totalSize = 0, currentSize = 0;
    uint8_t buf[1] = {0};
};

class WebServer {
public:
    using THandlerFunction = std::function<void()>;
    explicit WebServer(int = 80) {}
    void on(const String&, THandlerFunction) {}
    void on(const String&, HTTPMethod, THandlerFunction) {}
    void on(const String&, HTTPMethod, THandlerFunction, THandlerFunction) {}
    void onNotFound(THandlerFunction) {}
    void begin() {}
    void stop() {}
    void handleClient() {}
    String arg(const String&) { return String(); }
    bool hasArg(const String&) { return false; }
    bool authenticate(const char*, const char*) { return false; }
    void requestAuthentication() {}
    void sendHeader(const String&, const String&, bool = false) {}
    void send(int, const char*, const String&) {}
    void send(int, const char*, const char*) {}
    void send_P(int, const char*, const char*) {}
    HTTPUpload& upload() { return upload_; }

private:
    HTTPUpload upload_;
};

// ============================================================ áudio I2S (INERTE)
enum i2s_mode_t_ { I2S_MODE_STD = 0 };
enum i2s_bits_t_ { I2S_DATA_BIT_WIDTH_16BIT = 16 };
enum i2s_slot_t_ { I2S_SLOT_MODE_MONO = 1, I2S_SLOT_MODE_STEREO = 2 };
struct I2SClass {
    void setPins(int, int, int, int = -1, int = -1) {}
    bool begin(int, uint32_t, int, int) { return false; }  // false: o sketch fica sem som
    size_t write(const uint8_t*, size_t) { return 0; }
    void end() {}
};

// ============================================================ I2C e sensores (INERTES)
struct TwoWire {
    bool begin(int = -1, int = -1) { return true; }
    void setClock(uint32_t) {}
    void beginTransmission(uint8_t) {}
    size_t write(uint8_t) { return 1; }
    uint8_t endTransmission(bool = true) { return 4; }  // 4 = erro: ninguém respondeu
    uint8_t requestFrom(uint8_t, uint8_t) { return 0; }
    int available() { return 0; }
    int read() { return -1; }
};
inline TwoWire Wire;

// Biblioteca VL53L0X da Pololu (inerte: init() falha e o sketch segue sem o sensor)
class VL53L0X {
public:
    bool init(bool = true) { return false; }
    void setTimeout(uint16_t) {}
    bool setMeasurementTimingBudget(uint32_t) { return false; }
    void startContinuous(uint32_t = 0) {}
    uint16_t readRangeContinuousMillimeters() { return 65535; }
    bool timeoutOccurred() { return true; }
    uint8_t readReg(uint8_t) { return 0; }
};

// ============================================================ memória permanente (REAL)
class Preferences {
public:
    ~Preferences() { end(); }
    bool begin(const char* nome, bool somente_leitura = false);
    void end();
    bool clear();
    uint8_t getUChar(const char* chave, uint8_t padrao = 0);
    size_t putUChar(const char* chave, uint8_t v);
    uint16_t getUShort(const char* chave, uint16_t padrao = 0);
    size_t putUShort(const char* chave, uint16_t v);
    String getString(const char* chave, const String& padrao = String());
    size_t putString(const char* chave, const String& v);

private:
    uint32_t h_ = 0;
    bool aberto_ = false, so_leitura_ = false;
};

// ============================================================ SPI e tela do Adafruit (VIRTUAIS)
using GFXcanvas16 = ::doc_apps::DocCanvas;  // mesma conta: (largura, altura), getBuffer(), formas e texto
struct SPIClass {
    explicit SPIClass(int = 0) {}
    void begin(int = -1, int = -1, int = -1, int = -1) {}
};
constexpr int FSPI = 0, HSPI = 1;
constexpr uint8_t INITR_BLACKTAB = 1, INITR_GREENTAB = 0, INITR_REDTAB = 2;

// Telas que a plataforma entrega ao app (definidas em doc_arduino_compat.cc).
DocCanvas*& TopoAtual();   // 128x32: caixa de info (aparece no lugar dos olhos)

// O sketch acredita ter uma tela 128x160. A plataforma recebe as linhas 0..31 (caixa de info,
// mostrada por alguns segundos no lugar dos olhos) e 32..159 (a área do app).
class Adafruit_ST7735 {
public:
    Adafruit_ST7735(SPIClass*, int8_t, int8_t, int8_t) {}
    void initR(uint8_t) {}
    void setRotation(uint8_t) {}
    void setSPISpeed(uint32_t) {}
    int16_t width() const { return 128; }
    int16_t height() const { return 160; }
    void startWrite() {}
    void endWrite() {}
    void fillScreen(uint16_t cor);
    void setAddrWindow(uint16_t x, uint16_t y, uint16_t w, uint16_t h) { jx_ = x; jy_ = y; jw_ = w ? w : 1; jh_ = h; pos_ = 0; }
    void writePixels(const uint16_t* px, uint32_t n, bool = true, bool = false);

private:
    uint16_t jx_ = 0, jy_ = 0, jw_ = 128, jh_ = 160;
    uint32_t pos_ = 0;
};

// Aviso da plataforma: "mostre a caixa de info por tantos ms" (preenchido pelo gerente).
std::function<void(uint32_t)>& InfoHook();
inline void MostrarInfo(uint32_t ms) { if (InfoHook()) InfoHook()(ms); }

}  // namespace doc_apps::arduino
