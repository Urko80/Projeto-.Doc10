/*
 * DOC — Camada de compatibilidade com o Arduino (para os sketches dos apps).
 * Arquivo: main/doc_apps/doc_arduino_compat.h
 *
 * Faz o código do sketch compilar quase sem mudanças:
 *   millis, micros, delay, pinMode, digitalRead, Serial, constrain, map, random,
 *   cores ST77XX_*. O objeto "tft" depende do app: a ponte (<app>.cc) define
 *   "#define tft (*TelaAtual())" (apps que desenham na área 128x128) ou usa o
 *   Adafruit_ST7735 virtual do sketch (veja doc_arduino_shims.h).
 *
 * Limites (o compilador avisa se um sketch usar algo que falta):
 *   - digitalRead só enxerga o sensor de toque (GPIO48); outros pinos devolvem LOW.
 *   - pinMode/digitalWrite não mexem em pino nenhum (o resto do robô é da plataforma).
 *   - Serial só escreve (print/printf); available() é sempre 0.
 *   - Ainda não existem: String, WiFi, WebServer, Preferences, I2S, Wire.
 */
#pragma once

#include <cmath>
#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <type_traits>

#include "doc_app.h"
#include "doc_canvas.h"

#ifdef DOC_HOST_TEST
#include <chrono>
#include <thread>
#else
#include <esp_random.h>
#include <esp_timer.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <freertos/queue.h>
#endif

#ifndef PROGMEM
#define PROGMEM
#endif
#ifndef pgm_read_byte
#define pgm_read_byte(a) (*(const uint8_t*)(a))
#define pgm_read_word(a) (*(const uint16_t*)(a))
#define pgm_read_dword(a) (*(const uint32_t*)(a))
#endif
#ifndef F
#define F(s) (s)
#endif

