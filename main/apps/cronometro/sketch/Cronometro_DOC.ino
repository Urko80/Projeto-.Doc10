/*
  ============================================================
  CRONOMETRO - PROJETO .DOC (ESP32-S3-CAM)
  ============================================================
  Display : ST7735 1.77" 160x128 (BLACKTAB, paisagem, SPI 27 MHz)
  Toque   : TTP223 no GPIO 48 (unico pino livre da pinagem)
  Bibliotecas (Gerenciador de Bibliotecas do Arduino IDE):
    - Adafruit GFX Library
    - Adafruit ST7735 and ST7789 Library

  COMO USAR
    Toque curto  -> INICIA / PAUSA
    Toque longo  -> ZERA (segure ~1,5 s)
    Serial 115200: 's' = inicia/pausa | 'r' = zera  (para testar sem o sensor)

  OBS.: configure o TTP223 em modo MOMENTANEO (sem travamento).
  ============================================================
*/

#ifndef DOC_PLATAFORMA   // no DOC essas bibliotecas nao existem: a plataforma entrega a tela
#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>
#include <SPI.h>
#endif

// ------------------------------------------------------------
// PINOS  (pinagem "pinagendoc_ai" - ja soldada)
// ------------------------------------------------------------
#define PIN_TFT_SCK    14   // Mexa aqui se mudar o pino SCK do display
#define PIN_TFT_MOSI   21   // Mexa aqui se mudar o pino MOSI do display
#define PIN_TFT_CS     38   // Mexa aqui se mudar o pino CS do display
#define PIN_TFT_DC     39   // Mexa aqui se mudar o pino DC do display
#define PIN_TFT_RST    40   // Mexa aqui se mudar o pino RESET do display
#define PIN_TOQUE      48   // Mexa aqui para trocar o pino do sensor de toque TTP223

// ------------------------------------------------------------
// AJUSTES
// ------------------------------------------------------------
const uint32_t TFT_SPI_HZ        = 27000000; // Mexa aqui para alterar a velocidade do SPI do display
const uint8_t  TFT_ROTACAO       = 1;        // Mexa aqui para girar a tela (0 a 3). 1 = paisagem
const uint32_t TEMPO_TOQUE_LONGO = 1500;     // Mexa aqui para alterar o tempo (ms) do toque longo (zerar)
const uint32_t TEMPO_DEBOUNCE    = 40;       // Mexa aqui se o sensor registrar toques falsos (ms)
const bool     TOQUE_ATIVO_ALTO  = true;     // Mexa aqui: true = sensor manda HIGH ao tocar (padrao TTP223)

// ------------------------------------------------------------
// CORES (formato RGB565)
// ------------------------------------------------------------
#define COR_FUNDO        ST77XX_BLACK   // Mexa aqui para alterar a cor de fundo da tela
#define COR_TEMPO_RODANDO ST77XX_GREEN  // Mexa aqui para alterar a cor do tempo quando esta CONTANDO
#define COR_TEMPO_PAUSADO ST77XX_YELLOW // Mexa aqui para alterar a cor do tempo quando esta PAUSADO
#define COR_TEMPO_ZERO   ST77XX_WHITE   // Mexa aqui para alterar a cor do tempo quando esta ZERADO
#define COR_TITULO       ST77XX_CYAN    // Mexa aqui para alterar a cor do titulo
#define COR_RODAPE       ST77XX_ORANGE  // Mexa aqui para alterar a cor do texto de ajuda (rodape)

// ------------------------------------------------------------
// LAYOUT DA TELA (posicoes em pixels)
// ------------------------------------------------------------
#ifdef DOC_PLATAFORMA
// No DOC a area do app e quadrada: 128 x 128 pixels (os olhos ficam na faixa de cima)
const int TITULO_X = 24, TITULO_Y = 8;     // (o titulo e desenhado em TITULO_X - 20)
const int TEMPO_X  = 16, TEMPO_Y  = 44;
const uint8_t TEMPO_TAMANHO = 2;           // 8 caracteres x 12 px = 96 px
const int ESTADO_X = 31, ESTADO_Y = 72;
const int RODAPE_X = 6,  RODAPE_Y = 100;
#else
const int TITULO_X = 40, TITULO_Y = 8;     // Mexa aqui para mover o titulo "CRONOMETRO"
const int TEMPO_X  = 8,  TEMPO_Y  = 50;    // Mexa aqui para mover o numero do tempo
const uint8_t TEMPO_TAMANHO = 3;           // Mexa aqui para alterar o tamanho do numero (3 = cabe em 160 px)
const int ESTADO_X = 50, ESTADO_Y = 90;    // Mexa aqui para mover o texto de estado (RODANDO/PAUSADO)
const int RODAPE_X = 6,  RODAPE_Y = 114;   // Mexa aqui para mover o texto de ajuda do rodape
#endif

