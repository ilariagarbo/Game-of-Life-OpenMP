#include "life.h"
#include <fstream>
#include <iostream>

using namespace std;

// FUNZIONE PER LEGGERE LA GRIGLIA DA FILE
void leggi_file(const string& nome, float* griglia, int N) {
    ifstream file(nome); 
    if (!file.is_open()) { 
        cerr << "Errore: non riesco ad aprire il file di input " << nome << endl;
        return;
    }
    for (int i = 0; i < N * N; i++) { 
        file >> griglia[i];
    }
    file.close(); 
}

// FUNZIONE PER SCRIVERE LA GRIGLIA SU FILE 
void scrivi_file(const string& nome, float* griglia, int N) {
    ofstream file(nome); 
    if (!file.is_open()) { 
        cerr << "Errore: non riesco a creare il file di output " << nome << endl;
        return;
    }
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            file << (griglia[i * N + j] > 0.5f ? 1 : 0) << " "; 
        }
        file << "\n";
    }
    file.close(); 
}

// FUNZIONE PER CONTARE I VICINI VIVI DI UNA CELLA
// 0 = morto, 1 = vivo
int conta_vicini(float* griglia, int r, int c, int N) { 
    int vivi = 0; 
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue;
            int riga = r + i;
            int col = c + j;
            // gestione bordi: 
            if (riga >= 0 && riga < N && col >= 0 && col < N) {
                if (griglia[riga * N + col] > 0.5f) vivi++;
            }
        }
    }
    return vivi;
}

void esegui_generazione(float* attuale, float* prossima, int N, int num_threads) {
    // configurazione esplicita 
    #if defined(USE_PRIVATE) || defined(USE_FIRSTPRIVATE)
        int vicini;
        float stato_attuale;
        
        #ifdef USE_FIRSTPRIVATE
            #pragma omp parallel for num_threads(num_threads) collapse(2) \
            schedule(runtime) firstprivate(vicini, stato_attuale) shared(attuale, prossima, N)
        #else
            #pragma omp parallel for num_threads(num_threads) collapse(2) \
            schedule(runtime) private(vicini, stato_attuale) shared(attuale, prossima, N)
        #endif

        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                vicini = conta_vicini(attuale, i, j, N);
                stato_attuale = attuale[i * N + j];
                prossima[i * N + j] = (stato_attuale > 0.5f) ? 
                    ((vicini == 2 || vicini == 3) ? 1.0f : 0.0f) : ((vicini == 3) ? 1.0f : 0.0f);
            }
        }

    // configurazione implicita
    #else
        #pragma omp parallel for num_threads(num_threads) collapse(2) schedule(runtime) shared(attuale, prossima, N)
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                int vicini = conta_vicini(attuale, i, j, N);
                float stato_attuale = attuale[i * N + j];
                prossima[i * N + j] = (stato_attuale > 0.5f) ? 
                    ((vicini == 2 || vicini == 3) ? 1.0f : 0.0f) : ((vicini == 3) ? 1.0f : 0.0f);
            }
        }
    #endif
}