namespace doc_apps::arduino {

using ::doc_apps::DocCanvas;

// Tela do app que está aberto (definida em doc_arduino_compat.cc).
DocCanvas*& TelaAtual();


#ifdef DOC_HOST_TEST  // só para compilar no PC; no robô valem as definições reais do FreeRTOS
using TickType_t = uint32_t;
using QueueHandle_t = void*;
using TaskHandle_t = void*;
constexpr int pdTRUE = 1, pdFALSE = 0, pdPASS = 1;
constexpr uint32_t portMAX_DELAY = 0xFFFFFFFF;
#define pdMS_TO_TICKS(ms) ((uint32_t)(ms))
inline QueueHandle_t xQueueCreate(int, int) { return (QueueHandle_t)1; }
inline int xQueueSend(QueueHandle_t, const void*, uint32_t) { return pdTRUE; }
inline int xQueueReceive(QueueHandle_t, void*, uint32_t) { return pdFALSE; }
inline int xQueueReset(QueueHandle_t) { return pdTRUE; }
template <class F>
inline int xTaskCreatePinnedToCore(F, const char*, int, void*, int, TaskHandle_t*, int) { return pdPASS; }
#endif

// Os sketches criam a tarefa/fila de som a cada vez que o app abre. Estas versões criam UMA vez só
// (as chamadas seguintes devolvem a mesma). doc_sketch_inicio.h troca xTaskCreatePinnedToCore e
// xQueueCreate por elas, só dentro do sketch.
int TarefaUnica(void (*fn)(void*), const char* nome, uint32_t pilha, void* arg, int prio, TaskHandle_t* h, int nucleo);
QueueHandle_t FilaUnica(int tamanho, int item);

constexpr uint8_t LOW = 0, HIGH = 1;
constexpr uint8_t INPUT = 0, OUTPUT = 1, INPUT_PULLUP = 2;

// Cores da Adafruit_ST7735 (RGB565)
constexpr uint16_t ST77XX_BLACK = 0x0000, ST77XX_WHITE = 0xFFFF, ST77XX_RED = 0xF800, ST77XX_GREEN = 0x07E0,
                   ST77XX_BLUE = 0x001F, ST77XX_CYAN = 0x07FF, ST77XX_MAGENTA = 0xF81F, ST77XX_YELLOW = 0xFFE0,
                   ST77XX_ORANGE = 0xFC00;

inline uint32_t millis() {
#ifdef DOC_HOST_TEST
    using namespace std::chrono;
    return (uint32_t)duration_cast<milliseconds>(steady_clock::now().time_since_epoch()).count();
#else
    return (uint32_t)(esp_timer_get_time() / 1000);
#endif
}
inline uint32_t micros() {
#ifdef DOC_HOST_TEST
    using namespace std::chrono;
    return (uint32_t)duration_cast<microseconds>(steady_clock::now().time_since_epoch()).count();
#else
    return (uint32_t)esp_timer_get_time();
#endif
}
inline void delay(uint32_t ms) {
#ifdef DOC_HOST_TEST
    std::this_thread::sleep_for(std::chrono::milliseconds(ms));
#else
    vTaskDelay(pdMS_TO_TICKS(ms ? ms : 1));
#endif
}
inline void delayMicroseconds(uint32_t) {}

// Pinos: só o sensor de toque (GPIO48) é visível.
constexpr int kPinoToque = 48;
inline void pinMode(int, int) {}
inline void digitalWrite(int, int) {}
inline int digitalRead(int pino) { return (pino == kPinoToque && ::doc_apps::ToquePressionado()) ? HIGH : LOW; }

template <class T, class L, class H>
constexpr T constrain(T v, L lo, H hi) { return v < (T)lo ? (T)lo : (v > (T)hi ? (T)hi : v); }
inline long map(long x, long in0, long in1, long out0, long out1) {
    return (in1 == in0) ? out0 : (x - in0) * (out1 - out0) / (in1 - in0) + out0;
}
template <class A, class B>
constexpr auto min(A a, B b) -> std::common_type_t<A, B> { return a < b ? a : b; }
template <class A, class B>
constexpr auto max(A a, B b) -> std::common_type_t<A, B> { return a > b ? a : b; }

inline long random(long ate) {
#ifdef DOC_HOST_TEST
    return ate > 0 ? std::rand() % ate : 0;
#else
    return ate > 0 ? (long)(esp_random() % (uint32_t)ate) : 0;
#endif
}
inline long random(long de, long ate) { return de + random(ate - de); }
inline void randomSeed(unsigned long) {}
#ifdef DOC_HOST_TEST
inline uint32_t esp_random() { return (uint32_t)std::rand(); }
#else
using ::esp_random;
#endif

struct SerialShim {
    void begin(unsigned long) {}
    int available() { return 0; }
    int read() { return -1; }
    void print(const char* s) { std::fputs(s, stdout); }
    void print(char c) { std::fputc(c, stdout); }
    void print(long v) { std::printf("%ld", v); }
    void print(int v) { std::printf("%d", v); }
    void print(unsigned v) { std::printf("%u", v); }
    void print(unsigned long v) { std::printf("%lu", v); }
    void print(double v, int c = 2) { std::printf("%.*f", c, v); }
    void println() { std::fputc('\n', stdout); }
    void println(const char* s) { std::puts(s); }
    void println(long v) { std::printf("%ld\n", v); }
    void println(int v) { std::printf("%d\n", v); }
    void println(unsigned v) { std::printf("%u\n", v); }
    void println(unsigned long v) { std::printf("%lu\n", v); }
    void println(double v, int c = 2) { std::printf("%.*f\n", c, v); }
    int printf(const char* fmt, ...) __attribute__((format(printf, 2, 3))) {
        va_list ap;
        va_start(ap, fmt);
        int n = std::vprintf(fmt, ap);
        va_end(ap);
        return n;
    }
};
inline SerialShim Serial;

}  // namespace doc_apps::arduino