// ------------------------------------------------------------
// OBJETOS E VARIAVEIS DE ESTADO
// ------------------------------------------------------------
#ifndef DOC_PLATAFORMA   // no DOC o objeto "tft" e a tela do app, criada pela plataforma
SPIClass spiTFT(FSPI);
Adafruit_ST7735 tft(&spiTFT, PIN_TFT_CS, PIN_TFT_DC, PIN_TFT_RST);
#endif

bool     rodando      = false;  // true = cronometro contando
uint32_t inicioMs     = 0;      // momento (millis) em que comecou a contar
uint32_t acumuladoMs  = 0;      // tempo acumulado antes de pausar

// Controle do toque
bool     tocando         = false;
uint32_t inicioToqueMs   = 0;
bool     longoJaTratado  = false;
uint32_t ultimoEventoMs  = 0;

// Controle de redesenho (so redesenha o que mudou, evita piscar)
char     textoAnterior[12] = "";
int8_t   estadoAnterior    = -1;

// ------------------------------------------------------------
// FUNCOES DO CRONOMETRO
// ------------------------------------------------------------

// Declaracao antecipada (o Arduino IDE cria sozinho; o compilador do DOC nao)
uint16_t corDoEstado(int8_t estado);

// Retorna o tempo total em milissegundos
uint32_t tempoAtualMs() {
  return rodando ? (acumuladoMs + (millis() - inicioMs)) : acumuladoMs;
}

// Inicia ou pausa
void alternarCronometro() {
  if (rodando) {
    acumuladoMs += millis() - inicioMs;   // guarda o que ja contou
    rodando = false;
  } else {
    inicioMs = millis();
    rodando = true;
  }
}

// Zera tudo
void zerarCronometro() {
  rodando = false;
  acumuladoMs = 0;
}

// ------------------------------------------------------------
// FUNCOES DE DESENHO
// ------------------------------------------------------------

// Desenha titulo e rodape (fixos)
void desenharTelaFixa() {
  tft.fillScreen(COR_FUNDO);

  tft.setTextSize(2);                       // Mexa aqui para alterar o tamanho do titulo
  tft.setTextColor(COR_TITULO);
  tft.setCursor(TITULO_X - 20, TITULO_Y);
  tft.print("CRONOMETRO");

  tft.setTextSize(1);                       // Mexa aqui para alterar o tamanho do rodape
  tft.setTextColor(COR_RODAPE);
  tft.setCursor(RODAPE_X, RODAPE_Y);
  tft.print("Toque: inicia/pausa");         // Mexa aqui para alterar o texto de ajuda (linha 1)
  tft.setCursor(RODAPE_X, RODAPE_Y + 10);
  tft.print("Segure: zera");                // Mexa aqui para alterar o texto de ajuda (linha 2)
}

// Estado atual: 0 = zerado, 1 = rodando, 2 = pausado
int8_t estadoAtual() {
  if (rodando) return 1;
  return (acumuladoMs == 0) ? 0 : 2;
}

