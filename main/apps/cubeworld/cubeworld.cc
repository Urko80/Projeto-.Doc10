/*
 * DOC — App CubeWorld (a partir do sketch CubeWorld_V5_etapa7.ino).
 * Arquivo: main/apps/cubeworld/cubeworld.cc
 *
 * O sketch roda SEM nenhuma alteração. A plataforma entrega:
 *   - tela: o sketch acredita ter 128x160; as linhas 32..159 são a área do app e as linhas 0..31
 *     são a caixa de info, que aparece no lugar dos olhos por alguns segundos quando a ação muda;
 *   - toque: curto = toque do sketch, longo = dormir/acordar (esta ponte);
 *   - som: o sintetizador do sketch toca no alto-falante do DOC (some enquanto a IA fala);
 *   - rede: o painel web do jogo abre em http://IP-DO-DOC:8080 enquanto o app está aberto
 *     (o IP com a porta aparece na caixa de info quando o painel sobe);
 *   - voz: status, sleep, wake, touch, item, anim, auto, info.
 * Descontinuados no CubeWorld: gestos por sensor de distância e acelerômetro (ficam inertes).
 *
 * COMO ATUALIZAR O CUBEWORLD
 *   Troque sketch/CubeWorld_V5_etapa7.ino pela versão nova (pode mudar o nome do arquivo:
 *   ajuste o #include abaixo) e grave o firmware. Não precisa editar o sketch.
 *   Esta ponte usa estes nomes do sketch: setup, loop, aoToque, estado, E_VIVENDO,
 *   E_DORMINDO, E_VAZIO, sonoDesde, gMotivoSono, iniciarAnim, A_DORMIR, registrarAtividade,
 *   executarAnim, iniciarInteracaoPadrao, ITEM_NOME, IT_TOTAL, gNec, NEC_NOME, NEC_TOTAL,
 *   modoAutomatico, descreverEstado, infoExtraAte, atualizarHoraInfo, gHoraInfo.
 */
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <string>

#include "doc_apps/doc_app.h"
#include "doc_apps/doc_arduino_compat.h"
#include "doc_apps/doc_arduino_shims.h"
#include "doc_apps/doc_sketch_app.h"

#define DOC_PLATAFORMA 1

