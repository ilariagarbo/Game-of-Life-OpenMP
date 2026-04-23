#ifndef LIFE_H
#define LIFE_H

#include <omp.h>
#include <iostream>
#include <fstream>
#include <vector>

// REGOLE DI CONWAY
const int NASCITA = 3;
const int SOPRAVVIVENZA_MIN = 2;
const int SOPRAVVIVENZA_MAX = 3;

// FUNZIONI PRINCIPALI
void esegui_generazione(float* attuale, float* prossima, int N, int num_threads);
void leggi_file(const std::string& nome, float* griglia, int N);
void scrivi_file(const std::string& nome, float* griglia, int N);

#endif