/*
 * DOC — Início da área do sketch: avisos do compilador que NÃO devem parar o build.
 * Arquivo: main/doc_apps/doc_sketch_inicio.h
 *
 * O projeto compila com "avisos viram erros". O código dos sketches (escrito para o
 * Arduino IDE, que é mais tolerante) pode ter avisos inofensivos, como "if sem chaves
 * parecendo errado". Aqui eles são silenciados SÓ para o sketch. Use assim na ponte:
 *     #include "doc_apps/doc_sketch_inicio.h"
 *     #include "sketch/MeuSketch.ino"
 *     #include "doc_apps/doc_sketch_fim.h"
 */
#pragma once
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wmisleading-indentation"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Wunused-function"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-parameter"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wparentheses"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wformat-truncation"
#pragma GCC diagnostic ignored "-Wformat-overflow"
#pragma GCC diagnostic ignored "-Wreorder"
#pragma GCC diagnostic ignored "-Wcomment"
#pragma GCC diagnostic ignored "-Wmissing-field-initializers"

// Tarefa e fila do sketch (ex.: som) são criadas uma única vez, mesmo que o app abra várias vezes.
#undef xTaskCreatePinnedToCore
#undef xQueueCreate
#define xTaskCreatePinnedToCore(...) ::doc_apps::arduino::TarefaUnica(__VA_ARGS__)
#define xQueueCreate(n, sz) ::doc_apps::arduino::FilaUnica((n), (sz))