namespace app_cubeworld {

using namespace doc_apps::arduino;

#include "doc_apps/doc_sketch_inicio.h"
#include "sketch/CubeWorld_V5_etapa7.ino"
#include "doc_apps/doc_sketch_fim.h"

// ---- ponte entre o sketch e a plataforma -----------------------------------

namespace {
constexpr uint32_t kInfoMudancaMs = 3000;  // quanto tempo a caixa de info fica quando a ação muda
char g_catAnt[24] = "";
char g_nomeAnt[32] = "";
}  // namespace

// Roda antes do setup(): esquece o que a caixa de info mostrava.
static void Preparar() {
    g_catAnt[0] = '\0';
    g_nomeAnt[0] = '\0';
}

// Chamada a cada volta: relógio real e caixa de info (opção C: aparece quando a ação muda).
static void Loop() {
    atualizarHoraInfo(millis());
    {   // hora real do DOC (ele a recebe do servidor ao conectar)
        time_t t = time(nullptr);
        struct tm tm;
        localtime_r(&t, &tm);
        if (tm.tm_year >= 2025 - 1900) {
            std::snprintf(gHoraInfo, sizeof(gHoraInfo), "%02d:%02d", tm.tm_hour, tm.tm_min);
        }
    }
    loop();

    const char* cat = "";
    const char* nome = "";
    descreverEstado(cat, nome);
    if (!cat) cat = "";
    if (!nome) nome = "";
    if (std::strcmp(cat, g_catAnt) != 0 || std::strcmp(nome, g_nomeAnt) != 0) {
        std::snprintf(g_catAnt, sizeof(g_catAnt), "%s", cat);
        std::snprintf(g_nomeAnt, sizeof(g_nomeAnt), "%s", nome);
        uint32_t ms = kInfoMudancaMs;
        const uint32_t agora = millis();
        if (infoExtraAte != 0 && (int32_t)(infoExtraAte - agora) > 0) {  // texto temporário pedido pelo sketch
            ms = std::max<uint32_t>(ms, infoExtraAte - agora);
        }
        MostrarInfo(ms);
    }
}

// Toque curto = o mesmo toque do sketch. Toque longo = dormir (ou acordar).
static void Toque(doc_apps::Gesto g) {
    if (g == doc_apps::Gesto::kToque) {
        aoToque(millis());
    } else if (estado == E_VIVENDO) {
        estado = E_DORMINDO;
        sonoDesde = millis();
        gMotivoSono = 0;
        iniciarAnim(A_DORMIR);
    } else {
        registrarAtividade();
    }
}

static int AcharItem(const std::string& v) {
    char* fim = nullptr;
    long n = std::strtol(v.c_str(), &fim, 10);
    if (fim != v.c_str() && *fim == '\0') return (n >= 0 && n < IT_TOTAL) ? (int)n : -1;
    std::string alvo = v;
    for (auto& c : alvo) c = (char)std::tolower((unsigned char)c);
    for (int i = 0; i < IT_TOTAL; i++) {
        if (alvo == ITEM_NOME[i]) return i;
    }
    return -1;
}

// Comandos de voz: status, sleep, wake, touch, item <nome|número>, anim <número>, auto, info.
static bool Comando(const std::string& c, const std::string& v, std::string& resposta) {
    if (c == "sleep") {
        if (estado == E_VIVENDO) {
            estado = E_DORMINDO;
            sonoDesde = millis();
            gMotivoSono = 0;
            iniciarAnim(A_DORMIR);
        }
    } else if (c == "wake") {
        registrarAtividade();
    } else if (c == "touch") {
        aoToque(millis());
    } else if (c == "item") {
        const int n = AcharItem(v);
        if (n < 0) {
            resposta = "unknown item; use one of: rosquinha, pizza, banana, sorvete, pimenta, cafe, brocolis, bolo, bola, torta, flor, aviao, balao";
            return false;
        }
        const int codigo = iniciarInteracaoPadrao(n);
        char buf[80];
        std::snprintf(buf, sizeof(buf), "{\"item\":\"%s\",\"code\":%d}", ITEM_NOME[n], codigo);
        resposta = buf;
        return true;
    } else if (c == "anim") {
        executarAnim((int8_t)std::atoi(v.c_str()));
    } else if (c == "auto") {
        modoAutomatico = !modoAutomatico;
    } else if (c == "info") {
        MostrarInfo(6000);
    } else if (c != "status") {
        resposta = "unknown command; use status, sleep, wake, touch, item, anim, auto or info";
        return false;
    }
    std::string s = std::string("{\"state\":\"") + (estado == E_VIVENDO ? "living" : (estado == E_DORMINDO ? "sleeping" : "empty")) +
                    "\",\"auto\":" + (modoAutomatico ? "true" : "false") + ",\"needs\":{";
    for (int i = 0; i < NEC_TOTAL; i++) {
        char b[48];
        std::snprintf(b, sizeof(b), "%s\"%s\":%d", i ? "," : "", NEC_NOME[i], (int)(gNec[i] + 0.5f));
        s += b;
    }
    resposta = s + "}}";
    return true;
}

static const doc_apps::AppInfo kInfo = {
    "cubeworld",
    "CubeWorld",
    "cubeworld, cube world, cubo, mundo do cubo, slim, bichinho, bichinho virtual, mascote",
    "Virtual pet living inside a cube. Touch makes it do what fits its mood; long touch puts it to sleep.",
    "status, sleep, wake, touch, item (rosquinha|pizza|banana|sorvete|pimenta|cafe|brocolis|bolo|bola|torta|flor|aviao|balao), anim (number), auto, info",
};

static std::unique_ptr<doc_apps::DocApp> Criar() {
    // loop() do sketch cuida do próprio ritmo (QUADRO_MS): chamamos a cada 10 ms
    return std::make_unique<doc_apps::SketchApp>(kInfo, setup, Loop, Preparar, Comando, Toque, 10);
}

DOC_REGISTRAR_APP(kInfo, Criar);

}  // namespace app_cubeworld
