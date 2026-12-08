# Mini apps do DOC

O DOC abre mini apps dentro da "boca": os olhos sobem para a faixa de cima
(128x32) e o app ocupa a área de baixo (128x128). Só um app fica aberto por vez.

## Como abrir e fechar
- **Voz**: "DOC, abre o cronômetro" (ferramentas `self.app.open`, `self.app.close`, `self.app.command`).
  A IA do servidor entende a frase; os nomes que a pessoa pode falar vêm do campo `apelidos` de cada app.
- **Fechar**: por voz, pelo botão **BOOT**, ou segurando o sensor de toque por **4 segundos**.
- Abrir a câmera fecha o app, e abrir um app fecha a câmera.

## Estrutura
```
main/doc_apps/   núcleo da plataforma (mexa raramente)
main/apps/       um app = uma pasta
   _modelo/      modelo para copiar (não é compilado)
   cronometro/   cronometro.cc (ponte) + sketch/Cronometro_DOC.ino (o sketch)
   cubeworld/    cubeworld.cc (ponte) + sketch/CubeWorld_V5_etapa7.ino (o sketch)
```
Adicionar app: copie `_modelo`. Remover: apague a pasta. O CMake encontra sozinho.

## Contrato do app (doc_apps/doc_app.h)
`iniciar(ctx)`, `atualizar(agora_ms)` (~30x/s), `tocar(gesto)`, `comando(c, v, resposta)`, `encerrar()`.
A tela é `ctx.tela` (DocCanvas, estilo Adafruit_GFX, cores RGB565 normais).

## Como atualizar um app que veio de um sketch do Arduino
1. Troque o `.ino` dentro de `main/apps/<app>/sketch/` pela versão nova.
2. Confirme as **regras do sketch** abaixo.
3. Compile (`idf.py build`). Se o compilador reclamar de um nome em `<app>.cc` (a "ponte"),
   o sketch mudou o nome de uma função/variável: ajuste só a ponte.

### Regras para o sketch funcionar no DOC
- Os `#include <WiFi.h>`, `<SPI.h>`, `<Adafruit_ST7735.h>`... podem ficar: a plataforma tem versões de compatibilidade.
  O que mexe em hardware ou rede e precisa ser desligado no DOC fica entre `#ifndef DOC_PLATAFORMA ... #endif`:
  `#include <Adafruit_...>`, `<SPI.h>`, `SPIClass`, `Adafruit_ST7735 tft(...)`, `tft.initR`, `setSPISpeed`, Wi-Fi/OTA/servidor web.
- O objeto `tft` continua sendo usado normalmente (no DOC ele é a tela do app).
- A área é **128x128**. Posições/tamanhos que dependem da tela entram em um `#ifdef DOC_PLATAFORMA ... #else ... #endif`
  (veja as constantes de layout do Cronômetro), ou use `tft.width()` / `tft.height()`.
- Funções usadas **antes** de serem definidas precisam de declaração (`tipo nome(params);`) no começo.
  O Arduino IDE faz isso sozinho; o compilador do DOC não.
- Disponível: `millis micros delay constrain map min max random Serial.print/printf digitalRead(48) ST77XX_*`
  e as funções de desenho (`fillRect drawLine drawCircle fillTriangle print printf setTextSize ...`).
- Existem de verdade: `String`, `Preferences` (memória permanente), `GFXcanvas16`, `Adafruit_ST7735` virtual
  (tela 128x160: linhas 32..159 = área do app, 0..31 = caixa de info).
- De verdade: `WiFi` (só lê IP e sinal do DOC), `WebServer` (porta 8080), `ESP_I2S` (som no alto-falante do DOC).
- Existem só para compilar (**inertes**): `ESPmDNS`, `Update` (OTA é do DOC), `Wire` e `VL53L0X`.
- Ainda **não** existem: `drawRoundRect`, `drawBitmap`, `getTextBounds`, fontes GFX. Se um sketch precisar, avise.
- Caixa de info: o app chama `MostrarInfo(ms)` (ou, em apps de tela 128x160, desenha nas linhas 0..31).
- O sensor de toque (TTP223) deve estar em modo **momentâneo**.
- Painel web do sketch: abre na **porta 8080** do DOC (não na 80) enquanto o app está aberto; `WiFi.localIP().toString()`
  já devolve `IP:8080`. O Wi-Fi é do DOC: `WiFi.begin/softAP` não fazem nada.
- Som: o sketch escreve no `ESP_I2S` normalmente; sai no alto-falante do DOC e some enquanto a IA fala.
- Para o app lembrar dados: use `Settings` com o nome `ctx.ajustes_ns`.

## Avisos do compilador
O projeto trata avisos como erros. A ponte do app envolve o sketch com `doc_sketch_inicio.h` / `doc_sketch_fim.h`,
que silenciam avisos inofensivos do código Arduino (ex.: `if` sem chaves). Faça o mesmo em apps novos.

## Gravação
Os apps ficam **dentro** do firmware. Atualizar um app = trocar os arquivos da pasta dele e gravar o firmware.
O que você não precisa mais é mexer no resto do código do DOC.
