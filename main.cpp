// GESTIONE INPUT/OUTPUT, ALLOCAZIONE MEMORIA, CALCOLO TEMPO DI ESECUZIONE

#include "life.h"
#include <cstring> 

using namespace std;

int main(int argc, char** argv) {
    if(argc < 5) { 
        return 1; 
    }

    // PARSING DEI PARAMETRI
    string file_in = argv[1]; 
    string file_out = argv[2]; 
    int N = stoi(argv[3]); 
    int num_threads = stoi(argv[4]); 

    // ALLOCAZIONE HEAP (memoria dinamica)
    float* griglia_A = new float[N*N];
    float* griglia_B = new float[N*N];

    // CALCOLO TEMPO DI ESECUZIONE
    int num_test = 100;
    double tempo_totale = 0.0;

    for (int t = 0; t < num_test; t++) {
        leggi_file(file_in, griglia_A, N);

        double start = omp_get_wtime(); 
    
        for(int g = 0; g < 100; g++) { 
            esegui_generazione(griglia_A, griglia_B, N, num_threads);
            swap(griglia_A, griglia_B); 
        }

        double end = omp_get_wtime(); 
        double tempo_singolo_test = end - start;

        tempo_totale += tempo_singolo_test;
    }

    double media = tempo_totale / num_test;
    cout << "Tempo medio: " << media << "s" << endl;

    // SCRITTURA GRIGLIA FINALE SU FILE
    scrivi_file(file_out, griglia_A, N); 

    // system("pause"); // per evitare che la console si chiuda subito e calcolare la memoria RAM occupata con PowerShell (comando: Get-Process)

    // PULIZIA MEMORIA 
    delete[] griglia_A;
    delete[] griglia_B;

    return 0;
}