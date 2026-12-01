/*
 * DOC — Tela de desenho dos mini apps (implementação).
 * Arquivo: main/doc_apps/doc_canvas.cc
 */
#include "doc_canvas.h"

#include <cstdio>
#include <cstdlib>

#include "doc_font5x7.h"

#ifndef DOC_HOST_TEST
#include <esp_heap_caps.h>
#endif

namespace doc_apps {

namespace {
inline void trocar(int16_t& a, int16_t& b) { int16_t t = a; a = b; b = t; }
inline int16_t absi(int16_t v) { return v < 0 ? -v : v; }
}  // namespace

DocCanvas::DocCanvas(int16_t largura, int16_t altura) : w_(largura), h_(altura) {
    const size_t bytes = (size_t)w_ * h_ * sizeof(uint16_t);
#ifdef DOC_HOST_TEST
    buf_ = (uint16_t*)calloc(1, bytes);
#else
    // PSRAM primeiro (sobra bastante); se falhar, memória interna.
    buf_ = (uint16_t*)heap_caps_calloc(1, bytes, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
    if (buf_ == nullptr) buf_ = (uint16_t*)heap_caps_calloc(1, bytes, MALLOC_CAP_8BIT);
#endif
}

DocCanvas::~DocCanvas() {
#ifdef DOC_HOST_TEST
    free(buf_);
#else
    heap_caps_free(buf_);
#endif
}

void DocCanvas::drawPixel(int16_t x, int16_t y, uint16_t cor) {
    if (!buf_ || x < 0 || y < 0 || x >= w_ || y >= h_) return;
    buf_[(int32_t)y * w_ + x] = cor;
    dirty_ = true;
}

void DocCanvas::drawFastHLine(int16_t x, int16_t y, int16_t w, uint16_t cor) {
    if (!buf_ || y < 0 || y >= h_ || w <= 0) return;
    int16_t x1 = x + w;  // exclusivo
    if (x < 0) x = 0;
    if (x1 > w_) x1 = w_;
    if (x1 <= x) return;
    uint16_t* p = buf_ + (int32_t)y * w_ + x;
    for (int16_t i = x; i < x1; i++) *p++ = cor;
    dirty_ = true;
}

void DocCanvas::drawFastVLine(int16_t x, int16_t y, int16_t h, uint16_t cor) {
    if (!buf_ || x < 0 || x >= w_ || h <= 0) return;
    int16_t y1 = y + h;
    if (y < 0) y = 0;
    if (y1 > h_) y1 = h_;
    if (y1 <= y) return;
    uint16_t* p = buf_ + (int32_t)y * w_ + x;
    for (int16_t i = y; i < y1; i++, p += w_) *p = cor;
    dirty_ = true;
}

void DocCanvas::fillRect(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t cor) {
    if (w <= 0 || h <= 0) return;
    for (int16_t j = 0; j < h; j++) drawFastHLine(x, y + j, w, cor);
}

void DocCanvas::fillScreen(uint16_t cor) { fillRect(0, 0, w_, h_, cor); }

void DocCanvas::drawRect(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t cor) {
    if (w <= 0 || h <= 0) return;
    drawFastHLine(x, y, w, cor);
    drawFastHLine(x, y + h - 1, w, cor);
    drawFastVLine(x, y, h, cor);
    drawFastVLine(x + w - 1, y, h, cor);
}

void DocCanvas::drawLine(int16_t x0, int16_t y0, int16_t x1, int16_t y1, uint16_t cor) {
    if (x0 == x1) {
        if (y0 > y1) trocar(y0, y1);
        drawFastVLine(x0, y0, y1 - y0 + 1, cor);
        return;
    }
    if (y0 == y1) {
        if (x0 > x1) trocar(x0, x1);
        drawFastHLine(x0, y0, x1 - x0 + 1, cor);
        return;
    }
    const bool inclinada = absi(y1 - y0) > absi(x1 - x0);
    if (inclinada) { trocar(x0, y0); trocar(x1, y1); }
    if (x0 > x1) { trocar(x0, x1); trocar(y0, y1); }
    const int16_t dx = x1 - x0, dy = absi(y1 - y0);
    int16_t erro = dx / 2;
    const int16_t passoY = (y0 < y1) ? 1 : -1;
    for (; x0 <= x1; x0++) {
        if (inclinada) drawPixel(y0, x0, cor); else drawPixel(x0, y0, cor);
        erro -= dy;
        if (erro < 0) { y0 += passoY; erro += dx; }
    }
}

void DocCanvas::drawCircle(int16_t x0, int16_t y0, int16_t r, uint16_t cor) {
    int16_t f = 1 - r, ddx = 1, ddy = -2 * r, x = 0, y = r;
    drawPixel(x0, y0 + r, cor);
    drawPixel(x0, y0 - r, cor);
    drawPixel(x0 + r, y0, cor);
    drawPixel(x0 - r, y0, cor);
    while (x < y) {
        if (f >= 0) { y--; ddy += 2; f += ddy; }
        x++; ddx += 2; f += ddx;
        drawPixel(x0 + x, y0 + y, cor); drawPixel(x0 - x, y0 + y, cor);
        drawPixel(x0 + x, y0 - y, cor); drawPixel(x0 - x, y0 - y, cor);
        drawPixel(x0 + y, y0 + x, cor); drawPixel(x0 - y, y0 + x, cor);
        drawPixel(x0 + y, y0 - x, cor); drawPixel(x0 - y, y0 - x, cor);
    }
}

void DocCanvas::fillCircleHelper(int16_t x0, int16_t y0, int16_t r, uint8_t cantos, int16_t delta, uint16_t cor) {
    int16_t f = 1 - r, ddx = 1, ddy = -2 * r, x = 0, y = r, px = x, py = y;
    delta++;
    while (x < y) {
        if (f >= 0) { y--; ddy += 2; f += ddy; }
        x++; ddx += 2; f += ddx;
        if (x < (y + 1)) {
            if (cantos & 1) drawFastVLine(x0 + x, y0 - y, 2 * y + delta, cor);
            if (cantos & 2) drawFastVLine(x0 - x, y0 - y, 2 * y + delta, cor);
        }
        if (y != py) {
            if (cantos & 1) drawFastVLine(x0 + py, y0 - px, 2 * px + delta, cor);
            if (cantos & 2) drawFastVLine(x0 - py, y0 - px, 2 * px + delta, cor);
            py = y;
        }
        px = x;
    }
}

void DocCanvas::fillCircle(int16_t x0, int16_t y0, int16_t r, uint16_t cor) {
    drawFastVLine(x0, y0 - r, 2 * r + 1, cor);
    fillCircleHelper(x0, y0, r, 3, 0, cor);
}

void DocCanvas::drawTriangle(int16_t x0, int16_t y0, int16_t x1, int16_t y1, int16_t x2, int16_t y2, uint16_t cor) {
    drawLine(x0, y0, x1, y1, cor);
    drawLine(x1, y1, x2, y2, cor);
    drawLine(x2, y2, x0, y0, cor);
}

void DocCanvas::fillTriangle(int16_t x0, int16_t y0, int16_t x1, int16_t y1, int16_t x2, int16_t y2, uint16_t cor) {
    if (y0 > y1) { trocar(y0, y1); trocar(x0, x1); }
    if (y1 > y2) { trocar(y2, y1); trocar(x2, x1); }
    if (y0 > y1) { trocar(y0, y1); trocar(x0, x1); }
    int16_t a, b, y, ultima;
    if (y0 == y2) {  // tudo na mesma linha
        a = b = x0;
        if (x1 < a) a = x1; else if (x1 > b) b = x1;
        if (x2 < a) a = x2; else if (x2 > b) b = x2;
        drawFastHLine(a, y0, b - a + 1, cor);
        return;
    }
    const int16_t dx01 = x1 - x0, dy01 = y1 - y0, dx02 = x2 - x0, dy02 = y2 - y0, dx12 = x2 - x1, dy12 = y2 - y1;
    int32_t sa = 0, sb = 0;
    ultima = (y1 == y2) ? y1 : y1 - 1;
    for (y = y0; y <= ultima; y++) {
        a = x0 + sa / dy01;
        b = x0 + sb / dy02;
        sa += dx01;
        sb += dx02;
        if (a > b) trocar(a, b);
        drawFastHLine(a, y, b - a + 1, cor);
    }
    sa = (int32_t)dx12 * (y - y1);
    sb = (int32_t)dx02 * (y - y0);
    for (; y <= y2; y++) {
        a = x1 + sa / dy12;
        b = x0 + sb / dy02;
        sa += dx12;
        sb += dx02;
        if (a > b) trocar(a, b);
        drawFastHLine(a, y, b - a + 1, cor);
    }
}

void DocCanvas::drawCanvas(const DocCanvas& o, int16_t x, int16_t y) {
    if (!buf_ || !o.buf_) return;
    for (int16_t j = 0; j < o.h_; j++) {
        const int16_t yy = y + j;
        if (yy < 0 || yy >= h_) continue;
        for (int16_t i = 0; i < o.w_; i++) {
            const int16_t xx = x + i;
            if (xx < 0 || xx >= w_) continue;
            buf_[(int32_t)yy * w_ + xx] = o.buf_[(int32_t)j * o.w_ + i];
        }
    }
    dirty_ = true;
}

// ---------------------------------------------------------------- texto
void DocCanvas::drawChar(int16_t x, int16_t y, uint8_t c, uint16_t cor, uint16_t fundo, uint8_t s) {
    if (x >= w_ || y >= h_ || (x + 6 * s - 1) < 0 || (y + 8 * s - 1) < 0) return;
    if (!cp437_ && c >= 176) c++;  // mesmo "conserto" histórico da Adafruit_GFX
    for (int8_t i = 0; i < 5; i++) {
        uint8_t linha = kFont5x7[c * 5 + i];
        for (int8_t j = 0; j < 8; j++, linha >>= 1) {
            if (linha & 1) {
                if (s == 1) drawPixel(x + i, y + j, cor);
                else fillRect(x + i * s, y + j * s, s, s, cor);
            } else if (fundo != cor) {
                if (s == 1) drawPixel(x + i, y + j, fundo);
                else fillRect(x + i * s, y + j * s, s, s, fundo);
            }
        }
    }
    if (fundo != cor) {  // coluna de espaçamento
        if (s == 1) drawFastVLine(x + 5, y, 8, fundo);
        else fillRect(x + 5 * s, y, s, 8 * s, fundo);
    }
}

size_t DocCanvas::write(uint8_t c) {
    if (c == '\n') {
        cx_ = 0;
        cy_ += size_ * 8;
    } else if (c != '\r') {
        if (wrap_ && (cx_ + size_ * 6 > w_)) {
            cx_ = 0;
            cy_ += size_ * 8;
        }
        drawChar(cx_, cy_, c, fg_, bg_, size_);
        cx_ += size_ * 6;
    }
    return 1;
}

size_t DocCanvas::print(const char* s) {
    if (!s) return 0;
    size_t n = 0;
    while (*s) n += write((uint8_t)*s++);
    return n;
}

size_t DocCanvas::print(long n) {
    char b[24];
    snprintf(b, sizeof(b), "%ld", n);
    return print(b);
}

size_t DocCanvas::print(unsigned long n) {
    char b[24];
    snprintf(b, sizeof(b), "%lu", n);
    return print(b);
}

size_t DocCanvas::print(double v, int casas) {
    char b[40];
    snprintf(b, sizeof(b), "%.*f", casas < 0 ? 0 : casas, v);
    return print(b);
}

int DocCanvas::printf(const char* fmt, ...) {
    char b[160];
    va_list ap;
    va_start(ap, fmt);
    int n = vsnprintf(b, sizeof(b), fmt, ap);
    va_end(ap);
    print(b);
    return n;
}

}  // namespace doc_apps
