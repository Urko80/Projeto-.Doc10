/*
 * DOC — App Cronômetro (a partir do sketch Cronometro_DOC.ino).
 * Arquivo: main/apps/cronometro/cronometro.cc
 *
 * COMO ATUALIZAR O CRONÔMETRO
 *   Troque o arquivo sketch/Cronometro_DOC.ino pela versão nova e grave o
 *   firmware. Este arquivo (a "ponte") só muda se o sketch trocar o nome das
 *   funções/variáveis usadas aqui embaixo: alternarCronometro, zerarCronometro,
 *   rodando, acumuladoMs, tempoAtualMs, estadoAtual, textoAnterior, estadoAnterior,
 *   tocando, longoJaTratado, setup e loop.
 *   Regras do sketch para funcionar no DOC: veja docs/APPS_DOC.md.
 */
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>

#include "doc_apps/doc_app.h"
#include "doc_apps/doc_arduino_compat.h"
#include "doc_apps/doc_sketch_app.h"

#define DOC_PLATAFORMA 1
#define tft (*::doc_apps::arduino::TelaAtual())   // no Cronômetro, "tft" = a área 128x128

namespace app_cronometro {

using namespace doc_apps::arduino;

#include "doc_apps/doc_sketch_inicio.h"
#include "sketch/Cronometro_DOC.ino"
#include "doc_apps/doc_sketch_fim.h"

// ---- ponte entre o sketch e a plataforma -----------------------------------

// Chamada antes do setup(): esquece o que o sketch lembrava sobre o desenho anterior.
static void Preparar() {
    textoAnterior[0] = '\0';
    estadoAnterior = -1;
    tocando = false;
    longoJaTratado = false;
}

// Comandos de voz: start, pause, reset, status.
static bool Comando(const std::string& c, const std::string&, std::string& resposta) {
    if (c == "start") {
        if (!rodando) alternarCronometro();
    } else if (c == "pause") {
        if (rodando) alternarCronometro();
    } else if (c == "reset") {
        zerarCronometro();
    } else if (c != "status") {
        resposta = "unknown command; use start, pause, reset or status";
        return false;
    }
    const int8_t e = estadoAtual();
    char buf[96];
    std::snprintf(buf, sizeof(buf), "{\"state\":\"%s\",\"elapsed_ms\":%lu}",
                  e == 1 ? "running" : (e == 2 ? "paused" : "ready"), (unsigned long)tempoAtualMs());
    resposta = buf;
    return true;
}

static const doc_apps::AppInfo kInfo = {
    "cronometro",
    "Cronômetro",
    "cronômetro, cronometro, timer, contar tempo, marcar tempo, stopwatch",
    "Stopwatch: touch starts/pauses it, long touch resets it.",
    "start, pause, reset, status",
};

static std::unique_ptr<doc_apps::DocApp> Criar() {
    return std::make_unique<doc_apps::SketchApp>(kInfo, setup, loop, Preparar, Comando);
}

DOC_REGISTRAR_APP(kInfo, Criar);

}  // namespace app_cronometro
