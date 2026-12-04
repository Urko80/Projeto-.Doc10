/*
 ======================================================================
  CUBEWORLD  V5  -  Mundo do sticker "SLIM (magro)"  (com o NOVO STICK)
  Projeto .Doc  |  ESP32-S3 CAM (N16R8)  |  Display ST7735 1.77" (128x160)
 ======================================================================

  ETAPA 2 - NECESSIDADES E PRIORIDADE CONTEXTUAL (secao 10A)
    - O Slim tem fome, sono, higiene, energia, diversao e exercicio; escolhe as acoes pela necessidade
      mais urgente, sem repetir uma acao antes das outras elegiveis, respeitando pausas e sequencias.
    - Serial: "nec" mostra as necessidades; "nec fome 95" (ou sono, higiene, energia, diversao, exercicio) ajusta um valor.
    - (as etapas 3, 4 e 5 abaixo completam o documento de definicoes)

  ACABAMENTO - TRANSICAO SUAVE ENTRE ACOES (secao 7G)
    - Cada troca de animacao parte da ultima pose desenhada e chega na nova com uma curva suave (a duracao
      se adapta ao tamanho da diferenca). O lado do olhar, o rosto e o sapato trocam na metade.
    - Tambem suaviza os cortes DENTRO de uma acao (etapas de Tonto, Comendo e Empurrar): SALTO_INTERNO_PX.
    - Serial: "trans" liga/desliga na hora (para comparar com e sem).
    - Chave: TRANSICAO_LIGADA (false = cortes secos de antes). Ajustes: TRANS_MS_POR_PX, TRANS_MIN_MS, TRANS_MAX_MS.
    - O sapato fica reto quando as pernas estao quase verticais (acaba o "tranco" do pe ao comecar/parar de andar).

  ETAPA 5 - SENSOR DE DISTANCIA VL53L0X (secoes 10A, 11B e 10B)
    - Detecta quando alguem SE APROXIMA e quando SE AFASTA (leitura filtrada, faixas configuraveis,
      intervalo de seguranca, sem repetir enquanto a pessoa fica parada). O Slim reage com curiosidade,
      aceno ou joinha; ao ver alguem sair, acena. Entra na MESMA fila de pedidos do toque (o toque tem
      prioridade) e nunca interrompe uma animacao.
    - I2C compartilhado: SDA = GPIO 19, SCL = GPIO 20 (100 kHz), com o PCA9685 (0x40); VL53L0X = 0x29.
      O MPU-9250 (0x68) pode usar o MESMO par de fios (nao ha outros GPIOs livres no mapa).
    - Biblioteca: "VL53L0X" da Pololu (instalar no Gerenciador de Bibliotecas). Sem ela, USAR_LIB_VL53L0X = 0.
    - Painel: cartao "Sensor de distancia" na aba Necessidades (leitura ao vivo, faixas, simular chegada/saida).
    - Serial: "dist" mostra o estado; "dist aprox" e "dist afasta" simulam.

  ETAPA 4 - PAINEL DAS NECESSIDADES NO WEBAPP (secao 10B)
    - Nova aba "Necessidades": barras ao vivo (fome, sono, higiene, energia, diversao, exercicio), ajuste
      manual de cada valor, "por que ele fez isso" (a necessidade que motivou a ultima acao), pedido de
      toque na fila, liga/desliga do sistema, limiares e botao "Simular toque".
    - API nova: /api/nec (ver hNec). /api/estado agora traz as necessidades. Liga/desliga e limiares ficam salvos.

  ETAPA 3 - SENSOR DE TOQUE CONTEXTUAL (secoes 10A e 11)
    - Um toque faz o Slim agir conforme o estado: fome -> come, sono -> descansa, diversao -> brinca,
      exercicio -> treina, sem necessidade urgente -> acena ou faz joinha. Dormindo, o toque acorda.
    - Debounce (TOQUE_ESTAVEL_MS / TOQUE_SOLTAR_MS), 1 disparo por toque e intervalo de seguranca entre acoes.
    - Nunca interrompe uma animacao: o pedido espera na fila e passa na frente das pausas e do sorteio.
    - Para ligar o sensor: USAR_SENSOR_TOQUE = true (secao 1). Sem o sensor, teste pela serial ("toque") ou pelo painel (/api/toque).

  NOVO STICK (neste arquivo)
    - O Slim usa o "novo modelo stick": cabeca grande com sombra, olhos em traco, boca, duas
      sobrancelhas flutuantes, luvas brancas e sapatos marrons, tudo com bordas suaves.
    - O tamanho e as acoes continuam as mesmas (a altura total e igual; mude com ESCALA_SLIM).
    - O ANDAR e igual ao do novo modelo (pe de apoio parado no chao, joelho por cinematica,
      sapato girando calcanhar -> planta -> ponta, bracos em oposicao) em TODAS as caminhadas.
    - O Slim pisca em QUALQUER acao e as 10 expressoes do rosto foram refeitas no estilo novo.
    - O boneco e um "modulo" separado (secoes 3 e 7A a 7F): para melhorar o personagem no futuro
      mexa so la. Efeitos, comida e objetos usam ANCORAS (ancBoca, ancMao...) e acompanham sozinhos.

  V3.1 - AJUSTES DO SEU TESTE DA FASE 1 (neste arquivo)
    - Todas as acoes 40% mais longas (ESCALA_TEMPO 1.54).
    - "Acordar e alongar" so aparece ao ligar, depois do sleep e depois de meditar.
    - Sequencias obrigatorias: cair -> ficar bravo | bater a cabeca -> tonto e vomitando
      | meditar -> acordar e alongar | sair pelo topo/fundo -> NOVO item 27 "Entrando no cubo".
    - Item 3 (lado a lado) vai de parede a parede e anda 50% mais lento; item 4 tambem.
    - Item 6: mao do joinha redesenhada. Item 7: som "oi, oi, oi".
    - Item 15: o Slim flutua ate o TETO, fica de pe de cabeca para baixo e cai quando a gravidade volta.
    - Item 16 e item 26: fundo com nuvens e marcas no chao que se movem (impressao de movimento).
    - Portas laterais maiores (84 px de altura).
    - Modo sleep: so depois que TODAS as acoes passarem ou apos 1 hora de acoes; acorda sozinho
      depois de um tempo (SONO_DURACAO_MS) ou com serial "w" / toque / acelerometro / web (Fase 2).

  VERSAO 3  (em construcao, por FASES - planilha "CubeWorld_V3_Lista_de_Implementacoes")
  ---------------------------------------------------------------------
  FASE 3 (PARCIAL, NESTE ARQUIVO)  -  INTERAGIR PELO PAINEL: COMIDA E OBJETOS
    - O painel agora tem 3 abas: Controle | Interagir | Ajustes.
    - Aba INTERAGIR: arraste uma comida ou um objeto ate o mini-cubo e solte (ou toque no item).
        COMIDAS: rosquinha, pizza, banana, sorvete, pimenta, cafe, brocolis e bolo. O Slim anda ate a comida,
        pega, come em 3 mordidas e reage de um jeito diferente a cada uma. Depois de 3 comidas seguidas ele
        fica CHEIO: recusa, arrota e cochila.
        OBJETOS: bola, torta, flor, aviao de papel e balao de agua. Arremesse com um movimento rapido do dedo:
        o Slim pega, desvia ou leva o objeto na cabeca.
    - Botoes: remover item e "Resetar o Slim" (pede confirmacao).
    - Novas animacoes: 28 "Comendo" e 29 "Recebendo objeto". Teste pela serial: "item N" (N = 0 a 12).
    - Ainda NAO feito da Fase 3: controle ao vivo, brinquedos, carinho, decorar o quarto, espelho do cubo.

  FASE 2 (feita)  -  WI-FI E AMBIENTE WEB (painel pelo celular)
    - O cubo entra na rede da sua casa (Figueiredo). Se nao conseguir, cria a PROPRIA rede
      "CubeWorld-Slim" e continua tentando a de casa. Os dois modos funcionam.
    - O endereco do painel aparece na CAIXA DE INFO ao conectar (e na serial, comando "ip").
    - Painel web com usuario e senha: botoes das 28 acoes, modo automatico, acordar/dormir,
      volume (mudo/baixo/medio/alto), recado na caixa de info, historico de acoes,
      ajustes ao vivo (sleep, pausas, chance de sair pela porta), troca da rede Wi-Fi pela
      pagina e atualizacao do firmware pela pagina (OTA).
    - Hora real (internet) na caixa de info, ao lado do volume.
    - Instalavel no celular ("Adicionar a tela inicial").
    - Tudo usa so bibliotecas que ja vem com o ESP32 (nenhuma instalacao extra).

  FASE 1 (feita)  -  SOM RETRO + VOLUME
    - Motor de som sintetizado (ondas quadrada, triangular, serra e ruido,
      com deslize de tom e vibrato), sem arquivos. Saida pelo MAX98357A.
    - Sons em TODAS as acoes (inclusive andar, passear e observar), com
      momentos exatos configurados na tabela EVENTOS_SOM (secao 9B).
    - Volume geral em 4 niveis: 0 MUDO | 1 BAIXO | 2 MEDIO | 3 ALTO
      (comando "vol N" na serial; fica salvo na memoria do ESP32).
      Na FASE 2 o mesmo controle aparece no Ambiente Web.
    - Teste de sons pela serial: "sons" lista e "som N" toca.
    - Modo sleep LIGADO (decisao da planilha). Para desligar, troque
      USAR_MODO_SLEEP para false (secao 4). A tela nunca apaga.
    - Correcao: no modo sleep a respiracao e os "Zzz" agora continuam animados.
    - Caixa de info mostra o nivel do volume (ex.: "AUTO V1").

  PROXIMAS FASES (ainda NAO neste arquivo)
    (FASE 2 ja esta neste arquivo - veja acima)
    FASE 3  Interacao pela web: jogar objetos, dar comida (rosquinha...),
            brinquedos, carinho, controle ao vivo, espelho do cubo, historico,
            botao de reset total com confirmacao.
    FASE 4  Novas animacoes e comportamentos: mosca, barata, passarinho,
            brincadeiras (basquete, corda, skate, livro, flexoes), quarta
            parede, humor do dia, reacoes ao microfone e ao toque.
    FASE 5  Jogos, despertador, lembretes, notificacoes (sem e-mail),
            imagem real da tela, celular como sensor, PWA, acesso remoto,
            camera. (Acelerometro: o codigo ja esta preparado desde a V2;
            falta definir os pinos I2C.)
    V4 ou depois: outros stickers e visitas entre stickers.

  BIBLIOTECAS (Arduino IDE > Gerenciar Bibliotecas):
    - Adafruit GFX Library
    - Adafruit ST7735 and ST7789 Library
    (Wire ja vem com o ESP32)

  ORGANIZACAO DO ARQUIVO (procure pelo numero da secao):
    1. PINAGEM ................ pinos do display, toque e I2C
    2. TELA E CORES ........... retrato, areas, cores, fps
    3. CORPO DO SLIM .......... TODAS as medidas, cores, rosto, maos, sapatos e andar do boneco
    4. COMPORTAMENTO .......... velocidade, pausas, sleep, loop
    5. ACELEROMETRO ........... ajustes do sensor (versao futura)
    6. TIPOS .................. Pose / Key / Esqueleto
    7. DESENHO ................ primitivas, caixa de info, envio p/ tela
   7A-7F. PERSONAGEM .......... o boneco: primitivas, rosto, partes, andar, esqueleto e ancoras
   7G. TRANSICAO ............. troca suave de pose entre as acoes
    8. ANIMACOES .............. UMA FUNCAO POR ANIMACAO (a parte mais editada)
    9. TABELA DE ANIMACOES .... nome, categoria e duracao de cada uma
   9B. SOM RETRO .............. sons, sintetizador e QUANDO cada som toca
   9C. INTERACAO .............. comida e objetos jogados pelo painel (itens, fisica, reacoes)
   10. ESTADOS ................ comportamento automatico e pausas
   10A. NECESSIDADES ......... fome, sono, higiene, energia, diversao, exercicio e a escolha por prioridade
   11. CONTROLES .............. serial, toque, leitura do acelerometro
   12. SETUP E LOOP

  COMO FUNCIONA UMA ANIMACAO:
    Cada animacao e uma lista de "poses-chave" (Key). O codigo calcula o
    movimento entre uma pose e outra. Cada pose e escrita assim:

      mk( x, alt, giro, tronco, cabeca,
          bracoE, cotoveloE, bracoD, cotoveloD,
          coxaE, joelhoE, coxaD, joelhoD,  rosto )

    x ........ posicao horizontal (0 = centro, negativo = esquerda)
    alt ...... altura do pulo em pixels (positivo = sobe, negativo = afunda)
    giro ..... gira o corpo todo (negativo = cai para a ESQUERDA, 180 = de cabeca p/ baixo)
    tronco ... inclina o tronco (positivo = para a DIREITA)
    cabeca ... inclina a cabeca
    bracoE/D . angulo do braco: 0 = pendurado, 90 = reto p/ direita, -90 = reto p/ esquerda, 180 = p/ cima
    cotovelo . dobra do antebraco (somado ao angulo do braco)
    coxa ..... angulo da perna (mesma regra do braco)
    joelho ... dobra da canela (somado ao angulo da coxa)
    rosto .... 0 normal, 1 olhos fechados, 2 bocejo, 3 bravo, 4 sorriso,
               5 tonto, 6 enjoado, 7 confuso, 8 surpreso, 9 olhando p/ cima
    E = esquerda da TELA, D = direita da TELA.

  SERIAL (115200): digite o numero da animacao (0 a 29) e Enter para
  testar. "l" lista, "a" liga/desliga o modo automatico, "s" forca o
  sleep, "w" acorda, "i" liga/desliga o monitor do acelerometro.
  SONS: "sons" lista os sons, "som N" toca o som N, "vol 0..3" muda o
  volume geral (0 mudo, 1 baixo, 2 medio, 3 alto) e "mudo" silencia tudo.
  REDE: "ip" mostra o endereco do painel e o estado do Wi-Fi.
  INTERACAO: "item N" joga o item N no cubo (0 rosquinha ... 7 bolo, 8 bola ... 12 balao).
 ======================================================================
*/

#include <Arduino.h>
#include <SPI.h>
#include <Wire.h>
#include <Preferences.h>     // guarda o volume na memoria do ESP32
#include <ESP_I2S.h>         // saida de audio (I2S - core ESP32 3.x) para o amplificador MAX98357A
#include <WiFi.h>            // Wi-Fi (rede de casa e rede propria)
#include <WebServer.h>       // servidor do painel web
#include <ESPmDNS.h>         // nome "cubeworld.local"
#include <Update.h>          // atualizacao do firmware pela pagina (OTA)
#include <time.h>            // hora real
#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>
// Sensor de distancia: biblioteca "VL53L0X" do autor Pololu (Arduino IDE > Gerenciar Bibliotecas).
// O IDE so adiciona uma biblioteca ao projeto quando encontra o #include "solto" (a deteccao automatica
// __has_include NAO funciona nisso). Por isso o interruptor e este numero:
#define USAR_LIB_VL53L0X 1      //Mexa aqui: 1 = usa a biblioteca (precisa estar instalada) | 0 = compila sem ela (sensor de distancia desligado)
#if USAR_LIB_VL53L0X
  #include <VL53L0X.h>
  #define TEM_LIB_VL53L0X 1
#else
  #define TEM_LIB_VL53L0X 0
#endif

// ======================================================================
// 1. PINAGEM  (a mesma da pinagem "pinagendoc_ai" ja soldada)
// ======================================================================
#define PINO_TFT_SCK    14   //Mexa aqui para alterar o pino SCK do display
#define PINO_TFT_MOSI   21   //Mexa aqui para alterar o pino MOSI (SDA) do display
#define PINO_TFT_CS     38   //Mexa aqui para alterar o pino CS do display
#define PINO_TFT_DC     39   //Mexa aqui para alterar o pino DC do display
#define PINO_TFT_RST    40   //Mexa aqui para alterar o pino RESET do display
//  A luz de fundo (BL) do display esta ligada direto no 3V3.

#define PINO_TOQUE      48   //Mexa aqui para alterar o pino do sensor de toque TTP223 (GPIO 48 era o unico livre)
const bool USAR_SENSOR_TOQUE = false;  //Mexa aqui: troque para true quando ligar o TTP223

// Barramento I2C COMPARTILHADO (do mapa de pinagem): PCA9685 (0x40), VL53L0X (0x29) e, se ligar, MPU-9250 (0x68).
// ATENCAO: GPIO 19/20 tambem sao os pinos USB nativos do ESP32-S3. Como a gravacao e a serial usam a USB-C da UART
// (GPIO 43/44), tudo bem; mantenha "USB CDC On Boot: Disabled" no Arduino IDE.
#define PINO_I2C_SDA    19   //Mexa aqui para trocar o pino SDA (VL53L0X, PCA9685 e MPU-9250)
#define PINO_I2C_SCL    20   //Mexa aqui para trocar o pino SCL
const uint32_t I2C_CLOCK_HZ = 100000;   //Mexa aqui: velocidade do barramento (100 kHz = a do PCA9685 do projeto; ate 400000 se todos aceitarem)
const bool USAR_SENSOR_DISTANCIA = true;   //Mexa aqui: false = nunca usar o VL53L0X (mesmo com a biblioteca instalada)

// Amplificador de audio MAX98357A (pinagem "pinagendoc_ai" ja soldada)
#define PINO_AMP_BCLK   41   //Mexa aqui para alterar o pino BCLK do amplificador
#define PINO_AMP_LRC    42   //Mexa aqui para alterar o pino LRC (WS) do amplificador
#define PINO_AMP_DIN    47   //Mexa aqui para alterar o pino DIN do amplificador

// ---- Wi-Fi e Ambiente Web (FASE 2) ----
#ifdef DOC_PLATAFORMA     // no DOC, quem cuida do Wi-Fi e do painel web e a plataforma (fase B traz o painel do jogo)
const bool USAR_WIFI = false;
#else
const bool USAR_WIFI = true;                      //Mexa aqui: false = desliga o Wi-Fi e o painel web
#endif
#define WIFI_CASA_SSID   "Figueiredo"             //Mexa aqui: nome da rede Wi-Fi da sua casa (tambem da para trocar pelo painel)
#define WIFI_CASA_SENHA  "xqazwsxx"                //Mexa aqui: senha da rede Wi-Fi da sua casa
#define AP_SSID          "CubeWorld-Slim"         //Mexa aqui: nome da rede PROPRIA do cubo (usada quando a rede de casa falha)
#define SENHA_PAINEL     "slim1234"               //Mexa aqui: senha da rede propria E do painel web (minimo 8 caracteres)
#define PAINEL_USUARIO   "slim"                   //Mexa aqui: usuario do painel web
#define MDNS_NOME        "cubeworld"              //Mexa aqui: nome para abrir no navegador (http://cubeworld.local)
const uint32_t REDE_TEMPO_TENTATIVA_MS = 20000;   //Mexa aqui: quanto tempo tenta a rede de casa ao ligar antes de criar a rede propria
const uint32_t REDE_QUEDA_MS           = 60000;   //Mexa aqui: se a rede de casa cair por mais que isso, liga a rede propria
const long     FUSO_HORARIO_S          = -3 * 3600;   //Mexa aqui: fuso horario em segundos (-3 horas = horario de Brasilia)
const uint32_t RECADO_DURACAO_MS       = 20000;   //Mexa aqui: quanto tempo o recado fica na caixa de info
#define VERSAO_CODIGO "3.3"

// ======================================================================
// 2. TELA E CORES   (RETRATO: 128 largura x 160 altura)
//
//        +----------------+  y = 0
//        |  CAIXA DE INFO |  128 x 32   (acao atual)
//        +----------------+  y = 32
//        |                |
//        |      CUBO      |  128 x 128  (mundo do Slim)
//        |                |
//        +----------------+  y = 160
// ======================================================================
#define ROTACAO_TELA   0     //Mexa aqui: 0 = retrato normal | 2 = retrato de cabeca para baixo (se a tela ficar invertida)

#define INFO_LARGURA   128   // caixa de informacoes
#define INFO_ALTURA    32
#define INFO_Y         0     //Mexa aqui para mudar a posicao vertical da caixa de info (0 = topo)

#define LARGURA        128   // cubo (o mundo do Slim)
#define ALTURA         128
#define CUBO_Y         32    //Mexa aqui para mudar a posicao vertical do cubo (logo abaixo da caixa de info)

const int      CHAO_Y    = 108;  //Mexa aqui para alterar a altura do chao do quarto (em pixels, dentro do cubo)
const uint32_t QUADRO_MS = 33;   //Mexa aqui para alterar a velocidade da tela (33 ms = ~30 quadros por segundo)

#define RGB565(r,g,b) ((uint16_t)((((r)&0xF8)<<8)|(((g)&0xFC)<<3)|((b)>>3)))
const uint16_t COR_FUNDO    = RGB565(196, 206, 184);  //Mexa aqui para alterar a cor do fundo do cubo (cinza-esverdeado de LCD)
const uint16_t COR_TRACO    = RGB565( 25,  30,  25);  //Mexa aqui para alterar a cor do Slim, do chao e dos tracos
const uint16_t COR_INTERIOR = RGB565(110, 120, 105);  //Mexa aqui para alterar a cor do interior das portas/escotilhas abertas
const uint16_t COR_VOMITO   = RGB565( 90, 140,  40);  //Mexa aqui para alterar a cor do vomito
const uint16_t COR_INFO_FUNDO = RGB565( 25,  30,  25);  //Mexa aqui para alterar a cor do fundo da caixa de info
const uint16_t COR_INFO_TEXTO = RGB565(196, 206, 184);  //Mexa aqui para alterar a cor do texto da caixa de info

// ======================================================================
// 3. CORPO DO SLIM  (O PERSONAGEM "NOVO STICK")
// ======================================================================
//  COMO O PERSONAGEM ESTA ORGANIZADO  (leia antes de mexer no boneco)
//  ---------------------------------------------------------------------
//  Tudo que e do DESENHO e do JEITO DE ANDAR do boneco fica em 3 lugares:
//    SECAO 3  (aqui) ............ TODAS as medidas, cores e ajustes do boneco
//    SECAO 7A a 7F  ............. o "modulo do personagem" (o codigo que desenha)
//    funcao cicloAndar (sec. 8) .. so chama o andar do modulo (7E)
//  As ANIMACOES (secao 8) nao desenham o boneco: elas so dizem os angulos de cada
//  parte (Pose). O resto do programa (efeitos, comida, objetos) nunca usa numeros
//  soltos do corpo: usa as ANCORAS (ancBoca, ancMao, ancPontaMao, ancSola, ancTopoCabeca),
//  entao se voce mudar o tamanho da cabeca, da mao ou do pe, tudo acompanha sozinho.
//
//  ONDE MEXER PARA...
//    mudar o tamanho de tudo ................ ESCALA_SLIM
//    mudar proporcoes (cabeca, tronco, pernas) C_* e RAIO_CABECA_MOD
//    mudar olhos / boca / sobrancelhas ....... bloco ROSTO (abaixo) e funcoes rosto* / expr* (7C)
//    mudar mao ou sapato ..................... blocos MAOS e SAPATOS (abaixo) e 7D
//    mudar o jeito de andar .................. bloco ANDAR (abaixo) e stickPoseAndar (7E)
//    criar uma expressao nova ................ copie uma funcao expr* (7C) e some ao switch de desenharRosto
// ======================================================================
const float ESCALA_SLIM  = 1.0f;   //Mexa aqui para alterar o TAMANHO do Slim (1.0 = normal, 1.2 = maior, 0.8 = menor)
const float ESCALA_STICK = 0.65f * ESCALA_SLIM;   // 0.65 = escala do "novo modelo stick" que o deixa do MESMO tamanho do Slim antigo
                                                  // (todas as medidas "do modelo" abaixo sao multiplicadas por ela)

// ---- ESQUELETO (px do modelo x ESCALA_STICK = px do cubo) ----
const float RAIO_CABECA_MOD = 18.0f;              //Mexa aqui para alterar o tamanho da cabeca (raio, px do modelo)
const float C_COXA        = 20.0f * ESCALA_STICK; //Mexa aqui para alterar o comprimento da coxa
const float C_CANELA      = 21.0f * ESCALA_STICK; //Mexa aqui para alterar o comprimento da canela
const float C_TRONCO      = 32.0f * ESCALA_STICK; //Mexa aqui para alterar o comprimento do tronco
const float C_BRACO       = 18.0f * ESCALA_STICK; //Mexa aqui para alterar o comprimento do braco
const float C_ANTEBRACO   = 15.0f * ESCALA_STICK; //Mexa aqui para alterar o comprimento do antebraco
const float C_RAIO_CABECA = RAIO_CABECA_MOD * ESCALA_STICK;   // (calculado) raio da cabeca em pixels do cubo
const float DR_CABECA     = C_RAIO_CABECA - 8.0f; // (calculado) quanto a cabeca e maior que a do Slim antigo (usado para afastar efeitos)
const float OMBRO_ABAIXO_PESCOCO = 1.0f;          //Mexa aqui: quanto abaixo do pescoco nascem os bracos (px do modelo)
const float STICK_CHAO_AJUSTE = 1.0f;             //Mexa aqui: ajuste fino de quanto o sapato afunda no chao (px; 1 = a sola toca a linha do chao)

// ---- CORES ----
const uint16_t COR_ST_CABECA = RGB565(255, 255, 255);   //Mexa aqui: cor do rosto (use COR_FUNDO para a cabeca ficar da cor do cubo)
const uint16_t COR_ST_SOMBRA = RGB565(190, 202, 220);   //Mexa aqui: cor da meia-lua de sombra da cabeca
const uint16_t COR_ST_MAO    = RGB565(255, 255, 255);   //Mexa aqui: cor da luva
const uint16_t COR_ST_SAPATO = RGB565(124,  79,  47);   //Mexa aqui: cor do sapato
const uint16_t COR_ST_BOCA   = RGB565(170,  60,  70);   //Mexa aqui: cor de dentro da boca aberta (bocejo, enjoo, surpresa)

// ---- ESPESSURAS (px do modelo; multiplicadas por ESCALA_STICK) ----
const float ESPESSURA_LINHA  = 1.9f;   //Mexa aqui para alterar a grossura do tronco, bracos e pernas (traco fino do sprite; 2.5 = o traco mais grosso de antes)
const float CONTORNO_CABECA  = 1.7f;   //Mexa aqui para alterar a grossura do contorno da cabeca (2.2 = o contorno mais grosso de antes)
const float LINHA_RAIO_MIN   = 0.6f;   // limite minimo (px do cubo) do raio das linhas do corpo, para nao sumirem
const float CONTORNO_MIN     = 0.75f;  // limite minimo (px do cubo) do contorno da cabeca e das maos
const float FACE_LINHA_MIN   = 0.33f;  // limite minimo (px do cubo) do raio dos tracos do rosto
const float PE_SEGUE_CANELA  = 0.85f;  //Mexa aqui: nas poses SEM andar, quanto o sapato acompanha a inclinacao da canela (1 = totalmente, 0 = sempre reto)

// ---- ROSTO (medidas "xR" = fracao do raio da cabeca; px = px do modelo) ----
//    X positivo = para a FRENTE (lado para onde o Slim olha). Y positivo = para CIMA.
const float OLHO1_X          = 0.15f;  // xR  posicao do olho de tras
const float OLHO2_X          = 0.54f;  // xR  posicao do olho da frente
const float OLHO_Y           = 0.06f;  // xR  altura do centro dos olhos
const float OLHO_METADE_ALT  = 0.44f;  // xR  metade da altura do traco do olho
const float OLHO_CURVA       = 4.0f;   // px  quanto o traco "barriga" para a frente
const float OLHO_ESPESSURA   = 1.2f;   // raio do traco do olho
const float BOCA_X           = 0.05f;  // xR
const float BOCA_Y           = -0.59f; // xR  (negativo = abaixo do centro)
const float BOCA_LARGURA     = 9.0f;   // px
const float BOCA_CURVA       = 1.0f;   // px  >0 sorriso leve, <0 boca triste, 0 reta
const float BOCA_ESPESSURA   = 0.6f;   // raio do traco da boca
const float SOBR1_X          = -0.05f; // xR  sobrancelha de tras (flutua ACIMA da cabeca, como no sprite)
const float SOBR2_X          = 0.50f;  // xR  sobrancelha da frente
const float SOBR_DIST        = 3.0f;   // px  distancia acima do topo da cabeca
const float SOBR_METADE_LARG = 4.5f;   // px  metade da largura de cada uma
const float SOBR_CURVA       = 2.0f;   // px  altura do arco
const float SOBR_ESPESSURA   = 0.5f;   // raio do traco
const float SOMBRA_DESLOC_X  = 0.20f;  // xR  sombra: maior = meia-lua mais grossa
const float SOMBRA_DESLOC_Y  = 0.06f;  // xR  sombra: desloca a meia-lua para cima
const float SOMBRA_FORCA     = 1.0f;   // 0 = sem sombra, 1 = cor cheia
const uint16_t PISCA_PERIODO_MS = 3500;//Mexa aqui: de quanto em quanto tempo o Slim pisca (em QUALQUER acao com olhos abertos)
const uint16_t PISCA_DURACAO_MS = 150; //Mexa aqui: quanto tempo o olho fica fechado ao piscar

// ---- MAOS (luva aberta: palma oval + dedos + polegar) ----
const float MAO_A            = 4.8f;   // px  meia-largura da palma
const float MAO_B            = 6.2f;   // px  meio-comprimento da palma
const float MAO_CONTORNO     = 0.9f;   // px  grossura do contorno da mao
const float MAO_DEDOS        = 0.38f;  // separacao dos dedos (fracao da meia-largura)

// ---- SAPATOS (amendoa solida, sem contorno). Medidas a partir do TORNOZELO (px do modelo) ----
const float SAP_A      = 4.0f;   // calcanhar atras do tornozelo
const float SAP_B      = 11.5f;  // bico a frente do tornozelo
const float SAP_ALTURA = 5.5f;   // sola abaixo do tornozelo
const float SAP_HB     = 6.0f;   // altura do traseiro (calcanhar alto)
const float SAP_HT     = 3.6f;   // altura do bico
const float SAP_RB     = 2.0f;   // arredondamento do traseiro
const float SAP_RT     = 3.4f;   // arredondamento do bico
const float SOLA_STICK = SAP_ALTURA * ESCALA_STICK;   // (calculado) altura da sola em pixels do cubo

// ---- ANDAR (igual ao "novo modelo stick": o pe de apoio fica parado no chao, o pe de balanco levanta e o joelho dobra por cinematica) ----
const float STICK_PASSADA     = 44.0f;  //Mexa aqui: tamanho da passada completa (2 passos), px do modelo
const float FRACAO_APOIO      = 0.60f;  //Mexa aqui: fracao do ciclo com o pe no chao (0.5 = corrida leve)
const float LEVANTE_PE        = 7.0f;   //Mexa aqui: altura maxima que o pe levanta no passo (px do modelo)
const float ALTURA_QUADRIL    = 47.0f;  //Mexa aqui: quadril -> chao ao andar (maior = pernas mais esticadas; menor = agachado)
const float BALANCO_QUADRIL   = 1.0f;   //Mexa aqui: sobe/desce do corpo a cada passo (px do modelo)
const float AMPLITUDE_BRACO   = 0.42f;  //Mexa aqui: quanto os bracos balancam ao andar (rad)
const float INCLINACAO_TRONCO = 0.02f;  //Mexa aqui: inclinacao do corpo para a frente ao andar (rad)
const float PE_PITCH_CALCANHAR = -0.22f;//Mexa aqui: giro do sapato quando o calcanhar toca o chao (rad)
const float PE_PITCH_PONTA     = 0.60f; //Mexa aqui: giro do sapato quando sai pela ponta do pe (rad)

const int     TETO_APOIO_Y  = 4;   //Mexa aqui: altura (pixels) em que os pes do Slim ficam quando ele anda no teto (item 15)
const uint8_t GROSSURA_LINHA = 2;  //Mexa aqui para alterar a espessura dos tracos dos EFEITOS (o corpo do Slim usa ESPESSURA_LINHA)

// ======================================================================
// 4. COMPORTAMENTO
// ======================================================================

// ---- velocidade geral ----
const float ESCALA_TEMPO = 1.54f;  //Mexa aqui para alterar a velocidade de TODAS as acoes (1.54 = 40% mais longas que na V3.0 | 1.10 = como antes | 1.0 = original)

// ---- andar (valores REAIS em pixels por segundo, ja incluem a escala de tempo acima) ----
const float VEL_ANDAR_REAL   = 14.0f;  //Mexa aqui: velocidade de andar nas PORTAS e no "empurrar o cubo" (pixels por segundo)
const float VEL_LENTO_REAL   = 10.0f;  //Mexa aqui: velocidade de andar dos itens 3 (lado a lado) e 4 (bater a cabeca) - 50% mais lento que antes (20)
const float VEL_PASSEIO_REAL = 10.0f;  //Mexa aqui para alterar a velocidade do "passeio devagarinho" das pausas
const float VEL_ANDAR   = VEL_ANDAR_REAL   * ESCALA_TEMPO;   // (uso interno: velocidade em "tempo de animacao")
const float VEL_PASSEIO = VEL_PASSEIO_REAL * ESCALA_TEMPO;   // (uso interno)
const float VEL_LENTO   = VEL_LENTO_REAL   * ESCALA_TEMPO;   // (uso interno)
const float PASSO_LENTO_PX = 11.0f;  //Mexa aqui para alterar o tamanho do passo dos itens 3 e 4 (menor = passinhos mais curtos)
const float AMPL_LENTO     = 0.75f;  //Mexa aqui para alterar o balanco de pernas e bracos dos itens 3 e 4 (1.0 = igual ao andar normal)

const float PASSO_PX     = STICK_PASSADA * ESCALA_STICK / 2.0f;  // tamanho de UM passo (px do cubo) = metade da passada do novo modelo (STICK_PASSADA, secao 3)

// ---- pausas entre as acoes ----
uint8_t PAUSAS_ENTRE_ACOES_MIN = 1;  //Mexa aqui para alterar o MINIMO de pausas entre duas acoes
uint8_t PAUSAS_ENTRE_ACOES_MAX = 2;  //Mexa aqui para alterar o MAXIMO de pausas entre duas acoes
//  Cada pausa dura de 3,5 a 7 segundos (observando, olhando para cima ou passeando devagar).
//  Para trocar quais pausas existem, veja LISTA_PAUSAS na secao 10.

// ---- sair pela porta / cubo vazio ----
uint8_t  CHANCE_SAIR_PELA_PORTA = 6;       //Mexa aqui para alterar a chance (%) do Slim sair pela porta sozinho (0 = nunca)
const uint32_t VAZIO_ESPERA_MS        = 8000;    //Mexa aqui para alterar quanto tempo o cubo fica vazio (persiana baixa) ate o Slim voltar

// ---- modo sleep (OPCIONAL) ----
//  LIGADO na V3 (escolha da planilha). Para o Slim ficar ativo para sempre (loop infinito), troque para false.
//  O Slim so dorme (Zzz) depois que TODAS as acoes da LISTA_SORTEIO passarem, ou depois de
//  SONO_APOS_TEMPO_MS de acoes (o que vier primeiro). A tela NUNCA apaga.
//  Ele acorda sozinho depois de SONO_DURACAO_MS ou quando alguem interage (serial "w", toque, acelerometro, web).
bool     USAR_MODO_SLEEP = true;           //Mexa aqui: true = o Slim dorme de vez em quando; false = nunca dorme (loop infinito)
const bool     SONO_APOS_TODAS_ACOES = true;     //Mexa aqui: true = dorme quando todas as acoes da lista tiverem passado
uint32_t SONO_APOS_TEMPO_MS  = 3600000UL;  //Mexa aqui: ...ou depois deste tempo de acoes (3600000 = 1 hora)
uint32_t SONO_DURACAO_MS     = 600000UL;   //Mexa aqui: quanto tempo dorme ate acordar sozinho (600000 = 10 min; 0 = so acorda com interacao)

bool modoAutomatico = true;                      //Mexa aqui: false = o Slim fica parado esperando comandos pela serial

// ---- som ----
const bool     SOM_LIGADO     = true;            //Mexa aqui: false = desliga o sistema de som por completo (nenhum som, mesmo com volume alto)
const uint32_t SOM_TAXA       = 22050;           //Mexa aqui para alterar a qualidade do som (Hz). 22050 = retro com boa definicao; 16000 = mais "8 bits"
I2SClass somI2S;                                 // instancia I2S do amplificador (core ESP32 3.x)
const uint8_t  VOLUME_PADRAO  = 1;               //Mexa aqui para alterar o volume ao ligar pela primeira vez (0 mudo, 1 baixo, 2 medio, 3 alto)
const float    VOLUME_GANHO[4] = { 0.0f, 0.12f, 0.35f, 0.80f };   //Mexa aqui para alterar a forca de cada nivel de volume (0 a 1)
const char*    VOLUME_NOME[4]  = { "MUDO", "BAIXO", "MEDIO", "ALTO" };
char gHoraInfo[8] = "--:--";                   // hora mostrada na caixa de info (atualizada pelo Wi-Fi/NTP)
uint8_t volumeNivel = VOLUME_PADRAO;             // nivel atual (mudado por "vol N" na serial e pelo Ambiente Web na Fase 2)

// ======================================================================
// 5. ACELEROMETRO / GIROSCOPIO / BUSSOLA  (VERSAO FUTURA - MPU-9250)
// ======================================================================
const bool USAR_ACELEROMETRO = false;   //Mexa aqui: troque para true quando soldar o MPU-9250 e definir PINO_I2C_SDA/SCL
const bool DEBUG_ACELEROMETRO = false;  //Mexa aqui: true = imprime gx/gy na serial para calibrar os eixos (ou use o comando "i")
const uint8_t  IMU_ENDERECO  = 0x68;    //Mexa aqui se o AD0 do sensor estiver em 3V3 (aí o endereco vira 0x69)
const uint32_t IMU_PERIODO_MS = 20;     //Mexa aqui para alterar a frequencia de leitura (20 ms = 50 leituras por segundo)

// --- Como o sensor esta montado no cubo (CALIBRACAO) ---
//  Eixos: 0 = X, 1 = Y, 2 = Z.   Sinais: +1 ou -1.
//  Passo a passo: ligue DEBUG_ACELEROMETRO, deixe o cubo EM PE (tela para voce, caixa de info no topo):
//    - "gy" deve mostrar perto de +1.0   -> se estiver -1.0 troque IMU_SINAL_CIMA; se for ~0 troque IMU_EIXO_CIMA
//    - incline o cubo para a DIREITA (lado direito da tela para baixo): "gx" deve ficar positivo
//      -> se ficar negativo troque IMU_SINAL_DIREITA; se nao mexer troque IMU_EIXO_DIREITA
const uint8_t IMU_EIXO_CIMA     = 1;    //Mexa aqui: eixo do sensor que aponta para o TOPO da tela
const int8_t  IMU_SINAL_CIMA    = 1;    //Mexa aqui: sinal desse eixo (+1 ou -1)
const uint8_t IMU_EIXO_DIREITA  = 0;    //Mexa aqui: eixo do sensor que aponta para a DIREITA da tela
const int8_t  IMU_SINAL_DIREITA = 1;    //Mexa aqui: sinal desse eixo (+1 ou -1)

// --- Sensibilidade das reacoes (valores em "g": 1.0 = a gravidade) ---
const float    IMU_LIM_TOMBO       = 0.50f;   //Mexa aqui: inclinacao para o Slim cair para o lado (0.5 g = ~30 graus; menor = mais sensivel)
const float    IMU_LIM_INVERTIDO   = 0.70f;   //Mexa aqui: quao virado de cabeca para baixo o cubo precisa estar
const uint32_t IMU_DEBOUNCE_MS     = 300;     //Mexa aqui: tempo que a nova posicao precisa durar para valer (evita falsos disparos)
const float    IMU_LIM_CHACOALHAR_G = 0.90f;  //Mexa aqui: forca da sacudida para contar como "chacoalhao" (menor = mais sensivel)
const uint8_t  IMU_PICOS_PARA_TONTO = 4;      //Mexa aqui: quantos chacoalhoes seguidos deixam o Slim tonto
const uint32_t IMU_JANELA_CHACOALHAR_MS = 1500;   //Mexa aqui: janela de tempo para contar os chacoalhoes
const uint32_t IMU_INTERVALO_PICO_MS    = 100;    // intervalo minimo entre dois chacoalhoes contados
const uint32_t IMU_PAUSA_ENTRE_TONTO_MS = 10000;  //Mexa aqui: tempo minimo entre duas reacoes de "tonto"
const uint32_t IMU_EMPURRAR_APOS_MS  = 5000;      //Mexa aqui: cubo ficou inclinado por esse tempo -> o Slim tenta empurrar de volta
const uint32_t IMU_EMPURRAR_REPETE_MS = 10000;    //Mexa aqui: de quanto em quanto tempo ele tenta empurrar de novo
const uint8_t  CHANCE_BRAVO_AO_VIRAR = 40;        //Mexa aqui: ao virar o cubo de cabeca para baixo, chance (%) de ele ficar BRAVO (senao ele CAI)

// ======================================================================
// 6. TIPOS
// ======================================================================
struct Pose {
  float x, alt, giro, tronco, cabeca;
  float bracoE, cotoveloE, bracoD, cotoveloD;
  float coxaE, joelhoE, coxaD, joelhoD;
  uint8_t rosto;
  bool visivel;
  float teto;          // 0 = apoiado no chao | 1 = apoiado no TETO (cubo de cabeca para baixo)
  int8_t lado;         // para onde o Slim olha: +1 direita | -1 esquerda | 0 = mantem o lado de antes
  float peE, peD;      // giro dos sapatos (rad, + = bico para baixo). PE_AUTO = o sapato acompanha a canela (so o andar usa valores)
};

struct Key {          // pose-chave: "ms" = instante (em ms desde o inicio da animacao) em que a pose e atingida
  Pose p;
  uint16_t ms;
};

struct Ponto { float x, y; };

struct Esqueleto {    // posicoes calculadas (em pixels do cubo) de cada articulacao
  Ponto quadril, pescoco, ombro, cabeca, cotE, maoE, cotD, maoD, joeE, peE, joeD, peD;
  float angCabeca;
};

// ---- tipos do personagem (ficam aqui no topo por causa dos prototipos automaticos do Arduino IDE) ----
struct FramePe  { Ponto frente, sola; };                          // vetores do sapato: "frente" (dedos) e "sola" (chao)
struct CtxRosto { Ponto c, cima, frente; float k; bool pisca; };  // contexto para desenhar o rosto
struct SobrFace { float cima[2]; float inclina; };                // ajuste das sobrancelhas flutuantes por expressao

struct LeituraIMU {   // uma leitura do sensor de 9 eixos
  float ax, ay, az;   // acelerometro em g
  float gx, gy, gz;   // giroscopio em graus/s
  float mx, my, mz;   // bussola em microtesla (so quando a bussola for implementada)
  bool  temBussola;
};

const float PE_AUTO = 99.0f;       // valor especial de peE/peD: o sapato acompanha a canela

Pose mk(float x, float alt, float giro, float tronco, float cabeca,
        float bE, float cE, float bD, float cD,
        float qE, float jE, float qD, float jD, uint8_t rosto = 0) {
  Pose p = { x, alt, giro, tronco, cabeca, bE, cE, bD, cD, qE, jE, qD, jD, rosto, true, 0.0f, 0, PE_AUTO, PE_AUTO };
  return p;
}

#define QTD(a) (sizeof(a) / sizeof((a)[0]))
const float DEG = 0.0174532925f;   // graus -> radianos
const float DOIS_PI = 6.2831853f;

// ======================================================================
// 7. DESENHO
// ======================================================================
SPIClass spiTFT(FSPI);
Adafruit_ST7735 tft(&spiTFT, PINO_TFT_CS, PINO_TFT_DC, PINO_TFT_RST);
GFXcanvas16 canvas(LARGURA, ALTURA);                   // o CUBO e montado aqui (128x128)
GFXcanvas16 canvasInfo(INFO_LARGURA, INFO_ALTURA);     // a CAIXA DE INFO e montada aqui (128x32)

// ---- eventos que as animacoes avisam para os efeitos (zerados a cada quadro) ----
bool    gBatida  = false;   // true no instante em que o Slim bate na porta
bool    gImpacto = false;   // true no instante em que a cabeca bate na parede
int8_t  gImpactoDir = 1;    // lado do impacto (-1 esquerda, +1 direita)
int8_t  gDirStick = 1;      // para onde o Slim olha agora: +1 direita, -1 esquerda
bool    gMaoJoinha = false; // true enquanto a mao direita esta em "joinha" (item 6)
uint32_t gAgoraStick = 0;   // relogio real (ms) do quadro atual: o piscar usa este relogio
int8_t  gSaida = -1;        // como o Slim saiu do cubo: 0 porta esq, 1 porta dir, 2 topo, 3 fundo (usado pelo item 27 "Entrando no cubo")

// ---- auxiliares matematicos ----
int   ri(float v) { return (int)lroundf(v); }
float limitar(float v, float a, float b) { return v < a ? a : (v > b ? b : v); }
float misturar(float a, float b, float u) { return a + (b - a) * u; }
float suave(float u) { u = limitar(u, 0, 1); return u * u * (3 - 2 * u); }

Ponto abaixoPolar(Ponto o, float comp, float ang) {   // membro: 0 = para baixo, + = para a direita
  Ponto q = { o.x + comp * sinf(ang * DEG), o.y + comp * cosf(ang * DEG) };
  return q;
}
Ponto acimaPolar(Ponto o, float comp, float ang) {    // tronco/cabeca: 0 = para cima, + = para a direita
  Ponto q = { o.x + comp * sinf(ang * DEG), o.y - comp * cosf(ang * DEG) };
  return q;
}

// ---- primitivas de desenho ----
void linhaGrossa(float x0, float y0, float x1, float y1, uint16_t cor = COR_TRACO) {
  for (uint8_t i = 0; i < GROSSURA_LINHA; i++)
    for (uint8_t j = 0; j < GROSSURA_LINHA; j++)
      canvas.drawLine(ri(x0) + i, ri(y0) + j, ri(x1) + i, ri(y1) + j, cor);
}
void linhaGrossa(Ponto a, Ponto b, uint16_t cor = COR_TRACO) { linhaGrossa(a.x, a.y, b.x, b.y, cor); }

void elipseCheia(int cx, int cy, int a, int b, uint16_t cor) {
  if (a < 1 || b < 1) return;
  for (int dy = -b; dy <= b; dy++) {
    float w = a * sqrtf(1.0f - (float)(dy * dy) / (float)(b * b));
    canvas.drawFastHLine(cx - ri(w), cy + dy, ri(w) * 2 + 1, cor);
  }
}

void estrela(float x, float y, float r) {            // estrelinha de impacto
  int ix = ri(x), iy = ri(y), a = ri(r), d = ri(r * 0.7f);
  canvas.drawLine(ix - a, iy, ix + a, iy, COR_TRACO);
  canvas.drawLine(ix, iy - a, ix, iy + a, COR_TRACO);
  canvas.drawLine(ix - d, iy - d, ix + d, iy + d, COR_TRACO);
  canvas.drawLine(ix - d, iy + d, ix + d, iy - d, COR_TRACO);
}

void marcasBatida(Ponto m, float dx, float dy) {      // tres tracinhos de "toc toc" saindo da mao/pe
  for (int i = -1; i <= 1; i++) {
    float px = m.x + dx * 4 + (dy != 0 ? i * 4 : 0);
    float py = m.y + dy * 4 + (dx != 0 ? i * 4 : 0);
    canvas.drawLine(ri(px), ri(py), ri(px + dx * 4 + (dy != 0 ? i * 2 : 0)), ri(py + dy * 4 + (dx != 0 ? i * 2 : 0)), COR_TRACO);
  }
}

void desenharZ(float x, float y, float s) {           // letra Z (usada no sono)
  int ix = ri(x), iy = ri(y), is = ri(s);
  canvas.drawLine(ix, iy, ix + is, iy, COR_TRACO);
  canvas.drawLine(ix + is, iy, ix, iy + is, COR_TRACO);
  canvas.drawLine(ix, iy + is, ix + is, iy + is, COR_TRACO);
}

void desenharInterrogacao(float x, float y) {         // "?" de confuso
  static const int8_t pts[][2] = { {-3,-4}, {-1,-6}, {2,-6}, {4,-4}, {4,-2}, {1,0}, {1,2} };
  for (uint8_t i = 0; i < 6; i++)
    linhaGrossa(x + pts[i][0], y + pts[i][1], x + pts[i + 1][0], y + pts[i + 1][1]);
  canvas.fillRect(ri(x), ri(y) + 5, 2, 2, COR_TRACO);
}

void desenharRaiva(float x, float y, float r) {       // simbolo de raiva (cruz de 4 tracos)
  int ix = ri(x), iy = ri(y), a = ri(r), g = ri(r * 0.4f);
  canvas.drawLine(ix - a, iy - g, ix - g, iy - g, COR_TRACO);
  canvas.drawLine(ix - g, iy - g, ix - g, iy - a, COR_TRACO);
  canvas.drawLine(ix + a, iy - g, ix + g, iy - g, COR_TRACO);
  canvas.drawLine(ix + g, iy - g, ix + g, iy - a, COR_TRACO);
  canvas.drawLine(ix - a, iy + g, ix - g, iy + g, COR_TRACO);
  canvas.drawLine(ix - g, iy + g, ix - g, iy + a, COR_TRACO);
  canvas.drawLine(ix + a, iy + g, ix + g, iy + g, COR_TRACO);
  canvas.drawLine(ix + g, iy + g, ix + g, iy + a, COR_TRACO);
}

// ======================================================================
// 7A. PERSONAGEM - PRIMITIVAS COM ANTI-ALIASING (bordas suaves)
//     Formas basicas usadas por todas as partes do boneco. Nao precisa mexer.
// ======================================================================
// Mistura 'cor' sobre 'base' com opacidade a (0..1), em RGB565.
static inline uint16_t mistCor(uint16_t base, uint16_t cor, float a) {
  if (a <= 0.0f) return base;
  if (a >= 1.0f) return cor;
  const int ia = (int)(a * 256.0f);
  const int rb = (base >> 11) & 31, gb = (base >> 5) & 63, bb = base & 31;
  const int rc = (cor  >> 11) & 31, gc = (cor  >> 5) & 63, bc = cor  & 31;
  const int r = rb + ((rc - rb) * ia) / 256;
  const int g = gb + ((gc - gb) * ia) / 256;
  const int b = bb + ((bc - bb) * ia) / 256;
  return (uint16_t)((r << 11) | (g << 5) | b);
}

static inline void pintarAA(int x, int y, uint16_t cor, float a) {
  if (x < 0 || y < 0 || x >= LARGURA || y >= ALTURA) return;
  uint16_t* p = canvas.getBuffer() + y * LARGURA + x;
  *p = mistCor(*p, cor, a);
}

// Segmento com pontas arredondadas (usado em todos os "ossos").
void capsulaAA(Ponto a, Ponto b, float raio, uint16_t cor) {
  const float m = raio + 1.0f;
  const int x0 = (int)floorf(fminf(a.x, b.x) - m), x1 = (int)ceilf(fmaxf(a.x, b.x) + m);
  const int y0 = (int)floorf(fminf(a.y, b.y) - m), y1 = (int)ceilf(fmaxf(a.y, b.y) + m);
  const float vx = b.x - a.x, vy = b.y - a.y;
  const float L2 = vx * vx + vy * vy;
  const float rFora = raio + 0.5f, rDentro = raio - 0.5f;
  const float rFora2 = rFora * rFora, rDentro2 = (rDentro > 0.0f) ? rDentro * rDentro : -1.0f;
  for (int py = y0; py <= y1; py++) {
    for (int px = x0; px <= x1; px++) {
      const float qx = px + 0.5f - a.x, qy = py + 0.5f - a.y;
      const float t = (L2 > 0.0001f) ? limitar((qx * vx + qy * vy) / L2, 0.0f, 1.0f) : 0.0f;
      const float dx = qx - t * vx, dy = qy - t * vy;
      const float d2 = dx * dx + dy * dy;
      if (d2 >= rFora2) continue;                                   // fora (sem raiz quadrada)
      if (d2 <= rDentro2) { pintarAA(px, py, cor, 1.0f); continue; } // dentro (sem raiz quadrada)
      const float cob = rFora - sqrtf(d2);                          // so na borda
      if (cob > 0.0f) pintarAA(px, py, cor, cob > 1.0f ? 1.0f : cob);
    }
  }
}

// Curva suave de a ate b (c e o ponto de controle), feita de pequenas capsulas.
void curvaAA(Ponto a, Ponto c, Ponto b, float raio, uint16_t cor) {
  const int n = 6;
  Ponto ant = a;
  for (int i = 1; i <= n; i++) {
    const float t = (float)i / n, u = 1.0f - t;
    Ponto p = { u * u * a.x + 2 * u * t * c.x + t * t * b.x,
                u * u * a.y + 2 * u * t * c.y + t * t * b.y };
    capsulaAA(ant, p, raio, cor);
    ant = p;
  }
}

// Elipse preenchida. 'eixo' = vetor unitario do semi-eixo sa; sb e o perpendicular.
void elipseAA(Ponto c, Ponto eixo, float sa, float sb, uint16_t cor) {
  const float r = fmaxf(sa, sb) + 1.0f;
  const float mn = fminf(sa, sb);
  const float kFora = 1.0f + 0.5f / mn, kDentro = (mn > 0.5f) ? 1.0f - 0.5f / mn : -1.0f;
  const float kFora2 = kFora * kFora, kDentro2 = (kDentro > 0.0f) ? kDentro * kDentro : -1.0f;
  const int x0 = (int)floorf(c.x - r), x1 = (int)ceilf(c.x + r);
  const int y0 = (int)floorf(c.y - r), y1 = (int)ceilf(c.y + r);
  for (int py = y0; py <= y1; py++) {
    for (int px = x0; px <= x1; px++) {
      const float qx = px + 0.5f - c.x, qy = py + 0.5f - c.y;
      const float u = qx * eixo.x + qy * eixo.y;
      const float v = -qx * eixo.y + qy * eixo.x;
      const float k2 = (u * u) / (sa * sa) + (v * v) / (sb * sb);
      if (k2 >= kFora2) continue;                                   // fora
      if (k2 <= kDentro2) { pintarAA(px, py, cor, 1.0f); continue; } // dentro
      const float kk = sqrtf(k2);
      float cob;
      if (kk < 0.001f) {
        cob = 1.0f;
      } else {
        const float gx = u / (sa * sa), gy = v / (sb * sb);
        cob = 0.5f - (kk - 1.0f) * kk / sqrtf(gx * gx + gy * gy);   // distancia aprox. a borda
      }
      if (cob > 0.0f) pintarAA(px, py, cor, cob > 1.0f ? 1.0f : cob);
    }
  }
}

// ======================================================================
// 7B. PERSONAGEM - SAPATO E MAO: DIRECOES, PONTAS E ANCORAS
// ======================================================================
// ---- vetores do sapato: "sola" = para onde fica o chao e "frente" = para os dedos ----
//  pitch = PE_AUTO  -> o sapato acompanha a canela (usado nas poses em geral)
//  pitch = valor    -> giro explicito em radianos, + = bico para baixo (usado ao andar: calcanhar, planta, ponta)
FramePe framePeStick(Ponto joelho, Ponto tornozelo, float pitch) {
  FramePe f;
  if (pitch < 50.0f) {                                           // giro explicito (como no novo modelo)
    const float cs = cosf(pitch), sn = sinf(pitch);
    f.frente.x = gDirStick * cs;  f.frente.y = sn;
    f.sola.x   = -gDirStick * sn; f.sola.y   = cs;
    return f;
  }
  float ux = tornozelo.x - joelho.x, uy = tornozelo.y - joelho.y;
  const float n = sqrtf(ux * ux + uy * uy);
  if (n < 0.001f) { ux = 0; uy = 1; } else { ux /= n; uy /= n; }
  float th = atan2f(ux, uy);                                     // 0 = canela vertical, para baixo
  { const float zm = 8.0f * DEG; const float a = fabsf(th); th = (a <= zm) ? 0.0f : copysignf(a - zm, th); }   // zona morta: pernas quase retas = sapato reto (igual ao andar)
  th -= (1.0f - PE_SEGUE_CANELA) * limitar(th, -40.0f * DEG, 40.0f * DEG);
  f.sola.x = sinf(th);  f.sola.y = cosf(th);
  if (gDirStick > 0) { f.frente.x =  f.sola.y; f.frente.y = -f.sola.x; }
  else               { f.frente.x = -f.sola.y; f.frente.y =  f.sola.x; }
  return f;
}

// ---- pontos extremos do sapato (para o corpo encostar no chao/teto) ----
void pontasPeStick(Ponto joelho, Ponto tornozelo, float pitch, Ponto* o, uint8_t& n) {
  const FramePe f = framePeStick(joelho, tornozelo, pitch);
  const float k = ESCALA_STICK;
  const float xs[4] = { -SAP_A * k, SAP_B * k, -SAP_A * k, SAP_B * k };
  const float hs[4] = { SAP_ALTURA * k, SAP_ALTURA * k, (SAP_ALTURA - SAP_HB) * k, (SAP_ALTURA - SAP_HT) * k };
  for (uint8_t i = 0; i < 4; i++) {
    o[n].x = tornozelo.x + f.frente.x * xs[i] + f.sola.x * hs[i];
    o[n].y = tornozelo.y + f.frente.y * xs[i] + f.sola.y * hs[i];
    n++;
  }
}

// ---- eixo da mao: direcao do antebraco (do cotovelo para o pulso) ----
Ponto eixoMaoStick(Ponto cotovelo, Ponto pulso) {
  float ex = pulso.x - cotovelo.x, ey = pulso.y - cotovelo.y;
  const float n = sqrtf(ex * ex + ey * ey);
  if (n < 0.001f) { ex = 0; ey = 1; } else { ex /= n; ey /= n; }
  Ponto e = { ex, ey };
  return e;
}

Ponto pontaMaoStick(Ponto cotovelo, Ponto pulso) {      // ponta dos dedos
  const Ponto e = eixoMaoStick(cotovelo, pulso);
  const float c = (2.0f * MAO_B + MAO_CONTORNO) * ESCALA_STICK;
  Ponto q = { pulso.x + e.x * c, pulso.y + e.y * c };
  return q;
}

// ======================================================================
// 7C. PERSONAGEM - ROSTO  (uma funcao por expressao; todas usam as medidas da secao 3)
//     rosto: 0 normal | 1 olhos fechados | 2 bocejo | 3 bravo | 4 sorriso
//            5 tonto | 6 enjoado | 7 confuso | 8 surpreso | 9 olhando para cima
//     Coordenadas locais (lx = frente, ly = cima), em "px do modelo".
// ======================================================================
Ponto rostoPt(const CtxRosto& f, float lx, float ly) {
  Ponto p = { f.c.x + (f.frente.x * lx + f.cima.x * ly) * f.k, f.c.y + (f.frente.y * lx + f.cima.y * ly) * f.k };
  return p;
}
float rostoRaio(const CtxRosto& f, float v) { const float r = v * f.k; return r < FACE_LINHA_MIN ? FACE_LINHA_MIN : r; }

// ---- pecas do rosto (combine-as para criar expressoes novas) ----
void rostoOlho(const CtxRosto& f, float ex, float dy) {          // traco curvo ")"; pisca sozinho (PISCA_*)
  const float R = RAIO_CABECA_MOD, oy = OLHO_Y * R + dy, mh = OLHO_METADE_ALT * R;
  if (f.pisca) {
    curvaAA(rostoPt(f, ex - 3.5f, oy + 0.8f), rostoPt(f, ex, oy - 3.0f), rostoPt(f, ex + 3.5f, oy + 0.8f), rostoRaio(f, OLHO_ESPESSURA) * 0.9f, COR_TRACO);
  } else {
    curvaAA(rostoPt(f, ex, oy + mh), rostoPt(f, ex + OLHO_CURVA, oy), rostoPt(f, ex, oy - mh), rostoRaio(f, OLHO_ESPESSURA), COR_TRACO);
  }
}
void rostoOlhoFechado(const CtxRosto& f, float ex) {             // olho fechado "‿" (sempre)
  const float oy = OLHO_Y * RAIO_CABECA_MOD;
  curvaAA(rostoPt(f, ex - 3.5f, oy + 0.8f), rostoPt(f, ex, oy - 3.0f), rostoPt(f, ex + 3.5f, oy + 0.8f), rostoRaio(f, OLHO_ESPESSURA) * 0.9f, COR_TRACO);
}
void rostoBoca(const CtxRosto& f, float curv, float larg, float dy) {   // curv > 0 sorriso, < 0 triste
  const float R = RAIO_CABECA_MOD, bx = BOCA_X * R, by = BOCA_Y * R + dy, bw = BOCA_LARGURA * 0.5f * larg;
  curvaAA(rostoPt(f, bx - bw, by), rostoPt(f, bx, by - BOCA_CURVA * 2.0f * curv), rostoPt(f, bx + bw, by), rostoRaio(f, BOCA_ESPESSURA), COR_TRACO);
}
void rostoBocaOnda(const CtxRosto& f) {                           // boca ondulada (tonto, confuso)
  const float R = RAIO_CABECA_MOD, bx = BOCA_X * R, by = BOCA_Y * R;
  curvaAA(rostoPt(f, bx - 4.0f, by + 0.5f), rostoPt(f, bx - 2.0f, by - 2.0f), rostoPt(f, bx, by), rostoRaio(f, BOCA_ESPESSURA), COR_TRACO);
  curvaAA(rostoPt(f, bx, by), rostoPt(f, bx + 2.0f, by + 2.0f), rostoPt(f, bx + 4.0f, by - 0.5f), rostoRaio(f, BOCA_ESPESSURA), COR_TRACO);
}
void rostoBocaAberta(const CtxRosto& f, float rx, float ry, float dy) {   // oval escuro por dentro
  const float R = RAIO_CABECA_MOD, bx = BOCA_X * R, by = BOCA_Y * R + dy;
  const Ponto bc = rostoPt(f, bx, by);
  elipseAA(bc, f.cima, (ry + 0.7f) * f.k, (rx + 0.7f) * f.k, COR_TRACO);
  elipseAA(bc, f.cima, ry * f.k, rx * f.k, COR_ST_BOCA);
}
void rostoEspiral(const CtxRosto& f, float ex, float ey, float rmax) {    // olho tonto em espiral
  Ponto ant = rostoPt(f, ex, ey);
  for (uint8_t i = 1; i <= 14; i++) {
    const float u = (float)i / 14.0f, a = u * 2.6f * 3.14159f;
    Ponto q = rostoPt(f, ex + cosf(a) * rmax * u, ey + sinf(a) * rmax * u);
    capsulaAA(ant, q, rostoRaio(f, 0.5f), COR_TRACO);
    ant = q;
  }
}

// ---- as expressoes. 'sb' ajusta as sobrancelhas flutuantes (cima[0] = de tras, cima[1] = da frente, em px do modelo) ----
void exprNormal(const CtxRosto& f, SobrFace& sb) {
  const float R = RAIO_CABECA_MOD;
  rostoOlho(f, OLHO1_X * R, 0); rostoOlho(f, OLHO2_X * R, 0); rostoBoca(f, 1.0f, 1.0f, 0);
}
void exprOlhosFechados(const CtxRosto& f, SobrFace& sb) {
  const float R = RAIO_CABECA_MOD;
  rostoOlhoFechado(f, OLHO1_X * R); rostoOlhoFechado(f, OLHO2_X * R); rostoBoca(f, 0.6f, 0.7f, 0);
}
void exprBocejo(const CtxRosto& f, SobrFace& sb) {
  const float R = RAIO_CABECA_MOD;
  rostoOlhoFechado(f, OLHO1_X * R); rostoOlhoFechado(f, OLHO2_X * R); rostoBocaAberta(f, 2.4f, 3.2f, -0.8f);
}
void exprBravo(const CtxRosto& f, SobrFace& sb) {                 // olhos curtos, sobrancelhas "\ /" e dentes cerrados
  const float R = RAIO_CABECA_MOD, ex1 = OLHO1_X * R, ex2 = OLHO2_X * R, oy = OLHO_Y * R, mh = OLHO_METADE_ALT * R;
  const float re = rostoRaio(f, OLHO_ESPESSURA), top = oy + mh * 0.95f;                   // 'top' = altura das sobrancelhas
  curvaAA(rostoPt(f, ex1, oy + mh * 0.10f), rostoPt(f, ex1 + 1.0f, oy - mh * 0.35f), rostoPt(f, ex1, oy - mh * 0.75f), re, COR_TRACO);
  curvaAA(rostoPt(f, ex2, oy + mh * 0.10f), rostoPt(f, ex2 + 1.0f, oy - mh * 0.35f), rostoPt(f, ex2, oy - mh * 0.75f), re, COR_TRACO);
  capsulaAA(rostoPt(f, ex1 - 3.4f, top + 2.6f), rostoPt(f, ex1 + 3.0f, top - 0.6f), rostoRaio(f, 1.4f), COR_TRACO);
  capsulaAA(rostoPt(f, ex2 + 3.4f, top + 2.6f), rostoPt(f, ex2 - 3.0f, top - 0.6f), rostoRaio(f, 1.4f), COR_TRACO);
  const float bx = BOCA_X * R, by = BOCA_Y * R;
  const float zz[5][2] = { { -4.5f, 0.6f }, { -2.2f, -1.6f }, { 0.0f, 0.6f }, { 2.2f, -1.6f }, { 4.5f, 0.6f } };
  for (uint8_t i = 0; i < 4; i++)
    capsulaAA(rostoPt(f, bx + zz[i][0], by + zz[i][1]), rostoPt(f, bx + zz[i + 1][0], by + zz[i + 1][1]), rostoRaio(f, BOCA_ESPESSURA), COR_TRACO);
  sb.cima[0] = sb.cima[1] = -1.0f;
}
void exprSorriso(const CtxRosto& f, SobrFace& sb) {
  const float R = RAIO_CABECA_MOD;
  rostoOlho(f, OLHO1_X * R, 0); rostoOlho(f, OLHO2_X * R, 0); rostoBoca(f, 2.6f, 1.4f, 0.6f);
}
void exprTonto(const CtxRosto& f, SobrFace& sb) {                 // olhos em espiral e boca ondulada
  const float R = RAIO_CABECA_MOD, oy = OLHO_Y * R;
  rostoEspiral(f, OLHO1_X * R + 0.5f, oy, 4.8f); rostoEspiral(f, OLHO2_X * R, oy, 4.8f);
  rostoBocaOnda(f);
}
void exprEnjoado(const CtxRosto& f, SobrFace& sb) {              // olhos "> <" e boca aberta
  const float R = RAIO_CABECA_MOD, ex1 = OLHO1_X * R, ex2 = OLHO2_X * R, oy = OLHO_Y * R, re = rostoRaio(f, OLHO_ESPESSURA);
  capsulaAA(rostoPt(f, ex1 - 2.0f, oy + 3.0f), rostoPt(f, ex1 + 2.0f, oy), re, COR_TRACO);
  capsulaAA(rostoPt(f, ex1 + 2.0f, oy), rostoPt(f, ex1 - 2.0f, oy - 3.0f), re, COR_TRACO);
  capsulaAA(rostoPt(f, ex2 + 2.0f, oy + 3.0f), rostoPt(f, ex2 - 2.0f, oy), re, COR_TRACO);
  capsulaAA(rostoPt(f, ex2 - 2.0f, oy), rostoPt(f, ex2 + 2.0f, oy - 3.0f), re, COR_TRACO);
  rostoBocaAberta(f, 2.6f, 2.6f, -0.6f);
}
void exprConfuso(const CtxRosto& f, SobrFace& sb) {              // olhos normais, boca ondulada e uma sobrancelha levantada
  const float R = RAIO_CABECA_MOD;
  rostoOlho(f, OLHO1_X * R, 0); rostoOlho(f, OLHO2_X * R, 0); rostoBocaOnda(f);
  sb.cima[1] = 3.0f; sb.inclina = 1.5f;
}
void exprSurpreso(const CtxRosto& f, SobrFace& sb) {             // olhos arregalados e boca pequena aberta
  const float R = RAIO_CABECA_MOD, ex1 = OLHO1_X * R, ex2 = OLHO2_X * R, oy = OLHO_Y * R, mh = OLHO_METADE_ALT * R;
  const Ponto o1 = rostoPt(f, ex1 + 0.5f, oy), o2 = rostoPt(f, ex2, oy);
  elipseAA(o1, f.cima, (mh * 0.55f + 0.8f) * f.k, 3.6f * f.k, COR_TRACO);
  elipseAA(o1, f.cima, mh * 0.55f * f.k, 2.8f * f.k, COR_ST_CABECA);
  elipseAA(o2, f.cima, (mh * 0.55f + 0.8f) * f.k, 3.6f * f.k, COR_TRACO);
  elipseAA(o2, f.cima, mh * 0.55f * f.k, 2.8f * f.k, COR_ST_CABECA);
  capsulaAA(rostoPt(f, ex1 + 1.0f, oy), rostoPt(f, ex1 + 1.0f, oy), rostoRaio(f, 1.1f), COR_TRACO);
  capsulaAA(rostoPt(f, ex2 + 0.5f, oy), rostoPt(f, ex2 + 0.5f, oy), rostoRaio(f, 1.1f), COR_TRACO);
  rostoBocaAberta(f, 1.9f, 2.3f, -0.6f);
  sb.cima[0] = sb.cima[1] = 2.5f;
}
void exprOlhandoCima(const CtxRosto& f, SobrFace& sb) {          // olhos no alto, inclinados, e boca levemente triste
  const float R = RAIO_CABECA_MOD, ex1 = OLHO1_X * R, ex2 = OLHO2_X * R, oy = OLHO_Y * R + 2.0f, mh = OLHO_METADE_ALT * R, re = rostoRaio(f, OLHO_ESPESSURA);
  if (f.pisca) { rostoOlho(f, ex1, 2.0f); rostoOlho(f, ex2, 2.0f); }
  else {
    curvaAA(rostoPt(f, ex1 + 1.0f, oy + mh), rostoPt(f, ex1 + 2.0f + OLHO_CURVA * 0.4f, oy), rostoPt(f, ex1 - 1.0f, oy - mh * 0.9f), re, COR_TRACO);
    curvaAA(rostoPt(f, ex2 + 1.0f, oy + mh), rostoPt(f, ex2 + 2.0f + OLHO_CURVA * 0.4f, oy), rostoPt(f, ex2 - 1.0f, oy - mh * 0.9f), re, COR_TRACO);
  }
  rostoBoca(f, -0.8f, 0.8f, 0.4f);
}

// ---- desenha o rosto (girando junto com a cabeca) + as duas sobrancelhas flutuantes ----
void desenharRosto(Ponto c, float angGraus, uint8_t rosto) {
  CtxRosto f;
  const float co = cosf(angGraus * DEG), si = sinf(angGraus * DEG);
  f.c = c; f.k = ESCALA_STICK;
  f.cima.x = si;               f.cima.y = -co;
  f.frente.x = gDirStick * co; f.frente.y = gDirStick * si;
  f.pisca = (gAgoraStick % PISCA_PERIODO_MS) < PISCA_DURACAO_MS;   // pisca em qualquer acao (relogio real, como no novo modelo)
  SobrFace sb = { { 0.0f, 0.0f }, 0.0f };

  switch (rosto) {
    case 1:  exprOlhosFechados(f, sb); break;
    case 2:  exprBocejo(f, sb);        break;
    case 3:  exprBravo(f, sb);         break;
    case 4:  exprSorriso(f, sb);       break;
    case 5:  exprTonto(f, sb);         break;
    case 6:  exprEnjoado(f, sb);       break;
    case 7:  exprConfuso(f, sb);       break;
    case 8:  exprSurpreso(f, sb);      break;
    case 9:  exprOlhandoCima(f, sb);   break;
    default: exprNormal(f, sb);        break;
  }

  // Sobrancelhas: dois tracinhos curvos flutuando ACIMA da cabeca (como no sprite)
  const float R = RAIO_CABECA_MOD;
  const float sx[2] = { SOBR1_X * R, SOBR2_X * R };
  for (uint8_t i = 0; i < 2; i++) {
    const float sy = R + SOBR_DIST + sb.cima[i];
    const float inc = (i == 1) ? sb.inclina : 0.0f;
    curvaAA(rostoPt(f, sx[i] - SOBR_METADE_LARG, sy - SOBR_CURVA * 0.5f - inc),
            rostoPt(f, sx[i], sy + SOBR_CURVA * 1.5f),
            rostoPt(f, sx[i] + SOBR_METADE_LARG, sy - SOBR_CURVA * 0.5f + inc), rostoRaio(f, SOBR_ESPESSURA), COR_TRACO);
  }
}

// ======================================================================
// 7D. PERSONAGEM - PARTES: CABECA, MAO, SAPATO
// ======================================================================
// ---- cabeca: esfera com contorno e meia-lua de sombra no lado de TRAS ----
void desenharCabecaStick(Ponto c, float angGraus) {
  const float k = ESCALA_STICK;
  const float R = C_RAIO_CABECA;
  float cont = CONTORNO_CABECA * k; if (cont < CONTORNO_MIN) cont = CONTORNO_MIN;
  const float Ri = R - cont;
  const float co = cosf(angGraus * DEG), si = sinf(angGraus * DEG);
  const Ponto cima   = { si, -co };
  const Ponto frente = { gDirStick * co, gDirStick * si };
  // Centro do circulo que "recorta" a sombra: deslocado para a frente. O que sobra atras vira a meia-lua.
  const Ponto c2 = { c.x + frente.x * SOMBRA_DESLOC_X * R + cima.x * SOMBRA_DESLOC_Y * R,
                     c.y + frente.y * SOMBRA_DESLOC_X * R + cima.y * SOMBRA_DESLOC_Y * R };
  const float R2f = (R + 0.5f) * (R + 0.5f), R2d = (R - 0.5f) * (R - 0.5f);
  const float Ri2f = (Ri + 0.5f) * (Ri + 0.5f), Ri2d = (Ri - 0.5f) * (Ri - 0.5f);
  const int x0 = (int)floorf(c.x - R - 1), x1 = (int)ceilf(c.x + R + 1);
  const int y0 = (int)floorf(c.y - R - 1), y1 = (int)ceilf(c.y + R + 1);
  for (int py = y0; py <= y1; py++) {
    if (py < 0 || py >= ALTURA) continue;
    for (int px = x0; px <= x1; px++) {
      if (px < 0 || px >= LARGURA) continue;
      const float qx = px + 0.5f - c.x, qy = py + 0.5f - c.y;
      const float d2 = qx * qx + qy * qy;
      if (d2 >= R2f) continue;                                          // fora da cabeca
      const float covB = (d2 <= R2d) ? 1.0f : limitar(R + 0.5f - sqrtf(d2), 0.0f, 1.0f);   // contorno
      const float covW = (d2 >= Ri2f) ? 0.0f : ((d2 <= Ri2d) ? 1.0f : limitar(Ri + 0.5f - sqrtf(d2), 0.0f, 1.0f));   // interior
      uint16_t* pp = canvas.getBuffer() + py * LARGURA + px;
      uint16_t cor = mistCor(*pp, COR_TRACO, covB);
      if (covW > 0.0f) {
        const float dx2 = px + 0.5f - c2.x, dy2 = py + 0.5f - c2.y;
        const float e2 = dx2 * dx2 + dy2 * dy2;
        float sh;                                                       // sombra (meia-lua)
        if (e2 <= Ri2d) sh = 0.0f; else if (e2 >= (Ri + 0.5f) * (Ri + 0.5f)) sh = 1.0f; else sh = limitar(sqrtf(e2) - Ri + 0.5f, 0.0f, 1.0f);
        cor = mistCor(cor, mistCor(COR_ST_CABECA, COR_ST_SOMBRA, sh * SOMBRA_FORCA), covW);
      }
      *pp = cor;
    }
  }
}

// ---- mao: luva branca (palma oval, 2 cortes de dedos e polegar) ----
//  'pulso' = onde o antebraco termina; 'eixo' = direcao do antebraco (para os dedos).
void desenharMaoStick(Ponto pulso, Ponto eixo) {
  const float k = ESCALA_STICK;
  float cont = MAO_CONTORNO * k; if (cont < CONTORNO_MIN) cont = CONTORNO_MIN;
  const float A = MAO_A * k, B = MAO_B * k;
  const Ponto c = { pulso.x + eixo.x * B * 0.9f, pulso.y + eixo.y * B * 0.9f };       // centro da palma
  Ponto perp;                                                                           // lado da frente
  if (gDirStick > 0) { perp.x = eixo.y; perp.y = -eixo.x; } else { perp.x = -eixo.y; perp.y = eixo.x; }

  // Polegar: desenhado ANTES da palma (que cobre a base dele)
  const Ponto pBase  = { c.x + perp.x * A * 0.6f - eixo.x * B * 0.55f, c.y + perp.y * A * 0.6f - eixo.y * B * 0.55f };
  const Ponto pPonta = { c.x + perp.x * (A + 2.4f * k) - eixo.x * B * 0.05f, c.y + perp.y * (A + 2.4f * k) - eixo.y * B * 0.05f };
  capsulaAA(pBase, pPonta, 1.9f * k + cont * 0.5f, COR_TRACO);
  capsulaAA(pBase, pPonta, 1.0f * k, COR_ST_MAO);

  elipseAA(c, eixo, B + cont, A + cont, COR_TRACO);
  elipseAA(c, eixo, B, A, COR_ST_MAO);

  for (int sg = -1; sg <= 1; sg += 2) {                      // cortes que separam os dedos
    const float off = sg * MAO_DEDOS * A;
    const float ext = B * sqrtf(fmaxf(0.0f, 1.0f - (off / A) * (off / A)));
    const Ponto ini = { c.x + eixo.x * (ext - 0.2f) + perp.x * off, c.y + eixo.y * (ext - 0.2f) + perp.y * off };
    const Ponto fim = { c.x + eixo.x * (ext * 0.35f) + perp.x * off, c.y + eixo.y * (ext * 0.35f) + perp.y * off };
    capsulaAA(ini, fim, FACE_LINHA_MIN * 0.8f, COR_TRACO);
  }
}

// ---- mao em "joinha" (item 6): punho fechado com o polegar para cima ----
void desenharMaoJoinhaStick(Ponto pulso, Ponto eixo) {
  const float k = ESCALA_STICK;
  float cont = MAO_CONTORNO * k; if (cont < CONTORNO_MIN) cont = CONTORNO_MIN;
  Ponto perp;
  if (gDirStick > 0) { perp.x = eixo.y; perp.y = -eixo.x; } else { perp.x = -eixo.y; perp.y = eixo.x; }
  const float A = 5.0f * k, B = 5.4f * k;                    // punho
  const Ponto c = { pulso.x + eixo.x * B * 0.8f, pulso.y + eixo.y * B * 0.8f };
  const Ponto t0 = { c.x + eixo.x * B * 0.3f - perp.x * A * 0.25f, c.y + eixo.y * B * 0.3f - perp.y * A * 0.25f };   // polegar
  const Ponto t1 = { t0.x + eixo.x * 6.2f * k, t0.y + eixo.y * 6.2f * k };
  capsulaAA(t0, t1, 2.0f * k + cont, COR_TRACO);
  capsulaAA(t0, t1, 2.0f * k, COR_ST_MAO);
  elipseAA(c, eixo, B + cont, A + cont, COR_TRACO);
  elipseAA(c, eixo, B, A, COR_ST_MAO);
  for (int i = -1; i <= 1; i++) {                            // dedos dobrados (3 tracinhos no lado da frente)
    const Ponto a0 = { c.x + eixo.x * i * B * 0.55f + perp.x * A * 0.15f, c.y + eixo.y * i * B * 0.55f + perp.y * A * 0.15f };
    const Ponto a1 = { a0.x + perp.x * A * 0.8f, a0.y + perp.y * A * 0.8f };
    capsulaAA(a0, a1, FACE_LINHA_MIN * 0.8f, COR_TRACO);
  }
}

// ---- sapato: amendoa marrom (cor unica, sem contorno) ----
float alturaSapatoStick(float lx, float A, float Bf, float HB, float HT, float RB, float RT) {
  if (lx <= -A + RB) { const float t = (-A + RB - lx) / RB; return HB * sqrtf(fmaxf(0.0f, 1.0f - t * t)); }   // traseira arredondada
  if (lx >= Bf - RT) { const float t = (lx - (Bf - RT)) / RT; return HT * sqrtf(fmaxf(0.0f, 1.0f - t * t)); } // bico arredondado
  return HT + (HB - HT) * (Bf - RT - lx) / (Bf - RT + A - RB);                                                // rampa do topo
}

void desenharSapatoStick(Ponto joelho, Ponto tornozelo, float pitch) {
  const FramePe f = framePeStick(joelho, tornozelo, pitch);
  const float k = ESCALA_STICK;
  const float A = SAP_A * k, Bf = SAP_B * k, SOLA = SAP_ALTURA * k, HB = SAP_HB * k, HT = SAP_HT * k;
  const float RB = SAP_RB * k, RT = SAP_RT * k;
  const float m = sqrtf(Bf * Bf + SOLA * SOLA) + 1.5f;
  const int x0 = (int)floorf(tornozelo.x - m), x1 = (int)ceilf(tornozelo.x + m);
  const int y0 = (int)floorf(tornozelo.y - m), y1 = (int)ceilf(tornozelo.y + m);
  for (int py = y0; py <= y1; py++) {
    for (int px = x0; px <= x1; px++) {
      const float dx = px + 0.5f - tornozelo.x, dy = py + 0.5f - tornozelo.y;
      const float lx = dx * f.frente.x + dy * f.frente.y;     // + = frente, - = atras
      const float ly = dx * f.sola.x   + dy * f.sola.y;       // + = para a sola
      if (lx < -A - 1.0f || lx > Bf + 1.0f || ly > SOLA + 1.0f || ly < SOLA - HB - 1.0f) continue;   // fora do sapato
      const float h    = alturaSapatoStick(limitar(lx, -A, Bf), A, Bf, HB, HT, RB, RT);
      const float topo = SOLA - h;
      const float covTopo = limitar(ly - topo + 0.5f, 0.0f, 1.0f);
      const float covSola = limitar(SOLA - ly + 0.5f, 0.0f, 1.0f);
      const float covTras = limitar(lx + A + 0.5f, 0.0f, 1.0f);
      const float covBico = limitar(Bf - lx + 0.5f, 0.0f, 1.0f);
      const float cov = fminf(fminf(covTopo, covSola), fminf(covTras, covBico));
      if (cov > 0.0f) pintarAA(px, py, COR_ST_SAPATO, cov);
    }
  }
}

// ======================================================================
// 7E. PERSONAGEM - O ANDAR  (igual ao "novo modelo stick")
//     O pe de apoio fica PARADO no chao (o chao anda na mesma velocidade) e o joelho e
//     calculado por cinematica inversa; o pe de balanco levanta e avanca; o sapato gira
//     (calcanhar -> planta -> ponta). Os bracos balancam em oposicao as pernas.
//     O resultado e convertido nos angulos da Pose, entao todas as animacoes que
//     chamam cicloAndar() (secao 8) andam desse jeito sem precisar mudar.
// ======================================================================
// Quanto o ponto mais baixo do sapato fica abaixo do tornozelo (px do modelo), para um giro 'pitch'.
float baixoDoSapatoMod(float pitch) {
  const float s = sinf(pitch), c = cosf(pitch);
  const float lx = (s >= 0.0f) ? SAP_B : -SAP_A;       // ponta ou calcanhar, o que estiver mais baixo
  return lx * s + SAP_ALTURA * c;
}

//  dist = distancia andada (px) | dir = +1 direita, -1 esquerda | env = 0..1 (0 = parado, 1 = andando)
//  passo = tamanho de UM passo em px do cubo | ampl = multiplicador do balanco dos bracos e da altura do pe
void stickPoseAndar(Pose& p, float dist, float dir, float env, float passo, float ampl) {
  const float K = ESCALA_STICK;
  const float D = (dir >= 0.0f) ? 1.0f : -1.0f;
  const float e = limitar(env, 0.0f, 1.0f);
  const float RAD = 57.2957795f;
  p.lado = (int8_t)D;                                   // olha para onde anda
  if (e < 0.0005f) return;                              // parado: mantem a pose de antes

  float ciclo = fmodf(dist / (2.0f * passo), 1.0f);     // 0..1 (1 ciclo = 2 passos)
  if (ciclo < 0.0f) ciclo += 1.0f;
  const float stride = 2.0f * passo / K;                // passada em px do modelo
  const float hipH = ALTURA_QUADRIL + BALANCO_QUADRIL * cosf(4.0f * 3.14159265f * (ciclo - 0.3f));
  const float fFrente = 0.5f * stride * FRACAO_APOIO, fTras = -fFrente;
  const float l1 = C_COXA / K, l2 = C_CANELA / K;

  float coxaG[2], joelhoG[2], pitchG[2];                // i = 0: perna da frente | i = 1: perna de tras
  for (int i = 0; i < 2; i++) {
    const float q = fmodf(ciclo + 0.5f * i, 1.0f);      // a perna 1 anda meio ciclo defasada
    float f, levante = 0.0f, pt;
    if (q < FRACAO_APOIO) {                             // APOIO: pe no chao, indo para tras
      const float u = q / FRACAO_APOIO;
      f = fFrente - stride * q;
      if (u < 0.15f)      pt = PE_PITCH_CALCANHAR * (1.0f - u / 0.15f);                 // calcanhar toca
      else if (u > 0.70f) { const float w = (u - 0.70f) / 0.30f; pt = PE_PITCH_PONTA * w * w; }   // sai pela ponta
      else                pt = 0.0f;                                                    // sola plana
    } else {                                            // BALANCO: pe no ar, indo para a frente
      const float u = (q - FRACAO_APOIO) / (1.0f - FRACAO_APOIO);
      const float es = 0.5f * (u + u * u * (3.0f - 2.0f * u));
      f = fTras + (fFrente - fTras) * es;
      levante = LEVANTE_PE * ampl * sinf(3.14159265f * u);
      const float s = limitar(u / 0.75f, 0.0f, 1.0f);
      pt = PE_PITCH_PONTA - (PE_PITCH_PONTA - PE_PITCH_CALCANHAR) * (s * s * (3.0f - 2.0f * s));
    }
    // tornozelo em relacao ao quadril (x = para a frente, y = para baixo), em px do modelo
    float ax = f, ay = hipH - (baixoDoSapatoMod(pt) + levante);
    const float dReal = sqrtf(ax * ax + ay * ay);
    const float dMax = l1 + l2 - 0.05f;
    if (dReal > dMax) { ax = ax * dMax / dReal; ay = ay * dMax / dReal; }
    // joelho por cinematica inversa, sempre dobrando para a frente
    const float d = limitar(sqrtf(ax * ax + ay * ay), fabsf(l1 - l2) + 0.01f, l1 + l2 - 0.01f);
    const float dn = sqrtf(ax * ax + ay * ay + 1e-6f);
    const float ux = ax / dn, uy = ay / dn;
    const float a = (l1 * l1 - l2 * l2 + d * d) / (2.0f * d);
    const float h = sqrtf(fmaxf(0.0f, l1 * l1 - a * a));
    float px = -uy, py = ux;
    if (px < 0.0f) { px = -px; py = -py; }
    const float kx = ux * a + px * h, ky = uy * a + py * h;
    const float coxa = atan2f(kx, ky), canela = atan2f(ax - kx, ay - ky);
    coxaG[i]   = D * coxa * RAD;                        // angulo da coxa (0 = para baixo, + = para a direita)
    joelhoG[i] = D * (canela - coxa) * RAD;             // dobra da canela somada a coxa
    pitchG[i]  = pt * e;
  }

  // bracos: balancam em oposicao as pernas, com o cotovelo levemente dobrado
  float bracoG[2], cotG[2];
  for (int i = 0; i < 2; i++) {
    const float amp = AMPLITUDE_BRACO * ampl;
    const float ang = -amp * cosf(2.0f * 3.14159265f * (ciclo + 0.5f * i) - 0.15f) + 0.04f;
    const float dobra = 0.08f + 0.20f * limitar(ang / AMPLITUDE_BRACO, 0.0f, 1.0f);
    bracoG[i] = D * ang * RAD;
    cotG[i]   = D * dobra * RAD;
  }

  // i = 0 (frente) fica do lado D da tela quando anda para a direita e do lado E quando anda para a esquerda
  const bool frenteD = (D > 0.0f);
  const int iE = frenteD ? 1 : 0, iD = frenteD ? 0 : 1;
  p.coxaE = misturar(p.coxaE, coxaG[iE], e);  p.joelhoE = misturar(p.joelhoE, joelhoG[iE], e);
  p.coxaD = misturar(p.coxaD, coxaG[iD], e);  p.joelhoD = misturar(p.joelhoD, joelhoG[iD], e);
  p.bracoE = misturar(p.bracoE, bracoG[iE], e);  p.cotoveloE = misturar(p.cotoveloE, cotG[iE], e);
  p.bracoD = misturar(p.bracoD, bracoG[iD], e);  p.cotoveloD = misturar(p.cotoveloD, cotG[iD], e);
  p.peE = pitchG[iE];  p.peD = pitchG[iD];              // giro explicito dos sapatos
  p.tronco = misturar(p.tronco, D * INCLINACAO_TRONCO * RAD, e);
  p.cabeca = misturar(p.cabeca, 0.0f, e);
}

// ======================================================================
// 7F. PERSONAGEM - ESQUELETO, ANCORAS E MONTAGEM DO DESENHO
// ======================================================================
// ---- esqueleto: calcula onde fica cada articulacao a partir da Pose ----
void calcularEsqueleto(const Pose& p, Esqueleto& s) {
  Ponto q = { 0, 0 };
  float angTronco = p.tronco + p.giro;
  s.quadril = q;
  s.pescoco = acimaPolar(q, C_TRONCO, angTronco);
  s.ombro   = acimaPolar(s.pescoco, -OMBRO_ABAIXO_PESCOCO * ESCALA_STICK, angTronco);   // os bracos nascem um pouco abaixo do pescoco
  s.angCabeca = angTronco + p.cabeca;
  s.cabeca = acimaPolar(s.pescoco, C_RAIO_CABECA, s.angCabeca);

  float aE = p.bracoE - p.giro, aD = p.bracoD - p.giro;
  s.cotE = abaixoPolar(s.ombro, C_BRACO, aE);
  s.maoE = abaixoPolar(s.cotE, C_ANTEBRACO, aE + p.cotoveloE);
  s.cotD = abaixoPolar(s.ombro, C_BRACO, aD);
  s.maoD = abaixoPolar(s.cotD, C_ANTEBRACO, aD + p.cotoveloD);

  float lE = p.coxaE - p.giro, lD = p.coxaD - p.giro;
  s.joeE = abaixoPolar(q, C_COXA, lE);
  s.peE  = abaixoPolar(s.joeE, C_CANELA, lE + p.joelhoE);
  s.joeD = abaixoPolar(q, C_COXA, lD);
  s.peD  = abaixoPolar(s.joeD, C_CANELA, lD + p.joelhoD);

  // Pontos extremos dos sapatos e das maos (o sapato tem sola abaixo do tornozelo; a mao passa do pulso)
  Ponto ext[12]; uint8_t ne = 0;
  pontasPeStick(s.joeE, s.peE, p.peE, ext, ne);  pontasPeStick(s.joeD, s.peD, p.peD, ext, ne);
  ext[ne++] = pontaMaoStick(s.cotE, s.maoE);  ext[ne++] = pontaMaoStick(s.cotD, s.maoD);

  // O ponto mais baixo do corpo sempre encosta no chao (menos o "alt", que levanta o Slim)
  float maxY = s.cabeca.y + C_RAIO_CABECA;
  Ponto* todos[] = { &s.pescoco, &s.cotE, &s.maoE, &s.cotD, &s.maoD, &s.joeE, &s.peE, &s.joeD, &s.peD };
  for (uint8_t i = 0; i < 9; i++) if (todos[i]->y > maxY) maxY = todos[i]->y;
  for (uint8_t i = 0; i < ne; i++) if (ext[i].y > maxY) maxY = ext[i].y;
  float dx = LARGURA / 2.0f + p.x;
  float dy = CHAO_Y + STICK_CHAO_AJUSTE - p.alt - maxY;
  if (p.teto > 0.001f) {                       // "teto": o ponto mais ALTO do corpo encosta no teto (Slim de cabeca para baixo)
    float minY = s.cabeca.y - C_RAIO_CABECA;
    for (uint8_t i = 0; i < 9; i++) if (todos[i]->y < minY) minY = todos[i]->y;
    for (uint8_t i = 0; i < ne; i++) if (ext[i].y < minY) minY = ext[i].y;
    float dyTeto = TETO_APOIO_Y - minY;
    dy = misturar(dy, dyTeto, p.teto);
  }
  Ponto* mover[] = { &s.quadril, &s.pescoco, &s.ombro, &s.cabeca, &s.cotE, &s.maoE, &s.cotD, &s.maoD, &s.joeE, &s.peE, &s.joeD, &s.peD };
  for (uint8_t i = 0; i < 12; i++) { mover[i]->x += dx; mover[i]->y += dy; }
}

// ---- ANCORAS: pontos do boneco que os efeitos usam (se o desenho mudar, ajuste so aqui) ----
Ponto ancBoca(const Esqueleto& s) {                         // centro da boca (o vomito e as chamas saem daqui)
  const float k = ESCALA_STICK, R = RAIO_CABECA_MOD;
  const float co = cosf(s.angCabeca * DEG), si = sinf(s.angCabeca * DEG);
  const Ponto cima   = { si, -co };
  const Ponto frente = { gDirStick * co, gDirStick * si };
  const float lx = BOCA_X * R, ly = BOCA_Y * R;
  Ponto q = { s.cabeca.x + (frente.x * lx + cima.x * ly) * k, s.cabeca.y + (frente.y * lx + cima.y * ly) * k };
  return q;
}
Ponto ancMao(const Esqueleto& s, bool direita) {            // centro da palma (onde ele segura comida e objetos)
  const Ponto cot = direita ? s.cotD : s.cotE, pul = direita ? s.maoD : s.maoE;
  const Ponto e = eixoMaoStick(cot, pul);
  const float c = MAO_B * 0.9f * ESCALA_STICK;
  Ponto q = { pul.x + e.x * c, pul.y + e.y * c };
  return q;
}
Ponto ancPontaMao(const Esqueleto& s, bool direita) {       // ponta dos dedos (bate na porta, empurra a parede)
  return direita ? pontaMaoStick(s.cotD, s.maoD) : pontaMaoStick(s.cotE, s.maoE);
}
Ponto ancSola(const Esqueleto& s, bool direita) {           // ponto na altura da sola, abaixo do tornozelo
  Ponto q = direita ? s.peD : s.peE;
  q.y += SOLA_STICK;
  return q;
}
Ponto ancTopoCabeca(const Esqueleto& s, float acima) {      // ponto 'acima' pixels acima do topo da cabeca (vertical da tela)
  Ponto q = { s.cabeca.x, s.cabeca.y - C_RAIO_CABECA - acima };
  return q;
}

// ---- desenha o Slim inteiro: o membro de TRAS primeiro, depois tronco, depois o da FRENTE, cabeca por ultimo ----
void desenharSlim(const Pose& p, const Esqueleto& s) {
  float rl = ESPESSURA_LINHA * ESCALA_STICK * 0.5f;
  if (rl < LINHA_RAIO_MIN) rl = LINHA_RAIO_MIN;

  const bool frenteDireita = (gDirStick > 0);
  // "tras" = lado oposto ao do olhar (E = esquerda da tela)
  const Ponto* joeT = frenteDireita ? &s.joeE : &s.joeD;  const Ponto* peT = frenteDireita ? &s.peE : &s.peD;
  const Ponto* joeF = frenteDireita ? &s.joeD : &s.joeE;  const Ponto* peF = frenteDireita ? &s.peD : &s.peE;
  const Ponto* cotT = frenteDireita ? &s.cotE : &s.cotD;  const Ponto* maoT = frenteDireita ? &s.maoE : &s.maoD;
  const Ponto* cotF = frenteDireita ? &s.cotD : &s.cotE;  const Ponto* maoF = frenteDireita ? &s.maoD : &s.maoE;
  const float pitchT = frenteDireita ? p.peE : p.peD, pitchF = frenteDireita ? p.peD : p.peE;

  auto perna = [&](const Ponto* joe, const Ponto* pe, float pitch) {
    capsulaAA(s.quadril, *joe, rl, COR_TRACO);
    capsulaAA(*joe, *pe, rl, COR_TRACO);
    desenharSapatoStick(*joe, *pe, pitch);
  };
  auto braco = [&](const Ponto* cot, const Ponto* mao) {
    capsulaAA(s.ombro, *cot, rl, COR_TRACO);
    capsulaAA(*cot, *mao, rl, COR_TRACO);
    const Ponto eixo = eixoMaoStick(*cot, *mao);
    if (gMaoJoinha && cot == &s.cotD) desenharMaoJoinhaStick(*mao, eixo); else desenharMaoStick(*mao, eixo);
  };

  perna(joeT, peT, pitchT);
  capsulaAA(s.quadril, s.pescoco, rl, COR_TRACO);               // tronco
  braco(cotT, maoT);
  perna(joeF, peF, pitchF);

  desenharCabecaStick(s.cabeca, s.angCabeca);                   // cabeca antes do braco da FRENTE: a mao que coca a cabeca fica por cima
  desenharRosto(s.cabeca, s.angCabeca, p.rosto);

  braco(cotF, maoF);
}

// ======================================================================
// 7G. TRANSICAO ENTRE ACOES  (acabamento: trocas suaves, sem "corte seco")
// ======================================================================
//  Toda vez que o Slim troca de animacao, a pose mostrada sai da ULTIMA pose desenhada e caminha ate a pose
//  da nova animacao com uma curva suave (devagar-rapido-devagar). Assim nenhuma troca da um "pulo", nem
//  quando a pose final de uma acao e diferente da pose inicial da proxima (ex.: acordar deitado, tonto, comida).
//   - A duracao se adapta ao tamanho da diferenca: pequena = rapida, grande (ex.: levantar da cama) = mais lenta.
//   - Nao mistura quando o Slim some/aparece (portas, topo, fundo): ali o corte e escondido pelo cenario.
//   - O lado para onde ele olha, o rosto e o giro do sapato so trocam na METADE da transicao (nao da para
//     "misturar" um rosto com outro), quando o corpo ja esta a meio caminho.
//   - Padrao do projeto: toda acao comeca e termina na pose neutra (P_PARADO). Esta camada garante o
//     acabamento mesmo nas poucas que nao seguem (acordar, tonto, comer, brincar).
// ======================================================================
bool     TRANSICAO_LIGADA      = true;     //Mexa aqui: false = volta aos cortes secos de antes
float    TRANS_MS_POR_PX       = 18.0f;    //Mexa aqui: tempo da transicao por pixel de diferenca (maior = mais lenta)
uint32_t TRANS_MIN_MS          = 250;      //Mexa aqui: duracao minima da transicao (ms)
uint32_t TRANS_MAX_MS          = 1100;     //Mexa aqui: duracao maxima da transicao (ms)
float    TRANS_IGNORA_PX       = 0.8f;     // diferencas menores que isto (px) nao precisam de transicao
float    SALTO_INTERNO_PX      = 9.0f;     //Mexa aqui: mudanca de FORMA (px) de um quadro para o outro, DENTRO de uma acao, que conta como "corte seco"
                                           //          (as etapas de Tonto, Comendo e Empurrar eram trocadas de uma vez). 0 = nao suaviza dentro das acoes
float    SALTO_X_PX            = 5.0f;     //Mexa aqui: deslocamento horizontal (px) de um quadro para o outro, dentro de uma acao, que conta como corte (andar normal e < 1 px)

Pose     gPoseSaida;                       // ultima pose desenhada
bool     gTemSaida = false;
int8_t   gTransId = -3;                    // animacao do quadro anterior
uint32_t gTransT = 0;                      // tempo dela (para perceber que recomecou)
uint32_t gTransQuando = 0;                 // quando foi o quadro anterior (ms)
Pose     gPoseDe;                          // de onde a transicao sai
int8_t   gDirDe = 1;                       // para onde ele olhava
uint32_t gTransInicio = 0, gTransDur = 0;
bool     gTransAtiva = false;
Pose     gPoseCrua;                        // ultima pose da animacao ANTES da transicao (para achar cortes dentro dela)
bool     gTemCrua = false;

// Diferenca (px) entre duas poses: maior deslocamento de uma articulacao
float distanciaPoses(const Pose& a, const Pose& b) {
  Esqueleto sa, sb;
  calcularEsqueleto(a, sa); calcularEsqueleto(b, sb);
  const Ponto* pa[] = { &sa.pescoco, &sa.cabeca, &sa.cotE, &sa.maoE, &sa.cotD, &sa.maoD, &sa.joeE, &sa.peE, &sa.joeD, &sa.peD };
  const Ponto* pb[] = { &sb.pescoco, &sb.cabeca, &sb.cotE, &sb.maoE, &sb.cotD, &sb.maoD, &sb.joeE, &sb.peE, &sb.joeD, &sb.peD };
  float m = 0.0f;
  for (uint8_t i = 0; i < 10; i++) { const float d = hypotf(pa[i]->x - pb[i]->x, pa[i]->y - pb[i]->y); if (d > m) m = d; }
  return m;
}

// Diferenca de FORMA (px): como distanciaPoses, mas ignorando o deslocamento do corpo (x e alt).
// Andar para dentro de uma escotilha e so deslocamento (forma igual); um corte de pose e mudanca de forma.
float distanciaForma(Pose a, Pose b) {
  a.x = 0; a.alt = 0; a.teto = 0; b.x = 0; b.alt = 0; b.teto = 0;
  return distanciaPoses(a, b);
}

bool animacaoEscondida(int8_t id);          // (definida mais abaixo, junto de poseDoQuadro: precisa dos ids das animacoes)

// Mistura duas poses (w = 0: so 'de' | w = 1: so 'para')
Pose misturarPose(const Pose& de, const Pose& para, float w, int8_t dirDe) {
  Pose r = para;
  r.x = misturar(de.x, para.x, w);           r.alt = misturar(de.alt, para.alt, w);
  r.giro = misturar(de.giro, para.giro, w);  r.tronco = misturar(de.tronco, para.tronco, w);
  r.cabeca = misturar(de.cabeca, para.cabeca, w);
  r.bracoE = misturar(de.bracoE, para.bracoE, w);  r.cotoveloE = misturar(de.cotoveloE, para.cotoveloE, w);
  r.bracoD = misturar(de.bracoD, para.bracoD, w);  r.cotoveloD = misturar(de.cotoveloD, para.cotoveloD, w);
  r.coxaE = misturar(de.coxaE, para.coxaE, w);     r.joelhoE = misturar(de.joelhoE, para.joelhoE, w);
  r.coxaD = misturar(de.coxaD, para.coxaD, w);     r.joelhoD = misturar(de.joelhoD, para.joelhoD, w);
  r.teto = misturar(de.teto, para.teto, w);
  const bool metade = (w >= 0.5f);           // o que nao se mistura troca na metade
  r.rosto = metade ? para.rosto : de.rosto;
  r.lado  = metade ? para.lado : dirDe;      // (lado 0 = "mantem": gDirStick segue o lado de antes)
  if (de.peE < 50.0f && para.peE < 50.0f) r.peE = misturar(de.peE, para.peE, w); else r.peE = metade ? para.peE : de.peE;
  if (de.peD < 50.0f && para.peD < 50.0f) r.peD = misturar(de.peD, para.peD, w); else r.peD = metade ? para.peD : de.peD;
  return r;
}

// Recebe a pose "crua" da animacao e devolve a pose a desenhar (com a transicao, se houver)
Pose aplicarTransicao(const Pose& nova, int8_t id, uint32_t t, uint32_t agora, bool recomecoPermitido) {
  const bool mudou = (id != gTransId) || (recomecoPermitido && id >= 0 && t + 150 < gTransT);   // trocou de acao (ou a mesma recomecou)
  gTransId = id; gTransT = t;
  if (mudou && TRANSICAO_LIGADA && gTemSaida && (agora - gTransQuando) < 250 && gPoseSaida.visivel && nova.visivel) {
    const float d = distanciaPoses(gPoseSaida, nova);
    if (d > TRANS_IGNORA_PX) {
      gPoseDe = gPoseSaida; gDirDe = gDirStick; gTransInicio = agora;
      float dur = d * TRANS_MS_POR_PX; if (dur < TRANS_MIN_MS) dur = TRANS_MIN_MS; if (dur > TRANS_MAX_MS) dur = TRANS_MAX_MS;
      gTransDur = (uint32_t)dur; gTransAtiva = true;
    } else gTransAtiva = false;
  } else if (mudou) gTransAtiva = false;
  else if (TRANSICAO_LIGADA && SALTO_INTERNO_PX > 0.0f && gTemCrua && gTemSaida && id >= 0 && !animacaoEscondida(id)
           && (agora - gTransQuando) < 250 && gPoseCrua.visivel && nova.visivel
           && (distanciaForma(gPoseCrua, nova) > SALTO_INTERNO_PX || fabsf(nova.x - gPoseCrua.x) > SALTO_X_PX)) {          // CORTE dentro da propria acao: suaviza a partir do que esta na tela
    const float d = distanciaPoses(gPoseSaida, nova);
    gPoseDe = gPoseSaida; gDirDe = gDirStick; gTransInicio = agora;
    float dur = d * TRANS_MS_POR_PX; if (dur < TRANS_MIN_MS) dur = TRANS_MIN_MS; if (dur > TRANS_MAX_MS) dur = TRANS_MAX_MS;
    gTransDur = (uint32_t)dur; gTransAtiva = true;
  }
  gPoseCrua = nova; gTemCrua = true;
  Pose r = nova;
  if (gTransAtiva) {
    const float u = (float)(agora - gTransInicio) / (float)gTransDur;
    if (u >= 1.0f || !nova.visivel) gTransAtiva = false;
    else r = misturarPose(gPoseDe, nova, u * u * (3.0f - 2.0f * u), gDirDe);
  }
  gPoseSaida = r; gTemSaida = true; gTransQuando = agora;
  return r;
}

void desenharCenarioBase() {          // chao do quarto
  canvas.drawFastHLine(0, CHAO_Y + 1, LARGURA, COR_TRACO);
  canvas.drawFastHLine(0, CHAO_Y + 2, LARGURA, COR_TRACO);
}
void desenharMoldura() {              // borda do cubo (as "paredes" laterais)
  canvas.drawRect(0, 0, LARGURA, ALTURA, COR_TRACO);
}

// ---- CAIXA DE INFORMACOES (128x32, em cima do cubo) ----
// Converte acentos UTF-8 (ç, é, ã...) para o alfabeto da fonte do display (CP437).
// ã/õ nao existem nessa fonte e viram a/o.
void paraCP437(const char* in, char* out, size_t n) {
  size_t j = 0;
  for (size_t i = 0; in[i] && j + 1 < n; i++) {
    uint8_t c = (uint8_t)in[i];
    if (c == 0xC3 && in[i + 1]) {
      uint8_t d = (uint8_t)in[++i]; char r = '?';
      switch (d) {
        case 0xA7: r = (char)0x87; break;  // ç
        case 0xA1: r = (char)0xA0; break;  // á
        case 0xA0: r = (char)0x85; break;  // à
        case 0xA2: r = (char)0x83; break;  // â
        case 0xA3: r = 'a';        break;  // ã
        case 0xA9: r = (char)0x82; break;  // é
        case 0xAA: r = (char)0x88; break;  // ê
        case 0xAD: r = (char)0xA1; break;  // í
        case 0xB3: r = (char)0xA2; break;  // ó
        case 0xB4: r = (char)0x93; break;  // ô
        case 0xB5: r = 'o';        break;  // õ
        case 0xBA: r = (char)0xA3; break;  // ú
        case 0x87: r = (char)0x80; break;  // Ç
        case 0x89: r = (char)0x90; break;  // É
        case 0x81: case 0x82: case 0x83: r = 'A'; break;
        case 0x8A: r = 'E'; break;
        case 0x8D: r = 'I'; break;
        case 0x93: case 0x94: case 0x95: r = 'O'; break;
        case 0x9A: r = 'U'; break;
      }
      out[j++] = r;
    } else out[j++] = (char)c;
  }
  out[j] = 0;
}

void desenharInfo(const char* categoria, const char* nome) {
  char cat[40], txt[60];
  paraCP437(categoria, cat, sizeof(cat));
  paraCP437(nome, txt, sizeof(txt));
  canvasInfo.fillScreen(COR_INFO_FUNDO);
  canvasInfo.drawRect(0, 0, INFO_LARGURA, INFO_ALTURA, COR_INFO_TEXTO);
  canvasInfo.cp437(true);
  canvasInfo.setTextWrap(false);
  canvasInfo.setTextColor(COR_INFO_TEXTO);
  canvasInfo.setTextSize(1);
  canvasInfo.setCursor(5, 4);                                   // linha de cima: categoria (esquerda)
  canvasInfo.print(cat);
  // canto direito da linha de cima: HORA real (se o modo automatico estiver desligado, a hora fica em cores invertidas)
  int hx = INFO_LARGURA - 5 - 6 * (int)strlen(gHoraInfo);
  if (!modoAutomatico) canvasInfo.fillRect(hx - 2, 2, 6 * (int)strlen(gHoraInfo) + 3, 11, COR_INFO_TEXTO);
  canvasInfo.setTextColor(modoAutomatico ? COR_INFO_TEXTO : COR_INFO_FUNDO);
  canvasInfo.setCursor(hx, 4);
  canvasInfo.print(gHoraInfo);
  canvasInfo.setTextColor(COR_INFO_TEXTO);
  for (uint8_t b = 0; b < 3; b++) {                              // 3 barrinhas = volume (nenhuma acesa = mudo)
    int h = 3 + b * 2;
    canvasInfo.fillRect(hx - 17 + b * 5, 12 - h, 3, h, (volumeNivel > b) ? COR_INFO_TEXTO : RGB565(90, 100, 90));   //Mexa aqui para mudar o desenho do volume
  }
  canvasInfo.drawFastHLine(3, 14, INFO_LARGURA - 6, COR_INFO_TEXTO);
  int len = (int)strlen(txt);                                   // nome da acao: grande se couber, pequeno se for longo
  uint8_t tam = (len * 12 <= INFO_LARGURA - 8) ? 2 : 1;         //Mexa aqui para alterar o limite de tamanho do texto
  int x = (INFO_LARGURA - len * 6 * tam) / 2; if (x < 3) x = 3;
  int y = (tam == 2) ? 17 : 20;
  bool rola = (tam == 1 && len * 6 > INFO_LARGURA - 8);         // texto muito longo (recados): rola da direita para a esquerda
  if (rola) { int total = len * 6 + INFO_LARGURA - 8; x = INFO_LARGURA - 4 - (int)((millis() / 30) % total); }   //Mexa aqui: 30 = velocidade da rolagem (menor = mais rapido)
  canvasInfo.setTextSize(tam);
  canvasInfo.setCursor(x, y);
  canvasInfo.print(txt);
  if (rola) {                                                    // limpa as margens e refaz a borda
    canvasInfo.fillRect(1, 15, 3, 16, COR_INFO_FUNDO); canvasInfo.fillRect(INFO_LARGURA - 4, 15, 3, 16, COR_INFO_FUNDO);
    canvasInfo.drawRect(0, 0, INFO_LARGURA, INFO_ALTURA, COR_INFO_TEXTO);
  }
}

// Envia a caixa de info e o cubo para o display (cada um na sua area)
void enviarParaTela() {
  tft.startWrite();
  tft.setAddrWindow(0, INFO_Y, INFO_LARGURA, INFO_ALTURA);
  tft.writePixels(canvasInfo.getBuffer(), (uint32_t)INFO_LARGURA * INFO_ALTURA);
  tft.setAddrWindow(0, CUBO_Y, LARGURA, ALTURA);
  tft.writePixels(canvas.getBuffer(), (uint32_t)LARGURA * ALTURA);
  tft.endWrite();
}

// ======================================================================
// 8. ANIMACOES
//    (todos os tempos "ms" abaixo sao em tempo de animacao; o motor
//     multiplica por ESCALA_TEMPO para deixar tudo 10% mais lento)
// ======================================================================
// Poses-base usadas por varias animacoes
const Pose P_PARADO = mk(0, 0, 0, 0, 0,  -8, 0,   8, 0,  -5, 0,  5, 0,  0);   //Mexa aqui para alterar a pose de "parado" (em pe)
const Pose P_SONO   = mk(0, 0, 0, 14, 28, -3, 8,   3, -8,  -4, 6,  4, -6, 1);  //Mexa aqui para alterar a pose do Slim sonolento (cabeca caida)

// Interpola entre as poses-chave de uma animacao
Pose seq(const Key* k, uint8_t n, uint32_t t) {
  if (t >= k[n - 1].ms) return k[n - 1].p;
  for (uint8_t i = 0; i + 1 < n; i++) {
    if (t < k[i + 1].ms) {
      if (t <= k[i].ms) return k[i].p;
      float u = suave((float)(t - k[i].ms) / (float)(k[i + 1].ms - k[i].ms));
      const Pose& a = k[i].p; const Pose& b = k[i + 1].p;
      Pose r;
      r.x = misturar(a.x, b.x, u);               r.alt = misturar(a.alt, b.alt, u);
      r.giro = misturar(a.giro, b.giro, u);       r.tronco = misturar(a.tronco, b.tronco, u);
      r.cabeca = misturar(a.cabeca, b.cabeca, u);
      r.bracoE = misturar(a.bracoE, b.bracoE, u); r.cotoveloE = misturar(a.cotoveloE, b.cotoveloE, u);
      r.bracoD = misturar(a.bracoD, b.bracoD, u); r.cotoveloD = misturar(a.cotoveloD, b.cotoveloD, u);
      r.coxaE = misturar(a.coxaE, b.coxaE, u);    r.joelhoE = misturar(a.joelhoE, b.joelhoE, u);
      r.coxaD = misturar(a.coxaD, b.coxaD, u);    r.joelhoD = misturar(a.joelhoD, b.joelhoD, u);
      r.rosto = a.rosto; r.visivel = a.visivel; r.teto = misturar(a.teto, b.teto, u); r.lado = a.lado; r.peE = a.peE; r.peD = a.peD;
      return r;
    }
  }
  return k[n - 1].p;
}

// Espelha uma pose (esquerda <-> direita). Usado para criar as versoes "direita" a partir das "esquerda"
Pose espelho(const Pose& p) {
  Pose r = p;
  r.x = -p.x; r.giro = -p.giro; r.tronco = -p.tronco; r.cabeca = -p.cabeca;
  r.bracoE = -p.bracoD; r.cotoveloE = -p.cotoveloD; r.bracoD = -p.bracoE; r.cotoveloD = -p.cotoveloE;
  r.coxaE = -p.coxaD;   r.joelhoE = -p.joelhoD;     r.coxaD = -p.coxaE;   r.joelhoD = -p.joelhoE;
  r.lado = (int8_t)(-p.lado);                 // o espelho olha para o outro lado
  r.peE = p.peD;  r.peD = p.peE;              // os sapatos trocam de lado
  return r;
}

// Ciclo de caminhada: preenche pernas, bracos e tronco conforme a distancia andada.
//  dir = +1 andando para a direita, -1 para a esquerda.
//  env = 0..1 (0 = pernas juntas, 1 = andando)
//  passo = tamanho do passo em pixels | ampl = multiplicador das amplitudes (1.0 = andar normal)
void cicloAndar(Pose& p, float dist, float dir, float env, float passo = PASSO_PX, float ampl = 1.0f) {
  stickPoseAndar(p, dist, dir, env, passo, ampl);     // o andar do boneco (igual ao novo modelo) vive no modulo do personagem, secao 7E
}

// ---------------------------------------------------------------------
// PARADO (sem animacao): respira (o piscar e do rosto, secao 7C)
// ---------------------------------------------------------------------
void pParado(uint32_t t, Pose& p) {
  p = P_PARADO;
  p.tronco  = sinf(t / 650.0f) * 1.0f;          //Mexa aqui para alterar o balanco da respiracao do Slim parado
  p.cabeca  = sinf(t / 1700.0f) * 3.0f;
  p.bracoE += sinf(t / 650.0f) * 1.0f;
  p.bracoD -= sinf(t / 650.0f) * 1.0f;
                                                // (o piscar agora e feito pelo rosto em qualquer acao: PISCA_PERIODO_MS, secao 3)
}

// ---------------------------------------------------------------------
// [0] VIDA DIARIA - ACORDAR E ALONGAR
// ---------------------------------------------------------------------
const Key K_ACORDAR[] = {                       //Mexa aqui para alterar as poses de "acordar e alongar"
  { P_SONO, 0 },
  { P_SONO, 700 },
  { mk(0, 0, 0,   6,  12,  -25, 10,   25, -10,  -5, 0,  5, 0, 1), 1500 },       // esfrega os olhos
  { mk(0, 0, 0,  -6,  -6, -150,  0,  150,   0,  -6, 0,  6, 0, 2), 2400 },       // levanta os bracos e boceja
  { mk(0, 0, 0, -10, -12, -172,  0,  172,   0,  -6, 0,  6, 0, 2), 3200 },       // alongamento maximo
  { mk(0, 0, 0,   4,   0,  -60, 10,   60, -10,  -5, 0,  5, 0, 4), 3900 },       // relaxa sorrindo
  { P_PARADO, 4600 }
};
void pAcordar(uint32_t t, Pose& p) { p = seq(K_ACORDAR, QTD(K_ACORDAR), t); }

// ---------------------------------------------------------------------
// [1] VIDA DIARIA - BOCEJAR E DORMIR  (tambem e o MODO SLEEP)
// ---------------------------------------------------------------------
const uint32_t DORMIR_LOOP_INI = 5000;          //Mexa aqui: instante em que o Slim ja esta deitado e dormindo
const uint32_t DORMIR_LOOP_LEN = 6000;          // trecho que se repete enquanto dura o modo sleep
const Pose P_DEITADO = mk(0, 0, -90, 0, 6,  -5, 10,  -15, -10,  40, -80,  55, -80, 1);  //Mexa aqui para alterar a posicao de dormir (enrolado de lado; bracos deitados no chao)
const Key K_DORMIR[] = {
  { P_PARADO, 0 },
  { mk(0, 0, 0, -4, -10,  -8, 0,  70, 120,  -5, 0,  5, 0, 2), 1200 },           // boceja com a mao na boca
  { mk(0, 0, 0, -4, -10,  -8, 0,  70, 120,  -5, 0,  5, 0, 2), 2600 },
  { mk(0, 0, 0,  8,  18,  -4, 5,   4,  -5,  -5, 0,  5, 0, 1), 3400 },           // sonolento
  { P_DEITADO, 4800 },                                                            // deita
  { P_DEITADO, 12600 },                                                           //Mexa aqui para alterar o tempo da soneca
  { mk(0, 0, -45, 0, 10,  -60, 0,  60, 0,  10, 0,  10, 0, 1), 13400 },           // senta
  { P_PARADO, 14400 }
};
void pDormir(uint32_t t, Pose& p) {
  p = seq(K_DORMIR, QTD(K_DORMIR), t);
  if (t >= 4800 && t <= 12600) {                // respiracao enquanto dorme
    p.tronco += sinf(t * DOIS_PI / 2000.0f) * 2.0f;   //Mexa aqui para alterar a respiracao do sono
  }
}
void efDormir(uint32_t t, const Esqueleto& s) {  // Zzz subindo da cabeca
  if (t < 4800 || t > 12600) return;
  for (uint8_t i = 0; i < 3; i++) {             //Mexa aqui para alterar quantos "Z" aparecem
    float ph = fmodf(t / 3000.0f + i / 3.0f, 1.0f);
    desenharZ(s.cabeca.x + 6 + DR_CABECA + ph * 16, ancTopoCabeca(s, 4).y - ph * 26, 3 + ph * 5);
  }
}

// ---------------------------------------------------------------------
// [2] VIDA DIARIA - MEDITAR
// ---------------------------------------------------------------------
const Pose P_MEDITA = mk(0, 0, 0, 0, 2,  -35, 10,  35, -10,  -80, 150,  80, -150, 1);   //Mexa aqui para alterar a pose de meditar (pernas cruzadas)
const Key K_MEDITAR[] = {
  { P_PARADO, 0 },
  { P_MEDITA, 1600 },                           // senta
  { P_MEDITA, 7000 },                           //Mexa aqui para alterar quanto tempo medita
  { P_PARADO, 8200 }
};
void pMeditar(uint32_t t, Pose& p) {
  p = seq(K_MEDITAR, QTD(K_MEDITAR), t);
  if (t > 1600 && t < 7000) p.tronco += sinf(t * DOIS_PI / 2500.0f) * 1.5f;
}
void efMeditar(uint32_t t, const Esqueleto& s) { // bolinhas de "energia" subindo
  if (t < 1600 || t > 7000) return;
  for (uint8_t i = 0; i < 4; i++) {             //Mexa aqui para alterar quantas bolinhas de energia aparecem
    float ph = fmodf(t / 2400.0f + i * 0.25f, 1.0f);
    float x = s.cabeca.x + sinf(i * 2.1f + t / 700.0f) * 9;
    float y = ancTopoCabeca(s, 4).y - ph * 26;
    canvas.drawCircle(ri(x), ri(y), 1 + (ph < 0.5f ? 1 : 0), COR_TRACO);
  }
}

// ---------------------------------------------------------------------
// [3] VIDA DIARIA - ANDAR DE UM LADO PARA O OUTRO
// ---------------------------------------------------------------------
const float ANDAR_LIMITE_X = 50.0f;             //Mexa aqui para alterar ate onde o Slim anda para cada lado (pixels a partir do centro do cubo)
const uint16_t ANDAR_DUR = (uint16_t)(4.0f * ANDAR_LIMITE_X / VEL_LENTO * 1000.0f);   // duracao calculada pela velocidade
float caminho(float s, float R, float& dir) {   // trajeto: centro -> direita -> esquerda -> centro
  float L = 4 * R; s = fmodf(s, L);
  if (s < R)     { dir = 1;  return s; }
  if (s < 3 * R) { dir = -1; return 2 * R - s; }
  dir = 1; return s - 4 * R;
}
void pAndar(uint32_t t, Pose& p) {
  p = P_PARADO;
  float R = ANDAR_LIMITE_X, s = VEL_LENTO * t / 1000.0f, dir;
  if (s > 4 * R) s = 4 * R;
  p.x = caminho(s, R, dir);
  float d = fminf(fminf(fabsf(s - R), fabsf(s - 3 * R)), fminf(s, 4 * R - s));   // distancia ate virar/parar
  cicloAndar(p, s, dir, limitar(d / 10.0f, 0, 1), PASSO_LENTO_PX, AMPL_LENTO);
}

// ---------------------------------------------------------------------
// [4] VIDA DIARIA - ANDAR E BATER A CABECA NA PAREDE
// ---------------------------------------------------------------------
const float    BATER_PAREDE_X = 42.0f;          //Mexa aqui para alterar a distancia ate a parede (se a cabeca nao encostar, aumente; se sumir da tela, diminua)
const float    BATER_INCLINA  = 22.0f;          //Mexa aqui para alterar o quanto o Slim se inclina na cabecada (graus)
const uint8_t  BATER_QTD      = 4;              //Mexa aqui para alterar quantas cabecadas ele da em cada parede
const float    BATER_PERIODO  = 320.0f;         //Mexa aqui para alterar a velocidade das cabecadas (ms por cabecada)
const uint32_t B_T1 = (uint32_t)(BATER_PAREDE_X / VEL_LENTO * 1000.0f);
const uint32_t B_T2 = B_T1 + (uint32_t)(BATER_QTD * BATER_PERIODO);
const uint32_t B_T3 = B_T2 + (uint32_t)(2 * BATER_PAREDE_X / VEL_LENTO * 1000.0f);
const uint32_t B_T4 = B_T3 + (uint32_t)(BATER_QTD * BATER_PERIODO);
const uint32_t B_T5 = B_T4 + (uint32_t)(BATER_PAREDE_X / VEL_LENTO * 1000.0f);
const uint16_t BATER_DUR = (uint16_t)B_T5;
void bateCabeca(Pose& p, uint32_t t, uint32_t ini, float lado) {   // uma sequencia de cabecadas
  float u = fmodf((t - ini) / BATER_PERIODO, 1.0f);
  float f = 0.5f - 0.5f * cosf(u * DOIS_PI);    // 0 -> 1 -> 0
  p.x = lado * BATER_PAREDE_X;
  p.lado = (int8_t)lado;                        // olha para a parede
  p.tronco = lado * BATER_INCLINA * f;
  p.bracoE = -20; p.bracoD = 20;
  p.rosto = 3;
  if (f > 0.9f) { gImpacto = true; gImpactoDir = (int8_t)lado; }
}
void pAndarBater(uint32_t t, Pose& p) {
  p = P_PARADO;
  float R = BATER_PAREDE_X, v = VEL_LENTO;
  if (t < B_T1) {                               // anda ate a parede direita
    float s = v * t / 1000.0f;
    p.x = s; cicloAndar(p, s, 1, fminf(limitar(s / 10, 0, 1), limitar((R - s) / 10, 0, 1)), PASSO_LENTO_PX, AMPL_LENTO);
  } else if (t < B_T2) {                        // cabecadas na parede direita
    bateCabeca(p, t, B_T1, 1);
  } else if (t < B_T3) {                        // atravessa ate a parede esquerda
    float s = v * (t - B_T2) / 1000.0f;
    p.x = R - s; cicloAndar(p, s, -1, fminf(limitar(s / 10, 0, 1), limitar((2 * R - s) / 10, 0, 1)), PASSO_LENTO_PX, AMPL_LENTO);
  } else if (t < B_T4) {                        // cabecadas na parede esquerda
    bateCabeca(p, t, B_T3, -1);
  } else {                                      // volta ao centro
    float s = v * (t - B_T4) / 1000.0f;
    p.x = -R + s; cicloAndar(p, s, 1, fminf(limitar(s / 10, 0, 1), limitar((R - s) / 10, 0, 1)), PASSO_LENTO_PX, AMPL_LENTO);
  }
}
void efBaterCabeca(uint32_t t, const Esqueleto& s) {
  if (gImpacto) {                               // estrelinhas na batida
    float lado = gImpactoDir;
    estrela(s.cabeca.x + lado * (C_RAIO_CABECA + 5), s.cabeca.y - 5, 4);   //Mexa aqui para alterar o tamanho da estrela do impacto
    estrela(s.cabeca.x + lado * (C_RAIO_CABECA + 3), s.cabeca.y + 5, 3);
  }
}

// ---------------------------------------------------------------------
// [5] VIDA DIARIA - FICAR NA PONTA DOS PES
// ---------------------------------------------------------------------
const Pose P_PONTA = mk(0, 6, 0, 0, -4,  -30, 0,  30, 0,  -2, 0,  2, 0, 4);   //Mexa aqui para alterar a altura (alt) da ponta dos pes
const Key K_PONTA[] = {
  { P_PARADO, 0 }, { P_PONTA, 700 }, { P_PONTA, 3400 }, { P_PARADO, 4100 }
};
void pPontaPes(uint32_t t, Pose& p) {
  p = seq(K_PONTA, QTD(K_PONTA), t);
  if (t > 700 && t < 3400) {                    // balanca tentando se equilibrar
    float env = sinf(3.14159f * (t - 700) / 2700.0f);
    p.x      += sinf(t / 130.0f) * 2.0f * env;  //Mexa aqui para alterar o quanto ele balanca de lado
    p.tronco += sinf(t / 110.0f) * 5.0f * env;
    p.bracoE += sinf(t / 90.0f) * 25.0f * env;
    p.bracoD += sinf(t / 95.0f + 1) * 25.0f * env;
  }
}

// ---------------------------------------------------------------------
// [6] EXPRESSAO - POLEGAR PARA CIMA
// ---------------------------------------------------------------------
const Pose P_JOINHA = mk(0, 0, 0, 0, 0,  -8, 0,  70, 105,  -5, 0,  5, 0, 4);   //Mexa aqui para alterar a pose do joinha
const Key K_JOINHA[] = {
  { P_PARADO, 0 }, { P_JOINHA, 700 }, { P_JOINHA, 2800 }, { P_PARADO, 3500 }
};
void pJoinha(uint32_t t, Pose& p) {
  p = seq(K_JOINHA, QTD(K_JOINHA), t);
  if (t > 900 && t < 2600) p.alt = fabsf(sinf(t / 160.0f)) * 2.0f;   //Mexa aqui para alterar o pulinho de alegria
  gMaoJoinha = (t > 600 && t < 2900);           // a mao direita vira "joinha" (desenhada em desenharSlim, secao 7F)
}
// A mao em "joinha" e desenhada pelo personagem (desenharMaoJoinhaStick, secao 7D) enquanto gMaoJoinha = true.
void efJoinha(uint32_t t, const Esqueleto& s) { // brilhinho ao lado do polegar
  if (t < 600 || t > 2900) return;
  Ponto m = ancMao(s, true);
  if ((t / 200) % 2) { estrela(m.x + 8, m.y - 12, 3); }   // brilhinho
}

// ---------------------------------------------------------------------
// [7] EXPRESSAO - ACENAR
// ---------------------------------------------------------------------
const Pose P_ACENO = mk(0, 0, 0, 0, 0,  -8, 0,  150, 0,  -5, 0,  5, 0, 4);   //Mexa aqui para alterar a pose do aceno
const Key K_ACENAR[] = {
  { P_PARADO, 0 }, { P_ACENO, 600 }, { P_ACENO, 2700 }, { P_PARADO, 3300 }
};
void pAcenar(uint32_t t, Pose& p) {
  p = seq(K_ACENAR, QTD(K_ACENAR), t);
  if (t > 600 && t < 2700) p.cotoveloD = sinf((t - 600) / 70.0f) * 30.0f;   //Mexa aqui para alterar a velocidade e a abertura do aceno
}

// ---------------------------------------------------------------------
// [8] EXPRESSAO - FICAR BRAVO (balanca o punho)
// ---------------------------------------------------------------------
const Pose P_BRAVO = mk(0, 0, 0, 8, 6,  -25, 15,  130, -40,  -8, 0,  8, 0, 3);   //Mexa aqui para alterar a pose de bravo
const Key K_BRAVO[] = {
  { P_PARADO, 0 }, { P_BRAVO, 500 }, { P_BRAVO, 3000 }, { P_PARADO, 3600 }
};
void pBravo(uint32_t t, Pose& p) {
  p = seq(K_BRAVO, QTD(K_BRAVO), t);
  if (t > 500 && t < 3000) {
    p.cotoveloD += sinf(t / 45.0f) * 18.0f;     //Mexa aqui para alterar a velocidade do punho balancando
    float pisao = sinf(t / 180.0f);
    p.alt = pisao > 0 ? pisao * 3.0f : 0;       //Mexa aqui para alterar a altura do pisao
  }
}
void efBravo(uint32_t t, const Esqueleto& s) {
  if (t < 500 || t > 3000) return;
  float r = 4 + 1.5f * sinf(t / 90.0f);         //Mexa aqui para alterar o tamanho do simbolo de raiva
  desenharRaiva(s.cabeca.x + 14 + DR_CABECA, ancTopoCabeca(s, 3).y, r);
}

// ---------------------------------------------------------------------
// [9] EXPRESSAO - COCAR A CABECA (confuso)
// ---------------------------------------------------------------------
const Pose P_COCA_CAB = mk(0, 0, 0, 0, -8,  -8, 0,  140, 75,  -5, 0,  5, 0, 7);   //Mexa aqui para alterar a pose de coçar a cabeça
const Key K_COCA_CAB[] = {
  { P_PARADO, 0 }, { P_COCA_CAB, 600 }, { P_COCA_CAB, 3000 }, { P_PARADO, 3600 }
};
void pCocarCabeca(uint32_t t, Pose& p) {
  p = seq(K_COCA_CAB, QTD(K_COCA_CAB), t);
  if (t > 600 && t < 3000) p.cotoveloD += sinf(t / 60.0f) * 14.0f;   //Mexa aqui para alterar a velocidade da coçada
}
void efCocarCabeca(uint32_t t, const Esqueleto& s) {
  if (t > 1000 && t < 3000) desenharInterrogacao(s.cabeca.x + 3, ancTopoCabeca(s, 10).y);   //Mexa aqui para alterar a posicao do "?"
}

// ---------------------------------------------------------------------
// [10] EXPRESSAO - COCAR O TRASEIRO
// ---------------------------------------------------------------------
const Pose P_COCA_TRAS = mk(2, 0, 0, -3, 0,  -8, 0,  40, -55,  -5, 0,  5, 0, 4);   //Mexa aqui para alterar a pose de coçar o traseiro
const Key K_COCA_TRAS[] = {
  { P_PARADO, 0 }, { P_COCA_TRAS, 600 }, { P_COCA_TRAS, 2700 }, { P_PARADO, 3300 }
};
void pCocarTraseiro(uint32_t t, Pose& p) {
  p = seq(K_COCA_TRAS, QTD(K_COCA_TRAS), t);
  if (t > 600 && t < 2700) p.cotoveloD += sinf(t / 70.0f) * 12.0f;   //Mexa aqui para alterar a velocidade da coçada
}

// ---------------------------------------------------------------------
// [11][12] HUMOR - PEIDAR (esquerda / direita)
// ---------------------------------------------------------------------
const Key K_PEIDAR_E[] = {                      //Mexa aqui para alterar as poses do peido para a ESQUERDA (a direita e o espelho desta)
  { P_PARADO, 0 },
  { mk(0, 0, 0, 12, 0,  -30, 0,  10, 0,  -25, 20,  5, 0, 4), 600 },             // inclina e levanta a perna
  { mk(0, 0, 0, 12, 0,  -30, 0,  10, 0,  -25, 20,  5, 0, 4), 2000 },
  { mk(0, 0, 0,  4, 0,  -10, 0,  60, 130,  -5, 0,  5, 0, 4), 2300 },            // abana o cheiro
  { mk(0, 0, 0,  4, 0,  -10, 0,  60, 130,  -5, 0,  5, 0, 4), 3000 },
  { P_PARADO, 3600 }
};
void pPeidarE(uint32_t t, Pose& p) {
  p = seq(K_PEIDAR_E, QTD(K_PEIDAR_E), t);
  p.lado = 1;                                   // olha para a direita (a versao D e o espelho e olha para a esquerda)
  if (t > 600 && t < 2000) p.x += sinf(t / 30.0f) * 0.8f;            //Mexa aqui para alterar a tremedeira do peido
  if (t > 2300 && t < 3000) p.cotoveloD = 130 + sinf(t / 60.0f) * 25;
}
void pPeidarD(uint32_t t, Pose& p) { pPeidarE(t, p); p = espelho(p); }
void efeitoPeido(uint32_t t, const Esqueleto& s, int dir) {   // nuvem de gas saindo do traseiro
  if (t < 700 || t > 3000) return;
  Ponto o = { s.quadril.x + dir * 7.0f, s.quadril.y + 2.0f };
  for (uint8_t i = 0; i < 6; i++) {             //Mexa aqui para alterar quantas bolinhas tem a nuvem
    float idade = ((float)t - 700 - i * 170) / 1000.0f;
    if (idade < 0 || idade > 1.5f) continue;
    float x = o.x + dir * (6 + idade * 28);     //Mexa aqui para alterar a distancia que a nuvem percorre
    float y = o.y - idade * 9 + sinf(i * 1.7f) * 3;
    canvas.drawCircle(ri(x), ri(y), 2 + ri(idade * 5), COR_TRACO);
  }
  if (t < 1000) {                               // tracinhos de "pfft"
    canvas.drawLine(ri(o.x + dir * 3), ri(o.y), ri(o.x + dir * 9), ri(o.y - 2), COR_TRACO);
    canvas.drawLine(ri(o.x + dir * 3), ri(o.y + 3), ri(o.x + dir * 9), ri(o.y + 4), COR_TRACO);
  }
}
void efPeidarE(uint32_t t, const Esqueleto& s) { efeitoPeido(t, s, -1); }
void efPeidarD(uint32_t t, const Esqueleto& s) { efeitoPeido(t, s, +1); }

// ---------------------------------------------------------------------
// [13][14] SENSOR DE MOVIMENTO - CAIR PARA A ESQUERDA / DIREITA
// ---------------------------------------------------------------------
const Key K_CAIR_E[] = {                        //Mexa aqui para alterar as poses da queda para a ESQUERDA (a direita e o espelho)
  { P_PARADO, 0 },
  { mk(-4, 0, -12, 0, 0,  -120, 0,  100, 0,  -8, 0,  8, 0, 8), 350 },           // desequilibra
  { mk(-10, 0, -30, 0, 0,  -150, 0,  150, 0,  -5, 0,  5, 0, 8), 650 },
  { mk(-14, 0, -96, 0, 10,  -150, 0,  150, 0,  10, 0,  -10, 0, 8), 1000 },      // bate no chao
  { mk(-14, 0, -90, 0, 0,  -5, 10,  -20, -10,  5, 0,  5, 0, 5), 1250 },         // deitado, tonto (bracos no chao: se ficarem pendurados o Slim flutua)
  { mk(-14, 0, -90, 0, 0,  -5, 10,  -20, -10,  5, 0,  5, 0, 5), 2800 },
  { mk(-14, 0, -50, 0, 10,  -60, 0,  60, 0,  0, 0,  0, 0, 1), 3600 },           // se levanta
  { P_PARADO, 4400 }
};
void pCairE(uint32_t t, Pose& p) { p = seq(K_CAIR_E, QTD(K_CAIR_E), t); p.lado = -1; }   // cai para o lado em que olha
void pCairD(uint32_t t, Pose& p) { pCairE(t, p); p = espelho(p); }
void efeitoQueda(uint32_t t, const Esqueleto& s, int dir) {
  if (t > 950 && t < 1350) {                    // estrelinhas do tombo
    estrela(s.cabeca.x + dir * 4, s.cabeca.y - 10 - DR_CABECA, 4);
    estrela(s.cabeca.x - dir * 8, s.cabeca.y - 6 - DR_CABECA, 3);
  }
  if (t > 1250 && t < 2800) {                   // passarinhos de tonto girando
    for (uint8_t i = 0; i < 3; i++) {
      float a = t / 220.0f + i * 2.09f;
      canvas.fillCircle(ri(s.cabeca.x + cosf(a) * (12 + DR_CABECA)), ri(s.cabeca.y - 12 - DR_CABECA + sinf(a) * 3), 1, COR_TRACO);
    }
  }
}
void efCairE(uint32_t t, const Esqueleto& s) { efeitoQueda(t, s, -1); }
void efCairD(uint32_t t, const Esqueleto& s) { efeitoQueda(t, s, +1); }

// ---------------------------------------------------------------------
// [15] SENSOR DE MOVIMENTO - CAIR DE CABECA PARA BAIXO (cubo virado 180 graus)
// ---------------------------------------------------------------------
Pose comGiro(Pose p, float g)  { p.giro = g; return p; }
Pose comTeto(Pose p, float t)  { p.teto = t; return p; }
Pose comRosto(Pose p, uint8_t r) { p.rosto = r; return p; }
// Cubo virado de cabeca para baixo: a gravidade inverte, o Slim flutua ate o TETO, fica de pe de cabeca
// para baixo (pes no teto) e, quando a gravidade volta, cai girando e aterrissa no chao.
const Pose P_NO_TETO = comTeto(mk(0, 0, 180, 0, 0,  160, 0,  200, 0,  -12, 0,  12, 0, 5), 1.0f);   //Mexa aqui para alterar a pose do Slim no teto (pes no teto, bracos pendurados)
const Key K_CAIR_INV[] = {
  { P_PARADO, 0 },
  { mk(0, 0, 0, 0, 0,  -150, 0,  150, 0,  -8, 0,  8, 0, 8), 500 },                                          // assustado: o cubo virou
  { comTeto(mk(0, 35, 110, 0, 0,  -150, 0,  150, 0,  -8, 0,  8, 0, 8), 0.4f), 1000 },                       // flutua girando
  { comRosto(P_NO_TETO, 8), 1400 },                                                                            // chega ao teto
  { P_NO_TETO, 1700 },
  { P_NO_TETO, 3500 },                                                                                         //Mexa aqui para alterar quanto tempo ele fica no teto
  { comRosto(P_NO_TETO, 8), 3900 },                                                                            // sente que vai cair
  { comTeto(mk(0, 30, 270, 0, 0,  -150, 0,  150, 0,  -8, 0,  8, 0, 8), 0.3f), 4400 },                       // cai girando
  { comGiro(mk(0, 0, 0, 0, 0,  -60, 0,  60, 0,  -8, 0,  8, 0, 5), 360), 4800 },                             // aterrissa
  { comGiro(P_PARADO, 360), 5400 }
};
void pCairInv(uint32_t t, Pose& p) {
  p = seq(K_CAIR_INV, QTD(K_CAIR_INV), t);
  if (t > 1700 && t < 3500) {                   // balanca de leve, tonto, la no teto
    p.tronco += sinf(t / 400.0f) * 6.0f;        //Mexa aqui para alterar o balanco no teto
    p.cabeca += sinf(t / 300.0f) * 8.0f;
  }
}
void efCairInv(uint32_t t, const Esqueleto& s) {
  if (t > 1250 && t < 1650) { estrela(s.peE.x - 6, s.peE.y + 4, 4); estrela(s.peD.x + 6, s.peD.y + 4, 3); }   // batida dos pes no teto
  if (t > 1700 && t < 3500) {                   // passarinhos de tonto em volta da cabeca
    for (uint8_t i = 0; i < 3; i++) {
      float a = t / 220.0f + i * 2.09f;
      canvas.fillCircle(ri(s.cabeca.x + cosf(a) * (12 + DR_CABECA)), ri(s.cabeca.y + 12 + DR_CABECA + sinf(a) * 3), 1, COR_TRACO);
    }
  }
  if (t > 4650 && t < 5000) { estrela(s.peE.x - 8, s.peE.y - 4, 3); estrela(s.peD.x + 8, s.peD.y - 4, 3); }   // aterrissagem
}

// ---------------------------------------------------------------------
// FUNDO COM NUVENS E MARCAS NO CHAO (da impressao de movimento) - usado nos itens 16 e 26
// ---------------------------------------------------------------------
void desenharNuvem(int cx, int cy, float e) {   // uma nuvem de contorno cinza
  int rx[3] = { ri(5 * e), ri(7 * e), ri(5.5f * e) };
  int px[3] = { cx - ri(8 * e), cx, cx + ri(9 * e) };
  int py[3] = { cy + ri(2 * e), cy - ri(3 * e), cy + ri(1 * e) };
  for (uint8_t i = 0; i < 3; i++) canvas.drawCircle(px[i], py[i], rx[i], COR_INTERIOR);
  for (uint8_t i = 0; i < 3; i++) canvas.fillCircle(px[i], py[i], rx[i] - 1, COR_FUNDO);          // apaga as linhas de dentro
  canvas.fillRect(cx - ri(11 * e), cy + ri(1 * e), ri(23 * e), ri(5 * e), COR_FUNDO);
  canvas.drawFastHLine(cx - ri(11 * e), cy + ri(6 * e), ri(23 * e), COR_INTERIOR);                 // fundo reto da nuvem
}
// desloc = quanto o "mundo" andou (pixels). Nuvens (longe) andam devagar; marcas no chao (perto) andam rapido.
void desenharFundoMovel(float desloc) {
  const float volta = LARGURA + 50;
  static const int8_t nv[3][3] = { { 20, 22, 10 }, { 70, 38, 8 }, { 105, 16, 9 } };     //Mexa aqui para mudar posicao (x, y) e tamanho (x0,1) das 3 nuvens
  for (uint8_t i = 0; i < 3; i++) {
    float x = fmodf(nv[i][0] + 25 - desloc * 0.35f, volta); if (x < 0) x += volta;       //Mexa aqui: 0.35 = velocidade das nuvens
    desenharNuvem(ri(x) - 25, nv[i][1], nv[i][2] / 10.0f);
  }
  for (uint8_t k = 0; k < 6; k++) {                                                       // marcas no chao
    float x = fmodf(k * 26.0f - desloc * 1.0f, volta); if (x < 0) x += volta;
    canvas.drawFastHLine(ri(x) - 10, CHAO_Y + 9 + (k % 2) * 7, 7, COR_INTERIOR);
  }
}

// ---------------------------------------------------------------------
// [16] SENSOR DE MOVIMENTO - EMPURRAR O CUBO
// ---------------------------------------------------------------------
const float    EMPURRAR_X   = 28.0f;            //Mexa aqui para alterar a distancia ate a parede que ele empurra (a mao tem que encostar na borda direita)
const uint32_t E_T1 = (uint32_t)(EMPURRAR_X / VEL_ANDAR * 1000.0f);
const uint32_t E_T2 = E_T1 + 3000;              //Mexa aqui para alterar quanto tempo ele empurra (3000 = 3 s)
const uint32_t E_T3 = E_T2 + 900;
const uint16_t EMPURRAR_DUR = (uint16_t)E_T3;
void pEmpurrar(uint32_t t, Pose& p) {
  p = P_PARADO; p.lado = 1;
  if (t < E_T1) {                               // anda ate a parede
    float s = VEL_ANDAR * t / 1000.0f;
    p.x = s;
    cicloAndar(p, s, 1, fminf(limitar(s / 10, 0, 1), limitar((EMPURRAR_X - s) / 10, 0, 1)));
    float am = limitar((s - (EMPURRAR_X - 10)) / 10.0f, 0, 1);       // vai levantando os bracos
    p.bracoE = misturar(p.bracoE, 85, am); p.bracoD = misturar(p.bracoD, 85, am);
    p.tronco = misturar(p.tronco, 28, am);
  } else if (t < E_T2) {                        // empurra
    p.x = EMPURRAR_X;
    p.tronco = 28 + sinf(t / 180.0f) * 3;       //Mexa aqui para alterar o balanco do esforco
    p.bracoE = 85; p.bracoD = 85;
    p.coxaE = -38 + sinf(t / 150.0f) * 4; p.joelhoE = 0;
    p.coxaD = 18; p.joelhoD = -30;
    p.rosto = 3;
  } else {                                      // solta e volta ao centro
    float u = suave((t - E_T2) / (float)(E_T3 - E_T2));
    float dist = EMPURRAR_X * u;
    p.x = EMPURRAR_X - dist;
    cicloAndar(p, dist, -1, limitar(sinf(3.14159f * u) * 2, 0, 1));
    float am = 1 - limitar(u * 3, 0, 1);
    p.bracoE = misturar(p.bracoE, 85, am); p.bracoD = misturar(p.bracoD, 85, am);
    p.rosto = 4;
  }
}
void efEmpurrar(uint32_t t, const Esqueleto& s) {
  if (t < E_T1 || t > E_T2) return;
  float f = sinf(t / 90.0f);
  canvas.drawLine(ri(s.maoD.x) - 4, ri(s.maoD.y) - 5, ri(s.maoD.x) - 1 + (f > 0), ri(s.maoD.y) - 9, COR_TRACO);   // tracos de esforco
  canvas.drawLine(ri(s.maoD.x) - 4, ri(s.maoD.y) + 5, ri(s.maoD.x) - 1 + (f > 0), ri(s.maoD.y) + 9, COR_TRACO);
  for (uint8_t i = 0; i < 3; i++) {             // poeirinha atras do pe
    float ph = fmodf(t / 500.0f + i / 3.0f, 1.0f);
    canvas.drawCircle(ri(s.peE.x - 3 - ph * 12), ri(ancSola(s, false).y - 2 - ph * 6), 1 + (ph < 0.5f), COR_TRACO);
  }
}

void cenEmpurrar(uint32_t t, const Esqueleto& s) {   // o cubo anda quando o Slim empurra: o fundo desliza
  float tt = (float)((t < E_T1) ? E_T1 : (t > E_T2 ? E_T2 : t)) - (float)E_T1;
  float desloc = 14.0f * tt / 1000.0f + ((t > E_T1 && t < E_T2) ? 2.0f * sinf(t / 180.0f) : 0.0f);   //Mexa aqui: 14 = velocidade do cubo empurrado
  desenharFundoMovel(desloc);
}

// ---------------------------------------------------------------------
// [17] SENSOR DE MOVIMENTO - FICAR TONTO E VOMITAR
// ---------------------------------------------------------------------
const uint32_t V_TONTO_FIM   = 4600;            //Mexa aqui para alterar quanto tempo ele fica tonto antes de vomitar
const uint32_t V_INCLINA_FIM = 5300;
const uint32_t V_VOMITA_INI  = 5400;
const uint32_t V_VOMITA_FIM  = 6700;            //Mexa aqui para alterar quanto tempo dura o vomito
const uint32_t V_LEVANTA_FIM = 7500;
const uint16_t TONTO_DUR     = 8400;
void pTonto(uint32_t t, Pose& p) {
  p = P_PARADO; p.lado = 1;
  if (t < V_TONTO_FIM) {                        // balancando, tonto
    float env = limitar(t / 800.0f, 0, 1) * limitar((V_TONTO_FIM - t) / 600.0f, 0, 1);
    p.x = sinf(t / 300.0f) * 10 * env;          //Mexa aqui para alterar o balanco do Slim tonto
    p.tronco = sinf(t / 300.0f + 1) * 14 * env;
    p.cabeca = sinf(t / 260.0f) * 10 * env;
    p.bracoE = -50 + sinf(t / 250.0f) * 35 * env;
    p.bracoD =  50 + sinf(t / 270.0f + 2) * 35 * env;
    p.coxaE = -8 + sinf(t / 300.0f) * 12 * env;
    p.coxaD =  8 + sinf(t / 300.0f + 3) * 12 * env;
    p.rosto = 5;
  } else if (t < V_LEVANTA_FIM) {               // curvado vomitando
    float u = suave((t - V_TONTO_FIM) / (float)(V_INCLINA_FIM - V_TONTO_FIM));
    float vol = suave((t - V_VOMITA_FIM) / (float)(V_LEVANTA_FIM - V_VOMITA_FIM));
    float cur = u * (1 - vol);
    p.tronco = 55 * cur;
    p.cabeca = 10 * cur;
    p.bracoE = misturar(-8, -30, cur); p.bracoD = misturar(8, 25, cur);
    p.joelhoE = -20 * cur; p.joelhoD = -20 * cur;
    p.coxaE = -5 - 10 * cur; p.coxaD = 5 - 10 * cur;
    p.rosto = (vol > 0.4f) ? 1 : 6;
    if (t > V_VOMITA_INI && t < V_VOMITA_FIM) p.tronco += sinf(t / 60.0f) * 4;
    if (vol > 0.2f) { p.bracoD = misturar(25, 75, limitar((vol - 0.2f) * 3, 0, 1)); p.cotoveloD = 100 * limitar((vol - 0.2f) * 3, 0, 1); }
  }
}
void efTonto(uint32_t t, const Esqueleto& s) {
  if (t < V_TONTO_FIM) {                        // estrelinhas girando em volta da cabeca
    for (uint8_t i = 0; i < 3; i++) {
      float a = t / 200.0f + i * 2.09f;
      estrela(s.cabeca.x + cosf(a) * (13 + DR_CABECA), ancTopoCabeca(s, 4).y + sinf(a) * 3, 1.5f);
    }
    return;
  }
  // vomito: jato saindo da boca e poca no chao
  Ponto boca = ancBoca(s);
  Ponto alvo = { s.cabeca.x + gDirStick * (22 + DR_CABECA), (float)CHAO_Y - 1 };      //Mexa aqui para alterar onde o vomito cai (+ = mais para a direita)
  if (t > V_VOMITA_INI && t < V_VOMITA_FIM) {
    for (uint8_t i = 0; i < 9; i++) {
      float tau = fmodf(t / 420.0f + i / 9.0f, 1.0f);
      float cx = boca.x + gDirStick * 16, cy = boca.y - 4;               // ponto de controle da curva
      float x = (1 - tau) * (1 - tau) * boca.x + 2 * (1 - tau) * tau * cx + tau * tau * alvo.x;
      float y = (1 - tau) * (1 - tau) * boca.y + 2 * (1 - tau) * tau * cy + tau * tau * alvo.y;
      canvas.fillCircle(ri(x), ri(y), 1 + (i % 2), COR_VOMITO);
    }
  }
  if (t > V_VOMITA_INI + 350) {                 // poca crescendo e depois secando
    float cresce = limitar((t - (V_VOMITA_INI + 350)) / 1000.0f, 0, 1);
    float seca = 1 - limitar((t - 7000) / 1400.0f, 0, 1);
    float a = 4 + 12 * cresce * seca;           //Mexa aqui para alterar o tamanho da poca
    if (cresce * seca > 0.02f) elipseCheia(ri(alvo.x), CHAO_Y - 1, ri(a), ri(1 + 2 * cresce * seca), COR_VOMITO);
  }
}

// ---------------------------------------------------------------------
// [18][19] SISTEMA - SAIR PELA PORTA (esquerda / direita)
// ---------------------------------------------------------------------
const int      PORTA_W      = 28;               //Mexa aqui para alterar a largura das portas laterais
const int      PORTA_H      = 84;               //Mexa aqui para alterar a altura das portas laterais
const int      PORTA_MARGEM = 3;                //Mexa aqui para alterar a distancia da porta ate a borda do cubo
const float    PORTA_PARAR_X  = 11.0f;          //Mexa aqui para alterar onde o Slim para para bater (distancia do centro; maior = mais longe da porta)
const float    PORTA_DENTRO_X = 47.0f;          // posicao do Slim quando esta dentro da porta (centro da porta)
const uint32_t PORTA_T_ANDAR  = (uint32_t)(PORTA_PARAR_X / VEL_ANDAR * 1000.0f);
const uint32_t PORTA_T_BATER  = 1400;           //Mexa aqui para alterar quanto tempo ele bate na porta (3 batidas)
const uint32_t PORTA_T_ESPERA = 600;            // porta abrindo
const uint32_t PORTA_T_ENTRAR = (uint32_t)((PORTA_DENTRO_X - PORTA_PARAR_X) / VEL_ANDAR * 1000.0f);
const uint32_t PORTA_T_FECHAR = 500;
const uint32_t PORTA_ABRIR_INI  = PORTA_T_ANDAR + PORTA_T_BATER;
const uint32_t PORTA_FECHAR_INI = PORTA_ABRIR_INI + PORTA_T_ESPERA + PORTA_T_ENTRAR;
const uint16_t PORTA_DUR        = (uint16_t)(PORTA_FECHAR_INI + PORTA_T_FECHAR);

float aberturaGenerica(uint32_t t, uint32_t abrirIni, uint32_t fecharIni) {   // 0 = fechada, 1 = aberta
  float a = limitar(((float)t - (float)abrirIni) / 450.0f, 0, 1);
  float f = limitar(((float)t - (float)fecharIni) / 450.0f, 0, 1);
  return limitar(a - f, 0, 1);
}

void pPortaE(uint32_t t, Pose& p) {
  p = P_PARADO; p.lado = -1;
  if (t < PORTA_T_ANDAR) {                      // anda ate a porta
    float s = VEL_ANDAR * t / 1000.0f;
    p.x = -s;
    cicloAndar(p, s, -1, fminf(limitar(s / 10, 0, 1), limitar((PORTA_PARAR_X - s) / 10, 0, 1)));
  } else if (t < PORTA_ABRIR_INI) {             // bate na porta
    float tt = (float)(t - PORTA_T_ANDAR);
    float am = fminf(limitar(tt / 200.0f, 0, 1), limitar(((float)PORTA_ABRIR_INI - (float)t) / 200.0f, 0, 1));
    float u = fmodf(tt / (PORTA_T_BATER / 3.0f), 1.0f);               //Mexa aqui para alterar o numero de batidas (3)
    float k = 0.5f - 0.5f * cosf(u * DOIS_PI);
    p.x = -PORTA_PARAR_X;
    p.tronco = -3 * am;
    p.bracoE = misturar(-8, -85, am);
    p.cotoveloE = 30 * k * am;
    if (k < 0.15f && am > 0.9f) gBatida = true;
  } else if (t < PORTA_ABRIR_INI + PORTA_T_ESPERA) {   // porta abrindo, ele sorri
    p.x = -PORTA_PARAR_X; p.rosto = 4;
  } else if (t < PORTA_FECHAR_INI) {            // entra pela porta
    float s = VEL_ANDAR * (t - (PORTA_ABRIR_INI + PORTA_T_ESPERA)) / 1000.0f;
    p.x = -PORTA_PARAR_X - s;
    cicloAndar(p, s, -1, limitar(s / 8, 0, 1));
    p.rosto = 4;
  } else {                                      // sumiu (a porta fecha)
    p.x = -PORTA_DENTRO_X; p.visivel = false;
  }
}
void pPortaD(uint32_t t, Pose& p) { pPortaE(t, p); p = espelho(p); }

void cenarioPortaLateral(uint32_t t, int dir) {
  int x0 = dir < 0 ? PORTA_MARGEM : LARGURA - PORTA_MARGEM - PORTA_W;
  int y0 = CHAO_Y - PORTA_H;
  float ab = aberturaGenerica(t, PORTA_ABRIR_INI, PORTA_FECHAR_INI);
  if (ab > 0.02f) {
    canvas.fillRect(x0, y0, PORTA_W, PORTA_H, COR_INTERIOR);          // interior da porta aberta
    int w = ri(PORTA_W * (1.0f - ab) * 0.85f);                         // a folha vai se estreitando ao abrir
    if (w > 1) {
      int fx = dir < 0 ? x0 : x0 + PORTA_W - w;
      canvas.fillRect(fx, y0, w, PORTA_H, COR_FUNDO);
      canvas.drawRect(fx, y0, w, PORTA_H, COR_TRACO);
    }
  } else {
    canvas.fillRect(x0, y0, PORTA_W, PORTA_H, COR_FUNDO);
    canvas.drawRect(x0 + 5, y0 + 6, PORTA_W - 10, 28, COR_TRACO);      // almofadas da porta
    canvas.drawRect(x0 + 5, y0 + 42, PORTA_W - 10, 34, COR_TRACO);
    canvas.fillCircle(dir < 0 ? x0 + PORTA_W - 4 : x0 + 4, y0 + PORTA_H / 2, 1, COR_TRACO);   // macaneta
  }
  canvas.drawRect(x0, y0, PORTA_W, PORTA_H, COR_TRACO);
  canvas.drawRect(x0 - 1, y0 - 1, PORTA_W + 2, PORTA_H + 1, COR_TRACO);
}
void cenPortaE(uint32_t t, const Esqueleto& s) { cenarioPortaLateral(t, -1); }
void cenPortaD(uint32_t t, const Esqueleto& s) { cenarioPortaLateral(t, +1); }
void efPortaE(uint32_t t, const Esqueleto& s) { if (gBatida) marcasBatida(ancPontaMao(s, false), -1, 0); }
void efPortaD(uint32_t t, const Esqueleto& s) { if (gBatida) marcasBatida(ancPontaMao(s, true), +1, 0); }

// ---------------------------------------------------------------------
// [20] SISTEMA - SAIR PELA PORTA DO TOPO (escotilha no teto)
// ---------------------------------------------------------------------
const int      TETO_Y        = 26;              //Mexa aqui para alterar a altura do teto na animacao da porta do topo
const int      ESCOTILHA_W   = 28;              //Mexa aqui para alterar a largura da escotilha
const int      ESCOTILHA_X0  = (LARGURA - ESCOTILHA_W) / 2;   // escotilha centralizada no cubo
const uint32_t VERT_T_BATER  = 1400;            //Mexa aqui para alterar quanto tempo ele bate/pisa na escotilha
const uint32_t VERT_T_ESPERA = 600;
const uint32_t VERT_T_SAIR   = 1000;            //Mexa aqui para alterar a duracao da subida/descida
const uint32_t VERT_T_FECHAR = 500;
const uint32_t VERT_ABRIR_INI  = VERT_T_BATER;
const uint32_t VERT_FECHAR_INI = VERT_ABRIR_INI + VERT_T_ESPERA + VERT_T_SAIR;
const uint16_t VERT_DUR        = (uint16_t)(VERT_FECHAR_INI + VERT_T_FECHAR);

void pPortaTopo(uint32_t t, Pose& p) {
  p = P_PARADO;
  if (t < VERT_ABRIR_INI) {                     // pula batendo a mao no teto
    float a = limitar(t / 250.0f, 0, 1);
    float u = fmodf(t / (VERT_T_BATER / 3.0f), 1.0f);
    p.bracoE = misturar(-8, -172, a); p.bracoD = misturar(8, 172, a);
    p.alt = 9.0f * fabsf(sinf(3.14159f * u)) * a;                      //Mexa aqui para alterar a altura do pulo ao bater no teto
    if (p.alt > 8.3f) gBatida = true;
  } else if (t < VERT_ABRIR_INI + VERT_T_ESPERA) {
    p.rosto = 4; p.bracoE = -60; p.bracoD = 60;
  } else if (t < VERT_FECHAR_INI) {             // sobe pela escotilha
    float u = suave((t - (VERT_ABRIR_INI + VERT_T_ESPERA)) / (float)VERT_T_SAIR);
    p.alt = 150.0f * u;
    p.bracoE = -172; p.bracoD = 172;
    p.coxaE = -5 + sinf(t / 80.0f) * 20; p.coxaD = 5 - sinf(t / 80.0f) * 20;
    p.rosto = 4;
  } else {
    p.alt = 150; p.visivel = false;
  }
}
void cenPortaTopo(uint32_t t, const Esqueleto& s) {
  float ab = aberturaGenerica(t, VERT_ABRIR_INI, VERT_FECHAR_INI);
  canvas.drawFastHLine(0, TETO_Y, LARGURA, COR_TRACO);
  canvas.drawFastHLine(0, TETO_Y - 1, LARGURA, COR_TRACO);
  if (ab > 0.02f) canvas.fillRect(ESCOTILHA_X0, 0, ESCOTILHA_W, TETO_Y, COR_INTERIOR);   // poco escuro
  else { canvas.fillRect(ESCOTILHA_X0, TETO_Y - 5, ESCOTILHA_W, 5, COR_FUNDO); canvas.drawRect(ESCOTILHA_X0, TETO_Y - 6, ESCOTILHA_W, 6, COR_TRACO); }
}
void efPortaTopo(uint32_t t, const Esqueleto& s) {
  float ab = aberturaGenerica(t, VERT_ABRIR_INI, VERT_FECHAR_INI);
  if (ab > 0.02f) {                             // so se ve o Slim dentro do poco (o resto do teto esconde)
    canvas.fillRect(1, 1, ESCOTILHA_X0 - 1, TETO_Y - 2, COR_FUNDO);
    canvas.fillRect(ESCOTILHA_X0 + ESCOTILHA_W, 1, LARGURA - ESCOTILHA_X0 - ESCOTILHA_W - 1, TETO_Y - 2, COR_FUNDO);
    canvas.drawFastHLine(0, TETO_Y, LARGURA, COR_TRACO);
    canvas.drawFastHLine(0, TETO_Y - 1, LARGURA, COR_TRACO);
  }
  if (gBatida) marcasBatida(ancPontaMao(s, true), 0, -1);
}

// ---------------------------------------------------------------------
// [21] SISTEMA - SAIR PELA PORTA DO FUNDO (escotilha no chao)
// ---------------------------------------------------------------------
void pPortaFundo(uint32_t t, Pose& p) {
  p = P_PARADO;
  if (t < VERT_ABRIR_INI) {                     // bate o pe no chao
    float u = fmodf(t / (VERT_T_BATER / 3.0f), 1.0f);
    float k = 0.5f - 0.5f * cosf(u * DOIS_PI);
    p.coxaE = -5 - 30 * k; p.joelhoE = 40 * k;                         //Mexa aqui para alterar a altura do pe na batida
    if (k < 0.12f) gBatida = true;
  } else if (t < VERT_ABRIR_INI + VERT_T_ESPERA) {
    p.rosto = 8;
  } else if (t < VERT_FECHAR_INI) {             // cai pela escotilha
    float u = limitar((t - (VERT_ABRIR_INI + VERT_T_ESPERA)) / (float)VERT_T_SAIR, 0, 1);
    p.alt = -110.0f * u * u;
    p.bracoE = -150; p.bracoD = 150;
    p.rosto = 8;
  } else {
    p.alt = -110; p.visivel = false;
  }
}
void cenPortaFundo(uint32_t t, const Esqueleto& s) {
  float ab = aberturaGenerica(t, VERT_ABRIR_INI, VERT_FECHAR_INI);
  if (ab > 0.02f) {
    canvas.fillRect(ESCOTILHA_X0, CHAO_Y, ESCOTILHA_W, ALTURA - CHAO_Y, COR_INTERIOR);   // buraco no chao
  } else {
    canvas.drawRect(ESCOTILHA_X0, CHAO_Y - 1, ESCOTILHA_W, 5, COR_TRACO);               // escotilha fechada
  }
}
void efPortaFundo(uint32_t t, const Esqueleto& s) {
  float ab = aberturaGenerica(t, VERT_ABRIR_INI, VERT_FECHAR_INI);
  if (ab > 0.02f) {                             // esconde o Slim fora do buraco (ele "afunda" no chao)
    canvas.fillRect(1, CHAO_Y + 3, ESCOTILHA_X0 - 1, ALTURA - CHAO_Y - 4, COR_FUNDO);
    canvas.fillRect(ESCOTILHA_X0 + ESCOTILHA_W, CHAO_Y + 3, LARGURA - ESCOTILHA_X0 - ESCOTILHA_W - 1, ALTURA - CHAO_Y - 4, COR_FUNDO);
    canvas.drawFastHLine(0, CHAO_Y + 1, ESCOTILHA_X0, COR_TRACO); canvas.drawFastHLine(0, CHAO_Y + 2, ESCOTILHA_X0, COR_TRACO);
    canvas.drawFastHLine(ESCOTILHA_X0 + ESCOTILHA_W, CHAO_Y + 1, LARGURA, COR_TRACO);
    canvas.drawFastHLine(ESCOTILHA_X0 + ESCOTILHA_W, CHAO_Y + 2, LARGURA, COR_TRACO);
  }
  if (gBatida) marcasBatida(ancSola(s, false), 0, 1);
}

// ---------------------------------------------------------------------
// [27] SISTEMA - ENTRANDO NO CUBO (depois de sair pelo topo ou pelo fundo)
//  Saiu pelo topo  -> volta caindo pela escotilha do teto.
//  Saiu pelo fundo -> volta saltando pela escotilha do chao.
// ---------------------------------------------------------------------
const uint32_t ENTRAR_T_ABRE   = 450;          //Mexa aqui: instante em que a escotilha termina de abrir e o Slim aparece
const uint32_t ENTRAR_T_POUSA  = 1500;         //Mexa aqui: instante em que o Slim pousa no chao
const uint32_t ENTRAR_FECHA_INI = 1900;        //Mexa aqui: instante em que a escotilha comeca a fechar
const uint16_t ENTRAR_DUR      = 2800;         //Mexa aqui para alterar a duracao total do item 27
void pEntrando(uint32_t t, Pose& p) {
  p = P_PARADO;
  bool pelaTopo = (gSaida != 3);               // saiu pelo fundo (3) = volta pelo chao; qualquer outro caso = volta pelo teto
  if (t < ENTRAR_T_ABRE) { p.visivel = false; p.alt = pelaTopo ? 150 : -110; return; }      // escotilha abrindo
  float u = limitar((t - ENTRAR_T_ABRE) / (float)(ENTRAR_T_POUSA - ENTRAR_T_ABRE), 0, 1);
  if (pelaTopo) p.alt = 150.0f * (1 - u * u);                                                 // cai (acelerando)
  else if (u < 0.65f) { float v = u / 0.65f; p.alt = -110.0f + 132.0f * (1 - (1 - v) * (1 - v)); }   // salta do chao
  else { float w = (u - 0.65f) / 0.35f; p.alt = 22.0f * (1 - w * w); }                       // desce ate pousar
  if (t < ENTRAR_T_POUSA) { p.bracoE = -150; p.bracoD = 150; p.rosto = 8; return; }          // no ar, surpreso
  float a = 1 - limitar((t - ENTRAR_T_POUSA) / 350.0f, 0, 1);                                 // amortece o pouso
  p.coxaE = -5 - 25 * a; p.joelhoE = 50 * a; p.coxaD = 5 + 25 * a; p.joelhoD = -50 * a; p.tronco = 6 * a;
  p.rosto = (a > 0.3f) ? 8 : 4;
}
void cenarioTeto(float ab) {                   // teto com escotilha (aberta ou fechada)
  canvas.drawFastHLine(0, TETO_Y, LARGURA, COR_TRACO);
  canvas.drawFastHLine(0, TETO_Y - 1, LARGURA, COR_TRACO);
  if (ab > 0.02f) canvas.fillRect(ESCOTILHA_X0, 0, ESCOTILHA_W, TETO_Y, COR_INTERIOR);
  else { canvas.fillRect(ESCOTILHA_X0, TETO_Y - 5, ESCOTILHA_W, 5, COR_FUNDO); canvas.drawRect(ESCOTILHA_X0, TETO_Y - 6, ESCOTILHA_W, 6, COR_TRACO); }
}
void mascaraTeto(float ab) {                   // esconde o Slim fora do poco do teto
  if (ab <= 0.02f) return;
  canvas.fillRect(1, 1, ESCOTILHA_X0 - 1, TETO_Y - 2, COR_FUNDO);
  canvas.fillRect(ESCOTILHA_X0 + ESCOTILHA_W, 1, LARGURA - ESCOTILHA_X0 - ESCOTILHA_W - 1, TETO_Y - 2, COR_FUNDO);
  canvas.drawFastHLine(0, TETO_Y, LARGURA, COR_TRACO);
  canvas.drawFastHLine(0, TETO_Y - 1, LARGURA, COR_TRACO);
}
void cenarioChaoEscotilha(float ab) {          // buraco no chao (aberto ou fechado)
  if (ab > 0.02f) canvas.fillRect(ESCOTILHA_X0, CHAO_Y, ESCOTILHA_W, ALTURA - CHAO_Y, COR_INTERIOR);
  else canvas.drawRect(ESCOTILHA_X0, CHAO_Y - 1, ESCOTILHA_W, 5, COR_TRACO);
}
void mascaraChao(float ab) {                   // esconde o Slim fora do buraco do chao
  if (ab <= 0.02f) return;
  canvas.fillRect(1, CHAO_Y + 3, ESCOTILHA_X0 - 1, ALTURA - CHAO_Y - 4, COR_FUNDO);
  canvas.fillRect(ESCOTILHA_X0 + ESCOTILHA_W, CHAO_Y + 3, LARGURA - ESCOTILHA_X0 - ESCOTILHA_W - 1, ALTURA - CHAO_Y - 4, COR_FUNDO);
  canvas.drawFastHLine(0, CHAO_Y + 1, ESCOTILHA_X0, COR_TRACO); canvas.drawFastHLine(0, CHAO_Y + 2, ESCOTILHA_X0, COR_TRACO);
  canvas.drawFastHLine(ESCOTILHA_X0 + ESCOTILHA_W, CHAO_Y + 1, LARGURA, COR_TRACO);
  canvas.drawFastHLine(ESCOTILHA_X0 + ESCOTILHA_W, CHAO_Y + 2, LARGURA, COR_TRACO);
}
void cenEntrando(uint32_t t, const Esqueleto& s) {
  float ab = aberturaGenerica(t, 0, ENTRAR_FECHA_INI);
  if (gSaida != 3) cenarioTeto(ab); else cenarioChaoEscotilha(ab);
}
void efEntrando(uint32_t t, const Esqueleto& s) {
  float ab = aberturaGenerica(t, 0, ENTRAR_FECHA_INI);
  if (gSaida != 3) mascaraTeto(ab); else mascaraChao(ab);
}

// ---------------------------------------------------------------------
// [22][23] SISTEMA - PERSIANA DESCENDO / SUBINDO (cubo vazio)
// ---------------------------------------------------------------------
const uint16_t PERSIANA_DUR = 2800;             //Mexa aqui para alterar a velocidade da persiana descendo/subindo
void desenharPersiana(float nivel) {
  int h = ri(limitar(nivel, 0, 1) * ALTURA);
  if (h < 2) return;
  canvas.fillRect(0, 0, LARGURA, h, COR_FUNDO);
  for (int y = 3; y < h - 3; y += 6) {          //Mexa aqui para alterar o espacamento das ripas da persiana
    canvas.drawFastHLine(0, y, LARGURA, COR_INTERIOR);
    canvas.drawFastHLine(0, y + 1, LARGURA, COR_TRACO);
  }
  canvas.fillRect(0, h - 3, LARGURA, 4, COR_TRACO);                   // barra de baixo
  canvas.drawLine(LARGURA - 18, h, LARGURA - 18, h + 8, COR_TRACO);   // cordinha
  canvas.fillCircle(LARGURA - 18, h + 10, 2, COR_TRACO);
}
void pPersianaDesce(uint32_t t, Pose& p) { p = P_PARADO; p.rosto = 4; if (t > PERSIANA_DUR - 600) p.visivel = false; }
void efPersianaDesce(uint32_t t, const Esqueleto& s) { desenharPersiana(suave(t / (float)PERSIANA_DUR)); }
void pPersianaSobe(uint32_t t, Pose& p) { pParado(t, p); p.rosto = (t < 1800) ? 4 : p.rosto; p.visivel = (gSaida < 2); }   // se saiu pelo topo/fundo, o cubo aparece vazio e ele entra depois (item 27)
void efPersianaSobe(uint32_t t, const Esqueleto& s) { desenharPersiana(1.0f - suave(t / (float)PERSIANA_DUR)); }

// ---------------------------------------------------------------------
// [24] PAUSA - OBSERVANDO (parado, respirando e olhando em volta)
// ---------------------------------------------------------------------
const uint16_t PAUSA_PARADO_DUR = 3500;         //Mexa aqui para alterar quanto tempo dura a pausa "observando"
void pPausaParado(uint32_t t, Pose& p) {
  pParado(t, p);
  p.cabeca = sinf(t * DOIS_PI / 3500.0f) * 7.0f;     //Mexa aqui para alterar o quanto ele vira a cabeca olhando em volta
}

// ---------------------------------------------------------------------
// [25] PAUSA - OLHANDO PARA CIMA (acompanha um passarinho no ceu)
// ---------------------------------------------------------------------
const uint16_t PAUSA_OLHAR_DUR = 5200;          //Mexa aqui para alterar quanto tempo dura a pausa "olhando para cima"
void pPausaOlharCima(uint32_t t, Pose& p) {
  p = P_PARADO;
  float a = limitar(t / 700.0f, 0, 1) * limitar((PAUSA_OLHAR_DUR - t) / 700.0f, 0, 1);   // entra e sai suavemente
  float prog = limitar((t - 700.0f) / (PAUSA_OLHAR_DUR - 1400.0f), 0, 1);                // posicao do passarinho (0..1)
  p.rosto  = (a > 0.3f) ? 9 : 0;                 // olhos olhando para cima
  p.cabeca = misturar(-8, 8, prog) * a;          // a cabeca acompanha o passarinho
  p.tronco = -3 * a;
}
void efPausaOlharCima(uint32_t t, const Esqueleto& s) {   // passarinho atravessando o cubo
  if (t < 700 || t > PAUSA_OLHAR_DUR - 700) return;
  float prog = limitar((t - 700.0f) / (PAUSA_OLHAR_DUR - 1400.0f), 0, 1);
  float x = 12 + prog * (LARGURA - 24);          //Mexa aqui para alterar o trajeto do passarinho
  float y = 16 + sinf(t / 260.0f) * 3;           //Mexa aqui para alterar a altura do passarinho
  float asa = sinf(t / 80.0f) * 3;               // bater de asas
  canvas.drawLine(ri(x - 6), ri(y - asa), ri(x), ri(y), COR_TRACO);
  canvas.drawLine(ri(x), ri(y), ri(x + 6), ri(y - asa), COR_TRACO);
}

// ---------------------------------------------------------------------
// [26] PAUSA - PASSEANDO DEVAGAR (andando devagarinho)
// ---------------------------------------------------------------------
const float    PASSEIO_LIMITE_X = 40.0f;        //Mexa aqui para alterar ate onde ele passeia para cada lado (pixels)
const float    PASSEIO_PASSO_PX = 9.0f;         //Mexa aqui para alterar o tamanho do passinho do passeio
const float    PASSEIO_AMPL     = 0.6f;         //Mexa aqui para alterar o balanco das pernas no passeio (1.0 = igual ao andar normal)
const uint16_t PAUSA_PASSEIO_DUR = (uint16_t)(4.0f * PASSEIO_LIMITE_X / VEL_PASSEIO * 1000.0f);
void pPausaPasseio(uint32_t t, Pose& p) {
  p = P_PARADO;
  float R = PASSEIO_LIMITE_X, s = VEL_PASSEIO * t / 1000.0f, dir;
  if (s > 4 * R) s = 4 * R;
  float mundo = caminho(s, R, dir);               // quanto ele "andou" no mundo (vai e volta)
  p.x = mundo * 0.5f;                             // na tela ele anda metade; o resto e o fundo que desliza
  float d = fminf(fminf(fabsf(s - R), fabsf(s - 3 * R)), fminf(s, 4 * R - s));
  cicloAndar(p, s, dir, limitar(d / 6.0f, 0, 1), PASSEIO_PASSO_PX, PASSEIO_AMPL);
  p.cabeca += sinf(t / 900.0f) * 3.0f;           // olhando em volta enquanto passeia
}
void cenPasseio(uint32_t t, const Esqueleto& s) {   // fundo com nuvens deslizando (impressao de caminhada longa)
  float R = PASSEIO_LIMITE_X, st = VEL_PASSEIO * t / 1000.0f, dir;
  if (st > 4 * R) st = 4 * R;
  desenharFundoMovel(caminho(st, R, dir) * 0.5f);
}

// ======================================================================
// 9. TABELA DE ANIMACOES  (a ordem aqui e o numero usado na serial)
// ======================================================================
enum IdAnim {
  A_ACORDAR, A_DORMIR, A_MEDITAR, A_ANDAR, A_ANDAR_BATER, A_PONTA_PES,          // 0-5   Vida diaria
  A_JOINHA, A_ACENAR, A_BRAVO, A_COCAR_CABECA, A_COCAR_TRASEIRO,                // 6-10  Expressao
  A_PEIDAR_E, A_PEIDAR_D,                                                       // 11-12 Humor
  A_CAIR_E, A_CAIR_D, A_CAIR_INV, A_EMPURRAR, A_TONTO,                          // 13-17 Sensor de movimento
  A_PORTA_E, A_PORTA_D, A_PORTA_TOPO, A_PORTA_FUNDO,                            // 18-21 Sistema: sair pela porta
  A_PERSIANA_DESCE, A_PERSIANA_SOBE,                                            // 22-23 Sistema: persiana
  A_PAUSA_PARADO, A_PAUSA_OLHAR_CIMA, A_PAUSA_PASSEAR,                          // 24-26 Pausas entre acoes
  A_ENTRANDO,                                                                   // 27    Sistema: voltando ao cubo (depois de sair pelo topo/fundo)
  A_COMER, A_OBJETO,                                                            // 28-29 Interacao pelo painel (comida e objetos)
  A_TOTAL
};

uint32_t gDurInter = 4000;     // duracao (ms de animacao) da interacao atual - calculada na hora (secao 9C)
void pComer(uint32_t t, Pose& p);
void pObjeto(uint32_t t, Pose& p);
void efInteracao(uint32_t t, const Esqueleto& s);
typedef void (*FuncPose)(uint32_t, Pose&);
typedef void (*FuncDesenho)(uint32_t, const Esqueleto&);
struct Anim {
  const char* cat;        // categoria (aparece na linha de cima da caixa de info)
  const char* nome;       // nome da acao (aparece na caixa de info) - maximo ~20 letras
  uint16_t    dur;        // duracao em ms (tempo de animacao; o motor aplica ESCALA_TEMPO)
  FuncPose    pose;       // calcula a pose do Slim no instante t
  FuncDesenho cenario;    // desenha ANTES do Slim (portas, teto...) - pode ser 0
  FuncDesenho efeitos;    // desenha DEPOIS do Slim (nuvem, estrelas...) - pode ser 0
};

const Anim ANIMS[A_TOTAL] = {                   //Mexa aqui para alterar o NOME mostrado na caixa de info e a duracao (ms) de cada animacao
  { "VIDA DIÁRIA", "Acordar e alongar",    4600,              pAcordar,         0,             0 },
  { "VIDA DIÁRIA", "Bocejar e dormir",     14400,             pDormir,          0,             efDormir },
  { "VIDA DIÁRIA", "Meditar",              8200,              pMeditar,         0,             efMeditar },
  { "VIDA DIÁRIA", "Andar de lado a lado", ANDAR_DUR,         pAndar,           0,             0 },
  { "VIDA DIÁRIA", "Bater a cabeça",       BATER_DUR,         pAndarBater,      0,             efBaterCabeca },
  { "VIDA DIÁRIA", "Ponta dos pés",        4100,              pPontaPes,        0,             0 },
  { "EXPRESSÃO",   "Polegar para cima",    3500,              pJoinha,          0,             efJoinha },
  { "EXPRESSÃO",   "Acenar",               3300,              pAcenar,          0,             0 },
  { "EXPRESSÃO",   "Ficar bravo",          3600,              pBravo,           0,             efBravo },
  { "EXPRESSÃO",   "Coçar a cabeça",       3600,              pCocarCabeca,     0,             efCocarCabeca },
  { "EXPRESSÃO",   "Coçar o traseiro",     3300,              pCocarTraseiro,   0,             0 },
  { "HUMOR",       "Peidar (esquerda)",    3600,              pPeidarE,         0,             efPeidarE },
  { "HUMOR",       "Peidar (direita)",     3600,              pPeidarD,         0,             efPeidarD },
  { "SENSOR",      "Cair para a esquerda", 4400,              pCairE,           0,             efCairE },
  { "SENSOR",      "Cair para a direita",  4400,              pCairD,           0,             efCairD },
  { "SENSOR",      "De cabeça para baixo", 5400,              pCairInv,         0,             efCairInv },
  { "SENSOR",      "Empurrar o cubo",      EMPURRAR_DUR,      pEmpurrar,        cenEmpurrar,             efEmpurrar },
  { "SENSOR",      "Tonto e vomitando",    TONTO_DUR,         pTonto,           0,             efTonto },
  { "SISTEMA",     "Saindo pela esquerda", PORTA_DUR,         pPortaE,          cenPortaE,     efPortaE },
  { "SISTEMA",     "Saindo pela direita",  PORTA_DUR,         pPortaD,          cenPortaD,     efPortaD },
  { "SISTEMA",     "Saindo pelo topo",     VERT_DUR,          pPortaTopo,       cenPortaTopo,  efPortaTopo },
  { "SISTEMA",     "Saindo pelo fundo",    VERT_DUR,          pPortaFundo,      cenPortaFundo, efPortaFundo },
  { "SISTEMA",     "Persiana descendo",    PERSIANA_DUR,      pPersianaDesce,   0,             efPersianaDesce },
  { "SISTEMA",     "Persiana subindo",     PERSIANA_DUR,      pPersianaSobe,    0,             efPersianaSobe },
  { "PAUSA",       "Observando",           PAUSA_PARADO_DUR,  pPausaParado,     0,             0 },
  { "PAUSA",       "Olhando para cima",    PAUSA_OLHAR_DUR,   pPausaOlharCima,  0,             efPausaOlharCima },
  { "PAUSA",       "Passeando devagar",    PAUSA_PASSEIO_DUR, pPausaPasseio,    cenPasseio,    0 },
  { "SISTEMA",     "Entrando no cubo",     ENTRAR_DUR,        pEntrando,        cenEntrando,   efEntrando },
  { "INTERAÇÃO",   "Comendo",              1,                 pComer,           0,             efInteracao },
  { "INTERAÇÃO",   "Recebendo objeto",     1,                 pObjeto,          0,             efInteracao }
};

// duracao REAL de uma animacao (aplica a escala de tempo)
uint32_t durAnim(int8_t id) { return (id == A_COMER || id == A_OBJETO) ? gDurInter : ANIMS[id].dur; }   // as interacoes tem duracao calculada na hora
uint32_t duracaoReal(int8_t id) { return (uint32_t)(durAnim(id) * ESCALA_TEMPO); }

// ======================================================================
// 9B. SOM RETRO  (sintetizado no codigo, sem arquivos - saida pelo MAX98357A)
//
//  Cada SOM e uma lista de "segmentos". Cada segmento e uma nota/ruido:
//     SQ ( freq inicial, freq final, duracao em ms, volume 0-100 )   onda quadrada (som de 8 bits)
//     SQV( ..., vibrato Hz, vibrato profundidade em Hz )              quadrada com vibrato
//     TR / TRV   onda triangular (som mais suave)
//     SWV        onda serra (som mais "rouco")
//     NZ ( freq inicial, freq final, ms, volume )                    ruido (freq alta = chiado, baixa = estrondo)
//     PA ( ms )                                                       pausa
//  A frequencia desliza da inicial para a final durante o segmento (efeito de "pitch slide").
// ======================================================================
enum Onda : uint8_t { ONDA_QUADRADA, ONDA_TRIANGULAR, ONDA_SERRA, ONDA_RUIDO, ONDA_PAUSA };
struct Seg { uint8_t onda; uint16_t f0; uint16_t f1; uint16_t ms; uint8_t vol; uint8_t vibHz; uint8_t vibProf; };
#define SQ(a,b,ms,v)       { ONDA_QUADRADA,   a, b, ms, v, 0, 0 }
#define SQV(a,b,ms,v,h,p)  { ONDA_QUADRADA,   a, b, ms, v, h, p }
#define TR(a,b,ms,v)       { ONDA_TRIANGULAR, a, b, ms, v, 0, 0 }
#define TRV(a,b,ms,v,h,p)  { ONDA_TRIANGULAR, a, b, ms, v, h, p }
#define SWV(a,b,ms,v,h,p)  { ONDA_SERRA,      a, b, ms, v, h, p }
#define NZ(a,b,ms,v)       { ONDA_RUIDO,      a, b, ms, v, 0, 0 }
#define PA(ms)             { ONDA_PAUSA,      0, 0, ms, 0, 0, 0 }

// ---- OS SONS (Mexa aqui para alterar como cada som e ouvido) ----
const Seg S_LIGAR[]      = { SQ(523,523,90,60), SQ(659,659,90,60), SQ(784,784,90,60), SQ(1047,1047,180,60) };      //Mexa aqui: musiquinha ao ligar
const Seg S_PEIDO1[]     = { SQV(140,60,420,90,28,25), NZ(700,300,60,60) };                                        //Mexa aqui: peido 1
const Seg S_PEIDO2[]     = { SQV(220,90,520,85,34,40), SQV(100,45,300,80,26,18) };                                 //Mexa aqui: peido 2
const Seg S_PEIDO3[]     = { SWV(120,70,330,85,22,20), NZ(900,400,130,45), SQV(85,40,260,80,30,15) };              //Mexa aqui: peido 3
const Seg S_VOMITO[]     = { SQV(300,120,350,80,16,60), NZ(500,300,300,70), SQV(150,70,450,75,20,30) };            //Mexa aqui: "blergh"
const Seg S_SPLASH[]     = { NZ(3000,1500,120,70), NZ(1500,700,180,50), NZ(900,400,120,30) };                      //Mexa aqui: splash na poca
const Seg S_TONTO[]      = { SQV(450,450,1100,40,3,180), SQV(500,500,1100,40,3,200), SQV(550,550,1100,40,3,220), SQV(500,350,1100,40,3,180) };   //Mexa aqui: sirene do tonto
const Seg S_ALIVIO[]     = { TRV(500,300,350,60,6,10) };                                                           //Mexa aqui: "aah" de alivio
const Seg S_TUMP[]       = { SQ(160,60,110,90), NZ(400,200,60,50) };                                               //Mexa aqui: tombo no chao
const Seg S_BOING[]      = { TR(300,900,90,60), TRV(900,500,250,60,14,120) };                                      //Mexa aqui: boing
const Seg S_UAI[]        = { SQ(300,700,160,55) };                                                                 //Mexa aqui: susto (sobe)
const Seg S_UIII[]       = { TRV(1200,200,700,55,8,60) };                                                          //Mexa aqui: caindo (desce)
const Seg S_BONK[]       = { SQ(220,110,90,85), NZ(1200,300,40,60) };                                              //Mexa aqui: cabecada
const Seg S_TOC[]        = { SQ(320,180,50,80) };                                                                  //Mexa aqui: batida na porta
const Seg S_RANGIDO[]    = { SWV(180,260,320,60,14,40), SWV(260,150,380,60,12,30) };                               //Mexa aqui: rangido da porta
const Seg S_PORTA_FECHA[]= { NZ(1500,300,70,70), SQ(140,60,120,80) };                                              //Mexa aqui: porta fechando
const Seg S_WHOOSH[]     = { NZ(600,3500,220,45), NZ(3500,800,260,45) };                                           //Mexa aqui: "whoosh"
const Seg S_TIC[]        = { SQ(1800,1800,12,45) };                                                                //Mexa aqui: tic da persiana
const Seg S_DING[]       = { SQ(1568,1568,70,60), SQ(2093,2093,260,60) };                                          //Mexa aqui: "ding!" do joinha
const Seg S_PIUPIU[]     = { TR(1500,2300,70,55), PA(40), TR(1500,2300,70,55) };                                   //Mexa aqui: "piu-piu" do aceno
const Seg S_BOCEJO[]     = { TR(250,450,350,50), TRV(450,200,700,55,5,20) };                                       //Mexa aqui: bocejo
const Seg S_ESTALO[]     = { NZ(3000,3000,10,70), PA(60), NZ(3000,3000,10,70), PA(50), NZ(3000,3000,10,70) };      //Mexa aqui: estalinhos do alongamento
const Seg S_RONCO[]      = { SWV(70,55,500,55,25,20), NZ(300,200,350,35), SWV(60,80,350,50,20,15) };               //Mexa aqui: ronco
const Seg S_GRRR[]       = { SWV(90,70,550,80,40,25), NZ(250,150,120,50) };                                        //Mexa aqui: "grrr" de bravo
const Seg S_PISAO[]      = { SQ(120,60,70,85), NZ(500,200,40,50) };                                                //Mexa aqui: pisao
const Seg S_RASPA[]      = { NZ(4200,2800,90,35) };                                                                //Mexa aqui: coçada
const Seg S_HM[]         = { TR(300,320,120,55), TR(380,300,170,55) };                                             //Mexa aqui: "hm?"
const Seg S_NGH[]        = { SQV(180,140,200,70,30,20) };                                                          //Mexa aqui: grunhido de esforco
const Seg S_OMMM[]       = { TRV(220,220,1600,55,4,4) };                                                           //Mexa aqui: "ommm" da meditacao
const Seg S_UHOH[]       = { TR(500,500,110,55), PA(40), TR(380,380,200,55) };                                     //Mexa aqui: "uh-oh" da ponta dos pes
const Seg S_PIO[]        = { TR(2000,3200,60,50), TR(3200,2200,60,50), PA(50), TR(2400,3400,100,50) };             //Mexa aqui: pio do passarinho
const Seg S_PASSO[]      = { SQ(90,60,20,40), NZ(600,300,15,25) };                                                 //Mexa aqui: passinho
const Seg S_NHAC[]       = { NZ(1500,800,60,60), SQ(200,120,50,60) };                                              //Mexa aqui: mordida (para a comida)
const Seg S_ARROTO[]     = { SWV(110,70,420,75,22,40), NZ(200,100,150,50) };                                       //Mexa aqui: arroto (para a comida)
const Seg S_BIP[]        = { SQ(1200,1200,60,50) };
const Seg S_OI[]         = { TR(300,330,100,60), TRV(330,560,130,60,6,12) };                                    //Mexa aqui: "oi!" do aceno (som de "o" grave subindo para o "i")                                                                //Mexa aqui: bip de aviso (ex.: ao mudar o volume)

enum SomId : uint8_t {   // a ordem aqui e o numero usado no comando "som N" da serial
  SOM_LIGAR, SOM_PEIDO1, SOM_PEIDO2, SOM_PEIDO3, SOM_VOMITO, SOM_SPLASH, SOM_TONTO, SOM_ALIVIO,
  SOM_TUMP, SOM_BOING, SOM_UAI, SOM_UIII, SOM_BONK, SOM_TOC, SOM_RANGIDO, SOM_PORTA_FECHA,
  SOM_WHOOSH, SOM_TIC, SOM_DING, SOM_PIUPIU, SOM_BOCEJO, SOM_ESTALO, SOM_RONCO, SOM_GRRR,
  SOM_PISAO, SOM_RASPA, SOM_HM, SOM_NGH, SOM_OMMM, SOM_UHOH, SOM_PIO, SOM_PASSO,
  SOM_NHAC, SOM_ARROTO, SOM_BIP, SOM_OI,
  SOM_TOTAL
};
const uint8_t SOM_PEIDO_ALEATORIO = 200;   // "pedido" especial: sorteia um dos 3 peidos

struct Som { const char* nome; const Seg* seg; uint8_t n; };
#define SOM(nome, arr) { nome, arr, (uint8_t)(sizeof(arr) / sizeof((arr)[0])) }
const Som SONS[SOM_TOTAL] = {
  SOM("ligar", S_LIGAR), SOM("peido 1", S_PEIDO1), SOM("peido 2", S_PEIDO2), SOM("peido 3", S_PEIDO3),
  SOM("vomito", S_VOMITO), SOM("splash", S_SPLASH), SOM("tonto (sirene)", S_TONTO), SOM("alivio", S_ALIVIO),
  SOM("tump", S_TUMP), SOM("boing", S_BOING), SOM("susto", S_UAI), SOM("caindo", S_UIII),
  SOM("bonk", S_BONK), SOM("toc", S_TOC), SOM("rangido", S_RANGIDO), SOM("porta fechando", S_PORTA_FECHA),
  SOM("whoosh", S_WHOOSH), SOM("tic", S_TIC), SOM("ding", S_DING), SOM("piu-piu", S_PIUPIU),
  SOM("bocejo", S_BOCEJO), SOM("estalinhos", S_ESTALO), SOM("ronco", S_RONCO), SOM("grrr", S_GRRR),
  SOM("pisao", S_PISAO), SOM("coçada", S_RASPA), SOM("hm?", S_HM), SOM("ngh", S_NGH),
  SOM("ommm", S_OMMM), SOM("uh-oh", S_UHOH), SOM("pio", S_PIO), SOM("passo", S_PASSO),
  SOM("mordida", S_NHAC), SOM("arroto", S_ARROTO), SOM("bip", S_BIP), SOM("oi", S_OI)
};

// ---- o sintetizador (gera as amostras de audio, uma voz de cada vez, como num console antigo) ----
class Sintetizador {
 public:
  void iniciar(const Som* s) { som = s; iseg = 0; ativo = true; iniciarSeg(); }
  bool tocando() const { return ativo; }
  // gera n amostras de 16 bits em "saida" (silencio quando nao ha som). ganho = volume geral (0..1)
  void gerar(int16_t* saida, size_t n, float ganho) {
    for (size_t i = 0; i < n; i++) {
      if (!ativo) { saida[i] = 0; continue; }
      const Seg& g = som->seg[iseg];
      float s = 0;
      if (g.onda != ONDA_PAUSA) {
        float prog = (float)pos / (float)total;
        float f = g.f0 + ((float)g.f1 - (float)g.f0) * prog;                         // desliza a frequencia
        if (g.vibHz) {                                                                // vibrato
          f += g.vibProf * sinf(vibFase * 6.2831853f);
          vibFase += (float)g.vibHz / (float)SOM_TAXA; if (vibFase >= 1.0f) vibFase -= 1.0f;
        }
        if (f < 1.0f) f = 1.0f;
        fase += f / (float)SOM_TAXA;
        bool volta = false;
        if (fase >= 1.0f) { fase -= (float)(int)fase; volta = true; }
        switch (g.onda) {
          case ONDA_QUADRADA:    s = fase < 0.5f ? 1.0f : -1.0f; break;
          case ONDA_TRIANGULAR:  s = fase < 0.5f ? (4.0f * fase - 1.0f) : (3.0f - 4.0f * fase); break;
          case ONDA_SERRA:       s = 2.0f * fase - 1.0f; break;
          case ONDA_RUIDO:       if (volta) passoRuido(); s = ruidoSaida; break;
          default: break;
        }
        float env = 1.0f;                                                             // evita "cliques" no inicio e no fim
        if (pos < ataque) env = (float)pos / (float)ataque;
        uint32_t resto = total - pos;
        if (resto < solta) env *= (float)resto / (float)solta;
        s *= env * (g.vol / 100.0f);
      }
      saida[i] = (int16_t)(s * ganho * 16000.0f);                                     // 16000 = metade da escala (sem estourar)
      if (++pos >= total) { iseg++; if (iseg >= som->n) ativo = false; else iniciarSeg(); }
    }
  }
 private:
  const Som* som = 0; uint8_t iseg = 0; bool ativo = false;
  uint32_t pos = 0, total = 1, ataque = 1, solta = 1;
  float fase = 0, vibFase = 0, ruidoSaida = 1.0f; uint16_t lfsr = 0x7FFF;
  void passoRuido() { uint16_t b = (lfsr ^ (lfsr >> 1)) & 1; lfsr = (lfsr >> 1) | (b << 14); ruidoSaida = (lfsr & 1) ? 1.0f : -1.0f; }
  void iniciarSeg() {
    total = (uint32_t)som->seg[iseg].ms * SOM_TAXA / 1000; if (total < 1) total = 1;
    pos = 0; fase = 0; vibFase = 0;
    ataque = SOM_TAXA * 3 / 1000; if (ataque > total / 4) ataque = total / 4 + 1;
    solta  = SOM_TAXA * 8 / 1000; if (solta > total / 3) solta = total / 3 + 1;
  }
};

// ---- ligacao com o amplificador (tarefa separada, nao trava a animacao) ----
Sintetizador  sinte;
QueueHandle_t filaSom = NULL;
volatile float gGanho = 0.12f;      // volume atual (0 a 1), vem de VOLUME_GANHO[volumeNivel]
bool somPronto = false;
Preferences prefsSom;
float somTPrev = -1;                // instante anterior da animacao (para disparar os sons no momento certo)

void tarefaSom(void*) {
  int16_t buf[256];
  for (;;) {
    int pedido;
    bool chegou = false;
    TickType_t espera = sinte.tocando() ? 0 : pdMS_TO_TICKS(10);
    while (xQueueReceive(filaSom, &pedido, espera) == pdTRUE) { chegou = true; espera = 0; }   // o pedido mais novo vence
    if (chegou) sinte.iniciar(&SONS[pedido]);
    if (sinte.tocando()) {
      sinte.gerar(buf, 256, gGanho);
      somI2S.write((uint8_t*)buf, sizeof(buf));
    }
  }
}

void tocarSomId(uint8_t id) {
  if (!SOM_LIGADO || !somPronto || volumeNivel == 0) return;
  if (id == SOM_PEIDO_ALEATORIO) id = SOM_PEIDO1 + random(3);
  if (id >= SOM_TOTAL) return;
  int pedido = id;
  xQueueSend(filaSom, &pedido, 0);
}

// Muda o volume geral de TODOS os sons: 0 = mudo, 1 = baixo, 2 = medio, 3 = alto (a escolha fica salva)
void definirVolume(int nivel) {
  if (nivel < 0) nivel = 0; if (nivel > 3) nivel = 3;
  volumeNivel = (uint8_t)nivel;
  gGanho = VOLUME_GANHO[volumeNivel];
  prefsSom.putUChar("vol", volumeNivel);
  Serial.printf("volume: %d (%s)\n", volumeNivel, VOLUME_NOME[volumeNivel]);
  tocarSomId(SOM_BIP);
}

void iniciarSom() {
  prefsSom.begin("cubeworld", false);
  volumeNivel = prefsSom.getUChar("vol", VOLUME_PADRAO);
  if (volumeNivel > 3) volumeNivel = VOLUME_PADRAO;
  gGanho = VOLUME_GANHO[volumeNivel];

  somI2S.setPins(PINO_AMP_BCLK, PINO_AMP_LRC, PINO_AMP_DIN);
  if (!somI2S.begin(I2S_MODE_STD, SOM_TAXA, I2S_DATA_BIT_WIDTH_16BIT, I2S_SLOT_MODE_MONO)) {
    Serial.println("SOM: erro ao iniciar o I2S");
    return;
  }

  filaSom = xQueueCreate(8, sizeof(int));
  xTaskCreatePinnedToCore(tarefaSom, "somRetro", 4096, NULL, 2, NULL, 0);
  somPronto = true;
  tocarSomId(SOM_LIGAR);
  Serial.printf("SOM: pronto, volume %d (%s)\n", volumeNivel, VOLUME_NOME[volumeNivel]);
}

void listarSons() {
  Serial.println("\n=== SONS ===  digite: som N  (N = numero)");
  for (uint8_t i = 0; i < SOM_TOTAL; i++) Serial.printf("  %2d  %s\n", i, SONS[i].nome);
  Serial.println("   vol 0..3 = volume (0 mudo, 1 baixo, 2 medio, 3 alto) | mudo = silencio");
}

// ---- QUANDO CADA SOM TOCA ----
//  Cada linha: animacao | instante inicial (ms da animacao) | instante final | repete a cada (ms) | som
//  Se "repete a cada" = 0, o som toca UMA vez no instante inicial.
//  Mexa aqui para mudar quando cada som toca (os instantes sao os mesmos usados nas poses de cada animacao).
struct EventoSom { uint8_t anim; uint32_t t0; uint32_t t1; uint32_t periodo; uint8_t som; };
const uint32_t PASSO_ANDAR_MS   = (uint32_t)(PASSO_PX / VEL_ANDAR * 1000.0f);               // um passo do andar normal
const uint32_t PASSO_LENTO_MS    = (uint32_t)(PASSO_LENTO_PX / VEL_LENTO * 1000.0f);          // um passo dos itens 3 e 4 (andar lento)
const uint32_t PASSO_PASSEIO_MS = (uint32_t)(PASSEIO_PASSO_PX / VEL_PASSEIO * 1000.0f);     // um passo do passeio devagar
const EventoSom EVENTOS_SOM[] = {
  // --- vida diaria ---
  { A_ACORDAR,       2000, 0, 0, SOM_BOCEJO },
  { A_ACORDAR,       3300, 0, 0, SOM_ESTALO },
  { A_DORMIR,        1200, 0, 0, SOM_BOCEJO },
  { A_DORMIR,        5200, 12400, 2600, SOM_RONCO },                  // ronco da soneca (no modo sleep o ronco e tratado a parte)
  { A_MEDITAR,       1600, 0, 0, SOM_OMMM },
  { A_ANDAR,          300, ANDAR_DUR - 300, PASSO_LENTO_MS, SOM_PASSO },
  { A_ANDAR_BATER,    300, B_T1 - 300, PASSO_LENTO_MS, SOM_PASSO },
  { A_ANDAR_BATER,   B_T1 + (uint32_t)(BATER_PERIODO / 2), B_T2, (uint32_t)BATER_PERIODO, SOM_BONK },     // cabecadas na parede direita
  { A_ANDAR_BATER,   B_T2 + 300, B_T3 - 300, PASSO_LENTO_MS, SOM_PASSO },
  { A_ANDAR_BATER,   B_T3 + (uint32_t)(BATER_PERIODO / 2), B_T4, (uint32_t)BATER_PERIODO, SOM_BONK },     // cabecadas na parede esquerda
  { A_ANDAR_BATER,   B_T4 + 300, B_T5 - 300, PASSO_LENTO_MS, SOM_PASSO },
  { A_PONTA_PES,     1000, 0, 0, SOM_UHOH },
  { A_PONTA_PES,     2600, 0, 0, SOM_UHOH },
  // --- expressao ---
  { A_JOINHA,         700, 0, 0, SOM_DING },
  { A_ACENAR,         600, 2400, 800, SOM_OI },                       // "oi, oi, oi"
  { A_BRAVO,          500, 0, 0, SOM_GRRR },
  { A_BRAVO,          565, 3000, 1131, SOM_PISAO },
  { A_COCAR_CABECA,   700, 2900, 380, SOM_RASPA },
  { A_COCAR_CABECA,  1000, 0, 0, SOM_HM },
  { A_COCAR_TRASEIRO, 700, 2600, 440, SOM_RASPA },
  // --- humor ---
  { A_PEIDAR_E,       700, 0, 0, SOM_PEIDO_ALEATORIO },
  { A_PEIDAR_E,      2350, 0, 0, SOM_WHOOSH },
  { A_PEIDAR_D,       700, 0, 0, SOM_PEIDO_ALEATORIO },
  { A_PEIDAR_D,      2350, 0, 0, SOM_WHOOSH },
  // --- sensor de movimento ---
  { A_CAIR_E,         350, 0, 0, SOM_UAI },
  { A_CAIR_E,        1000, 0, 0, SOM_TUMP },
  { A_CAIR_E,        1100, 0, 0, SOM_BOING },
  { A_CAIR_D,         350, 0, 0, SOM_UAI },
  { A_CAIR_D,        1000, 0, 0, SOM_TUMP },
  { A_CAIR_D,        1100, 0, 0, SOM_BOING },
  { A_CAIR_INV,       500, 0, 0, SOM_UAI },
  { A_CAIR_INV,       800, 0, 0, SOM_WHOOSH },
  { A_CAIR_INV,      1300, 0, 0, SOM_BONK },                     // bate no teto
  { A_CAIR_INV,      3900, 0, 0, SOM_UAI },
  { A_CAIR_INV,      4100, 0, 0, SOM_UIII },
  { A_CAIR_INV,      4750, 0, 0, SOM_TUMP },
  { A_CAIR_INV,      4850, 0, 0, SOM_BOING },
  { A_EMPURRAR,       300, E_T1 - 200, PASSO_ANDAR_MS, SOM_PASSO },
  { A_EMPURRAR,      E_T1 + 200, E_T2, 1100, SOM_NGH },
  { A_TONTO,          100, 0, 0, SOM_TONTO },
  { A_TONTO,         V_VOMITA_INI, 0, 0, SOM_VOMITO },
  { A_TONTO,         V_VOMITA_INI + 800, 0, 0, SOM_SPLASH },
  { A_TONTO,         V_LEVANTA_FIM - 500, 0, 0, SOM_ALIVIO },
  // --- sistema: portas ---
  { A_PORTA_E,       PORTA_T_ANDAR + 466, PORTA_ABRIR_INI - 100, 467, SOM_TOC },      // 2 batidas da mao na porta
  { A_PORTA_E,       PORTA_ABRIR_INI, 0, 0, SOM_RANGIDO },
  { A_PORTA_E,       PORTA_FECHAR_INI, 0, 0, SOM_PORTA_FECHA },
  { A_PORTA_D,       PORTA_T_ANDAR + 466, PORTA_ABRIR_INI - 100, 467, SOM_TOC },
  { A_PORTA_D,       PORTA_ABRIR_INI, 0, 0, SOM_RANGIDO },
  { A_PORTA_D,       PORTA_FECHAR_INI, 0, 0, SOM_PORTA_FECHA },
  { A_PORTA_TOPO,    233, VERT_ABRIR_INI, 467, SOM_TOC },
  { A_PORTA_TOPO,    VERT_ABRIR_INI, 0, 0, SOM_RANGIDO },
  { A_PORTA_TOPO,    VERT_ABRIR_INI + VERT_T_ESPERA, 0, 0, SOM_WHOOSH },
  { A_PORTA_TOPO,    VERT_FECHAR_INI, 0, 0, SOM_PORTA_FECHA },
  { A_PORTA_FUNDO,   467, VERT_ABRIR_INI, 467, SOM_TOC },
  { A_PORTA_FUNDO,   VERT_ABRIR_INI, 0, 0, SOM_RANGIDO },
  { A_PORTA_FUNDO,   VERT_ABRIR_INI + VERT_T_ESPERA, 0, 0, SOM_UIII },
  { A_PORTA_FUNDO,   VERT_FECHAR_INI, 0, 0, SOM_PORTA_FECHA },
  // --- sistema: persiana ---
  { A_PERSIANA_DESCE, 0, 2300, 110, SOM_TIC },
  { A_PERSIANA_SOBE,  0, 2300, 110, SOM_TIC },
  // --- pausas ---
  { A_PAUSA_PARADO,  1750, 0, 0, SOM_HM },
  { A_PAUSA_OLHAR_CIMA, 1000, 0, 0, SOM_PIO },
  { A_PAUSA_OLHAR_CIMA, 2500, 0, 0, SOM_PIO },
  { A_PAUSA_OLHAR_CIMA, 3900, 0, 0, SOM_PIO },
  { A_PAUSA_PASSEAR,  500, PAUSA_PASSEIO_DUR - 500, PASSO_PASSEIO_MS, SOM_PASSO },
  // --- sistema: entrando no cubo (item 27) ---
  { A_ENTRANDO,         0, 0, 0, SOM_RANGIDO },
  { A_ENTRANDO,       400, 0, 0, SOM_WHOOSH },
  { A_ENTRANDO, ENTRAR_T_POUSA, 0, 0, SOM_TUMP },
  { A_ENTRANDO, ENTRAR_T_POUSA + 100, 0, 0, SOM_BOING },
  { A_ENTRANDO, ENTRAR_FECHA_INI, 0, 0, SOM_PORTA_FECHA }
};

void mostrarInfo(const char* cat, const char* txt, uint32_t ms);   // (definida na secao 10)

// ======================================================================
// 9C. INTERACAO PELO PAINEL: DAR COMIDA E JOGAR OBJETOS  (FASE 3)
//
//  Pelo painel (aba "Interagir") voce solta uma comida ou joga um objeto dentro do cubo:
//   - COMIDA (itens 0 a 7): cai, o Slim anda ate ela, pega, come em 3 mordidas e reage (cada comida reage de um jeito).
//     Depois de BARRIGA_MAX comidas seguidas ele fica cheio: recusa, arrota e cochila.
//   - OBJETO (itens 8 a 12): voa pelo cubo (fisica simples) e o Slim PEGA, DESVIA ou LEVA o objeto.
//  Animacoes: 28 "Comendo" e 29 "Recebendo objeto" (tempos calculados na hora; veja gDurInter).
// ======================================================================
enum ItemTipo : uint8_t { IT_ROSQUINHA, IT_PIZZA, IT_BANANA, IT_SORVETE, IT_PIMENTA, IT_CAFE, IT_BROCOLIS, IT_BOLO,
                          IT_BOLA, IT_TORTA, IT_FLOR, IT_AVIAO, IT_BALAO, IT_TOTAL };
const char* const ITEM_NOME[IT_TOTAL] = { "rosquinha", "pizza", "banana", "sorvete", "pimenta", "cafe", "brocolis", "bolo", "bola", "torta", "flor", "aviao", "balao" };
const char* const ITEM_MSG[IT_TOTAL]  = {                          //Mexa aqui para alterar a mensagem que aparece na caixa de info para cada item
  "Ganhou uma rosquinha!", "Ganhou uma pizza!", "Ganhou uma banana!", "Ganhou um sorvete!", "Ganhou uma pimenta!",
  "Ganhou um café!", "Ganhou brócolis!", "Ganhou um bolo!", "Jogaram uma bola!", "Jogaram uma torta!",
  "Jogaram uma flor!", "Jogaram um avião!", "Jogaram um balão!" };
bool itemEhComida(uint8_t t) { return t < IT_BOLA; }

const int     ITEM_RAIO     = 13;        //Mexa aqui para alterar o TAMANHO dos itens (raio em pixels; 13 = 26 px de largura)
const uint8_t BARRIGA_MAX   = 3;         //Mexa aqui: quantas comidas seguidas ate o Slim ficar cheio
const uint32_t BARRIGA_DECAI_MS = 120000; //Mexa aqui: de quanto em quanto tempo a barriga "esvazia" uma comida (120000 = 2 min)
const int     ZONA_SLIM_LARG = 20;       // largura (para cada lado do centro) da area onde o objeto "acerta" o Slim

// Fisica de cada item (gravidade em px/s2, quique no chao 0..1, arrasto do ar)
const float FIS_G[IT_TOTAL]   = { 450,450,450,450,450,450,450,450,  450, 400, 200,  70, 130 };   //Mexa aqui para alterar o peso/queda de cada item
const float FIS_REB[IT_TOTAL] = { 0.25f,0.2f,0.2f,0.2f,0.2f,0.2f,0.2f,0.2f,  0.7f, 0.0f, 0.15f, 0.1f, 0.0f };   // quique no chao
const float FIS_ARR[IT_TOTAL] = { 0,0,0,0,0,0,0,0,  0, 0, 0.3f, 0.8f, 0.2f };                    // resistencia do ar

enum Reacao : uint8_t { REA_DESVIA, REA_PEGA, REA_LEVA, REA_ERRA, REA_RECUSA };
const uint8_t PROB_OBJ[5][3] = {                  //Mexa aqui para alterar as chances (%) de PEGAR / DESVIAR / LEVAR de cada objeto (a soma e 100)
  { 40, 20, 40 },   // bola
  {  0, 35, 65 },   // torta
  { 55,  0, 45 },   // flor
  { 40, 20, 40 },   // aviao de papel
  { 20, 30, 50 } }; // balao de agua

const uint16_t TRAJ_MAX = 220;                    // amostras da trajetoria (uma a cada ~33 ms reais)
int16_t trajX[TRAJ_MAX], trajY[TRAJ_MAX]; uint16_t trajN = 0;

struct Inter {
  bool ativo = false; uint8_t tipo = 0; uint8_t reacao = REA_ERRA; int8_t dir = 1;
  float x0 = 0, y0 = 0, vx0 = 0, vy0 = 0;
  float tzReal = -1, zx = 0, zy = 0; uint8_t evento = 0;   // evento: 0 nenhum, 1 mao, 2 cabeca, 3 chao (estouro/splat)
  uint32_t tzA = 0;                                // instante do encontro (ms de animacao)
  float tChao = -1, chX = 0, chY = 0; uint32_t tChaoA = 0;   // estouro/splat no chao (balao e torta): instante real, posicao e instante de animacao
  bool agacha = false;
  uint32_t tPouso = 0, aIni = 0, aFim = 0, pFim = 0, lFim = 0, m1 = 0, m2 = 0, m3 = 0, rIni = 0, fim = 0;   // cronograma da comida
  float xS = 0, xItem = 64;
  uint16_t durReacao = 1500;
};
Inter gI;
uint8_t gBarriga = 0; uint32_t gBarrigaUlt = 0; bool gCochilar = false;

struct AgSom { uint32_t t; uint8_t som; bool feito; };    // sons agendados da interacao atual
AgSom gAg[40]; uint8_t gAgN = 0;
void agendar(uint32_t tAnim, uint8_t som) { if (gAgN < 40) { AgSom a = { tAnim, som, false }; gAg[gAgN++] = a; } }

// ---- fisica: simula a trajetoria do item (guarda as posicoes em trajX/trajY) ----
void simularItem(uint8_t tipo, float x0, float y0, float vx0, float vy0, uint8_t reacao, bool comida) {
  const float dt = 1.0f / 60.0f / ESCALA_TEMPO, R = (float)ITEM_RAIO;     // a fisica tambem fica mais lenta (mesma escala de tempo das acoes)
  const float msPasso = 1000.0f / 60.0f;                                    // tempo REAL de cada passo da simulacao
  x0 = limitar(x0, R, LARGURA - R);
  float x = x0, y = y0, vx = vx0, vy = vy0, g = FIS_G[tipo], reb = FIS_REB[tipo], arr = FIS_ARR[tipo];
  trajN = 0; gI.tzReal = -1; gI.evento = 0; gI.tChao = -1;
  bool preso = false, fim = false; int parado = 0, extra = 0;
  for (int step = 0; step < (int)TRAJ_MAX * 2 && !fim; step++) {
    if (!preso) {
      vy += g * dt; vx -= vx * arr * dt; x += vx * dt; y += vy * dt;
      if (x < R) { x = R; if (vx < 0) vx = -vx * 0.5f; }
      if (x > LARGURA - R) { x = LARGURA - R; if (vx > 0) vx = -vx * 0.5f; }
      float yc = CHAO_Y - R;
      if (y > yc) {
        y = yc;
        if (!comida && (tipo == IT_BALAO || tipo == IT_TORTA)) { gI.tChao = step * msPasso; gI.chX = x; gI.chY = y; preso = true; }
        else if (fabsf(vy) > 60) { vy = -vy * reb; vx *= 0.85f; }
        else { vy = 0; vx *= 0.9f; }
      }
      if (!comida && gI.tzReal < 0 && fabsf(x - LARGURA / 2) < ZONA_SLIM_LARG && y > 30 && y < CHAO_Y) {   // entrou na area do Slim
        gI.tzReal = step * msPasso; gI.zx = x; gI.zy = y;
        if (reacao == REA_PEGA) { gI.evento = 1; preso = true; }
        else if (reacao == REA_LEVA) {
          gI.evento = 2;
          if (tipo == IT_TORTA || tipo == IT_FLOR || tipo == IT_BALAO) preso = true;
          else if (tipo == IT_BOLA) { vx = (x < LARGURA / 2) ? -90.0f : 90.0f; vy = -200.0f; }
          else { vx = (vx > 0) ? -40.0f : 40.0f; vy = 0; }
        }
      }
    }
    if ((step & 1) == 0 && trajN < TRAJ_MAX) { trajX[trajN] = (int16_t)x; trajY[trajN] = (int16_t)y; trajN++; }
    if (preso) { if (++extra > 2) fim = true; }
    else if (y >= CHAO_Y - R - 0.5f && fabsf(vx) < 6 && fabsf(vy) < 6) { if (++parado > 40) fim = true; } else parado = 0;
  }
  if (trajN == 0) { trajX[0] = (int16_t)x; trajY[0] = (int16_t)y; trajN = 1; }
}
// posicao do item no instante t (ms de animacao) ao longo da trajetoria
void posTraj(uint32_t tA, float& x, float& y) {
  float i = (float)tA * ESCALA_TEMPO / 33.0f;
  uint16_t a = (uint16_t)i; if (a >= trajN - 1) { x = trajX[trajN - 1]; y = trajY[trajN - 1]; return; }
  float f = i - a; x = trajX[a] + (trajX[a + 1] - trajX[a]) * f; y = trajY[a] + (trajY[a + 1] - trajY[a]) * f;
}

// ---- desenho dos itens (feitos com formas simples, cada um com o seu jeito) ----
void itemCirculo(int cx, int cy, int r, uint16_t fill) {
  canvas.fillCircle(cx, cy, r, fill); canvas.drawCircle(cx, cy, r, COR_TRACO); canvas.drawCircle(cx, cy, r - 1, COR_TRACO);
}
void itemTriangulo(int x0, int y0, int x1, int y1, int x2, int y2, uint16_t fill) {
  canvas.fillTriangle(x0, y0, x1, y1, x2, y2, fill);
  canvas.drawLine(x0, y0, x1, y1, COR_TRACO); canvas.drawLine(x1, y1, x2, y2, COR_TRACO); canvas.drawLine(x2, y2, x0, y0, COR_TRACO);
}
void desenharItem(uint8_t tipo, int cx, int cy, int r, uint8_t mord, bool chama, float ang, int dirF) {
  float a;
  switch (tipo) {
    case IT_ROSQUINHA:                                            // massa + glace + granulado + buraco
      itemCirculo(cx, cy, r, COR_INTERIOR); canvas.fillCircle(cx, cy, r - 3, COR_FUNDO); canvas.drawCircle(cx, cy, r - 3, COR_TRACO);
      for (int k = 0; k < 7; k++) { a = k * 0.9f + 0.4f; canvas.fillRect(cx + ri(cosf(a) * r * 0.62f), cy + ri(sinf(a) * r * 0.62f), 2, 2, COR_TRACO); }
      canvas.fillCircle(cx, cy, r / 3, COR_FUNDO); canvas.drawCircle(cx, cy, r / 3, COR_TRACO); canvas.drawCircle(cx, cy, r / 3 + 1, COR_TRACO);
      break;
    case IT_PIZZA:                                                // fatia com borda e calabresa
      itemTriangulo(cx - r, cy - r + 3, cx + r, cy - r + 3, cx, cy + r, COR_INTERIOR);
      canvas.fillRect(cx - r, cy - r, 2 * r + 1, 4, COR_TRACO);
      canvas.fillCircle(cx - r / 3, cy - r / 4, 2, COR_TRACO); canvas.fillCircle(cx + r / 3, cy - r / 4, 2, COR_TRACO); canvas.fillCircle(cx, cy + r / 3, 2, COR_TRACO);
      break;
    case IT_BANANA:                                               // meia-lua grossa
      for (int k = 0; k < 8; k++) {
        float a0 = 3.4f + k * 0.28f, a1 = 3.4f + (k + 1) * 0.28f;
        int x0 = cx + ri(cosf(a0) * r * 1.2f), y0 = cy - r / 3 + ri(sinf(a0) * r * 1.2f), x1 = cx + ri(cosf(a1) * r * 1.2f), y1 = cy - r / 3 + ri(sinf(a1) * r * 1.2f);
        for (int d = -2; d <= 2; d++) canvas.drawLine(x0, y0 + d, x1, y1 + d, (d == -2 || d == 2) ? COR_TRACO : COR_INTERIOR);
      }
      canvas.fillRect(cx - ri(r * 1.15f), cy - r / 3 - 3, 3, 4, COR_TRACO);
      break;
    case IT_SORVETE:                                              // casquinha com textura + bola
      itemTriangulo(cx - ri(r * 0.55f), cy - 2, cx + ri(r * 0.55f), cy - 2, cx, cy + ri(r * 1.1f), COR_INTERIOR);
      canvas.drawLine(cx - r / 3, cy + 1, cx + r / 8, cy + ri(r * 0.6f), COR_TRACO); canvas.drawLine(cx + r / 3, cy + 1, cx - r / 8, cy + ri(r * 0.6f), COR_TRACO);
      itemCirculo(cx, cy - ri(r * 0.4f), ri(r * 0.62f), COR_FUNDO); canvas.fillCircle(cx + 3, cy - r / 2, 1, COR_TRACO);
      canvas.fillCircle(cx - ri(r * 0.5f), cy + 1, 2, COR_FUNDO); canvas.drawCircle(cx - ri(r * 0.5f), cy + 1, 2, COR_TRACO);   // pingo derretendo
      break;
    case IT_PIMENTA:                                              // pimenta curva com cabinho
      for (int k = 0; k < 7; k++) {
        float f0 = k / 7.0f, f1 = (k + 1) / 7.0f;
        int x0 = cx - r + ri(2 * r * f0), y0 = cy + r / 2 - ri(sinf(f0 * 2.2f) * r * 0.9f), x1 = cx - r + ri(2 * r * f1), y1 = cy + r / 2 - ri(sinf(f1 * 2.2f) * r * 0.9f);
        int w = 3 - k / 3; for (int d = -w; d <= w; d++) canvas.drawLine(x0, y0 + d, x1, y1 + d, (abs(d) == w) ? COR_TRACO : COR_INTERIOR);
      }
      canvas.fillRect(cx + r - 3, cy - r / 2 - 1, 3, 5, COR_TRACO);
      break;
    case IT_CAFE: {                                               // xicara com vapor
      canvas.fillRect(cx - ri(r * 0.7f), cy - r / 4, ri(r * 1.4f), ri(r * 1.0f), COR_INTERIOR);
      canvas.drawRect(cx - ri(r * 0.7f), cy - r / 4, ri(r * 1.4f), ri(r * 1.0f), COR_TRACO); canvas.drawRect(cx - ri(r * 0.7f) + 1, cy - r / 4 + 1, ri(r * 1.4f) - 2, ri(r * 1.0f) - 2, COR_TRACO);
      canvas.drawCircle(cx + ri(r * 0.95f), cy + r / 6, ri(r * 0.4f), COR_TRACO); canvas.drawCircle(cx + ri(r * 0.95f), cy + r / 6, ri(r * 0.4f) - 1, COR_TRACO);
      canvas.fillRect(cx - ri(r * 0.6f), cy - r / 4 + 2, ri(r * 1.2f), 3, COR_TRACO); canvas.drawFastHLine(cx - r, cy + ri(r * 0.8f), 2 * r, COR_TRACO);
      for (int k = 0; k < 3; k++) { float w = sinf(millis() / 200.0f + k) * 2; canvas.drawLine(cx - 5 + k * 5 + ri(w), cy - r / 4 - 2, cx - 5 + k * 5 - ri(w), cy - r / 4 - 7, COR_TRACO); }
      break; }
    case IT_BROCOLIS:                                             // 3 bolinhas + caule
      canvas.fillRect(cx - r / 4, cy + r / 5, r / 2, ri(r * 0.8f), COR_INTERIOR); canvas.drawRect(cx - r / 4, cy + r / 5, r / 2, ri(r * 0.8f), COR_TRACO);
      itemCirculo(cx - r / 2, cy - r / 6, r / 2 + 2, COR_INTERIOR); itemCirculo(cx + r / 2, cy - r / 6, r / 2 + 2, COR_INTERIOR); itemCirculo(cx, cy - r / 2, r / 2 + 3, COR_INTERIOR);
      break;
    case IT_BOLO:                                                 // bolo de 2 andares com vela
      canvas.fillRect(cx - r, cy + r / 4, 2 * r, ri(r * 0.7f), COR_INTERIOR); canvas.drawRect(cx - r, cy + r / 4, 2 * r, ri(r * 0.7f), COR_TRACO);
      canvas.fillRect(cx - ri(r * 0.65f), cy - r / 4, ri(r * 1.3f), r / 2 + 1, COR_FUNDO); canvas.drawRect(cx - ri(r * 0.65f), cy - r / 4, ri(r * 1.3f), r / 2 + 1, COR_TRACO);
      canvas.fillRect(cx, cy - r / 4 - 7, 2, 7, COR_TRACO);
      if (chama) { canvas.fillCircle(cx, cy - r / 4 - 10, 2, COR_TRACO); canvas.fillTriangle(cx, cy - r / 4 - 15, cx - 2, cy - r / 4 - 10, cx + 2, cy - r / 4 - 10, COR_TRACO); }
      break;
    case IT_BOLA: {                                               // bola (basquete) girando: cruz + 2 arcos
      itemCirculo(cx, cy, r, COR_INTERIOR);
      float ca = cosf(ang), sa = sinf(ang);
      canvas.drawLine(cx - ri(ca * (r - 1)), cy - ri(sa * (r - 1)), cx + ri(ca * (r - 1)), cy + ri(sa * (r - 1)), COR_TRACO);
      canvas.drawLine(cx + ri(sa * (r - 1)), cy - ri(ca * (r - 1)), cx - ri(sa * (r - 1)), cy + ri(ca * (r - 1)), COR_TRACO);
      for (int lado = -1; lado <= 1; lado += 2)                                                  // costuras curvas
        for (float q = 0; q < 6.283f; q += 0.07f) {
          float ux = lado * r * 1.05f + cosf(q) * r * 0.95f, uy = sinf(q) * r * 0.95f;           // circulo deslocado, depois girado
          int px = cx + ri(ux * ca - uy * sa), py = cy + ri(ux * sa + uy * ca);
          if ((px - cx) * (px - cx) + (py - cy) * (py - cy) < (r - 2) * (r - 2)) canvas.drawPixel(px, py, COR_TRACO);
        }
      break; }
    case IT_TORTA:                                                // torta de creme com cereja
      canvas.fillRect(cx - r, cy + r / 3, 2 * r, r / 2, COR_INTERIOR); canvas.drawRect(cx - r, cy + r / 3, 2 * r, r / 2, COR_TRACO);
      itemCirculo(cx - r / 3, cy, r / 2 + 1, COR_FUNDO); itemCirculo(cx + r / 3, cy - 2, r / 2 + 1, COR_FUNDO); itemCirculo(cx, cy - r / 2, r / 2, COR_FUNDO);
      canvas.fillCircle(cx, cy - r + 2, 2, COR_TRACO);
      break;
    case IT_FLOR:                                                 // flor com 5 petalas
      canvas.drawLine(cx, cy, cx, cy + r, COR_TRACO); canvas.drawLine(cx + 1, cy, cx + 1, cy + r, COR_TRACO); canvas.drawLine(cx, cy + r * 2 / 3, cx + 6, cy + r / 3, COR_TRACO);
      for (int k = 0; k < 5; k++) { a = ang + k * 1.2566f; itemCirculo(cx + ri(cosf(a) * r * 0.55f), cy - 2 + ri(sinf(a) * r * 0.55f), ri(r * 0.35f) + 1, COR_FUNDO); }
      canvas.fillCircle(cx, cy - 2, 3, COR_TRACO);
      break;
    case IT_AVIAO:                                                // aviao de papel (aponta para onde voa)
      itemTriangulo(cx + dirF * r, cy, cx - dirF * r, cy - ri(r * 0.85f), cx - dirF * r / 3, cy + ri(r * 0.45f), COR_FUNDO);
      itemTriangulo(cx + dirF * r, cy, cx - dirF * r, cy - ri(r * 0.85f), cx - dirF * r / 2, cy - r / 8, COR_INTERIOR);
      break;
    case IT_BALAO:                                                // balao de agua
      itemCirculo(cx, cy, ri(r * 0.85f), COR_INTERIOR); canvas.fillCircle(cx - 3, cy - 3, 2, COR_FUNDO);
      itemTriangulo(cx - 3, cy + ri(r * 0.85f) + 3, cx + 3, cy + ri(r * 0.85f) + 3, cx, cy + ri(r * 0.85f) - 1, COR_TRACO);
      break;
  }
  if (mord >= 1) canvas.fillCircle(cx + ri(r * 0.8f), cy - r / 2, ri(r * 0.6f), COR_FUNDO);          // mordidas (apagam pedacos do item)
  if (mord >= 2) { canvas.fillCircle(cx + ri(r * 0.9f), cy + r / 3, ri(r * 0.65f), COR_FUNDO); canvas.fillCircle(cx - r / 4, cy + ri(r * 0.9f), ri(r * 0.6f), COR_FUNDO); }
}

// ---- preparacao: calcula tudo de uma interacao no momento em que ela comeca ----
uint16_t reacaoComidaMs(uint8_t t) {                                     //Mexa aqui para alterar quanto tempo dura a reacao de cada comida (ms)
  static const uint16_t d[8] = { 2200, 2200, 2600, 2200, 3200, 3000, 2200, 2600 };
  return d[t];
}
uint16_t reacaoObjetoMs(uint8_t t, uint8_t r) {                          //Mexa aqui para alterar quanto tempo dura a reacao a cada objeto (ms)
  if (r == REA_DESVIA || r == REA_ERRA) return 1100;
  if (r == REA_PEGA) return (t == IT_BALAO) ? 2000 : 1700;
  return (t == IT_TORTA) ? 2400 : (t == IT_BALAO ? 2000 : 1800);
}

void prepararComida(uint8_t tipo, float x0, float y0, float vx0, float vy0) {
  gI.ativo = true; gI.tipo = tipo; gI.x0 = x0; gI.y0 = y0; gI.vx0 = vx0; gI.vy0 = vy0; gAgN = 0;
  if (fabsf(x0 - LARGURA / 2) < 24) x0 = LARGURA / 2 + ((x0 >= LARGURA / 2) ? 28 : -28);     // nao cai em cima do Slim
  simularItem(tipo, x0, y0, vx0, vy0, REA_ERRA, true);
  gI.xItem = trajX[trajN - 1];
  gI.tPouso = (uint32_t)((trajN * 33.0f) / ESCALA_TEMPO) ; if (gI.tPouso < 500) gI.tPouso = 500;
  float off = gI.xItem - LARGURA / 2;
  gI.dir = (off >= 0) ? 1 : -1;
  gI.xS = off - gI.dir * 18.0f;                                                              // onde o Slim para (perto do item)
  bool cheio = (gBarriga >= BARRIGA_MAX);
  gI.reacao = cheio ? REA_RECUSA : REA_PEGA;
  gI.aIni = gI.tPouso + 350;
  gI.aFim = gI.aIni + (uint32_t)(fabsf(gI.xS) / VEL_ANDAR * 1000.0f) + 80;
  if (cheio) {                                                                               // recusa: balanca a cabeca, empurra, arrota e cochila
    gI.pFim = gI.aFim + 1300; gI.lFim = gI.pFim + 800; gI.rIni = gI.lFim; gI.fim = gI.lFim + 1600;
    agendar(gI.tPouso, SOM_TOC); agendar(gI.aFim + 200, SOM_HM); agendar(gI.pFim + 100, SOM_WHOOSH); agendar(gI.lFim + 250, SOM_ARROTO); agendar(gI.lFim + 1000, SOM_BOCEJO);
    mostrarInfo("BARRIGA CHEIA", "Estou cheio!", 6000);
  } else {
    gI.pFim = gI.aFim + 700; gI.lFim = gI.pFim + 500;
    gI.m1 = gI.lFim + 450; gI.m2 = gI.m1 + 650; gI.m3 = gI.m2 + 650;
    gI.rIni = gI.m3 + 450; gI.durReacao = reacaoComidaMs(tipo); gI.fim = gI.rIni + gI.durReacao + 800;
    agendar(gI.tPouso, SOM_TOC);
    agendar(gI.m1, SOM_NHAC); agendar(gI.m2, SOM_NHAC); agendar(gI.m3, SOM_NHAC);
    switch (tipo) {                                                                           // sons da reacao de cada comida
      case IT_BANANA:   agendar(gI.rIni + 500, SOM_UAI); agendar(gI.rIni + 950, SOM_TUMP); agendar(gI.rIni + 1050, SOM_BOING); break;
      case IT_SORVETE:  agendar(gI.rIni + 100, SOM_UAI); agendar(gI.rIni + 800, SOM_UHOH); break;
      case IT_PIMENTA:  agendar(gI.rIni + 100, SOM_WHOOSH); agendar(gI.rIni + 700, SOM_WHOOSH); agendar(gI.rIni + 1300, SOM_WHOOSH); agendar(gI.rIni + 2400, SOM_ALIVIO); break;
      case IT_CAFE:     for (int k = 0; k < 8; k++) agendar(gI.rIni + 150 + k * 280, SOM_TIC); break;
      case IT_BROCOLIS: agendar(gI.rIni + 150, SOM_VOMITO); break;
      default:          agendar(gI.rIni + 300, SOM_DING); agendar(gI.rIni + 1300, SOM_ARROTO); break;
    }
    mostrarInfo("COMIDA", ITEM_MSG[tipo], 6000);
  }
  gDurInter = gI.fim;
}

void prepararObjeto(uint8_t tipo, float x0, float y0, float vx0, float vy0) {
  gI.ativo = true; gI.tipo = tipo; gI.x0 = x0; gI.y0 = y0; gI.vx0 = vx0; gI.vy0 = vy0; gAgN = 0;
  simularItem(tipo, x0, y0, vx0, vy0, REA_DESVIA, false);                                      // 1a simulacao: ve se o objeto passa pelo Slim
  uint8_t rea = REA_ERRA;
  if (gI.tzReal >= 0) {                                                                         // passa pelo Slim: ele escolhe o que fazer
    const uint8_t* p = PROB_OBJ[tipo - IT_BOLA]; int sorte = random(100);
    rea = (sorte < p[0]) ? REA_PEGA : (sorte < p[0] + p[1] ? REA_DESVIA : REA_LEVA);
    if (rea != REA_DESVIA) simularItem(tipo, x0, y0, vx0, vy0, rea, false);                    // 2a simulacao com o resultado escolhido
  }
  gI.reacao = rea;
  if (rea == REA_DESVIA || rea == REA_ERRA) gI.evento = (gI.tChao >= 0) ? 3 : 0;               // balao/torta que cai no chao: estouro/splat
  gI.tChaoA = (gI.tChao >= 0) ? (uint32_t)(gI.tChao / ESCALA_TEMPO) : 0;
  gI.dir = (fabsf(vx0) > 25) ? (vx0 < 0 ? 1 : -1) : (x0 >= LARGURA / 2 ? 1 : -1);             // olha para o lado de onde o objeto vem
  gI.agacha = gI.zy > 62;
  gI.tzA = (gI.tzReal >= 0) ? (uint32_t)(gI.tzReal / ESCALA_TEMPO) : ((gI.tChao >= 0) ? gI.tChaoA : (uint32_t)(trajN * 33.0f * 0.6f / ESCALA_TEMPO));
  uint32_t fimTraj = (uint32_t)(trajN * 33.0f / ESCALA_TEMPO);
  gI.durReacao = reacaoObjetoMs(tipo, rea);
  uint32_t fim = gI.tzA + gI.durReacao;
  if (gI.evento == 3 && fim < gI.tChaoA + 1800) fim = gI.tChaoA + 1800;
  if (gI.evento == 0 && fim < fimTraj) fim = fimTraj;
  if (fim > 9000) fim = 9000;
  gI.fim = fim + 500; gDurInter = gI.fim;
  agendar(0, SOM_WHOOSH);
  if (gI.tzReal >= 0) {                                                                          // sons do encontro
    uint32_t t0 = gI.tzA;
    switch (tipo) {
      case IT_BOLA:   agendar(t0, rea == REA_PEGA ? SOM_TOC : (rea == REA_LEVA ? SOM_BONK : SOM_WHOOSH)); if (rea == REA_LEVA) agendar(t0 + 500, SOM_GRRR); else if (rea == REA_PEGA) agendar(t0 + 500, SOM_DING); break;
      case IT_TORTA:  agendar(t0, rea == REA_LEVA ? SOM_SPLASH : SOM_WHOOSH); if (rea == REA_LEVA) { agendar(t0 + 700, SOM_NHAC); agendar(t0 + 1400, SOM_NHAC); } break;
      case IT_FLOR:   agendar(t0, SOM_TOC); agendar(t0 + 600, SOM_HM); agendar(t0 + 1000, SOM_DING); break;
      case IT_AVIAO:  agendar(t0, rea == REA_LEVA ? SOM_TOC : SOM_WHOOSH); if (rea != REA_DESVIA) agendar(t0 + 500, SOM_DING); break;
      case IT_BALAO:  agendar(t0, rea == REA_DESVIA ? SOM_WHOOSH : SOM_SPLASH); if (rea != REA_DESVIA) { agendar(t0 + 500, SOM_UAI); agendar(t0 + 1100, SOM_UHOH); } break;
    }
    if (rea == REA_DESVIA) agendar(t0 + 300, SOM_BOING);
  }
  if (gI.tChao >= 0 && gI.evento == 3) agendar(gI.tChaoA, SOM_SPLASH);
  mostrarInfo("BRINCADEIRA", ITEM_MSG[tipo], 6000);
}

// ---- Slim: poses das duas interacoes (calculadas "virado para a direita"; se o item esta na esquerda a pose e espelhada) ----
void reacaoComida(uint8_t tipo, uint32_t tr, Pose& p) {                   // tr = ms desde o inicio da reacao
  float xs = fabsf(gI.xS);
  p.x = xs;
  switch (tipo) {
    case IT_BANANA:                                                       // escorrega na propria casca
      if (tr < 500) { p.x = xs + tr * 0.006f; cicloAndar(p, tr * 0.02f, 1, 0.8f); p.x = xs + tr * 0.006f; p.rosto = 4; }
      else if (tr < 950) { float u = suave((tr - 500) / 450.0f); p.x = xs + 3 + 3 * u; p.giro = -90 * u; p.alt = 14 * sinf(3.14159f * u); p.bracoE = -150; p.bracoD = 150; p.rosto = 8; }
      else if (tr < 1700) { p.x = xs + 6; p.giro = -90; p.bracoE = -5; p.cotoveloE = 10; p.bracoD = -20; p.coxaE = 5; p.coxaD = 5; p.rosto = 5; }
      else if (tr < 2400) { float u = suave((tr - 1700) / 700.0f); p.x = xs + 6; p.giro = -90 * (1 - u); p.rosto = 5; }
      else { p.x = xs + 6; p.rosto = 4; }
      break;
    case IT_SORVETE:                                                      // "dor de cabeca" de gelo
      p.rosto = 6; p.bracoD = 140; p.cotoveloD = 75; p.bracoE = -140; p.cotoveloE = -75; p.cabeca = sinf(tr / 60.0f) * 6; break;
    case IT_PIMENTA:                                                      // pimenta: sai fogo da boca e ele corre
      if (tr < 2400) { p.x = xs + sinf(tr / 130.0f) * 24; p.coxaE = -4 + sinf(tr / 90.0f) * 35; p.coxaD = 4 - sinf(tr / 90.0f) * 35; p.bracoE = -140 + sinf(tr / 70.0f) * 20; p.bracoD = 140 - sinf(tr / 70.0f) * 20; p.rosto = 3; p.tronco = 5; }
      else { p.rosto = 2; p.tronco = 10 * sinf((tr - 2400) / 120.0f); p.bracoE = -20; p.bracoD = 20; }
      break;
    case IT_CAFE:                                                         // cafe: fica acelerado
      p.x = xs + sinf(tr / 22.0f) * 1.5f; p.bracoE = -30 + sinf(tr / 60.0f) * 35; p.bracoD = 30 - sinf(tr / 60.0f) * 35;
      p.alt = fabsf(sinf(tr / 80.0f)) * 2.0f; p.rosto = 8; if (tr > 2200) { p.alt = 0; p.rosto = 4; } break;
    case IT_BROCOLIS:                                                     // brocolis: cara de nojo
      p.rosto = 6; p.cabeca = sinf(tr / 70.0f) * 12; p.tronco = 6; p.bracoD = 40; p.cotoveloD = -98; break;
    default:                                                              // rosquinha, pizza, bolo: satisfeito, esfrega a barriga
      p.rosto = 4; p.bracoD = 40; p.cotoveloD = -98 + sinf(tr / 120.0f) * 8; p.bracoE = -40; p.cotoveloE = 98;
      p.alt = (tipo == IT_BOLO) ? fabsf(sinf(tr / 200.0f)) * 4.0f : fabsf(sinf(tr / 220.0f)) * 2.0f; break;
  }
}
void pComer(uint32_t t, Pose& p) {
  const Inter& c = gI;
  p = P_PARADO; p.lado = 1;       // (calculado virado para a direita; se o item esta na esquerda a pose e espelhada)
  float xs = fabsf(c.xS);
  if (t < c.tPouso) { p.rosto = 8; p.cabeca = 6; p.bracoE = -30; p.bracoD = 30; }                  // olha a comida cair
  else if (t < c.aIni) { p.rosto = 4; p.cabeca = 5; }
  else if (t < c.aFim) {                                                                         // anda ate a comida
    float s = VEL_ANDAR * (t - c.aIni) / 1000.0f; if (s > xs) s = xs;
    p.x = s; cicloAndar(p, s, 1, fminf(limitar(s / 8, 0, 1), limitar((xs - s) / 8, 0, 1))); p.rosto = 4;
  } else if (c.reacao == REA_RECUSA) {
    p.x = xs;
    if (t < c.pFim) { p.rosto = 6; p.cabeca = sinf((t - c.aFim) / 70.0f) * 14; p.bracoE = -30; p.bracoD = 30; }          // balanca a cabeca: "nao quero"
    else if (t < c.lFim) { float u = suave((t - c.pFim) / (float)(c.lFim - c.pFim)); p.bracoD = 85 * u; p.tronco = 12 * u; p.rosto = 3; }   // empurra a comida
    else if (t < c.lFim + 500) { p.tronco = -8; p.rosto = 6; p.bracoD = 40; p.cotoveloD = -98; }                              // arrota
    else { float u = limitar((t - c.lFim - 500) / 1100.0f, 0, 1); p.rosto = 2; p.tronco = 6 * u; p.cabeca = 12 * u; }          // boceja (vai cochilar)
  } else if (t < c.pFim) {                                                                       // agacha e pega
    float u = (t - c.aFim) / (float)(c.pFim - c.aFim), k = (u < 0.6f) ? suave(u / 0.6f) : 1.0f;
    p.x = xs; p.tronco = 38 * k; p.coxaE = -25 * k; p.coxaD = 30 * k; p.joelhoD = -55 * k; p.bracoD = misturar(8, 40, k); p.cotoveloD = 15 * k; p.cabeca = 10 * k; p.rosto = 4;
  } else if (t < c.lFim) {                                                                       // levanta e leva a comida a boca
    float v = suave((t - c.pFim) / (float)(c.lFim - c.pFim));
    p.x = xs; p.tronco = 38 * (1 - v); p.coxaE = -25 * (1 - v); p.coxaD = 30 * (1 - v); p.joelhoD = -55 * (1 - v);
    p.bracoD = misturar(40, 70, v); p.cotoveloD = misturar(15, 120, v); p.cabeca = 10 * (1 - v); p.rosto = 4;
  } else if (t < c.rIni) {                                                                       // 3 mordidas
    p.x = xs; p.bracoD = 70; p.cotoveloD = 120; p.rosto = 4;
    uint32_t mo[3] = { c.m1, c.m2, c.m3 };
    for (uint8_t k = 0; k < 3; k++) {
      if (t + 220 >= mo[k] && t < mo[k]) { p.rosto = 2; p.cabeca = 8; }                          // abre a boca
      else if (t >= mo[k] && t < mo[k] + 380) { p.cabeca = sinf((t - mo[k]) / 55.0f) * 4; }       // mastiga
    }
  } else if (t < c.rIni + c.durReacao) reacaoComida(c.tipo, t - c.rIni, p);
  else { p.x = xs; p.rosto = 4; }
  if (c.dir < 0) p = espelho(p);
}

void pObjeto(uint32_t t, Pose& p) {
  const Inter& c = gI;
  p = P_PARADO; p.lado = 1;
  bool temEncontro = (c.tzReal >= 0);
  if (!temEncontro || t < c.tzA - 450) { p.rosto = 8; p.cabeca = 7; p.bracoE = -25; p.bracoD = 25; }          // observa o objeto voando
  else if (t < c.tzA) {                                                                                      // prepara: desvia / pega / espera o impacto
    float u = (t - (c.tzA - 450)) / 450.0f;
    if (c.reacao == REA_DESVIA) {
      p.rosto = 8;
      if (c.agacha) { p.tronco = 25 * u; p.coxaE = -45 * u; p.joelhoE = 90 * u; p.coxaD = 45 * u; p.joelhoD = -90 * u; p.bracoE = -165 * u; p.bracoD = 165 * u; }   // agacha
      else { p.alt = 20 * sinf(3.14159f * u); p.bracoE = -150; p.bracoD = 150; }                                                                                          // pula
    } else if (c.reacao == REA_PEGA) { p.rosto = 4; p.bracoD = 85; p.bracoE = 55; p.tronco = 10 * u; }       // abre os bracos para pegar
    else { p.rosto = 8; p.cabeca = 7; }
  } else if (t < c.tzA + c.durReacao) {                                                                      // reacao depois do encontro
    uint32_t tr = t - c.tzA; float d = 1 - limitar(tr / 350.0f, 0, 1);
    uint8_t tp = c.tipo;
    if (c.reacao == REA_DESVIA || c.reacao == REA_ERRA) { p.rosto = 4; p.bracoD = 150 + sinf(tr / 80.0f) * 10; p.cotoveloD = 100; }          // "ufa!": seca a testa
    else if (c.reacao == REA_PEGA && tp != IT_BALAO) {
      p.rosto = (tp == IT_FLOR) ? 1 : 4; p.bracoD = 70; p.cotoveloD = 100;
      if (tp == IT_BOLA) p.alt = fabsf(sinf(tr / 200.0f)) * 5.0f; if (tp == IT_FLOR) p.cabeca = 10;
    } else if (tp == IT_BALAO) { p.rosto = 6; p.x = sinf(tr / 40.0f) * 1.6f; p.bracoE = -35; p.cotoveloE = 100; p.bracoD = 35; p.cotoveloD = -100; }    // molhado: treme de frio
    else {                                                                                                // levou na cabeca
      p.cabeca = -22 * d; p.tronco = -10 * d; p.rosto = (tr < 600) ? 5 : 4;
      if (tp == IT_BOLA || tp == IT_AVIAO) { if (tr > 600) { p.rosto = 3; p.bracoD = 140; p.cotoveloD = 75 + sinf(tr / 60.0f) * 14; } }                // esfrega a cabeca, bravo
      if (tp == IT_TORTA && tr > 700) { p.bracoD = 70; p.cotoveloD = 120; p.rosto = 4; }                                                          // limpa o creme
      if (tp == IT_FLOR) { p.rosto = 1; p.cabeca = 8; }
    }
  } else p.rosto = 4;
  if (c.dir < 0) p = espelho(p);
}

// ---- desenho do item, efeitos e sons agendados ----
void efInteracao(uint32_t t, const Esqueleto& s) {
  const Inter& c = gI; if (!c.ativo) return;
  const float R = (float)ITEM_RAIO; float x, y; uint8_t mord = 0; bool chama = (c.tipo == IT_BOLO); bool visivel = true;
  Ponto mao = ancMao(s, c.dir > 0); mao.x += c.dir * 5; mao.y += 1;      // o item fica na palma da mao (um pouco a frente, para nao cobrir os olhos)
  float ang = t / 120.0f;
  if (itemEhComida(c.tipo)) {
    float restoX = c.xItem, restoY = CHAO_Y - R;
    uint32_t tPega = c.aFim + (uint32_t)(0.6f * (c.pFim - c.aFim)), tIni = c.aFim + (uint32_t)(0.3f * (c.pFim - c.aFim));
    if (t < c.tPouso) posTraj(t, x, y);
    else if (c.reacao == REA_RECUSA) {                                                                       // empurrado para longe
      uint32_t tp = c.pFim; x = restoX; y = restoY; if (t > tp) { x += c.dir * (t - tp) * 0.09f; if (x > LARGURA + 20 || x < -20) visivel = false; }
    } else if (t < tIni) { x = restoX; y = restoY; }
    else if (t < tPega) { float f = (float)(t - tIni) / (float)(tPega - tIni); x = misturar(restoX, mao.x, f); y = misturar(restoY, mao.y, f); }
    else { x = mao.x; y = mao.y; }
    if (c.reacao != REA_RECUSA) {
      mord = (t >= c.m1) + (t >= c.m2); if (t >= c.m3) visivel = false;
      if (c.tipo == IT_BOLO && t > c.m1 - 300) chama = false;                                               // sopra a vela
    }
    if (visivel) desenharItem(c.tipo, ri(x), ri(y), ITEM_RAIO, mord, chama, 0, c.dir);
    // efeitos de cada comida
    uint32_t tr = (t >= c.rIni) ? t - c.rIni : 0; bool naReacao = (c.reacao != REA_RECUSA && t >= c.rIni && t < c.rIni + c.durReacao);
    if (naReacao && c.tipo == IT_PIMENTA && tr < 2300) {                                                      // chamas saindo da boca
      Ponto bc = ancBoca(s); int mx = ri(bc.x) + c.dir * 2, my = ri(bc.y); int L = 16 + ri(sinf(millis() / 40.0f) * 4);
      canvas.fillTriangle(mx, my - 4, mx + c.dir * L, my, mx, my + 4, COR_TRACO); canvas.fillTriangle(mx, my - 2, mx + c.dir * (L - 6), my, mx, my + 2, COR_FUNDO);
    }
    if (naReacao && c.tipo == IT_SORVETE) { for (int k = 0; k < 4; k++) estrela(s.cabeca.x - 12 + k * 8, ancTopoCabeca(s, 6).y + (k % 2) * 3, 2); }
    if (c.tipo == IT_BANANA && t >= c.rIni + 300) {                                                           // a casca fica no chao
      int px = ri(LARGURA / 2 + c.xS) + ri(c.dir * 14.0f);
      canvas.drawLine(px - 7, CHAO_Y - 1, px + 7, CHAO_Y - 1, COR_TRACO); canvas.drawLine(px - 5, CHAO_Y - 4, px, CHAO_Y - 1, COR_TRACO); canvas.drawLine(px + 5, CHAO_Y - 4, px, CHAO_Y - 1, COR_TRACO);
    }
    if (naReacao && c.tipo == IT_CAFE) { for (int k = 0; k < 3; k++) { int lx = ri(s.cabeca.x) + (k - 1) * ri(C_RAIO_CABECA + 5); canvas.drawLine(lx, ri(s.cabeca.y) - 4 + (int)(sinf(millis() / 30.0f + k) * 2), lx, ri(s.cabeca.y) + 4, COR_TRACO); } }   // tremedeira
    return;
  }
  // ---- objetos ----
  float f = 1.0f; bool desenha = true; bool temEnc = (c.tzReal >= 0);
  if (!temEnc || t < c.tzA) {
    posTraj(t, x, y);
    if (temEnc && c.reacao == REA_PEGA && t + 120 >= c.tzA) { float k = 1 - (float)(c.tzA - t) / 120.0f; x = misturar(x, mao.x, k); y = misturar(y, mao.y, k); }
  } else if (c.evento == 1) { x = mao.x; y = mao.y; }                                                        // na mao
  else if (c.evento == 2 && (c.tipo == IT_TORTA || c.tipo == IT_FLOR || c.tipo == IT_BALAO)) { x = s.cabeca.x; y = s.cabeca.y - C_RAIO_CABECA + 2; }   // na cabeca
  else if (c.evento == 3) { if (t >= c.tChaoA) { x = c.chX; y = c.chY; } else posTraj(t, x, y); }
  else posTraj(t, x, y);                                                                                     // bola/aviao que quicam na cabeca e seguem
  uint32_t tr = (temEnc && t >= c.tzA) ? t - c.tzA : 0; bool depois = temEnc && t >= c.tzA;
  if (depois && c.tipo == IT_BALAO && c.evento != 3) {                                                       // balao estourou: gotas caindo
    desenha = false;
    for (int k = 0; k < 8; k++) { float ph = fmodf(tr / 700.0f + k * 0.13f, 1.0f); canvas.fillCircle(ri(s.cabeca.x - 16 + k * 4.5f), ri(s.cabeca.y - C_RAIO_CABECA + 2 + ph * 70), 1, COR_TRACO); }
  }
  if (c.evento == 3 && t >= c.tChaoA) {                                                                      // estouro / splat no chao
    uint32_t tc = t - c.tChaoA; desenha = false;
    if (tc < 1800) {
      if (c.tipo == IT_TORTA) { canvas.fillCircle(ri(x), CHAO_Y - 3, 6, COR_FUNDO); canvas.drawCircle(ri(x), CHAO_Y - 3, 6, COR_TRACO); canvas.drawFastHLine(ri(x) - 9, CHAO_Y - 1, 18, COR_TRACO); }
      else { elipseCheia(ri(x), CHAO_Y - 1, 10, 2, COR_VOMITO); for (int k = 0; k < 4; k++) canvas.fillCircle(ri(x) - 9 + k * 6, CHAO_Y - 7 - (int)(fabsf(sinf(k + tc / 120.0f)) * 6), 1, COR_TRACO); }
    }
  }
  if (depois && c.evento == 2 && c.tipo == IT_TORTA) {                                                       // creme na cara
    if (tr < c.durReacao - 900) {
      int hx = ri(s.cabeca.x), hy = ri(s.cabeca.y), rc = ri(C_RAIO_CABECA) + 2;   // rc = raio do creme (um pouco maior que a cabeca)
      canvas.fillCircle(hx, hy, rc, COR_INTERIOR); canvas.drawCircle(hx, hy, rc, COR_TRACO);                       // creme (cinza para aparecer no fundo claro)
      for (int k = -1; k <= 1; k++) { int L = 6 + (k == 0 ? 3 : 0); canvas.fillRect(hx + k * 6 - 1, hy + rc - 1, 3, L, COR_INTERIOR); canvas.drawFastHLine(hx + k * 6 - 1, hy + rc - 1 + L, 3, COR_TRACO); }   // pingos de creme
      canvas.fillCircle(hx - 5, hy - 5, 1, COR_FUNDO); canvas.fillCircle(hx + 6, hy + 4, 1, COR_FUNDO);
      canvas.fillRect(hx - 4, hy - 2, 2, 2, COR_TRACO); canvas.fillRect(hx + 3, hy - 2, 2, 2, COR_TRACO);
    }
    desenha = false;
  }
  if (depois && c.evento != 3 && tr > c.durReacao) desenha = false;                                                           // o item some no fim da reacao
  if (desenha) desenharItem(c.tipo, ri(x), ri(y), ITEM_RAIO, 0, false, ang, (c.vx0 >= 0) ? 1 : -1);
  if (depois && c.reacao == REA_LEVA && tr < 700 && (c.tipo == IT_BOLA || c.tipo == IT_AVIAO || c.tipo == IT_FLOR)) { estrela(s.cabeca.x + 10 + DR_CABECA, s.cabeca.y - 10 - DR_CABECA, 4); estrela(s.cabeca.x - 11 - DR_CABECA, s.cabeca.y - 6 - DR_CABECA, 3); }   // estrelinhas do impacto
  if (depois && c.tipo == IT_BALAO && tr < c.durReacao) { int bx = ri(s.cabeca.x) - ri(C_RAIO_CABECA + 5); canvas.drawLine(bx, ri(s.cabeca.y) - 12 - ri(DR_CABECA), bx, ri(s.cabeca.y) - 6 - ri(DR_CABECA), COR_TRACO); }
}
void processarAgendaSom(uint32_t t) {                                                                       // toca os sons agendados quando chega a hora
  for (uint8_t i = 0; i < gAgN; i++) if (!gAg[i].feito && t >= gAg[i].t) { gAg[i].feito = true; tocarSomId(gAg[i].som); }
}

// ======================================================================
// 10. ESTADOS (comportamento automatico: acao -> pausa(s) -> acao ...)
// ======================================================================

// Acoes que o Slim escolhe sozinho (modo automatico)
const uint8_t LISTA_SORTEIO[] = {               //Mexa aqui para incluir/remover acoes do modo automatico (o "acordar e alongar" NAO entra: so aparece ao ligar, depois do sleep e depois de meditar)
  A_DORMIR, A_MEDITAR, A_ANDAR, A_ANDAR_BATER, A_PONTA_PES,
  A_JOINHA, A_ACENAR, A_BRAVO, A_COCAR_CABECA, A_COCAR_TRASEIRO,
  A_PEIDAR_E, A_PEIDAR_D
};

// Pausas que o Slim faz ENTRE as acoes
const uint8_t LISTA_PAUSAS[] = {                //Mexa aqui para incluir/remover tipos de pausa (repetir um id aumenta a chance)
  A_PAUSA_PARADO, A_PAUSA_OLHAR_CIMA, A_PAUSA_PASSEAR
};

enum Estado { E_VIVENDO, E_VAZIO, E_DORMINDO };
Estado   estado = E_VIVENDO;
int8_t   animAtual = -1;           // -1 = parado (respirando)
uint32_t animInicio = 0;
uint8_t  pausasRestantes = 0;      // quantas pausas ainda faltam antes da proxima acao
uint32_t ultimaAtividade = 0;      // ultima vez que alguem interagiu (toque/serial/acelerometro)
uint32_t vazioDesde = 0;
int8_t   ultimaSorteada = -1;
int8_t   ultimaPausa = -1;
uint32_t acoesFeitas = 0;          // bits: quais acoes da LISTA_SORTEIO ja passaram neste ciclo
uint32_t inicioCiclo = 0;          // quando o ciclo atual comecou (liga ou acorda)
uint32_t sonoDesde = 0;            // quando o Slim comecou a dormir

void marcarFeita(int8_t id) {      // anota que uma acao da lista ja passou
  for (uint8_t i = 0; i < QTD(LISTA_SORTEIO); i++) if (LISTA_SORTEIO[i] == id) acoesFeitas |= (1UL << i);
}
bool cicloCompleto() { uint32_t todas = (1UL << QTD(LISTA_SORTEIO)) - 1; return (acoesFeitas & todas) == todas; }
void resetarCiclo(uint32_t agora) { acoesFeitas = 0; inicioCiclo = agora; }

// Sequencias obrigatorias: depois de certas acoes, a proxima ja esta decidida (sem pausa no meio)
int8_t proximaObrigatoria(int8_t id) {          //Mexa aqui para mudar ou criar sequencias obrigatorias
  if (id == A_MEDITAR) return A_ACORDAR;                       // depois de meditar: acorda e alonga
  if (id == A_CAIR_E || id == A_CAIR_D) return A_BRAVO;        // depois de cair: fica bravo
  if (id == A_ANDAR_BATER) return A_TONTO;                     // depois de bater a cabeca: fica tonto e vomita
  if (id == A_COMER && gCochilar) { gCochilar = false; gBarriga = 0; return A_DORMIR; }   // recusou comida (cheio): cochila
  return -1;
}

// ======================================================================
// 10A. NECESSIDADES E PRIORIDADE CONTEXTUAL  (etapa 2 do documento "definicoes finais")
// ======================================================================
//  O Slim tem 6 necessidades, de 0 a 100. Elas mudam sozinhas com o tempo e com o que ele faz:
//    FOME ........ sobe com o tempo; cai quando ele come (comida do painel ou sorteada por ele)
//    SONO ........ sobe com o tempo; cai rapido enquanto dorme (e um pouco ao meditar)
//    HIGIENE ..... sobe com o tempo e com o exercicio. AINDA NAO TEM ACAO que a atenda (falta a
//                  animacao do banho): por isso ela so aparece nos numeros e nao manda no sorteio
//    ENERGIA ..... 100 = cheio. Gasta com o tempo e com as acoes fisicas; recupera dormindo
//    DIVERSAO .... (vontade de se divertir) sobe com o tempo; cai com brincadeiras e interacoes
//    EXERCICIO ... (vontade de se mexer) sobe com o tempo; cai ao andar. Hoje "treino" = andar e ponta dos pes
//                  (quando existir a animacao da academia, ela entra em candidatosNec)
//
//  COMO ELE ESCOLHE A PROXIMA ACAO (uma vez, quando a acao e as pausas terminam):
//    1) Calcula a pontuacao de cada necessidade. Se alguma passa de NEC_LIMIAR_AUTO, a de maior
//       pontuacao manda (empate = sorteio entre as que estao ate NEC_EMPATE pontos do topo).
//    2) Energia baixa: nao faz acao fisica, e a pontuacao do sono sobe.
//    3) Uma acao automatica NAO se repete antes de todas as outras elegiveis terem passado
//       (controle por acoesFeitas), a menos que a necessidade seja critica (>= NEC_CRITICO).
//    4) Se nenhuma necessidade pede nada, usa o rodizio normal (sortearAnim), que respeita a mesma regra.
//    5) As sequencias obrigatorias (proximaObrigatoria) e as pausas continuam valendo: a escolha so
//       acontece com o Slim parado, nunca no meio de uma animacao. "Observando" (pausa) fica fora do rodizio.
//
//  PONTO UNICO DE ENTRADA: escolherAcaoContextual() + iniciarEscolha(). O sensor de toque, o de
//  distancia e o painel web (proximas etapas) vao usar essas mesmas funcoes.
// ======================================================================
// (declaracoes adiantadas: estas funcoes ficam mais abaixo no arquivo)
void iniciarAnim(int8_t id);
uint8_t iniciarInteracaoPadrao(uint8_t tipo);

const uint8_t NEC_FOME = 0, NEC_SONO = 1, NEC_HIGIENE = 2, NEC_ENERGIA = 3, NEC_DIVERSAO = 4, NEC_EXERCICIO = 5, NEC_TOTAL = 6;
const char* const NEC_NOME[NEC_TOTAL] = { "Fome", "Sono", "Higiene", "Energia", "Diversao", "Exercicio" };

bool        USAR_NECESSIDADES = true;     //Mexa aqui: false = volta ao sorteio simples de antes (sem necessidades). Tambem liga/desliga no painel (aba Necessidades)
//                                         fome  sono higiene energia diversao exercicio
const float NEC_SOBE_POR_MIN[NEC_TOTAL] = { 1.6f, 1.2f, 0.8f, -0.6f, 2.0f, 1.4f };   //Mexa aqui: quanto cada necessidade muda por MINUTO acordado (energia negativa = gasta)
const float NEC_INICIAL[NEC_TOTAL]      = { 30.f, 20.f, 10.f, 80.f, 40.f, 30.f };     //Mexa aqui: valores ao ligar
const float SONO_DORMINDO_POR_MIN    = -8.0f;   //Mexa aqui: quanto o sono cai por minuto enquanto dorme
const float ENERGIA_DORMINDO_POR_MIN = 6.0f;    //Mexa aqui: quanto a energia sobe por minuto enquanto dorme
float       NEC_LIMIAR_AUTO   = 60.0f;          //Mexa aqui: a partir de quanto uma necessidade passa a mandar no modo automatico (ajustavel no painel)
float       NEC_LIMIAR_TOQUE  = 35.0f;          //Mexa aqui: idem, quando quem pede e o sensor de toque (ajustavel no painel)
const float NEC_CRITICO       = 90.0f;          //Mexa aqui: acima disso a necessidade ignora a regra de "nao repetir"
const float NEC_EMPATE        = 5.0f;           //Mexa aqui: diferenca (pontos) para duas necessidades contarem como empate
const float ENERGIA_BAIXA     = 25.0f;          //Mexa aqui: abaixo disso ele evita acoes fisicas e pede descanso
const float ENERGIA_MIN_EXERCICIO = 35.0f;      //Mexa aqui: energia minima para a necessidade de exercicio mandar
const float SONO_PROFUNDO_A_PARTIR = 70.0f;     //Mexa aqui: sono acima disso = dorme de verdade (Zzz longo); abaixo = so medita
const float SONO_NIVEL_ACORDAR = 15.0f;         //Mexa aqui: quando o sono cai ate aqui ele acorda (so no sono por necessidade)
const uint32_t SONO_MIN_MS     = 60000UL;       //Mexa aqui: tempo minimo dormindo por necessidade (ms)
const float FOME_POR_COMIDA    = 35.0f;         //Mexa aqui: quanto a fome cai ao comer um item

float   gNec[NEC_TOTAL];                        // valores atuais (0..100)
uint8_t gMotivoSono = 0;                        // 0 = dorme por fim de ciclo/comando | 1 = dorme por necessidade (acorda descansado)
const uint8_t MOTIVO_SAIDA = 251, MOTIVO_PRESENCA = 252, MOTIVO_MANUAL = 253, MOTIVO_SOCIAL = 254, MOTIVO_RODIZIO = 255;
uint8_t gMotivoNec = MOTIVO_RODIZIO;            // por que a ultima acao foi escolhida: 0..5 = necessidade | MOTIVO_* (aparece no painel)
float   gMotivoPont = 0.0f;                     // pontuacao dessa necessidade na hora da escolha
const int8_t ESC_DORMIR_PROFUNDO = 100;         // "id especial": entrar no modo sleep de verdade (estado E_DORMINDO)

void necAplicar(uint8_t n, float delta) { if (n < NEC_TOTAL) gNec[n] = limitar(gNec[n] + delta, 0.0f, 100.0f); }
void necIniciar() { for (uint8_t i = 0; i < NEC_TOTAL; i++) gNec[i] = NEC_INICIAL[i]; }

// Acoes que cansam (ficam bloqueadas com energia baixa)
bool acaoFisica(int8_t id) { return id == A_ANDAR || id == A_ANDAR_BATER || id == A_PONTA_PES; }

// O que cada acao faz com as necessidades (somado quando a acao COMECA). Comer e tratado em iniciarInteracao.
struct EfeitoAcao { int8_t id; int8_t fome, sono, higiene, energia, diversao, exercicio; };
const EfeitoAcao EFEITOS[] = {                  //Mexa aqui para mudar o efeito de cada acao (use valores negativos para SATISFAZER a necessidade)
  //  acao            fome sono hig  ener  diver exerc
  { A_MEDITAR,         0,  -8,  0,   8,    0,    0 },
  { A_ANDAR,           0,   0,  3,  -6,   -4,  -25 },
  { A_ANDAR_BATER,     0,   0,  3,  -8,   -2,  -10 },
  { A_PONTA_PES,       0,   0,  1,  -4,   -8,  -15 },
  { A_JOINHA,          0,   0,  0,   0,  -15,    0 },
  { A_ACENAR,          0,   0,  0,   0,  -15,    0 },
  { A_PEIDAR_E,        0,   0,  0,   0,  -10,    0 },
  { A_PEIDAR_D,        0,   0,  0,   0,  -10,    0 },
  { A_COCAR_CABECA,    0,   0,  0,   0,   -3,    0 },
  { A_COCAR_TRASEIRO,  0,   0,  0,   0,   -3,    0 },
  { A_OBJETO,          0,   0,  0,  -3,  -35,   -5 },   // brincadeira com bola, aviao, flor ou balao
};
void aplicarEfeitosAcao(int8_t id) {
  for (uint8_t i = 0; i < QTD(EFEITOS); i++) if (EFEITOS[i].id == id) {
    necAplicar(NEC_FOME, EFEITOS[i].fome);       necAplicar(NEC_SONO, EFEITOS[i].sono);
    necAplicar(NEC_HIGIENE, EFEITOS[i].higiene); necAplicar(NEC_ENERGIA, EFEITOS[i].energia);
    necAplicar(NEC_DIVERSAO, EFEITOS[i].diversao); necAplicar(NEC_EXERCICIO, EFEITOS[i].exercicio);
    return;
  }
}

// Chamado a cada quadro: o tempo passando muda as necessidades
void atualizarNecessidades(uint32_t agora) {
  static uint32_t ultimo = 0;
  if (ultimo == 0) { ultimo = agora; return; }
  uint32_t dt = agora - ultimo; ultimo = agora;
  if (dt > 2000) dt = 2000;                      // protege contra saltos de relogio
  const float min = dt / 60000.0f;
  if (estado == E_DORMINDO) {                    // dormindo: o sono passa e a energia volta
    necAplicar(NEC_SONO, SONO_DORMINDO_POR_MIN * min);
    necAplicar(NEC_ENERGIA, ENERGIA_DORMINDO_POR_MIN * min);
    necAplicar(NEC_FOME, NEC_SOBE_POR_MIN[NEC_FOME] * 0.5f * min);   // com fome sobe mais devagar enquanto dorme
    return;
  }
  for (uint8_t i = 0; i < NEC_TOTAL; i++) necAplicar(i, NEC_SOBE_POR_MIN[i] * min);
}

// Pontuacao de cada necessidade (quanto ela "manda" agora)
float necScore(uint8_t n) {
  if (n == NEC_ENERGIA) return 0.0f;             // energia nao tem acao propria: energia baixa aumenta o sono
  if (n == NEC_SONO) { const float e = gNec[NEC_ENERGIA]; return gNec[NEC_SONO] + ((e < ENERGIA_BAIXA) ? (ENERGIA_BAIXA - e) * 1.5f : 0.0f); }
  if (n == NEC_EXERCICIO && gNec[NEC_ENERGIA] < ENERGIA_MIN_EXERCICIO) return 0.0f;   // sem energia nao treina
  return gNec[n];
}

// Acoes que atendem cada necessidade (preenche 'out', devolve quantas). Para incluir uma acao nova, e so somar aqui.
uint8_t candidatosNec(uint8_t n, int8_t* out) {
  uint8_t k = 0;
  switch (n) {
    case NEC_FOME:     out[k++] = A_COMER; break;                                        // come um item sorteado
    case NEC_SONO:     out[k++] = (gNec[NEC_SONO] >= SONO_PROFUNDO_A_PARTIR) ? A_DORMIR : A_MEDITAR; break;
    case NEC_HIGIENE:  break;                                                            // FALTA a animacao do banho (ex.: out[k++] = A_BANHO;)
    case NEC_DIVERSAO: out[k++] = A_OBJETO; out[k++] = A_ACENAR; out[k++] = A_JOINHA; out[k++] = A_PEIDAR_E; out[k++] = A_PEIDAR_D; break;
    case NEC_EXERCICIO: out[k++] = A_ANDAR; out[k++] = A_PONTA_PES; break;               // "academia" no futuro
    default: break;
  }
  return k;
}

// Regra de nao repetir: uma acao automatica so volta depois que as outras elegiveis passaram (ou se for critica)
bool acaoRepetida(int8_t id, float score) {
  if (score >= NEC_CRITICO) return false;
  if (id == ultimaSorteada) return true;
  for (uint8_t i = 0; i < QTD(LISTA_SORTEIO); i++) if (LISTA_SORTEIO[i] == id) return ((acoesFeitas >> i) & 1UL) != 0;
  return false;                                  // acoes fora da lista (comer, brincar) so respeitam "nao repetir seguida"
}

// Escolhe a acao pela necessidade mais urgente. Retorna o id da acao, ESC_DORMIR_PROFUNDO ou -1 (nenhuma necessidade pede nada).
//  porToque = true: usado pelo sensor de toque (limiar menor e sem a regra de nao repetir).
int8_t escolherAcaoContextual(uint32_t agora, bool porToque) {
  const float limiar = porToque ? NEC_LIMIAR_TOQUE : NEC_LIMIAR_AUTO;
  const bool cansado = gNec[NEC_ENERGIA] < ENERGIA_BAIXA;
  float   pont[NEC_TOTAL];
  int8_t  cand[NEC_TOTAL][6];
  uint8_t nc[NEC_TOTAL];
  float   melhor = -1.0f;
  for (uint8_t n = 0; n < NEC_TOTAL; n++) {
    nc[n] = 0; pont[n] = -1.0f;
    const float sc = necScore(n);
    if (sc < limiar) continue;
    int8_t tmp[6]; const uint8_t k = candidatosNec(n, tmp);
    for (uint8_t i = 0; i < k; i++) {
      if (cansado && acaoFisica(tmp[i])) continue;                     // cansado: nada de esforco
      if (!porToque && acaoRepetida(tmp[i], sc)) continue;             // regra de nao repetir
      cand[n][nc[n]++] = tmp[i];
    }
    if (nc[n] > 0) { pont[n] = sc; if (sc > melhor) melhor = sc; }
  }
  if (melhor < 0.0f) return -1;
  uint8_t emp[NEC_TOTAL]; uint8_t ne = 0;                              // necessidades empatadas no topo
  for (uint8_t n = 0; n < NEC_TOTAL; n++) if (pont[n] >= 0.0f && pont[n] >= melhor - NEC_EMPATE) emp[ne++] = n;
  const uint8_t n = emp[random(ne)];
  int8_t id = cand[n][random(nc[n])];
  gMotivoNec = n; gMotivoPont = pont[n];                               // guarda o motivo (o painel mostra)
  if (id == A_DORMIR) id = ESC_DORMIR_PROFUNDO;                        // sono alto: dorme de verdade
  Serial.printf("necessidade: %s (%.0f) -> acao %d\n", NEC_NOME[n], pont[n], (int)id);
  return id;
}

// Inicia a acao escolhida (cuida dos casos especiais: item para comer/brincar e o sono profundo)
void iniciarEscolha(int8_t id, uint32_t agora) {
  if (id == ESC_DORMIR_PROFUNDO) { estado = E_DORMINDO; sonoDesde = agora; gMotivoSono = 1; iniciarAnim(A_DORMIR); return; }
  if (id == A_COMER) {
    static const uint8_t COMIDAS[] = { IT_ROSQUINHA, IT_PIZZA, IT_BANANA, IT_SORVETE, IT_BROCOLIS, IT_BOLO };   //Mexa aqui: o que ele pede quando esta com fome
    iniciarInteracaoPadrao(COMIDAS[random(QTD(COMIDAS))]);
    return;
  }
  if (id == A_OBJETO) {
    static const uint8_t BRINQUEDOS[] = { IT_BOLA, IT_AVIAO, IT_FLOR, IT_BALAO };                              //Mexa aqui: com o que ele brinca quando quer diversao
    iniciarInteracaoPadrao(BRINQUEDOS[random(QTD(BRINQUEDOS))]);
    return;
  }
  iniciarAnim(id);
}

// ---------------------------------------------------------------------
// PEDIDOS EXTERNOS  (etapa 3: sensor de toque | etapa 5: sensor de distancia | painel web)
//  Quem pede (toque, distancia...) NUNCA interrompe uma animacao: o pedido espera na fila (so 1 por vez)
//  e e atendido assim que o Slim fica livre (fim da animacao e de qualquer sequencia obrigatoria).
//  Ele passa na frente das pausas e do sorteio automatico, mas usa o MESMO sistema de necessidades.
// ---------------------------------------------------------------------
const uint8_t ORIGEM_AUTO = 0, ORIGEM_TOQUE = 1, ORIGEM_DISTANCIA = 2, ORIGEM_WEB = 3;
const uint8_t PEDIDO_SUB_APROXIMOU = 0, PEDIDO_SUB_AFASTOU = 1;   // detalhe de um pedido de DISTANCIA
int8_t escolherAcaoParaDistancia(bool aproximou);  // (idem)
const uint8_t PEDIDO_NENHUM = 0, PEDIDO_CONTEXTUAL = 1, PEDIDO_TONTO = 2;
const uint32_t PEDIDO_VALIDADE_MS   = 45000;    //Mexa aqui: quanto tempo um pedido espera pela vez antes de ser esquecido (ms). 45 s cobre as sequencias mais longas (ex.: bater a cabeca + tonto)
const bool     PEDIDO_INTERROMPE_PAUSA = true;  //Mexa aqui: true = um pedido encerra as pausas PARADAS (Observando / Olhando para cima) para responder na hora; false = sempre espera. Animacoes de verdade e a pausa de passear nunca sao interrompidas
const float    TOQUE_CHANCE_BRINCAR = 30.0f;    //Mexa aqui: % de chance de brincar (em vez de acenar) quando nao ha necessidade urgente
const float    ENERGIA_BRINCAR      = 60.0f;    //Mexa aqui: energia minima para ele aceitar brincar por um toque

uint8_t  gPedido = PEDIDO_NENHUM;               // pedido na fila
uint8_t  gPedidoOrigem = ORIGEM_AUTO;           // quem pediu
uint32_t gPedidoDesde = 0;
uint8_t  gPedidoSub = PEDIDO_SUB_APROXIMOU;     // aproximou ou afastou (so para pedidos de distancia)
uint32_t gPedidoVale = 45000;                   // quanto tempo (ms) este pedido espera pela vez antes de ser esquecido                      // quando pediu

// Entra na fila um pedido "faca a coisa certa para o meu estado". Ignora se ja ha um esperando.
void liberarPausaParada() {                     // pausa parada nao e uma "acao": pode ser encerrada para atender o pedido
  if (PEDIDO_INTERROMPE_PAUSA && estado == E_VIVENDO && (animAtual == A_PAUSA_PARADO || animAtual == A_PAUSA_OLHAR_CIMA)) { animAtual = -1; pausasRestantes = 0; }
}
void solicitarAcaoContextual(uint8_t origem) {
  if (gPedido != PEDIDO_NENHUM && !(gPedidoOrigem == ORIGEM_DISTANCIA && origem != ORIGEM_DISTANCIA)) return;   // o toque passa na frente de uma reacao de distancia que espera
  gPedido = PEDIDO_CONTEXTUAL; gPedidoOrigem = origem; gPedidoDesde = millis(); gPedidoVale = PEDIDO_VALIDADE_MS;
  liberarPausaParada();
}
void solicitarTonto() {                         // muitos toques seguidos: ele fica tonto (tem vez na frente de um pedido normal)
  gPedido = PEDIDO_TONTO; gPedidoOrigem = ORIGEM_TOQUE; gPedidoDesde = millis(); gPedidoVale = PEDIDO_VALIDADE_MS;
  liberarPausaParada();
}

// Escolha para o TOQUE:
//   1) a necessidade mais urgente (limiar menor, sem a regra de "nao repetir"): fome -> come | sono -> descansa |
//      diversao -> brinca | exercicio -> treina (higiene: falta a animacao do banho)
//   2) sem necessidade urgente: interacao social (acena ou faz joinha) e, com energia, as vezes brinca
int8_t escolherAcaoParaToque(uint32_t agora) {
  const int8_t esc = USAR_NECESSIDADES ? escolherAcaoContextual(agora, true) : -1;
  if (esc >= 0) return esc;
  gMotivoNec = MOTIVO_SOCIAL;                    // sem necessidade urgente: interacao social
  if (USAR_NECESSIDADES && gNec[NEC_ENERGIA] >= ENERGIA_BRINCAR && random(100) < (long)TOQUE_CHANCE_BRINCAR) return A_OBJETO;
  return random(2) ? A_ACENAR : A_JOINHA;
}

// Chamado quando o Slim esta livre (animAtual < 0): atende o pedido da fila. Retorna true se comecou algo.
bool processarPedido(uint32_t agora) {
  if (gPedido == PEDIDO_NENHUM) return false;
  if (agora - gPedidoDesde > gPedidoVale) { gPedido = PEDIDO_NENHUM; return false; }   // esperou demais: esquece
  const uint8_t tipo = gPedido, origem = gPedidoOrigem;
  gPedido = PEDIDO_NENHUM;
  const int8_t esc = (tipo == PEDIDO_TONTO) ? (int8_t)A_TONTO
                   : (origem == ORIGEM_DISTANCIA) ? escolherAcaoParaDistancia(gPedidoSub == PEDIDO_SUB_APROXIMOU)
                   : escolherAcaoParaToque(agora);
  Serial.printf("pedido (origem %d): acao %d\n", (int)origem, (int)esc);
  ultimaSorteada = esc;
  ultimaAtividade = agora;
  iniciarEscolha(esc, agora);
  return true;
}

// ---------------------------------------------------------------------
// SENSOR DE DISTANCIA (etapa 5): configuracao, estado e reacoes
//  A leitura do sensor VL53L0X e a deteccao de aproximacao/afastamento ficam na secao 11B.
//  Aqui ficam o que o Slim FAZ quando alguem chega ou sai: a reacao entra na MESMA fila de pedidos
//  do toque (nunca interrompe uma animacao) e passa pelo mesmo sistema de necessidades.
// ---------------------------------------------------------------------
// (declaracoes adiantadas: estas funcoes ficam na secao 11B)
void listarDistancia();
bool simularDistancia(bool aproximou);
// Faixas e limites (todas ajustaveis tambem pelo painel, aba Necessidades; ficam salvas)
bool     gDistOn          = true;      //Mexa aqui: false = o Slim ignora quem chega e sai (o sensor continua lendo)
uint16_t DIST_PRESENCA_MM = 800;       //Mexa aqui: ate esta distancia (mm) alguem conta como "presente" (aproximacao)
uint16_t DIST_PERTO_MM    = 300;       //Mexa aqui: ate esta distancia (mm) alguem esta "muito perto" (so informativo no painel)
uint16_t DIST_INTERVALO_S = 20;        //Mexa aqui: intervalo minimo (s) entre duas reacoes do MESMO tipo (aproximar / afastar)
// Ajustes finos (so no codigo)
const uint16_t DIST_ALCANCE_MM       = 1500;   //Mexa aqui: leituras alem disto (ou sem eco) contam como "ninguem"
const int16_t  DIST_NADA             = 9999;   // valor usado para "nada no alcance"
const uint16_t DIST_HISTERESE_MM     = 100;    //Mexa aqui: folga para SAIR da faixa de presenca (evita ficar entrando e saindo na borda)
const uint8_t  DIST_MEDIANA_N        = 5;      //Mexa aqui: quantas leituras entram na mediana que filtra picos de ruido (impar)
const uint8_t  DIST_CONFIRMA_N       = 3;      //Mexa aqui: leituras seguidas dentro da faixa para confirmar a APROXIMACAO
const uint32_t DIST_SAIDA_MS         = 1500;   //Mexa aqui: tempo (ms) fora da faixa para confirmar o AFASTAMENTO
const uint32_t DIST_PRESENCA_MIN_MS  = 2500;   //Mexa aqui: quem ficou menos que isso (so passou) nao ganha "tchau"
const uint32_t DIST_PEDIDO_VALE_MS   = 20000;  //Mexa aqui: se o Slim nao ficar livre em ate este tempo (ms), a reacao de um sensor real e esquecida (20 s cobre "Passeando devagar")
const uint8_t  DIST_CHANCE_TCHAU     = 60;     //Mexa aqui: chance (%) de acenar ao ver alguem se afastar (senao so olha para cima)
const float    DIST_BONUS_DIVERSAO   = 8.0f;   //Mexa aqui: quanto a diversao cai (satisfaz) quando alguem aparece
const uint32_t DIST_PERIODO_MS       = 50;     // intervalo entre leituras do sensor (ms)
const uint32_t DIST_ORCAMENTO_US     = 33000;  // tempo de cada medicao do VL53L0X (us): menor = mais rapido, maior = mais preciso
const uint32_t DIST_RETENTA_MS       = 10000;  //Mexa aqui: se o sensor nao for achado, tenta de novo de quanto em quanto tempo (ms)

// Estado lido pelo painel (secao 10B) e atualizado pela secao 11B
bool     gDistPronto   = false;        // sensor achado e funcionando
int16_t  gDistMm       = -1;           // distancia filtrada (mm): -1 sem leitura | DIST_NADA ninguem no alcance
bool     gDistPresente = false;        // alguem na faixa de presenca (ja confirmado)
uint8_t  gDistZona     = 0;            // 0 longe | 1 presente | 2 muito perto
uint8_t  gDistEvento   = 0;            // ultimo evento: 0 nenhum | 1 aproximou | 2 afastou
uint32_t gDistEventoEm = 0;            // quando aconteceu (ms)

// Entra na fila uma reacao a quem chegou/saiu. O toque tem prioridade (ver solicitarAcaoContextual).
//  forcado = simulacao do painel/serial: espera mais tempo pela vez. Retorna false se ja havia um pedido na fila.
bool solicitarPedidoDistancia(bool aproximou, bool forcado) {
  if (gPedido != PEDIDO_NENHUM) return false;    // ja ha um pedido esperando (toque ou outra reacao)
  gPedido = PEDIDO_CONTEXTUAL; gPedidoOrigem = ORIGEM_DISTANCIA; gPedidoDesde = millis();
  gPedidoVale = forcado ? PEDIDO_VALIDADE_MS : DIST_PEDIDO_VALE_MS;
  gPedidoSub = aproximou ? PEDIDO_SUB_APROXIMOU : PEDIDO_SUB_AFASTOU;
  liberarPausaParada();                          // as pausas paradas dao lugar a reacao na hora
  return true;
}

// O que o Slim faz:
//   alguem CHEGOU  -> curiosidade (olha para cima), acena ou faz joinha
//   alguem SAIU    -> acena (tchau) ou so olha
// (nenhuma e acao fisica; ele pode reagir mesmo cansado)
int8_t escolherAcaoParaDistancia(bool aproximou) {
  gMotivoNec = aproximou ? MOTIVO_PRESENCA : MOTIVO_SAIDA;
  if (aproximou) {
    const long r = random(100);
    return (r < 45) ? (int8_t)A_PAUSA_OLHAR_CIMA : ((r < 80) ? (int8_t)A_ACENAR : (int8_t)A_JOINHA);
  }
  return (random(100) < DIST_CHANCE_TCHAU) ? (int8_t)A_ACENAR : (int8_t)A_PAUSA_OLHAR_CIMA;
}

void listarNecessidades() {
  Serial.print("necessidades:");
  for (uint8_t i = 0; i < NEC_TOTAL; i++) Serial.printf(" %s=%.0f", NEC_NOME[i], gNec[i]);
  Serial.println();
}

// ---- historico de acoes (aparece no painel web) ----
struct ItemHist { uint32_t t; time_t epoch; int8_t id; };
const uint8_t HIST_MAX = 20;                    //Mexa aqui para alterar quantas acoes o historico guarda
ItemHist hist[HIST_MAX]; uint8_t histIdx = 0, histTotal = 0;
void registrarHistorico(int8_t id) {
  if (id >= A_PAUSA_PARADO && id <= A_PAUSA_PASSEAR) return;          // as pausas nao entram no historico
  ItemHist h = { millis(), time(nullptr), id };
  hist[histIdx] = h;
  histIdx = (histIdx + 1) % HIST_MAX; if (histTotal < HIST_MAX) histTotal++;
}

// ---- texto temporario na caixa de info (endereco do Wi-Fi, recados do painel...) ----
char infoExtraCat[24] = ""; char infoExtraTxt[96] = ""; uint32_t infoExtraAte = 0;
void mostrarInfo(const char* cat, const char* txt, uint32_t ms) {
  strncpy(infoExtraCat, cat, sizeof(infoExtraCat) - 1); infoExtraCat[sizeof(infoExtraCat) - 1] = 0;
  strncpy(infoExtraTxt, txt, sizeof(infoExtraTxt) - 1); infoExtraTxt[sizeof(infoExtraTxt) - 1] = 0;
  infoExtraAte = millis() + ms;
}

void iniciarAnim(int8_t id) {
  animAtual = id;
  animInicio = millis();
  somTPrev = -1;                 // reinicia o relogio dos sons desta animacao
  marcarFeita(id);
  registrarHistorico(id);
  aplicarEfeitosAcao(id);        // a acao mexe nas necessidades (secao 10A)
  Serial.printf("> %d: %s\n", id, ANIMS[id].nome);
}

int8_t sortearAnim() {                          // rodizio normal (quando nenhuma necessidade pede nada)
  if (random(100) < CHANCE_SAIR_PELA_PORTA) return A_PORTA_E + random(4);   // sai por uma das 4 portas
  const bool cansado = USAR_NECESSIDADES && gNec[NEC_ENERGIA] < ENERGIA_BAIXA;
  int8_t pool[QTD(LISTA_SORTEIO)]; uint8_t n = 0;
  for (uint8_t i = 0; i < QTD(LISTA_SORTEIO); i++) {            // so entram as acoes que AINDA NAO passaram neste ciclo
    const int8_t id = LISTA_SORTEIO[i];
    if ((acoesFeitas >> i) & 1UL) continue;
    if (id == ultimaSorteada) continue;
    if (cansado && acaoFisica(id)) continue;                     // cansado: sem esforco
    pool[n++] = id;
  }
  if (n == 0) return cansado ? ESC_DORMIR_PROFUNDO : LISTA_SORTEIO[random(QTD(LISTA_SORTEIO))];   // so sobrou esforco e ele esta cansado: descansa
  return pool[random(n)];
}

int8_t sortearPausa() {
  int8_t id;
  do { id = LISTA_PAUSAS[random(QTD(LISTA_PAUSAS))]; } while (id == ultimaPausa && QTD(LISTA_PAUSAS) > 1);
  return id;
}

// Chamado a cada quadro: decide o que o Slim faz. O ciclo NUNCA para (loop infinito).
void atualizarComportamento(uint32_t agora) {
  atualizarNecessidades(agora);                                              // o tempo passando muda as necessidades (secao 10A)
  bool terminou = (animAtual >= 0) && (agora - animInicio >= duracaoReal(animAtual));
  if (gBarriga > 0 && agora - gBarrigaUlt > BARRIGA_DECAI_MS) { gBarriga--; gBarrigaUlt = agora; }   // a barriga vai esvaziando

  switch (estado) {
    case E_VIVENDO:
      if (terminou) {
        int8_t fim = animAtual;
        bool saiu = (fim >= A_PORTA_E && fim <= A_PORTA_FUNDO);
        bool eraPausa = (fim >= A_PAUSA_PARADO && fim <= A_PAUSA_PASSEAR);
        if (saiu) { gSaida = fim - A_PORTA_E; estado = E_VAZIO; iniciarAnim(A_PERSIANA_DESCE); break; }   // cubo vazio -> persiana desce
        int8_t seguinte = proximaObrigatoria(fim);
        if (seguinte >= 0) { iniciarAnim(seguinte); break; }                  // sequencia obrigatoria (sem pausa)
        animAtual = -1;
        if (!eraPausa) pausasRestantes = PAUSAS_ENTRE_ACOES_MIN + random(PAUSAS_ENTRE_ACOES_MAX - PAUSAS_ENTRE_ACOES_MIN + 1);
      }
      if (animAtual < 0) {
        if (processarPedido(agora)) break;                                     // toque (ou outro pedido externo) tem a vez antes das pausas e do sorteio
        bool horaDeDormir = (SONO_APOS_TODAS_ACOES && cicloCompleto()) || (agora - inicioCiclo >= SONO_APOS_TEMPO_MS);
        if (USAR_MODO_SLEEP && horaDeDormir) {                                 // todas as acoes passaram (ou 1 hora): dorme
          estado = E_DORMINDO; sonoDesde = agora; gMotivoSono = 0; iniciarAnim(A_DORMIR);
        } else if (!USAR_MODO_SLEEP && horaDeDormir) {
          resetarCiclo(agora);                                                 // sem sleep: so recomeca a contagem
        } else if (modoAutomatico) {
          if (pausasRestantes > 0) {                                           // PAUSA entre as acoes
            pausasRestantes--;
            ultimaPausa = sortearPausa();
            iniciarAnim(ultimaPausa);
          } else {                                                             // proxima ACAO
            int8_t esc = USAR_NECESSIDADES ? escolherAcaoContextual(agora, false) : -1;   // 1) a necessidade mais urgente
            if (esc < 0) { esc = sortearAnim(); gMotivoNec = MOTIVO_RODIZIO; }  // 2) senao, o rodizio normal
            ultimaSorteada = esc;
            iniciarEscolha(esc, agora);
          }
        }
      }
      break;

    case E_VAZIO:
      if (terminou && animAtual == A_PERSIANA_DESCE) { animAtual = -1; vazioDesde = agora; }
      else if (animAtual < 0 && agora - vazioDesde >= VAZIO_ESPERA_MS) iniciarAnim(A_PERSIANA_SOBE);
      else if (terminou && animAtual == A_PERSIANA_SOBE) {
        estado = E_VIVENDO;
        if (gSaida >= 2) iniciarAnim(A_ENTRANDO);                              // saiu pelo topo/fundo: entra pela escotilha (item 27)
        else { animAtual = -1; pausasRestantes = 1; }
      }
      break;

    case E_DORMINDO:                                                           // dorme em loop (a tela NUNCA apaga)
      {
        bool acorda = (SONO_DURACAO_MS > 0 && agora - sonoDesde >= SONO_DURACAO_MS);          // tempo maximo dormindo
        if (gMotivoSono == 1 && agora - sonoDesde >= SONO_MIN_MS && gNec[NEC_SONO] <= SONO_NIVEL_ACORDAR) acorda = true;   // dormiu por necessidade: acorda descansado
        if (acorda) { estado = E_VIVENDO; resetarCiclo(agora); pausasRestantes = 1; iniciarAnim(A_ACORDAR); }   // acorda sozinho e comeca um novo ciclo
      }
      break;
  }
}

// Alguem interagiu: registra e acorda o Slim se estiver dormindo. Retorna true se acordou.
bool registrarAtividade() {
  ultimaAtividade = millis();
  gPedido = PEDIDO_NENHUM;                       // um pedido que estava na fila perde o sentido ao acordar/reiniciar
  if (estado == E_DORMINDO) { estado = E_VIVENDO; resetarCiclo(millis()); pausasRestantes = 1; iniciarAnim(A_ACORDAR); return true; }
  return false;
}

// ---- interacao pelo painel: comida e objetos ----
// Retorno: 0 ok | 1 ocupado | 2 dormindo (ele acorda; tente de novo) | 3 cubo vazio | 4 item invalido
uint8_t iniciarInteracao(uint8_t tipo, float x, float y, float vx, float vy) {
  if (tipo >= IT_TOTAL) return 4;
  if (estado == E_DORMINDO) { registrarAtividade(); return 2; }
  if (estado == E_VAZIO) return 3;
  if (animAtual == A_COMER || animAtual == A_OBJETO) return 1;
  ultimaAtividade = millis();
  if (itemEhComida(tipo)) {
    prepararComida(tipo, x, y, vx, vy);
    if (gI.reacao == REA_RECUSA) gCochilar = true; else { gBarriga++; gBarrigaUlt = millis(); necAplicar(NEC_FOME, -FOME_POR_COMIDA); necAplicar(NEC_ENERGIA, 5.0f); }
    iniciarAnim(A_COMER);
  } else { prepararObjeto(tipo, x, y, vx, vy); iniciarAnim(A_OBJETO); }
  return 0;
}
// jogada "padrao" (sem posicao escolhida): comida cai do alto perto do Slim; objeto vem de um dos lados
uint8_t iniciarInteracaoPadrao(uint8_t tipo) {
  if (itemEhComida(tipo)) return iniciarInteracao(tipo, LARGURA / 2 + (random(2) ? 1 : -1) * (30 + random(18)), -10, 0, 0);   //Mexa aqui para mudar de onde a comida cai
  bool daEsq = random(2);
  return iniciarInteracao(tipo, daEsq ? 8 : LARGURA - 8, 62 + random(20), daEsq ? 170 : -170, -50);                          //Mexa aqui para mudar a forca e a altura do arremesso padrao
}
void removerItem() {                                       // tira o item do cubo e interrompe a interacao
  if (animAtual == A_COMER || animAtual == A_OBJETO) { gI.ativo = false; gCochilar = false; animAtual = -1; pausasRestantes = 1; }
}
void resetarSlim() {                                       // "reset total": zera comida, historico, ciclo de acoes e recomeca acordando
  gI.ativo = false; gBarriga = 0; gCochilar = false; gSaida = -1; histTotal = 0; histIdx = 0; infoExtraAte = 0;
  modoAutomatico = true; estado = E_VIVENDO; resetarCiclo(millis()); pausasRestantes = 1; ultimaAtividade = millis();
  necIniciar();
  iniciarAnim(A_ACORDAR);
}

void executarAnim(int8_t id) {                  // forca uma animacao (usado pela serial, toque e acelerometro)
  if (id < 0 || id >= A_TOTAL) return;
  if (id == A_COMER)  { iniciarInteracaoPadrao(IT_ROSQUINHA); return; }   // as interacoes precisam de um item
  if (id == A_OBJETO) { iniciarInteracaoPadrao(IT_BOLA); return; }
  if (registrarAtividade()) return;
  if (estado == E_VAZIO) estado = E_VIVENDO;
  iniciarAnim(id);
}

// Texto que aparece na caixa de info
void descreverAcao(const char*& cat, const char*& nome) {
  if (estado == E_VAZIO && animAtual < 0) { cat = "SISTEMA"; nome = "Cubo vazio"; return; }
  if (estado == E_DORMINDO && animAtual == A_DORMIR) { cat = "SISTEMA"; nome = "Modo sleep... Zzz"; return; }   //Mexa aqui para mudar o texto do modo sleep
  if (animAtual >= 0) { cat = ANIMS[animAtual].cat; nome = ANIMS[animAtual].nome; return; }
  cat = "PAUSA"; nome = "Parado";
}
// o que aparece na caixa de info: texto temporario (endereco, recado) ou a acao atual
void descreverEstado(const char*& cat, const char*& nome) {
  if (millis() < infoExtraAte) { cat = infoExtraCat; nome = infoExtraTxt; return; }
  descreverAcao(cat, nome);
}

// ======================================================================
// 10B. WI-FI E AMBIENTE WEB  (FASE 2)
//
//  COMO FUNCIONA:
//   1. Ao ligar, o cubo tenta entrar na rede da sua casa (WIFI_CASA_SSID / WIFI_CASA_SENHA, secao 1).
//   2. Se nao conseguir em REDE_TEMPO_TENTATIVA_MS, ele cria a PROPRIA rede (AP_SSID) e continua
//      tentando a rede de casa. Quando a rede de casa volta, a rede propria desliga.
//   3. O endereco do painel aparece na CAIXA DE INFO (e na serial). Abra no navegador do celular:
//        rede de casa  -> o numero (IP) mostrado na caixa, ou http://cubeworld.local
//        rede propria  -> http://192.168.4.1
//   4. O painel pede usuario e senha (PAINEL_USUARIO / SENHA_PAINEL).
//   A pagina do painel esta no fim desta secao (PAGINA_PAINEL). Para mudar o visual, edite o CSS dela.
// ======================================================================
WebServer servidor(80);
enum RedeEstado { REDE_DESLIGADA, REDE_TENTANDO, REDE_CASA, REDE_AP };
RedeEstado redeEstado = REDE_DESLIGADA;
uint32_t redeInicio = 0, redeCaiuEm = 0;
String   redeSsid, redeSenha;              // rede de casa (a do codigo, ou a salva pela pagina)

bool horaValida() { return time(nullptr) > 1700000000L; }   // true depois que a hora da internet (NTP) chegou

// ---- ajustes que podem ser mudados ao vivo pelo painel (ficam salvos na memoria do ESP32) ----
void carregarAjustes() {
  USAR_MODO_SLEEP          = prefsSom.getUChar("sleep", USAR_MODO_SLEEP ? 1 : 0) != 0;
  USAR_NECESSIDADES        = prefsSom.getUChar("necOn", USAR_NECESSIDADES ? 1 : 0) != 0;
  NEC_LIMIAR_AUTO          = prefsSom.getUChar("limAuto", (uint8_t)NEC_LIMIAR_AUTO);
  NEC_LIMIAR_TOQUE         = prefsSom.getUChar("limToque", (uint8_t)NEC_LIMIAR_TOQUE);
  gDistOn                  = prefsSom.getUChar("dOn", gDistOn ? 1 : 0) != 0;
  DIST_PRESENCA_MM         = prefsSom.getUShort("dPres", DIST_PRESENCA_MM);
  DIST_PERTO_MM            = prefsSom.getUShort("dPerto", DIST_PERTO_MM);
  DIST_INTERVALO_S         = prefsSom.getUShort("dInt", DIST_INTERVALO_S);
  SONO_APOS_TEMPO_MS       = prefsSom.getUShort("aposMin", (uint16_t)(SONO_APOS_TEMPO_MS / 60000UL)) * 60000UL;
  SONO_DURACAO_MS          = prefsSom.getUShort("sonoMin", (uint16_t)(SONO_DURACAO_MS / 60000UL)) * 60000UL;
  PAUSAS_ENTRE_ACOES_MIN   = prefsSom.getUChar("pMin", PAUSAS_ENTRE_ACOES_MIN);
  PAUSAS_ENTRE_ACOES_MAX   = prefsSom.getUChar("pMax", PAUSAS_ENTRE_ACOES_MAX);
  CHANCE_SAIR_PELA_PORTA   = prefsSom.getUChar("porta", CHANCE_SAIR_PELA_PORTA);
  if (PAUSAS_ENTRE_ACOES_MAX < PAUSAS_ENTRE_ACOES_MIN) PAUSAS_ENTRE_ACOES_MAX = PAUSAS_ENTRE_ACOES_MIN;
}

String jsonEsc(const char* s) {            // protege aspas e caracteres de controle para o JSON
  String r;
  for (; *s; s++) { char c = *s; if (c == '"' || c == '\\') { r += '\\'; r += c; } else if ((uint8_t)c < 0x20) r += ' '; else r += c; }
  return r;
}

String horaTexto(time_t epoch, uint32_t ms) {   // "12:34:56" (hora real) ou "~mm:ss" (tempo desde que ligou)
  char b[16];
  if (epoch > 1700000000L) { struct tm tm; localtime_r(&epoch, &tm); snprintf(b, sizeof(b), "%02d:%02d:%02d", tm.tm_hour, tm.tm_min, tm.tm_sec); }
  else snprintf(b, sizeof(b), "~%02lu:%02lu", (unsigned long)(ms / 60000UL), (unsigned long)((ms / 1000UL) % 60));
  return String(b);
}

bool autorizado() {                         // pede usuario e senha do painel
  if (!servidor.authenticate(PAINEL_USUARIO, SENHA_PAINEL)) { servidor.requestAuthentication(); return false; }
  return true;
}
void responderJson(const String& j) { servidor.sendHeader("Cache-Control", "no-store"); servidor.send(200, "application/json", j); }
void responderOk(bool ok) { responderJson(ok ? "{\"ok\":1}" : "{\"ok\":0}"); }

// ---- rotas da API (o painel conversa com o cubo por aqui) ----
void hEstado() {
  if (!autorizado()) return;
  const char *cat, *nome;
  descreverAcao(cat, nome);
  const char* est = (estado == E_VIVENDO) ? "vivendo" : (estado == E_VAZIO ? "cubo vazio" : "dormindo");
  const char* modoRede = (redeEstado == REDE_CASA) ? "casa" : (redeEstado == REDE_AP ? "ap" : (redeEstado == REDE_TENTANDO ? "conectando" : "off"));
  String ip = (redeEstado == REDE_AP) ? WiFi.softAPIP().toString() : (WiFi.status() == WL_CONNECTED ? WiFi.localIP().toString() : String(""));
  String j; j.reserve(3300);
  j += "{\"v\":\"" VERSAO_CODIGO "\",\"acao\":{\"id\":"; j += (int)animAtual;
  j += ",\"nome\":\""; j += jsonEsc(nome); j += "\",\"cat\":\""; j += jsonEsc(cat); j += "\"}";
  j += ",\"est\":\""; j += est; j += "\",\"auto\":"; j += modoAutomatico ? 1 : 0;
  j += ",\"vol\":"; j += (int)volumeNivel;
  j += ",\"barriga\":"; j += (int)gBarriga;
  j += ",\"item\":"; j += (gI.ativo && (animAtual == A_COMER || animAtual == A_OBJETO)) ? (int)gI.tipo : -1;
  j += ",\"hora\":\""; j += horaTexto(time(nullptr), millis()); j += "\"";
  j += ",\"info\":\""; j += (millis() < infoExtraAte && !strcmp(infoExtraCat, "RECADO")) ? jsonEsc(infoExtraTxt) : String(""); j += "\"";
  j += ",\"rede\":{\"modo\":\""; j += modoRede; j += "\",\"ssid\":\""; j += jsonEsc(redeSsid.c_str());
  j += "\",\"ip\":\""; j += ip; j += "\",\"rssi\":"; j += (WiFi.status() == WL_CONNECTED ? WiFi.RSSI() : 0); j += "}";
  j += ",\"aj\":{\"sono\":"; j += USAR_MODO_SLEEP ? 1 : 0;
  j += ",\"aposMin\":"; j += (unsigned long)(SONO_APOS_TEMPO_MS / 60000UL);
  j += ",\"sonoMin\":"; j += (unsigned long)(SONO_DURACAO_MS / 60000UL);
  j += ",\"pMin\":"; j += (int)PAUSAS_ENTRE_ACOES_MIN; j += ",\"pMax\":"; j += (int)PAUSAS_ENTRE_ACOES_MAX;
  j += ",\"porta\":"; j += (int)CHANCE_SAIR_PELA_PORTA; j += "}";
  j += ",\"nec\":[";                                          // necessidades (secao 10A)
  for (uint8_t i = 0; i < NEC_TOTAL; i++) { if (i) j += ","; j += (int)(gNec[i] + 0.5f); }
  j += "],\"necOn\":"; j += USAR_NECESSIDADES ? 1 : 0;
  j += ",\"motivo\":{\"n\":"; j += (int)gMotivoNec; j += ",\"p\":"; j += (int)(gMotivoPont + 0.5f); j += "}";
  j += ",\"fila\":"; j += (int)gPedido;
  j += ",\"lim\":{\"auto\":"; j += (int)NEC_LIMIAR_AUTO; j += ",\"toque\":"; j += (int)NEC_LIMIAR_TOQUE; j += "}";
  j += ",\"dist\":{\"usa\":"; j += USAR_SENSOR_DISTANCIA ? 1 : 0; j += ",\"lib\":"; j += TEM_LIB_VL53L0X;   // sensor de distancia (secao 11B)
  j += ",\"ok\":"; j += gDistPronto ? 1 : 0; j += ",\"on\":"; j += gDistOn ? 1 : 0;
  j += ",\"mm\":"; j += (int)gDistMm; j += ",\"pres\":"; j += gDistPresente ? 1 : 0; j += ",\"zona\":"; j += (int)gDistZona;
  j += ",\"ev\":"; j += (int)gDistEvento; j += ",\"evS\":"; j += (int)((millis() - gDistEventoEm) / 1000UL);
  j += ",\"pM\":"; j += (int)DIST_PRESENCA_MM; j += ",\"pP\":"; j += (int)DIST_PERTO_MM; j += ",\"int\":"; j += (int)DIST_INTERVALO_S; j += "}";
  j += ",\"hist\":[";
  uint8_t n = histTotal < 12 ? histTotal : 12;
  for (uint8_t i = 0; i < n; i++) {
    const ItemHist& h = hist[(histIdx + HIST_MAX - 1 - i) % HIST_MAX];
    if (i) j += ",";
    j += "{\"h\":\""; j += horaTexto(h.epoch, h.t); j += "\",\"n\":\""; j += jsonEsc(ANIMS[h.id].nome); j += "\"}";
  }
  j += "]}";
  responderJson(j);
}

void hAcoes() {
  if (!autorizado()) return;
  String j = "[";
  for (uint8_t i = 0; i < A_TOTAL; i++) {
    if (i) j += ",";
    j += "{\"id\":"; j += (int)i; j += ",\"nome\":\""; j += jsonEsc(ANIMS[i].nome); j += "\",\"cat\":\""; j += jsonEsc(ANIMS[i].cat); j += "\"}";
  }
  j += "]";
  responderJson(j);
}
void hAcao()    { if (!autorizado()) return; int id = servidor.arg("id").toInt(); bool ok = servidor.hasArg("id") && id >= 0 && id < A_TOTAL; if (ok) { gMotivoNec = MOTIVO_MANUAL; executarAnim(id); } responderOk(ok); }
void hAuto()    { if (!autorizado()) return; modoAutomatico = servidor.arg("v").toInt() != 0; registrarAtividade(); responderOk(true); }
void hVolume()  { if (!autorizado()) return; bool ok = servidor.hasArg("n"); if (ok) definirVolume(servidor.arg("n").toInt()); responderOk(ok); }
// /api/nec  -> controla as necessidades pelo painel
//   ?n=0..5&v=0..100 define o valor de uma necessidade (0 fome, 1 sono, 2 higiene, 3 energia, 4 diversao, 5 exercicio)
//   ?reset=1 volta aos valores iniciais | ?on=0/1 liga/desliga o sistema | ?limAuto=..&limToque=.. (ficam salvos)
void hNec() {
  if (!autorizado()) return;
  bool ok = false;
  if (servidor.hasArg("n") && servidor.hasArg("v")) {
    int n = servidor.arg("n").toInt();
    if (n >= 0 && n < NEC_TOTAL) { gNec[n] = (float)constrain(servidor.arg("v").toInt(), 0, 100); ok = true; }
  }
  if (servidor.hasArg("reset")) { necIniciar(); ok = true; }
  if (servidor.hasArg("on")) { USAR_NECESSIDADES = servidor.arg("on").toInt() != 0; prefsSom.putUChar("necOn", USAR_NECESSIDADES ? 1 : 0); ok = true; }
  if (servidor.hasArg("limAuto"))  { int v = constrain(servidor.arg("limAuto").toInt(), 20, 100);  NEC_LIMIAR_AUTO = (float)v;  prefsSom.putUChar("limAuto", v);  ok = true; }
  if (servidor.hasArg("limToque")) { int v = constrain(servidor.arg("limToque").toInt(), 10, 100); NEC_LIMIAR_TOQUE = (float)v; prefsSom.putUChar("limToque", v); ok = true; }
  responderOk(ok);
}
// /api/dist  -> sensor de distancia pelo painel
//   ?on=0/1 liga/desliga a reacao | ?pres=200..1500 (mm) | ?perto=50..1000 (mm) | ?int=1..600 (s)  (ficam salvos)
//   ?sim=aprox | ?sim=afasta  simula alguem chegando/saindo (para testar sem o sensor)
bool simularDistancia(bool aproximou);                           // (definida na secao 11B)
void hDist() {
  if (!autorizado()) return;
  bool ok = false;
  if (servidor.hasArg("on"))    { gDistOn = servidor.arg("on").toInt() != 0; prefsSom.putUChar("dOn", gDistOn ? 1 : 0); ok = true; }
  if (servidor.hasArg("pres"))  { int v = constrain(servidor.arg("pres").toInt(), 200, 1500); DIST_PRESENCA_MM = (uint16_t)v; prefsSom.putUShort("dPres", (uint16_t)v); ok = true; }
  if (servidor.hasArg("perto")) { int v = constrain(servidor.arg("perto").toInt(), 50, 1000); DIST_PERTO_MM = (uint16_t)v; prefsSom.putUShort("dPerto", (uint16_t)v); ok = true; }
  if (DIST_PERTO_MM > DIST_PRESENCA_MM) { DIST_PERTO_MM = DIST_PRESENCA_MM; prefsSom.putUShort("dPerto", DIST_PERTO_MM); }
  if (servidor.hasArg("int"))   { int v = constrain(servidor.arg("int").toInt(), 1, 600); DIST_INTERVALO_S = (uint16_t)v; prefsSom.putUShort("dInt", (uint16_t)v); ok = true; }
  if (servidor.hasArg("sim")) {                                    // simula chegada/saida: avisa o porque quando nao da para fazer
    String q = servidor.arg("sim");
    if (q == "aprox" || q == "afasta") {
      if (estado == E_DORMINDO)     { responderJson("{\"ok\":0,\"msg\":\"O Slim está dormindo (a distância não o acorda). Acorde-o antes.\"}"); return; }
      if (estado == E_VAZIO)        { responderJson("{\"ok\":0,\"msg\":\"O cubo está vazio agora. Espere o Slim voltar.\"}"); return; }
      if (!simularDistancia(q == "aprox")) { responderJson("{\"ok\":0,\"msg\":\"Já há um pedido esperando a vez. Aguarde o Slim reagir.\"}"); return; }
      ok = true;
    }
  }
  responderOk(ok);
}
void hAcordar() { if (!autorizado()) return; registrarAtividade(); responderOk(true); }
void hDormir()  { if (!autorizado()) return; if (estado == E_VIVENDO) { estado = E_DORMINDO; sonoDesde = millis(); gMotivoSono = 0; iniciarAnim(A_DORMIR); } responderOk(true); }
void aoToque(uint32_t agora);                                  // (definida na secao 11)
void hToque()   { if (!autorizado()) return; aoToque(millis()); responderOk(true); }     // simula um toque (testes e painel)
void hRecado() {                                              // texto na caixa de info (o Slim acena antes)
  if (!autorizado()) return;
  String t = servidor.arg("texto"); t.trim();
  bool ok = t.length() > 0;
  if (ok) {
    if (t.length() > 60) t = t.substring(0, 60);
    mostrarInfo("RECADO", t.c_str(), RECADO_DURACAO_MS);
    executarAnim(A_ACENAR);
  }
  responderOk(ok);
}
void hAjustes() {                                             // ajustes ao vivo (ficam salvos)
  if (!autorizado()) return;
  if (servidor.hasArg("sono"))    { USAR_MODO_SLEEP = servidor.arg("sono").toInt() != 0; prefsSom.putUChar("sleep", USAR_MODO_SLEEP ? 1 : 0); }
  if (servidor.hasArg("aposMin")) { int v = constrain(servidor.arg("aposMin").toInt(), 1, 600); SONO_APOS_TEMPO_MS = v * 60000UL; prefsSom.putUShort("aposMin", v); }
  if (servidor.hasArg("sonoMin")) { int v = constrain(servidor.arg("sonoMin").toInt(), 0, 600); SONO_DURACAO_MS = v * 60000UL; prefsSom.putUShort("sonoMin", v); }
  if (servidor.hasArg("pMin"))    { PAUSAS_ENTRE_ACOES_MIN = constrain(servidor.arg("pMin").toInt(), 0, 5); prefsSom.putUChar("pMin", PAUSAS_ENTRE_ACOES_MIN); }
  if (servidor.hasArg("pMax"))    { PAUSAS_ENTRE_ACOES_MAX = constrain(servidor.arg("pMax").toInt(), 0, 5); prefsSom.putUChar("pMax", PAUSAS_ENTRE_ACOES_MAX); }
  if (servidor.hasArg("porta"))   { CHANCE_SAIR_PELA_PORTA = constrain(servidor.arg("porta").toInt(), 0, 100); prefsSom.putUChar("porta", CHANCE_SAIR_PELA_PORTA); }
  if (PAUSAS_ENTRE_ACOES_MAX < PAUSAS_ENTRE_ACOES_MIN) PAUSAS_ENTRE_ACOES_MAX = PAUSAS_ENTRE_ACOES_MIN;
  resetarCiclo(millis());
  responderOk(true);
}
void hWifi() {                                                // troca a rede de casa pela pagina (sem mexer no codigo)
  if (!autorizado()) return;
  String ssid = servidor.arg("ssid"), senha = servidor.arg("senha");
  bool ok = ssid.length() > 0 && ssid.length() <= 32 && senha.length() <= 63;
  if (ok) {
    prefsSom.putString("ssid", ssid); prefsSom.putString("senha", senha);
    redeSsid = ssid; redeSenha = senha;
  }
  responderOk(ok);
  if (ok) {
    delay(300);
    WiFi.disconnect(); WiFi.begin(redeSsid.c_str(), redeSenha.c_str());
    redeEstado = REDE_TENTANDO; redeInicio = millis();
    mostrarInfo("WI-FI", "Conectando...", 8000);
  }
}

void hItem() {                                                // joga uma comida ou um objeto no cubo (aba Interagir)
  if (!autorizado()) return;
  int tipo = servidor.hasArg("tipo") ? servidor.arg("tipo").toInt() : -1;
  if (tipo < 0 || tipo >= IT_TOTAL) { responderJson("{\"ok\":0,\"erro\":\"tipo\"}"); return; }
  uint8_t r;
  if (servidor.hasArg("x")) {
    float x = constrain(servidor.arg("x").toFloat(), 4, LARGURA - 4), y = constrain(servidor.arg("y").toFloat(), -20, CHAO_Y);
    float vx = constrain(servidor.arg("vx").toFloat(), -400, 400), vy = constrain(servidor.arg("vy").toFloat(), -400, 400);
    r = iniciarInteracao(tipo, x, y, vx, vy);
  } else r = iniciarInteracaoPadrao(tipo);
  static const char* const erros[] = { "", "ocupado", "dormindo", "vazio", "tipo" };
  if (r == 0) responderOk(true); else responderJson(String("{\"ok\":0,\"erro\":\"") + erros[r] + "\"}");
}
void hRemoverItem() { if (!autorizado()) return; removerItem(); responderOk(true); }
void hResetar()     { if (!autorizado()) return; resetarSlim(); responderOk(true); }

// ---- atualizar o firmware pela pagina (OTA) ----
bool otaAutorizado = false;
void hUpdateFim() {
  if (!otaAutorizado) { servidor.requestAuthentication(); return; }
  bool falhou = Update.hasError();
  servidor.sendHeader("Connection", "close");
  servidor.send(200, "text/plain", falhou ? "FALHOU: tente de novo" : "Atualizado! O cubo vai reiniciar...");
  delay(600);
  if (!falhou) ESP.restart();
}
void hUpdateArquivo() {
  HTTPUpload& up = servidor.upload();
  if (up.status == UPLOAD_FILE_START) {
    otaAutorizado = servidor.authenticate(PAINEL_USUARIO, SENHA_PAINEL);
    if (!otaAutorizado) return;
    mostrarInfo("ATUALIZANDO", "Nao desligue!", 120000);
    desenharInfo("ATUALIZANDO", "Nao desligue!"); enviarParaTela();
    Update.begin(UPDATE_SIZE_UNKNOWN);
  } else if (up.status == UPLOAD_FILE_WRITE) {
    if (otaAutorizado) Update.write(up.buf, up.currentSize);
  } else if (up.status == UPLOAD_FILE_END) {
    if (otaAutorizado) Update.end(true);
  }
}

// ---- pagina do painel, manifesto e icone (para "Adicionar a tela inicial") ----
const char PAGINA_PAINEL[] PROGMEM = R"rawliteral(<!doctype html><html lang="pt-br"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,viewport-fit=cover">
<meta name="theme-color" content="#191e19"><link rel="manifest" href="/manifest.json"><link rel="icon" href="/icone.svg">
<title>CubeWorld · Slim</title>
<style>
/* CORES E ESTILO DA PAGINA - Mexa aqui para mudar o visual do painel */
:root{--bg:#c4ceb8;--fg:#191e19;--mid:#6e7869;--card:#d6dfcb;--on:#2f5d3a}
*{box-sizing:border-box}
body{margin:0;font-family:system-ui,-apple-system,Arial,sans-serif;background:var(--bg);color:var(--fg);padding-bottom:40px}
header{background:var(--fg);color:var(--bg);padding:12px 14px;display:flex;justify-content:space-between;align-items:center;position:sticky;top:0;z-index:5}
header b{font-size:18px}#conn{font-size:12px;opacity:.8}
main{max-width:640px;margin:0 auto;padding:10px}
.card{background:var(--card);border:2px solid var(--fg);border-radius:10px;padding:12px;margin:10px 0}
h2{font-size:13px;letter-spacing:.08em;text-transform:uppercase;margin:0 0 8px;color:var(--mid)}
#cat{font-size:12px;letter-spacing:.1em;color:var(--mid)}#nome{font-size:26px;font-weight:700;margin:2px 0}#sub{font-size:13px}
.row{display:flex;gap:8px;flex-wrap:wrap}
button,.btn{font:inherit;background:var(--bg);color:var(--fg);border:2px solid var(--fg);border-radius:8px;padding:10px 12px;cursor:pointer;flex:1 1 auto;min-height:44px}
button:active{background:var(--fg);color:var(--bg)}
button.on{background:var(--fg);color:var(--bg)}
.grid{display:grid;grid-template-columns:repeat(auto-fill,minmax(140px,1fr));gap:8px}
.grid button{font-size:14px;padding:8px}
input,select{font:inherit;padding:10px;border:2px solid var(--fg);border-radius:8px;background:#fff;width:100%}
label{display:block;font-size:13px;margin:8px 0 2px}
details summary{cursor:pointer;font-weight:700;padding:4px 0}
ul{list-style:none;margin:0;padding:0}li{padding:4px 0;border-bottom:1px dashed var(--mid);font-size:14px;display:flex;justify-content:space-between}
li span{color:var(--mid)}
#msg{position:fixed;left:0;right:0;bottom:0;background:var(--fg);color:var(--bg);padding:10px;text-align:center;display:none}
progress{width:100%}
[hidden]{display:none!important}
nav{display:flex;gap:6px;padding:8px 10px;background:var(--bg);position:sticky;top:46px;z-index:4;max-width:640px;margin:0 auto}
nav button{padding:8px;min-height:40px;font-weight:700}
.it{font-size:30px;padding:6px 2px;min-height:56px;touch-action:none;user-select:none;-webkit-user-select:none;cursor:grab;line-height:1}
.it small{display:block;font-size:10px;font-weight:400;margin-top:2px}
#ghost{position:fixed;font-size:44px;pointer-events:none;transform:translate(-50%,-50%);z-index:20}
#mini{width:100%;max-width:384px;aspect-ratio:1;display:block;margin:0 auto;border:3px solid var(--fg);border-radius:6px;image-rendering:pixelated;touch-action:none}
#barriga{font-size:14px;margin:6px 0}
.nrow{margin:12px 0}.nrow b{display:flex;justify-content:space-between;font-size:14px;margin-bottom:3px}.nrow small{font-weight:400;color:var(--mid)}
.nb{height:14px;border:2px solid var(--fg);border-radius:7px;background:var(--bg);overflow:hidden}.nb>i{display:block;height:100%;background:var(--on);transition:width .6s}
.nb.urg>i{background:#9b2c2c}
input[type=range]{padding:0;border:0;background:transparent;min-height:28px;accent-color:var(--on)}input[type=checkbox]{accent-color:var(--on)}
</style></head><body>
<header><b>CubeWorld · Slim</b><span id="conn">conectando…</span></header>
<nav id="tabs"><button data-tab="controle" class="on">🎮 Controle</button><button data-tab="interagir">🍩 Interagir</button><button data-tab="nec">🧠 Necessidades</button><button data-tab="ajustes">⚙️ Ajustes</button></nav>
<main>
<div class="card"><div id="cat">—</div><div id="nome">…</div><div id="sub"></div></div>

<div class="tab" id="tab-controle">
<div class="card"><h2>Controles</h2>
<div class="row"><button onclick="cmd('/api/acordar')">☀️ Acordar</button><button onclick="cmd('/api/dormir')">😴 Dormir</button><button id="bAuto" onclick="alterarAuto()">🤖 Automático</button></div>
<label>Volume dos sons</label>
<div class="row" id="vols"><button data-v="0">🔇 Mudo</button><button data-v="1">🔈 Baixo</button><button data-v="2">🔉 Médio</button><button data-v="3">🔊 Alto</button></div>
</div>

<div class="card"><h2>Ações do Slim</h2><div id="acoes"></div></div>

<div class="card"><h2>Recado na caixa de info</h2>
<div class="row"><input id="txt" maxlength="60" placeholder="Digite um recado para o Slim mostrar"><button onclick="enviarRecado()" style="flex:0 0 auto">Enviar</button></div></div>

<div class="card"><h2>Histórico</h2><ul id="hist"></ul></div>

</div>

<div class="tab" id="tab-interagir" hidden>
<div class="card"><h2>Mini-cubo</h2>
<canvas id="mini" width="128" height="128"></canvas>
<p style="font-size:13px;margin:8px 0 0">Arraste uma comida ou um objeto até o mini-cubo e solte. <b>Arremesse</b> com um movimento rápido do dedo, ou <b>toque</b> no item para o cubo escolher o lugar.</p></div>
<div class="card"><h2>Comidas</h2><div class="grid" id="comidas"></div><div id="barriga"></div></div>
<div class="card"><h2>Jogar objetos</h2><div class="grid" id="objetos"></div></div>
<div class="card"><h2>Limpeza</h2><div class="row"><button onclick="cmd('/api/removeritem')">🧹 Remover item</button><button onclick="resetarSlim()">🔄 Resetar o Slim</button></div></div>
</div>

<div class="tab" id="tab-nec" hidden>
<div class="card"><h2>Necessidades do Slim</h2><div id="necs"></div>
<p style="font-size:12px;margin:8px 0 0">Barra cheia = precisa (em <b>Energia</b>, cheia = descansado). Vermelho = urgente. Arraste a barra de baixo para mudar o valor e testar.</p></div>
<div class="card"><h2>Por que ele fez isso?</h2><div id="motivo" style="font-size:15px">—</div><div id="fila" style="font-size:13px;margin-top:4px"></div></div>
<div class="card"><h2>Controles</h2>
<label><input type="checkbox" id="nOn" style="width:auto"> Sistema de necessidades ligado (desligado = sorteio simples)</label>
<label>Limiar automático (a partir de quanto uma necessidade manda)</label><input type="number" id="nLimA" min="20" max="100">
<label>Limiar do toque (mais baixo = reage mais fácil ao toque)</label><input type="number" id="nLimT" min="10" max="100">
<div class="row" style="margin-top:10px"><button onclick="salvarNec()">Salvar</button><button onclick="cmd('/api/nec?reset=1')">🔄 Valores iniciais</button><button onclick="cmd('/api/toque')">👆 Simular toque</button></div></div>
<div class="card"><h2>Sensor de distância</h2>
<div id="dTxt" style="font-size:15px;margin-bottom:6px">—</div>
<div class="nb" id="dBar"><i id="dBi" style="width:0"></i></div>
<div id="dEv" style="font-size:13px;margin:6px 0 10px"></div>
<label><input type="checkbox" id="dOn" style="width:auto"> Reagir a quem chega e a quem sai</label>
<label>Presença até (mm): a partir daqui conta como "alguém perto"</label><input type="number" id="dPres" min="200" max="1500">
<label>Muito perto até (mm)</label><input type="number" id="dPerto" min="50" max="1000">
<label>Intervalo entre reações (s)</label><input type="number" id="dInt" min="1" max="600">
<div class="row" style="margin-top:10px"><button onclick="salvarDist()">Salvar</button><button onclick="cmd('/api/dist?sim=aprox')">👀 Simular chegada</button><button onclick="cmd('/api/dist?sim=afasta')">👋 Simular saída</button></div></div>
</div>

<div class="tab" id="tab-ajustes" hidden>
<details class="card" open><summary>⚙️ Ajustes ao vivo</summary>
<label><input type="checkbox" id="aSono" style="width:auto"> Modo sleep ligado (dorme depois de todas as ações)</label>
<label>Dorme depois de (minutos de ações)</label><input type="number" id="aApos" min="1" max="600">
<label>Dormir por (minutos, 0 = só acorda com interação)</label><input type="number" id="aDur" min="0" max="600">
<label>Pausas entre ações (mínimo)</label><input type="number" id="aPMin" min="0" max="5">
<label>Pausas entre ações (máximo)</label><input type="number" id="aPMax" min="0" max="5">
<label>Chance de sair pela porta sozinho (%)</label><input type="number" id="aPorta" min="0" max="100">
<div class="row" style="margin-top:10px"><button onclick="salvarAjustes()">Salvar ajustes</button></div></details>

<details class="card"><summary>📶 Wi-Fi</summary>
<div id="wifiInfo" style="font-size:14px"></div>
<label>Nome da rede da casa</label><input id="wSsid">
<label>Senha da rede da casa</label><input id="wSenha" type="password">
<div class="row" style="margin-top:10px"><button onclick="salvarWifi()">Salvar e reconectar</button></div></details>

<details class="card"><summary>⬆️ Atualizar firmware</summary>
<p style="font-size:14px">Arduino IDE → Sketch → <i>Exportar Binário Compilado</i> e escolha o arquivo <b>.bin</b> (sem "bootloader" nem "partitions").</p>
<input type="file" id="bin" accept=".bin"><div class="row" style="margin-top:10px"><button onclick="enviarBin()">Enviar e atualizar</button></div><progress id="prog" value="0" max="100" style="display:none"></progress></details>
</div>
</main><div id="msg"></div>
<script>
const $=id=>document.getElementById(id);
let acoes=[],ult=null;
function aviso(t){const m=$('msg');m.textContent=t;m.style.display='block';clearTimeout(aviso.t);aviso.t=setTimeout(()=>m.style.display='none',2500)}
async function cmd(u){try{const r=await fetch(u);const j=await r.json();aviso(j.ok?'Enviado ✔':(j.msg||'Não foi possível'));tick()}catch(e){aviso('Sem conexão com o cubo')}}
function montarAcoes(){const g={};acoes.forEach(a=>(g[a.cat]=g[a.cat]||[]).push(a));
 $('acoes').innerHTML=Object.keys(g).map(c=>`<h2 style="margin-top:12px">${c}</h2><div class="grid">`+g[c].map(a=>`<button onclick="cmd('/api/acao?id=${a.id}')">${a.nome}</button>`).join('')+'</div>').join('')}
function alterarAuto(){cmd('/api/auto?v='+(ult&&ult.auto?0:1))}
document.querySelectorAll('#vols button').forEach(b=>b.onclick=()=>cmd('/api/volume?n='+b.dataset.v));
function enviarRecado(){const t=$('txt').value.trim();if(!t)return;cmd('/api/recado?texto='+encodeURIComponent(t));$('txt').value=''}
function salvarAjustes(){cmd(`/api/ajustes?sono=${$('aSono').checked?1:0}&aposMin=${$('aApos').value}&sonoMin=${$('aDur').value}&pMin=${$('aPMin').value}&pMax=${$('aPMax').value}&porta=${$('aPorta').value}`)}
async function salvarWifi(){const b=new URLSearchParams({ssid:$('wSsid').value,senha:$('wSenha').value});
 try{const r=await fetch('/api/wifi',{method:'POST',body:b});const j=await r.json();aviso(j.ok?'Reconectando… a página pode cair, abra o novo endereço':'Dados inválidos')}catch(e){aviso('Reconectando…')}}
function enviarBin(){const f=$('bin').files[0];if(!f){aviso('Escolha o arquivo .bin');return}
 if(!confirm('Atualizar o firmware do cubo agora? Ele vai reiniciar.'))return;
 const x=new XMLHttpRequest();x.open('POST','/update');const p=$('prog');p.style.display='block';
 x.upload.onprogress=e=>{p.value=e.loaded*100/e.total};x.onload=()=>aviso(x.responseText);x.onerror=()=>aviso('Falha no envio');
 const d=new FormData();d.append('firmware',f);x.send(d)}
/* ---------- abas ---------- */
document.querySelectorAll('#tabs button').forEach(b=>b.onclick=()=>{document.querySelectorAll('#tabs button').forEach(x=>x.classList.toggle('on',x===b));
 document.querySelectorAll('.tab').forEach(t=>t.hidden=t.id!=='tab-'+b.dataset.tab)});
/* ---------- aba Interagir: comidas e objetos (a ordem tem de ser a mesma do cubo: ItemTipo no .ino) ---------- */
const ITENS=[{t:0,e:'🍩',n:'Rosquinha'},{t:1,e:'🍕',n:'Pizza'},{t:2,e:'🍌',n:'Banana'},{t:3,e:'🍦',n:'Sorvete'},{t:4,e:'🌶️',n:'Pimenta'},{t:5,e:'☕',n:'Café'},{t:6,e:'🥦',n:'Brócolis'},{t:7,e:'🎂',n:'Bolo'},
 {t:8,e:'⚽',n:'Bola'},{t:9,e:'🥧',n:'Torta'},{t:10,e:'🌸',n:'Flor'},{t:11,e:'✈️',n:'Avião'},{t:12,e:'🎈',n:'Balão'}];
const FORCA_ARREMESSO=0.35, VEL_MAX=380;   /* Mexa aqui: força do arremesso (maior = mais forte) e velocidade máxima */
function montarItens(){const mk=(l,el)=>{el.innerHTML=l.map(i=>`<button class="it" data-t="${i.t}">${i.e}<small>${i.n}</small></button>`).join('')};
 mk(ITENS.filter(i=>i.t<8),$('comidas'));mk(ITENS.filter(i=>i.t>=8),$('objetos'));
 document.querySelectorAll('.it').forEach(b=>b.addEventListener('pointerdown',ev=>iniciarDrag(ev,ITENS[+b.dataset.t])))}
const mini=$('mini'),mx=mini.getContext('2d');
function desenharMini(ponto){mx.fillStyle='#c4ceb8';mx.fillRect(0,0,128,128);mx.fillStyle='#191e19';mx.fillRect(0,109,128,2);
 mx.strokeStyle='#191e19';mx.lineWidth=2;mx.beginPath();mx.arc(64,52,8,0,7);mx.moveTo(64,60);mx.lineTo(64,86);mx.moveTo(64,66);mx.lineTo(52,80);mx.moveTo(64,66);mx.lineTo(76,80);mx.moveTo(64,86);mx.lineTo(55,108);mx.moveTo(64,86);mx.lineTo(73,108);mx.stroke();
 if(ponto){mx.fillStyle='#2f5d3a';mx.beginPath();mx.arc(ponto.x,ponto.y,4,0,7);mx.fill()}}
let drag=null;
function iniciarDrag(ev,it){ev.preventDefault();const g=document.createElement('div');g.id='ghost';g.textContent=it.e;document.body.appendChild(g);
 drag={it,g,pts:[],x0:ev.clientX,y0:ev.clientY};mover(ev);window.addEventListener('pointermove',mover);window.addEventListener('pointerup',soltar);window.addEventListener('pointercancel',soltar)}
function mover(ev){if(!drag)return;drag.g.style.left=ev.clientX+'px';drag.g.style.top=ev.clientY+'px';drag.pts.push({t:performance.now(),x:ev.clientX,y:ev.clientY});if(drag.pts.length>10)drag.pts.shift()}
function soltar(ev){window.removeEventListener('pointermove',mover);window.removeEventListener('pointerup',soltar);window.removeEventListener('pointercancel',soltar);
 const d=drag;drag=null;if(!d)return;d.g.remove();const r=mini.getBoundingClientRect(),k=128/r.width;
 const dentro=ev.clientX>=r.left&&ev.clientX<=r.right&&ev.clientY>=r.top&&ev.clientY<=r.bottom;
 const moveu=Math.hypot(ev.clientX-d.x0,ev.clientY-d.y0);
 if(!dentro){if(moveu<12)enviarItem(d.it.t,null);return}
 const x=(ev.clientX-r.left)*k,y=(ev.clientY-r.top)*k;let vx=0,vy=0;const agora=performance.now(),p=d.pts.filter(q=>agora-q.t<140);
 if(p.length>1){const a=p[0],b=p[p.length-1],dt=Math.max(b.t-a.t,16)/1000;vx=(b.x-a.x)*k/dt*FORCA_ARREMESSO;vy=(b.y-a.y)*k/dt*FORCA_ARREMESSO;
  const m=Math.hypot(vx,vy);if(m>VEL_MAX){vx*=VEL_MAX/m;vy*=VEL_MAX/m}if(m<25){vx=0;vy=0}}
 enviarItem(d.it.t,{x,y,vx,vy})}
async function enviarItem(t,p){let q='tipo='+t;if(p){q+=`&x=${p.x.toFixed(0)}&y=${p.y.toFixed(0)}&vx=${p.vx.toFixed(0)}&vy=${p.vy.toFixed(0)}`;desenharMini(p)}
 try{const j=await (await fetch('/api/item?'+q)).json();aviso(j.ok?'Enviado ✔':({ocupado:'O Slim ainda está ocupado',dormindo:'O Slim estava dormindo, acordando… tente de novo',vazio:'O cubo está vazio'}[j.erro]||'Não foi possível'));tick()}catch(e){aviso('Sem conexão com o cubo')}}
function resetarSlim(){if(confirm('Tem certeza que deseja resetar todas as ações do stick?'))cmd('/api/resetar')}
desenharMini();montarItens();
/* ---------- aba Necessidades (a ordem tem de ser a mesma do cubo: NEC_* no .ino) ---------- */
const NECS=[{e:'🍽️',n:'Fome'},{e:'😴',n:'Sono'},{e:'🛁',n:'Higiene',nota:'sem animação de banho ainda: só aparece aqui'},{e:'🔋',n:'Energia',inv:1},{e:'🎈',n:'Diversão'},{e:'💪',n:'Exercício'}];
function montarNecs(){$('necs').innerHTML=NECS.map((x,i)=>`<div class="nrow"><b><span>${x.e} ${x.n}${x.nota?` <small>(${x.nota})</small>`:''}</span><span id="nv${i}">–</span></b><div class="nb" id="nb${i}"><i id="ni${i}" style="width:0"></i></div><input type="range" min="0" max="100" id="ns${i}" oninput="$('nv${i}').textContent=this.value" onchange="cmd('/api/nec?n=${i}&v='+this.value)"></div>`).join('')}
function renderNec(e){if(!e.nec)return;e.nec.forEach((v,i)=>{const x=NECS[i],lim=e.lim.auto,urg=x.inv?v<25:v>=lim;
  $('ni'+i).style.width=v+'%';$('nb'+i).classList.toggle('urg',urg);
  if(document.activeElement!==$('ns'+i)){$('ns'+i).value=v;$('nv'+i).textContent=v}});
 const m=e.motivo,t=m.n<6?`${NECS[m.n].e} ${NECS[m.n].n} (${m.p})`:m.n===252?'👀 alguém se aproximou (sensor de distância)':m.n===251?'👋 alguém se afastou (sensor de distância)':m.n===254?'👋 interação social (toque sem necessidade urgente)':m.n===253?'🕹️ comando manual do painel':'🔁 rodízio normal (nenhuma necessidade pediu nada)';
 $('motivo').textContent='Última decisão: '+t;$('fila').textContent=e.fila?'⏳ Há um pedido de toque na fila, esperando a vez.':'';}
function renderDist(e){const d=e.dist;if(!d)return;
 let t;if(!d.usa)t='Sensor desligado no código (USAR_SENSOR_DISTANCIA).';else if(!d.lib)t='Biblioteca desligada no código (USAR_LIB_VL53L0X = 0): sensor desativado.';else if(!d.ok)t='Sensor não encontrado (GPIO 19/20, endereço 0x29).';
 else if(d.mm<0)t='Aguardando leitura…';else if(d.mm>=9999)t='Ninguém no alcance';else t=(d.zona==2?'👀 Muito perto: ':d.zona==1?'🙂 Alguém perto: ':'Mais longe: ')+d.mm+' mm';
 $('dTxt').textContent=t;const w=(d.ok&&d.mm>=0&&d.mm<1500)?Math.max(4,100-d.mm/15):0;$('dBi').style.width=w+'%';$('dBar').classList.toggle('urg',d.pres==1);
 $('dEv').textContent=(d.ev?(d.ev==1?'Última reação: alguém se aproximou':'Última reação: alguém se afastou')+' (há '+d.evS+' s)':'')+(e.fila?'  ⏳ pedido na fila: o Slim reage quando ficar livre':'');}
function salvarDist(){cmd(`/api/dist?on=${$('dOn').checked?1:0}&pres=${$('dPres').value}&perto=${$('dPerto').value}&int=${$('dInt').value}`)}
function salvarNec(){cmd(`/api/nec?on=${$('nOn').checked?1:0}&limAuto=${$('nLimA').value}&limToque=${$('nLimT').value}`)}
montarNecs();
let preenchido=false;
function render(e){ult=e;renderNec(e);renderDist(e);$('conn').textContent=e.hora+' · '+e.rede.modo.toUpperCase();
 $('cat').textContent=e.acao.cat;$('nome').textContent=e.info?e.info:e.acao.nome;
 $('sub').textContent='estado: '+e.est+' · versão '+e.v+(e.rede.ip?' · '+e.rede.ip:'');
 $('bAuto').classList.toggle('on',!!e.auto);
 $('barriga').textContent='Barriga: '+'🟢'.repeat(e.barriga)+'⚪'.repeat(Math.max(0,3-e.barriga))+(e.barriga>=3?' — cheio!':'')+(e.item>=0?' · item em cena: '+ITENS[e.item].n:'');
 document.querySelectorAll('#vols button').forEach(b=>b.classList.toggle('on',+b.dataset.v===e.vol));
 $('hist').innerHTML=e.hist.map(h=>`<li>${h.n}<span>${h.h}</span></li>`).join('')||'<li>—</li>';
 $('wifiInfo').textContent=e.rede.modo==='casa'?`Conectado em "${e.rede.ssid}" (${e.rede.ip}, sinal ${e.rede.rssi} dBm)`:e.rede.modo==='ap'?`Rede própria do cubo ativa (${e.rede.ip})`:'Sem conexão';
 if(!preenchido){preenchido=true;$('dOn').checked=!!e.dist.on;$('dPres').value=e.dist.pM;$('dPerto').value=e.dist.pP;$('dInt').value=e.dist.int;$('nOn').checked=!!e.necOn;$('nLimA').value=e.lim.auto;$('nLimT').value=e.lim.toque;$('aSono').checked=!!e.aj.sono;$('aApos').value=e.aj.aposMin;$('aDur').value=e.aj.sonoMin;$('aPMin').value=e.aj.pMin;$('aPMax').value=e.aj.pMax;$('aPorta').value=e.aj.porta;$('wSsid').value=e.rede.ssid||''}}
async function tick(){if(document.hidden)return;try{const r=await fetch('/api/estado');render(await r.json())}catch(e){$('conn').textContent='sem conexão'}}
(async()=>{try{acoes=await (await fetch('/api/acoes')).json();montarAcoes()}catch(e){}tick();setInterval(tick,700)})();
</script></body></html>
)rawliteral";
const char MANIFESTO[] PROGMEM = "{\"name\":\"CubeWorld Slim\",\"short_name\":\"Slim\",\"start_url\":\"/\",\"display\":\"standalone\",\"background_color\":\"#c4ceb8\",\"theme_color\":\"#191e19\",\"icons\":[{\"src\":\"/icone.svg\",\"sizes\":\"any\",\"type\":\"image/svg+xml\"}]}";
const char ICONE_SVG[] PROGMEM = "<svg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 128 128'><rect width='128' height='128' rx='22' fill='#c4ceb8'/><g fill='none' stroke='#191e19' stroke-width='5' stroke-linecap='round'><circle cx='64' cy='36' r='13'/><path d='M64 49V84M64 58L46 74M64 58L82 74M64 84L50 108M64 84L78 108'/></g><path d='M16 112H112' stroke='#191e19' stroke-width='4'/></svg>";

void registrarRotas() {
  servidor.on("/", HTTP_GET, []() { if (!autorizado()) return; servidor.send_P(200, "text/html; charset=utf-8", PAGINA_PAINEL); });
  servidor.on("/manifest.json", HTTP_GET, []() { servidor.send_P(200, "application/manifest+json", MANIFESTO); });
  servidor.on("/icone.svg", HTTP_GET, []() { servidor.send_P(200, "image/svg+xml", ICONE_SVG); });
  servidor.on("/api/estado", HTTP_GET, hEstado);
  servidor.on("/api/acoes", HTTP_GET, hAcoes);
  servidor.on("/api/acao", HTTP_GET, hAcao);
  servidor.on("/api/auto", HTTP_GET, hAuto);
  servidor.on("/api/volume", HTTP_GET, hVolume);
  servidor.on("/api/acordar", HTTP_GET, hAcordar);
  servidor.on("/api/dormir", HTTP_GET, hDormir);
  servidor.on("/api/toque", HTTP_GET, hToque);
  servidor.on("/api/nec", HTTP_GET, hNec);
  servidor.on("/api/dist", HTTP_GET, hDist);
  servidor.on("/api/recado", HTTP_GET, hRecado);
  servidor.on("/api/ajustes", HTTP_GET, hAjustes);
  servidor.on("/api/wifi", HTTP_POST, hWifi);
  servidor.on("/api/item", HTTP_GET, hItem);
  servidor.on("/api/removeritem", HTTP_GET, hRemoverItem);
  servidor.on("/api/resetar", HTTP_GET, hResetar);
  servidor.on("/update", HTTP_POST, hUpdateFim, hUpdateArquivo);
  servidor.onNotFound([]() { servidor.send(404, "text/plain", "nao encontrado"); });
}

// ---- conexao: rede de casa primeiro, rede propria como reserva ----
void redeConectou() {
  redeEstado = REDE_CASA; redeCaiuEm = 0;
  MDNS.begin(MDNS_NOME); MDNS.addService("http", "tcp", 80);
  configTime(FUSO_HORARIO_S, 0, "pool.ntp.org", "time.google.com");           // hora real (para a caixa de info)
  String ip = WiFi.localIP().toString();
  Serial.printf("Wi-Fi: conectado em \"%s\" | painel: http://%s  ou  http://%s.local | usuario: %s\n", redeSsid.c_str(), ip.c_str(), MDNS_NOME, PAINEL_USUARIO);
  mostrarInfo("WI-FI OK", ip.c_str(), 20000);                                  //Mexa aqui para alterar quanto tempo (ms) o endereco fica na caixa de info
}
void iniciarAP() {
  WiFi.mode(WIFI_AP_STA);
  WiFi.softAP(AP_SSID, SENHA_PAINEL);
  WiFi.begin(redeSsid.c_str(), redeSenha.c_str());                            // continua tentando a rede de casa
  redeEstado = REDE_AP;
  String msg = String("Rede ") + AP_SSID + "  http://192.168.4.1";
  Serial.printf("Wi-Fi: rede de casa indisponivel. REDE PROPRIA \"%s\" (senha %s) | painel: http://192.168.4.1\n", AP_SSID, SENHA_PAINEL);
  mostrarInfo("REDE PROPRIA", msg.c_str(), 40000);
}
void iniciarRede() {
  if (!USAR_WIFI) return;
  redeSsid  = prefsSom.getString("ssid", WIFI_CASA_SSID);
  redeSenha = prefsSom.getString("senha", WIFI_CASA_SENHA);
  WiFi.persistent(false);
  WiFi.mode(WIFI_STA);
  WiFi.setHostname(MDNS_NOME);
  WiFi.setAutoReconnect(true);
  WiFi.begin(redeSsid.c_str(), redeSenha.c_str());
  redeEstado = REDE_TENTANDO; redeInicio = millis();
  registrarRotas();
  servidor.begin();
  Serial.printf("Wi-Fi: conectando em \"%s\"...\n", redeSsid.c_str());
}
void atualizarRede(uint32_t agora) {
  switch (redeEstado) {
    case REDE_TENTANDO:
      if (WiFi.status() == WL_CONNECTED) redeConectou();
      else if (agora - redeInicio > REDE_TEMPO_TENTATIVA_MS) iniciarAP();
      break;
    case REDE_CASA:                                                           // caiu por mais de 1 minuto: liga a rede propria
      if (WiFi.status() != WL_CONNECTED) { if (!redeCaiuEm) redeCaiuEm = agora; else if (agora - redeCaiuEm > REDE_QUEDA_MS) iniciarAP(); }
      else redeCaiuEm = 0;
      break;
    case REDE_AP:                                                             // a rede de casa voltou: desliga a rede propria
      if (WiFi.status() == WL_CONNECTED) { WiFi.softAPdisconnect(true); WiFi.mode(WIFI_STA); redeConectou(); }
      break;
    default: break;
  }
}
void atualizarHoraInfo(uint32_t agora) {                                       // hora real na caixa de info (HH:MM)
  static uint32_t ultima = 0;
  if (agora - ultima < 1000) return;
  ultima = agora;
  if (horaValida()) { struct tm tm; time_t t = time(nullptr); localtime_r(&t, &tm); snprintf(gHoraInfo, sizeof(gHoraInfo), "%02d:%02d", tm.tm_hour, tm.tm_min); }
  else strcpy(gHoraInfo, "--:--");
}
void lerRede() {
  if (!USAR_WIFI) return;
  uint32_t agora = millis();
  atualizarRede(agora);
  atualizarHoraInfo(agora);
  servidor.handleClient();
}

// ======================================================================
// 11. CONTROLES
// ======================================================================
void listarAnimacoes() {
  Serial.println("\n=== CUBEWORLD V3 - SLIM ===  digite o numero + Enter");
  for (uint8_t i = 0; i < A_TOTAL; i++) Serial.printf("  %2d  %s\n", i, ANIMS[i].nome);
  Serial.println("   l = lista | a = automatico liga/desliga | s = sleep | w = acordar | toque = simula um toque | trans = liga/desliga a transicao suave | dist = sensor de distancia | nec = necessidades | i = monitor do acelerometro");
  Serial.println("   sons = lista de sons | som N = toca | vol 0..3 = volume | mudo");
}

bool debugIMU = DEBUG_ACELEROMETRO;

void lerSerial() {
  static String linha = "";
  while (Serial.available()) {
    char c = (char)Serial.read();
    if (c != '\n' && c != '\r') { linha += c; continue; }
    linha.trim();
    if (linha.length() == 0) { linha = ""; continue; }
    if (isDigit(linha[0])) executarAnim((int8_t)linha.toInt());
    else if (linha.startsWith("som ")) { int n = linha.substring(4).toInt(); if (n >= 0 && n < SOM_TOTAL) { Serial.printf("som %d: %s\n", n, SONS[n].nome); tocarSomId(n); } }   // testa um som
    else if (linha == "sons") listarSons();
    else if (linha.startsWith("vol ")) definirVolume(linha.substring(4).toInt());
    else if (linha == "mudo") definirVolume(0);
    else if (linha.startsWith("item ")) { int n = linha.substring(5).toInt(); if (n >= 0 && n < IT_TOTAL) Serial.printf("item %d: %s -> codigo %d\n", n, ITEM_NOME[n], iniciarInteracaoPadrao(n)); }
    else if (linha == "ip") {
      Serial.printf("Wi-Fi: %s | rede \"%s\" | IP %s | AP %s | painel: usuario %s\n",
        redeEstado == REDE_CASA ? "casa" : (redeEstado == REDE_AP ? "rede propria" : (redeEstado == REDE_TENTANDO ? "conectando" : "desligado")),
        redeSsid.c_str(), WiFi.localIP().toString().c_str(), WiFi.softAPIP().toString().c_str(), PAINEL_USUARIO);
      mostrarInfo("WI-FI", WiFi.status() == WL_CONNECTED ? WiFi.localIP().toString().c_str() : "192.168.4.1", 15000);
    }
    else if (linha == "nec") listarNecessidades();
    else if (linha == "dist") listarDistancia();
    else if (linha == "trans") { TRANSICAO_LIGADA = !TRANSICAO_LIGADA; Serial.println(TRANSICAO_LIGADA ? "transicao suave: LIGADA" : "transicao suave: desligada (cortes secos)"); }
    else if (linha == "dist aprox")  Serial.println(simularDistancia(true)  ? "aproximacao simulada (entrou na fila)" : "nao deu: o Slim esta dormindo/cubo vazio, ou ja ha um pedido na fila");
    else if (linha == "dist afasta") Serial.println(simularDistancia(false) ? "afastamento simulado (entrou na fila)" : "nao deu: o Slim esta dormindo/cubo vazio, ou ja ha um pedido na fila");
    else if (linha.startsWith("nec ")) {                                    // ex.: nec fome 95
      String resto = linha.substring(4); int sp = resto.indexOf(' ');
      if (sp > 0) {
        String nome = resto.substring(0, sp); nome.toLowerCase(); float v = (float)resto.substring(sp + 1).toInt();
        for (uint8_t i = 0; i < NEC_TOTAL; i++) { String alvo = NEC_NOME[i]; alvo.toLowerCase(); if (alvo == nome) { gNec[i] = limitar(v, 0.0f, 100.0f); break; } }
      }
      listarNecessidades();
    }
    else if (linha == "l") listarAnimacoes();
    else if (linha == "a") { modoAutomatico = !modoAutomatico; Serial.println(modoAutomatico ? "automatico: LIGADO" : "automatico: DESLIGADO"); registrarAtividade(); }
    else if (linha == "s") { if (estado == E_VIVENDO) { estado = E_DORMINDO; sonoDesde = millis(); gMotivoSono = 0; iniciarAnim(A_DORMIR); } }   // forca o modo sleep agora
    else if (linha == "w") registrarAtividade();
    else if (linha == "toque") { aoToque(millis()); Serial.println("toque simulado"); }
    else if (linha == "i") { debugIMU = !debugIMU; Serial.println(debugIMU ? "monitor do acelerometro: LIGADO" : "monitor do acelerometro: DESLIGADO"); }
    linha = "";
  }
}

// ---- sensor de toque (TTP223) - etapa 3 ----
//  Um toque vira um PEDIDO "faca o que combina com o meu estado" (secao 10A):
//    com fome -> come | com sono -> descansa | quer diversao -> brinca | quer treinar -> treina
//    (energia baixa: nada de esforco) | sem necessidade urgente -> acena ou faz joinha
//  Dormindo: o toque acorda. Cubo vazio: o toque chama a persiana. Animacao em andamento: o pedido espera a vez.
//  Varios toques seguidos (TOQUES_PARA_CHACOALHAR): o Slim fica tonto.
const uint8_t  TOQUES_PARA_CHACOALHAR = 5;       //Mexa aqui para alterar quantos toques rapidos fazem o Slim ficar tonto
const uint32_t JANELA_CHACOALHAR_MS   = 2500;    //Mexa aqui para alterar o tempo (ms) para contar esses toques
const uint32_t TOQUE_ESTAVEL_MS       = 30;      //Mexa aqui: o sensor precisa ficar ligado por este tempo (ms) para o toque valer (filtra ruido)
const uint32_t TOQUE_SOLTAR_MS        = 60;      //Mexa aqui: e desligado por este tempo (ms) para liberar o proximo toque (evita repique)
const uint32_t TOQUE_INTERVALO_MS     = 1200;    //Mexa aqui: intervalo minimo (ms) entre dois toques que disparam acao
// Um toque ja validado (pelo sensor, pela serial "toque" ou pelo painel web)
void aoToque(uint32_t agora) {
  static uint32_t tempos[8];
  static uint8_t  n = 0;
  static uint32_t ultimoAcionado = 0;
  if (estado == E_DORMINDO) { n = 0; ultimoAcionado = agora; registrarAtividade(); return; }       // toque acorda o Slim
  ultimaAtividade = agora;
  if (estado == E_VAZIO) { if (animAtual < 0) iniciarAnim(A_PERSIANA_SOBE); return; }               // cubo vazio: a persiana sobe
  if (n < 8) tempos[n++] = agora; else { for (uint8_t i = 1; i < 8; i++) tempos[i - 1] = tempos[i]; tempos[7] = agora; }
  uint8_t recentes = 0;
  for (uint8_t i = 0; i < n; i++) if (agora - tempos[i] <= JANELA_CHACOALHAR_MS) recentes++;
  if (recentes >= TOQUES_PARA_CHACOALHAR) { n = 0; ultimoAcionado = agora; solicitarTonto(); return; }   //Mexa aqui para trocar a reacao a muitos toques
  if (ultimoAcionado != 0 && agora - ultimoAcionado < TOQUE_INTERVALO_MS) return;                  // intervalo de seguranca
  ultimoAcionado = agora;
  solicitarAcaoContextual(ORIGEM_TOQUE);                                                            // entra na fila do sistema de prioridades
}
void lerToque() {
  if (!USAR_SENSOR_TOQUE) return;
  static bool estavel = false, ultimaLeitura = false;
  static uint32_t mudouEm = 0;
  const uint32_t agora = millis();
  const bool leitura = digitalRead(PINO_TOQUE) == HIGH;
  if (leitura != ultimaLeitura) { ultimaLeitura = leitura; mudouEm = agora; }                       // a leitura mudou: comeca a contar a estabilidade
  const uint32_t exigido = leitura ? TOQUE_ESTAVEL_MS : TOQUE_SOLTAR_MS;
  if (leitura != estavel && agora - mudouEm >= exigido) {                                           // so vale se ficou estavel
    estavel = leitura;
    if (estavel) aoToque(agora);                                                                    // 1 toque = 1 disparo (segurar o dedo nao repete)
  }
}

// ======================================================================
// 11B. SENSOR DE DISTANCIA VL53L0X  (etapa 5)   +   BARRAMENTO I2C COMPARTILHADO
// ======================================================================
//  O sensor fica no barramento I2C compartilhado (GPIO 19 = SDA, GPIO 20 = SCL, 100 kHz), junto do PCA9685
//  (0x40) e, se ligar, do MPU-9250 (0x68). O VL53L0X responde no endereco 0x29.
//  Como funciona:
//    1) lerDistancia() le uma medida a cada DIST_PERIODO_MS (sem travar o programa);
//    2) processarAmostraDistancia() filtra (mediana), confirma e detecta APROXIMACAO e AFASTAMENTO;
//    3) cada evento vira um PEDIDO na fila (secao 10A): nunca interrompe animacao e respeita o intervalo
//       de seguranca (DIST_INTERVALO_S). Quem fica parado na frente NAO repete a reacao.
//    4) dormindo ou cubo vazio: o evento e registrado, mas o Slim nao reage (a distancia nao acorda).
//  Biblioteca: "VL53L0X" da Pololu (Arduino IDE > Gerenciar Bibliotecas); interruptor: USAR_LIB_VL53L0X (inicio do arquivo).
//  Se NAO tiver a biblioteca, ponha USAR_LIB_VL53L0X = 0: o programa compila e funciona, so sem o sensor de distancia.
// ======================================================================
#if TEM_LIB_VL53L0X
VL53L0X distSensor;
#endif

void iniciarI2C() {                              // liga o barramento uma unica vez (usado pelo VL53L0X e pelo MPU-9250)
  static bool feito = false;
  if (feito) return;
  if (PINO_I2C_SDA < 0 || PINO_I2C_SCL < 0) return;
  Wire.begin(PINO_I2C_SDA, PINO_I2C_SCL);
  Wire.setClock(I2C_CLOCK_HZ);
  feito = true;
}

bool iniciarDistancia() {                        // retorna true se o sensor respondeu
  if (!USAR_SENSOR_DISTANCIA) return false;
#if TEM_LIB_VL53L0X
  iniciarI2C();
  distSensor.setTimeout(100);
  if (!distSensor.init()) {
    Serial.println("DISTANCIA: o VL53L0X nao respondeu (endereco 0x29). Confira SDA = GPIO 19, SCL = GPIO 20, a alimentacao e o GND comum.");
    return false;
  }
  distSensor.setMeasurementTimingBudget(DIST_ORCAMENTO_US);
  distSensor.startContinuous(DIST_PERIODO_MS);
  Serial.println("DISTANCIA: VL53L0X pronto.");
  return true;
#else
  Serial.println("DISTANCIA: desligada no codigo (USAR_LIB_VL53L0X = 0). Para usar o sensor, ponha 1 (com a biblioteca \"VL53L0X\" da Pololu instalada).");
  return false;
#endif
}

// Chamado quando alguem CHEGA (forcado = simulacao: ignora o intervalo e o liga/desliga)
bool eventoDistancia(bool aproximou, bool forcado, uint32_t agora, uint32_t duracaoPresenca) {
  static uint32_t ultimaAprox = 0, ultimaSaida = 0;
  uint32_t& ultima = aproximou ? ultimaAprox : ultimaSaida;
  if (!forcado) {
    if (!gDistOn) return false;
    if (estado != E_VIVENDO) return false;                                         // dormindo/vazio: so registra
    if (ultima != 0 && agora - ultima < (uint32_t)DIST_INTERVALO_S * 1000UL) return false;   // intervalo de seguranca
    if (!aproximou && duracaoPresenca < DIST_PRESENCA_MIN_MS) return false;        // so passou: sem "tchau"
  }
  if (!solicitarPedidoDistancia(aproximou, forcado)) return false;                 // ja havia um pedido na fila
  ultima = agora;
  if (aproximou) necAplicar(NEC_DIVERSAO, -DIST_BONUS_DIVERSAO);                  // companhia diverte
  return true;
}

// Entrada da deteccao: recebe uma leitura em mm (DIST_NADA = nada no alcance), filtra e detecta os eventos
void processarAmostraDistancia(int16_t mm, uint32_t agora) {
  static int16_t amostras[DIST_MEDIANA_N];
  static uint8_t idx = 0, n = 0, dentroN = 0;
  static uint32_t foraDesde = 0, presenteDesde = 0;

  amostras[idx] = mm; idx = (idx + 1) % DIST_MEDIANA_N; if (n < DIST_MEDIANA_N) n++;
  int16_t t[DIST_MEDIANA_N];                                                       // mediana (ordena uma copia)
  for (uint8_t i = 0; i < n; i++) t[i] = amostras[i];
  for (uint8_t i = 1; i < n; i++) { int16_t v = t[i]; int8_t j = i - 1; while (j >= 0 && t[j] > v) { t[j + 1] = t[j]; j--; } t[j + 1] = v; }
  const int16_t f = t[n / 2];
  gDistMm = f;

  const int16_t limPres  = DIST_PRESENCA_MM + (gDistPresente ? DIST_HISTERESE_MM : 0);
  const bool dentro = (f <= limPres);
  gDistZona = (f <= DIST_PERTO_MM) ? 2 : (dentro ? 1 : 0);

  if (dentro) {
    foraDesde = 0;
    if (!gDistPresente) {
      if (++dentroN >= DIST_CONFIRMA_N) {                                          // CHEGOU (confirmado)
        gDistPresente = true; dentroN = 0; presenteDesde = agora;
        gDistEvento = 1; gDistEventoEm = agora;
        Serial.printf("DISTANCIA: alguem se aproximou (%d mm)\n", (int)f);
        eventoDistancia(true, false, agora, 0);
      }
    } else dentroN = 0;
  } else {
    dentroN = 0;
    if (gDistPresente) {
      if (foraDesde == 0) foraDesde = agora;
      else if (agora - foraDesde >= DIST_SAIDA_MS) {                               // SAIU (confirmado)
        gDistPresente = false; foraDesde = 0;
        gDistEvento = 2; gDistEventoEm = agora;
        Serial.println("DISTANCIA: alguem se afastou");
        eventoDistancia(false, false, agora, agora - presenteDesde);
      }
    }
  }
}

// Chamado a cada volta do loop: le o sensor sem travar
void lerDistancia() {
  if (!USAR_SENSOR_DISTANCIA) return;
  static uint32_t ultimaTentativa = 0, ultimaLeitura = 0;
  const uint32_t agora = millis();
  if (!gDistPronto) {                                                              // nao achou o sensor: tenta de novo de tempos em tempos
    if (agora - ultimaTentativa >= DIST_RETENTA_MS) { ultimaTentativa = agora; gDistPronto = iniciarDistancia(); }
    return;
  }
#if TEM_LIB_VL53L0X
  if (agora - ultimaLeitura < DIST_PERIODO_MS) return;
  if ((distSensor.readReg(0x13) & 0x07) == 0) return;                              // ainda nao ha medida nova (nao espera)
  ultimaLeitura = agora;
  const uint16_t mm = distSensor.readRangeContinuousMillimeters();
  const bool valida = !distSensor.timeoutOccurred() && mm < DIST_ALCANCE_MM;
  processarAmostraDistancia(valida ? (int16_t)mm : DIST_NADA, agora);
#endif
}

// Simulacao (painel e serial): faz de conta que alguem chegou/saiu, sem o sensor
bool simularDistancia(bool aproximou) {                                            // retorna false se nao deu para enfileirar
  if (estado != E_VIVENDO) return false;                                           // dormindo ou cubo vazio: nao ha quem reaja
  const bool ok = eventoDistancia(aproximou, true, millis(), DIST_PRESENCA_MIN_MS);
  if (ok) { gDistEvento = aproximou ? 1 : 2; gDistEventoEm = millis(); }
  return ok;
}

void listarDistancia() {
  Serial.printf("distancia: sensor=%s | reagir=%s | leitura=%d mm | zona=%d | presente=%d | faixas: presenca %u mm, perto %u mm, intervalo %u s\n",
                gDistPronto ? "ok" : "NAO", gDistOn ? "sim" : "nao", (int)gDistMm, (int)gDistZona, (int)gDistPresente,
                (unsigned)DIST_PRESENCA_MM, (unsigned)DIST_PERTO_MM, (unsigned)DIST_INTERVALO_S);
}

// ---- ACELEROMETRO / GIROSCOPIO / BUSSOLA (MPU-9250) ----
// Tudo abaixo so roda se USAR_ACELEROMETRO = true (secao 5) e os pinos I2C estiverem definidos.
bool imuPronto = false;

bool imuEscrever(uint8_t reg, uint8_t val) {
  Wire.beginTransmission(IMU_ENDERECO);
  Wire.write(reg); Wire.write(val);
  return Wire.endTransmission() == 0;
}

bool iniciarAcelerometro() {
  if (!USAR_ACELEROMETRO) return false;
  if (PINO_I2C_SDA < 0 || PINO_I2C_SCL < 0) {
    Serial.println("ACELEROMETRO: defina PINO_I2C_SDA e PINO_I2C_SCL na secao 1");
    return false;
  }
  iniciarI2C();                 // barramento compartilhado com o VL53L0X e o PCA9685 (secao 11B; 100 kHz)
  imuEscrever(0x6B, 0x00);      // acorda o sensor (PWR_MGMT_1)
  delay(50);
  imuEscrever(0x1C, 0x08);      //Mexa aqui para alterar a faixa do acelerometro (0x08 = +-4 g)
  imuEscrever(0x1B, 0x08);      //Mexa aqui para alterar a faixa do giroscopio (0x08 = +-500 graus/s)
  Wire.beginTransmission(IMU_ENDERECO); Wire.write(0x75); Wire.endTransmission(false);     // WHO_AM_I
  Wire.requestFrom((uint8_t)IMU_ENDERECO, (uint8_t)1);
  uint8_t id = Wire.available() ? Wire.read() : 0xFF;
  Serial.printf("ACELEROMETRO: WHO_AM_I = 0x%02X (MPU-9250 = 0x71, MPU-9255 = 0x73, MPU-6050 = 0x68)\n", id);
  return (id != 0xFF && id != 0x00);
}

// Bussola AK8963 (3 eixos): ainda NAO implementada - o sensor esta pronto para receber.
//Mexa aqui quando for usar a bussola (ex.: o Slim olhar para o norte). Passos: ativar o modo "bypass"
//(registrador 0x37 = 0x02) e ler o AK8963 no endereco I2C 0x0C. Preencha mx/my/mz e temBussola = true.
bool lerBussola(LeituraIMU& l) { l.mx = l.my = l.mz = 0; l.temBussola = false; return false; }

bool lerAcelerometro(LeituraIMU& l) {
  Wire.beginTransmission(IMU_ENDERECO); Wire.write(0x3B);     // ACCEL_XOUT_H
  if (Wire.endTransmission(false) != 0) return false;
  if (Wire.requestFrom((uint8_t)IMU_ENDERECO, (uint8_t)14) != 14) return false;
  int16_t v[7];
  for (uint8_t i = 0; i < 7; i++) { uint8_t h = Wire.read(); uint8_t b = Wire.read(); v[i] = (int16_t)((h << 8) | b); }
  l.ax = v[0] / 8192.0f;  l.ay = v[1] / 8192.0f;  l.az = v[2] / 8192.0f;     // +-4 g  -> 8192 LSB/g
  l.gx = v[4] / 65.5f;    l.gy = v[5] / 65.5f;    l.gz = v[6] / 65.5f;       // +-500 dps -> 65.5 LSB/(graus/s)
  lerBussola(l);
  return true;
}

// Transforma uma leitura em uma REACAO do Slim. Retorna o id da animacao, ou -1 se nada aconteceu.
//  "ocupado" = o Slim esta no meio de uma animacao (usado para nao empilhar "empurrar").
enum PosCubo { POS_EM_PE, POS_ESQ, POS_DIR, POS_INVERTIDO };
int8_t interpretarMovimento(const LeituraIMU& l, uint32_t agora, bool ocupado) {
  static PosCubo posAtual = POS_EM_PE, posCandidata = POS_EM_PE;
  static uint32_t candidataDesde = 0, proxEmpurrar = 0, ultimoTonto = 0;
  static uint32_t picos[8]; static uint8_t nPicos = 0;

  // 1) converte o sensor para a orientacao da tela (ver calibracao na secao 5)
  float a[3] = { l.ax, l.ay, l.az };
  float gy = IMU_SINAL_CIMA * a[IMU_EIXO_CIMA];          // +1 = cubo em pe
  float gx = -(IMU_SINAL_DIREITA * a[IMU_EIXO_DIREITA]); // + = lado direito do cubo para baixo
  float mod = sqrtf(l.ax * l.ax + l.ay * l.ay + l.az * l.az);

  // 2) chacoalhar: conta sacudidas fortes dentro de uma janela de tempo
  if (fabsf(mod - 1.0f) > IMU_LIM_CHACOALHAR_G && (nPicos == 0 || agora - picos[nPicos - 1] > IMU_INTERVALO_PICO_MS)) {
    if (nPicos < 8) picos[nPicos++] = agora;
    else { for (uint8_t i = 1; i < 8; i++) picos[i - 1] = picos[i]; picos[7] = agora; }
  }
  uint8_t k = 0;
  for (uint8_t i = 0; i < nPicos; i++) if (agora - picos[i] <= IMU_JANELA_CHACOALHAR_MS) picos[k++] = picos[i];
  nPicos = k;
  if (nPicos >= IMU_PICOS_PARA_TONTO && agora - ultimoTonto > IMU_PAUSA_ENTRE_TONTO_MS) {
    nPicos = 0; ultimoTonto = agora;
    return A_TONTO;                                       // muito chacoalho -> fica tonto e vomita
  }

  // 3) orientacao do cubo
  PosCubo pos = POS_EM_PE;
  if (gy < -IMU_LIM_INVERTIDO) pos = POS_INVERTIDO;
  else if (gx > IMU_LIM_TOMBO) pos = POS_DIR;
  else if (gx < -IMU_LIM_TOMBO) pos = POS_ESQ;
  if (pos != posCandidata) { posCandidata = pos; candidataDesde = agora; }   // so vale se durar IMU_DEBOUNCE_MS
  if (posCandidata != posAtual && agora - candidataDesde >= IMU_DEBOUNCE_MS) {
    posAtual = posCandidata;
    proxEmpurrar = agora + IMU_EMPURRAR_APOS_MS;
    if (posAtual == POS_ESQ) return A_CAIR_E;
    if (posAtual == POS_DIR) return A_CAIR_D;
    if (posAtual == POS_INVERTIDO)                        // virou de cabeca para baixo: cai OU fica bravo
      return (random(100) < CHANCE_BRAVO_AO_VIRAR) ? A_BRAVO : A_CAIR_INV;
    return -1;                                            // voltou em pe
  }

  // 4) ficou inclinado por muito tempo: o Slim tenta empurrar o cubo de volta
  if ((posAtual == POS_ESQ || posAtual == POS_DIR) && !ocupado && agora >= proxEmpurrar) {
    proxEmpurrar = agora + IMU_EMPURRAR_REPETE_MS;
    return A_EMPURRAR;
  }

  if (debugIMU) {                                         // monitor para calibrar (comando "i" na serial)
    static uint32_t ultimoDebug = 0;
    if (agora - ultimoDebug > 300) { ultimoDebug = agora; Serial.printf("IMU gx=%.2f gy=%.2f |a|=%.2f\n", gx, gy, mod); }
  }
  return -1;
}

void lerMovimentoCubo() {
  if (!imuPronto) return;
  static uint32_t ultimaLeitura = 0;
  uint32_t agora = millis();
  if (agora - ultimaLeitura < IMU_PERIODO_MS) return;
  ultimaLeitura = agora;
  LeituraIMU l;
  if (!lerAcelerometro(l)) return;
  int8_t ev = interpretarMovimento(l, agora, animAtual >= 0);
  if (ev >= 0) executarAnim(ev);
}

// ======================================================================
// 12. SETUP E LOOP
// ======================================================================
// Dispara os sons no instante certo de cada animacao (tabela EVENTOS_SOM, secao 9B)
void processarEventosSom(int8_t id, float tAnt, float t, uint32_t agora) {
  if (id == A_COMER || id == A_OBJETO) { processarAgendaSom((uint32_t)t); return; }   // sons da interacao (agenda calculada na hora)
  if (estado == E_DORMINDO && id == A_DORMIR && t >= DORMIR_LOOP_INI) {      // modo sleep: ronco de tempos em tempos
    static uint32_t ultimoRonco = 0;
    if (agora - ultimoRonco > 3300) { ultimoRonco = agora; tocarSomId(SOM_RONCO); }   //Mexa aqui para alterar de quanto em quanto tempo ele ronca no modo sleep
    return;
  }
  for (uint16_t i = 0; i < QTD(EVENTOS_SOM); i++) {
    const EventoSom& e = EVENTOS_SOM[i];
    if (e.anim != id) continue;
    if (e.periodo == 0) {                                                    // toca uma vez
      if (tAnt < (float)e.t0 && t >= (float)e.t0) tocarSomId(e.som);
    } else {                                                                 // repete a cada "periodo" ate o instante final
      float k1 = floorf((t - (float)e.t0) / (float)e.periodo);
      float k0 = floorf((tAnt - (float)e.t0) / (float)e.periodo);
      if (k1 > k0 && k1 >= 0 && (float)e.t0 + k1 * (float)e.periodo <= (float)e.t1) tocarSomId(e.som);
    }
  }
}

// As animacoes de escotilha (sair/entrar pelo topo e pelo fundo) tem cortes escondidos pelo cenario: a transicao nao mexe nelas
bool animacaoEscondida(int8_t id) { return id == A_PORTA_TOPO || id == A_PORTA_FUNDO || id == A_ENTRANDO; }

// A pose do quadro: a da animacao (ou do Slim parado) + a transicao suave da secao 7G
Pose poseDoQuadro(int8_t id, uint32_t t, uint32_t agora) {
  Pose p;
  if (id < 0) pParado((uint32_t)(agora / ESCALA_TEMPO), p); else ANIMS[id].pose(t, p);
  const bool dormindoLoop = (estado == E_DORMINDO && id == A_DORMIR);          // no sono o tempo da animacao se repete: nao e "troca"
  p = aplicarTransicao(p, id, t, agora, !dormindoLoop);
  if (p.lado != 0) gDirStick = p.lado;          // para onde o Slim olha (mantem o lado de antes se a pose nao disser)
  return p;
}

void renderizarQuadro(int8_t id, uint32_t t, uint32_t agora) {
  // modo sleep: repete o trecho "dormindo" enquanto o Slim estiver no estado de sono
  if (estado == E_DORMINDO && id == A_DORMIR && t >= DORMIR_LOOP_INI)
    t = DORMIR_LOOP_INI + (t - DORMIR_LOOP_INI) % DORMIR_LOOP_LEN;

  gBatida = false; gImpacto = false; gMaoJoinha = false;
  gAgoraStick = agora;                          // relogio real para o piscar do rosto (secao 7C)
  Pose p = poseDoQuadro(id, t, agora);
  Esqueleto s;
  calcularEsqueleto(p, s);

  canvas.fillScreen(COR_FUNDO);
  desenharCenarioBase();
  if (id >= 0 && ANIMS[id].cenario) ANIMS[id].cenario(t, s);
  if (p.visivel) desenharSlim(p, s);
  if (id >= 0 && ANIMS[id].efeitos) ANIMS[id].efeitos(t, s);
  desenharMoldura();
}

void renderizar() {
  uint32_t agora = millis();
  int8_t id = animAtual;
  uint32_t t = (uint32_t)((agora - animInicio) / ESCALA_TEMPO);     // tempo de animacao (a escala deixa tudo mais lento)
  if (estado == E_VAZIO && id < 0) { id = A_PERSIANA_DESCE; t = ANIMS[id].dur; }   // cubo vazio: persiana toda baixada
  bool dormindo = (estado == E_DORMINDO && id == A_DORMIR);           // no modo sleep o tempo continua correndo (respiracao e Zzz animados)
  if (id >= 0 && !dormindo && t > durAnim(id)) t = durAnim(id);
  if (animAtual >= 0) { processarEventosSom(animAtual, somTPrev, (float)t, agora); somTPrev = (float)t; }   // sons da animacao
  renderizarQuadro(id, t, agora);

  const char *cat, *nome;                                            // caixa de informacoes
  descreverEstado(cat, nome);
  desenharInfo(cat, nome);
}

void setup() {
  Serial.begin(115200);
  delay(300);

  if (USAR_SENSOR_TOQUE) pinMode(PINO_TOQUE, INPUT);

  spiTFT.begin(PINO_TFT_SCK, -1, PINO_TFT_MOSI, PINO_TFT_CS);
  tft.initR(INITR_BLACKTAB);                    //Mexa aqui se o display mostrar cores/posicao erradas (testado: BLACKTAB)
  tft.setRotation(ROTACAO_TELA);                //Mexa aqui (secao 2, ROTACAO_TELA) para girar a tela
  tft.fillScreen(0x0000);
  iniciarSom();                                 // liga o amplificador e o sintetizador (secao 9B)
  carregarAjustes();                            // ajustes salvos pelo painel web
  iniciarRede();                                // Wi-Fi + painel web (secao 10B)

  if (!canvas.getBuffer() || !canvasInfo.getBuffer()) { Serial.println("ERRO: sem memoria para a tela"); while (true) delay(1000); }

  randomSeed(esp_random());
  iniciarI2C();
  gDistPronto = iniciarDistancia();               // sensor de distancia (secao 11B)
  imuPronto = iniciarAcelerometro();            // so liga se USAR_ACELEROMETRO = true
  ultimaAtividade = millis();
  necIniciar();                                 // necessidades iniciais (secao 10A)
  animAtual = A_ACORDAR;                        //Mexa aqui para mudar o que o Slim faz ao ligar
  animInicio = millis();
  pausasRestantes = 1;
  listarAnimacoes();
}

void loop() {
  static uint32_t ultimoQuadro = 0;
  lerSerial();
  lerToque();
  lerMovimentoCubo();                           // acelerometro (versao futura)
  lerDistancia();                                 // sensor de distancia (secao 11B)
  lerRede();                                    // Wi-Fi, hora e painel web

  uint32_t agora = millis();
  if (agora - ultimoQuadro < QUADRO_MS) return;
  ultimoQuadro = agora;

  atualizarComportamento(agora);
  renderizar();
  enviarParaTela();
}
