#include <iostream>
#include <vector>
using namespace std;

class ExamTracker {
public:
    vector<int> tiempos;
    vector<int> puntajes;

    ExamTracker() {
        // no necesita inicializar nada
    }

    void record(int time, int score) {
        tiempos.push_back(time);
        puntajes.push_back(score);
    }

    long long totalScore(int startTime, int endTime) {
        long long suma = 0;
        for (int i = 0; i < tiempos.size(); i++) {
            if (tiempos[i] >= startTime && tiempos[i] <= endTime) {
                suma = suma + puntajes[i];
            }
        }
        return suma;
    }
};

int main() {
    ExamTracker* examTracker = new ExamTracker();

    int opcion;
    while (true) {
        cout << "\n1. Registrar examen" << endl;
        cout << "2. Ver puntaje total en un periodo" << endl;
        cout << "0. Salir" << endl;
        cout << "Elija una opcion: ";
        cin >> opcion;

        if (opcion == 0) {
            cout << "Saliendo..." << endl;
            break;
        }

        if (opcion == 1) {
            int time, score;
            cout << "Ingrese el tiempo del examen: ";
            cin >> time;
            cout << "Ingrese el puntaje: ";
            cin >> score;
            examTracker->record(time, score);
            cout << "Examen registrado!" << endl;
        }

        if (opcion == 2) {
            int startTime, endTime;
            cout << "Ingrese el tiempo de inicio: ";
            cin >> startTime;
            cout << "Ingrese el tiempo de fin: ";
            cin >> endTime;
            long long resultado = examTracker->totalScore(startTime, endTime);
            cout << "Puntaje total: " << resultado << endl;
        }
    }

    return 0;
}