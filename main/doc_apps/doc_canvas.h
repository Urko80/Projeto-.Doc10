/*
 * DOC — Tela de desenho dos mini apps (RGB565 na memória).
 * Arquivo: main/doc_apps/doc_canvas.h
 *
 * Imita as funções mais usadas da Adafruit_GFX / GFXcanvas16, para que o código
 * dos sketches do Arduino (tft.fillRect, tft.setCursor, tft.print...) funcione
 * quase sem mudanças. O app desenha aqui; a plataforma copia para a tela.
 *
 * Cores: use RGB565 normal (ex.: 0xF800 = vermelho). A troca vermelho/azul que
 * a tela do DOC exige é feita pela plataforma ao copiar, não pelo app.
 *
 * Funções ainda NÃO implementadas (avise se algum sketch precisar):
 *   drawRoundRect/fillRoundRect, drawBitmap, getTextBounds, setFont (fontes GFX).
 */
#pragma once

#include <cstdarg>
#include <cstdint>
#include <cstring>

namespace doc_apps {

class DocCanvas {
public:
    DocCanvas(int16_t largura, int16_t altura);
    ~DocCanvas();
    DocCanvas(const DocCanvas&) = delete;
    DocCanvas& operator=(const DocCanvas&) = delete;

    bool ok() const { return buf_ != nullptr; }
    int16_t width() const { return w_; }
    int16_t height() const { return h_; }
    uint16_t* getBuffer() { dirty_ = true; return buf_; }
    const uint16_t* data() const { return buf_; }

    // "Mudou desde a última cópia para a tela?" (a plataforma usa para poupar trabalho)
    bool takeDirty() { bool d = dirty_; dirty_ = false; return d; }
    void markDirty() { dirty_ = true; }

    // ---- formas ----
    void drawPixel(int16_t x, int16_t y, uint16_t cor);
    void drawFastHLine(int16_t x, int16_t y, int16_t w, uint16_t cor);
    void drawFastVLine(int16_t x, int16_t y, int16_t h, uint16_t cor);
    void drawLine(int16_t x0, int16_t y0, int16_t x1, int16_t y1, uint16_t cor);
    void drawRect(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t cor);
    void fillRect(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t cor);
    void fillScreen(uint16_t cor);
    void drawCircle(int16_t x0, int16_t y0, int16_t r, uint16_t cor);
    void fillCircle(int16_t x0, int16_t y0, int16_t r, uint16_t cor);
    void drawTriangle(int16_t x0, int16_t y0, int16_t x1, int16_t y1, int16_t x2, int16_t y2, uint16_t cor);
    void fillTriangle(int16_t x0, int16_t y0, int16_t x1, int16_t y1, int16_t x2, int16_t y2, uint16_t cor);
    // Copia outra tela (mesma conta de cores) com o canto superior esquerdo em (x, y).
    void drawCanvas(const DocCanvas& origem, int16_t x, int16_t y);

    // ---- texto (fonte 5x7, célula de 6x8 pixels no tamanho 1) ----
    void setCursor(int16_t x, int16_t y) { cx_ = x; cy_ = y; }
    int16_t getCursorX() const { return cx_; }
    int16_t getCursorY() const { return cy_; }
    void setTextColor(uint16_t cor) { fg_ = bg_ = cor; }
    void setTextColor(uint16_t cor, uint16_t fundo) { fg_ = cor; bg_ = fundo; }
    void setTextSize(uint8_t s) { size_ = s ? s : 1; }
    void setTextWrap(bool w) { wrap_ = w; }
    void cp437(bool x = true) { cp437_ = x; }
    void setRotation(uint8_t) {}  // sem efeito: a plataforma controla a orientação

    size_t write(uint8_t c);
    size_t print(const char* s);
    size_t print(char c) { return write((uint8_t)c); }
    size_t print(int n) { return print((long)n); }
    size_t print(unsigned n) { return print((unsigned long)n); }
    size_t print(long n);
    size_t print(unsigned long n);
    size_t print(long long n) { return print((long)n); }
    size_t print(double v, int casas = 2);
    size_t println() { return write('\n'); }
    size_t println(const char* s) { size_t n = print(s); return n + write('\n'); }
    size_t println(char c) { size_t n = print(c); return n + write('\n'); }
    size_t println(int v) { size_t n = print(v); return n + write('\n'); }
    size_t println(unsigned v) { size_t n = print(v); return n + write('\n'); }
    size_t println(long v) { size_t n = print(v); return n + write('\n'); }
    size_t println(unsigned long v) { size_t n = print(v); return n + write('\n'); }
    size_t println(double v, int casas = 2) { size_t n = print(v, casas); return n + write('\n'); }
    int printf(const char* fmt, ...) __attribute__((format(printf, 2, 3)));

private:
    void drawChar(int16_t x, int16_t y, uint8_t c, uint16_t cor, uint16_t fundo, uint8_t s);
    void fillCircleHelper(int16_t x0, int16_t y0, int16_t r, uint8_t cantos, int16_t delta, uint16_t cor);

    int16_t w_, h_;
    uint16_t* buf_ = nullptr;
    bool dirty_ = true;
    int16_t cx_ = 0, cy_ = 0;
    uint16_t fg_ = 0xFFFF, bg_ = 0xFFFF;
    uint8_t size_ = 1;
    bool wrap_ = true, cp437_ = false;
};

}  // namespace doc_apps