// Atualiza o numero do tempo (MM:SS.cc) e o texto de estado
void desenharTempo() {
  uint32_t t = tempoAtualMs();

  uint32_t centesimos = (t / 10) % 100;
  uint32_t segundos   = (t / 1000) % 60;
  uint32_t minutos    = (t / 60000) % 100;   // volta a 00 depois de 99 min

  char texto[12];
  snprintf(texto, sizeof(texto), "%02lu:%02lu.%02lu",
           (unsigned long)minutos, (unsigned long)segundos, (unsigned long)centesimos);

  int8_t estado = estadoAtual();

  // So redesenha se algo mudou
  if (strcmp(texto, textoAnterior) != 0 || estado != estadoAnterior) {

    uint16_t corTempo = COR_TEMPO_ZERO;
    if (estado == 1) corTempo = COR_TEMPO_RODANDO;
    if (estado == 2) corTempo = COR_TEMPO_PAUSADO;

    // Cor do texto COM fundo = apaga o digito antigo sem precisar limpar a tela
    tft.setTextSize(TEMPO_TAMANHO);
    tft.setTextColor(corTempo, COR_FUNDO);
    tft.setCursor(TEMPO_X, TEMPO_Y);
    tft.print(texto);

    strcpy(textoAnterior, texto);
  }

  // Texto de estado (so quando o estado muda)
  if (estado != estadoAnterior) {
    tft.setTextSize(1);
    tft.setTextColor(corDoEstado(estado), COR_FUNDO);
    tft.setCursor(ESTADO_X, ESTADO_Y);
    if (estado == 0) tft.print("  PRONTO   ");   // Mexa aqui para alterar o texto "zerado"
    if (estado == 1) tft.print(" RODANDO   ");    // Mexa aqui para alterar o texto "contando"
    if (estado == 2) tft.print("  PAUSADO  ");   // Mexa aqui para alterar o texto "pausado"
    estadoAnterior = estado;
  }
}

// Cor usada no texto de estado
uint16_t corDoEstado(int8_t estado) {
  if (estado == 1) return COR_TEMPO_RODANDO;
  if (estado == 2) return COR_TEMPO_PAUSADO;
  return COR_TEMPO_ZERO;
}

// ------------------------------------------------------------
// LEITURA DO SENSOR DE TOQUE (TTP223)
// ------------------------------------------------------------
void lerToque() {
  bool nivel = digitalRead(PIN_TOQUE);
  bool tocadoAgora = TOQUE_ATIVO_ALTO ? nivel : !nivel;
  uint32_t agora = millis();

  // Comecou a tocar
  if (tocadoAgora && !tocando && (agora - ultimoEventoMs > TEMPO_DEBOUNCE)) {
    tocando = true;
    inicioToqueMs = agora;
    longoJaTratado = false;
    ultimoEventoMs = agora;
  }

  // Segurando: se passou do tempo longo, ZERA (uma unica vez)
  if (tocando && tocadoAgora && !longoJaTratado &&
      (agora - inicioToqueMs >= TEMPO_TOQUE_LONGO)) {
    zerarCronometro();
    longoJaTratado = true;
  }

  // Soltou: se foi toque curto, INICIA/PAUSA
  if (!tocadoAgora && tocando && (agora - ultimoEventoMs > TEMPO_DEBOUNCE)) {
    tocando = false;
    ultimoEventoMs = agora;
    if (!longoJaTratado) alternarCronometro();
  }
}

// Comandos pela Serial (teste sem o sensor)
void lerSerial() {
  while (Serial.available()) {
    char c = Serial.read();
    if (c == 's') alternarCronometro();   // Mexa aqui para trocar a tecla de iniciar/pausar
    if (c == 'r') zerarCronometro();      // Mexa aqui para trocar a tecla de zerar
  }
}

// ------------------------------------------------------------
// SETUP / LOOP
// ------------------------------------------------------------
void setup() {
  Serial.begin(115200);
  pinMode(PIN_TOQUE, INPUT);              // TTP223 ja tem saida ativa, sem pull-up

#ifndef DOC_PLATAFORMA   // no DOC a plataforma ja preparou a tela
  // Display (mesma configuracao testada: ST7735 BLACKTAB, paisagem)
  spiTFT.begin(PIN_TFT_SCK, -1, PIN_TFT_MOSI, PIN_TFT_CS);
  tft.initR(INITR_BLACKTAB);              // Mexa aqui se as cores/bordas sairem erradas (ex.: INITR_GREENTAB)
  tft.setSPISpeed(TFT_SPI_HZ);
  tft.setRotation(TFT_ROTACAO);
#endif

  desenharTelaFixa();
  desenharTempo();
}

void loop() {
  lerToque();
  lerSerial();
  desenharTempo();
  delay(5);   // Mexa aqui para alterar a taxa de atualizacao (menor = mais fluido)
}
