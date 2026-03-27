#include <iostream>
#include <map>
using namespace std;

class AuthenticationManager {
public:
    int tiempoDeVida;
    map<string, int> tokens;

    AuthenticationManager(int timeToLive) {
        tiempoDeVida = timeToLive;
    }

    void generate(string tokenId, int currentTime) {
        tokens[tokenId] = currentTime + tiempoDeVida;
    }

    void renew(string tokenId, int currentTime) {
        if (tokens.count(tokenId) == 0) {
            return;
        }
        if (tokens[tokenId] <= currentTime) {
            return;
        }
        tokens[tokenId] = currentTime + tiempoDeVida;
    }

    int countUnexpiredTokens(int currentTime) {
        int contador = 0;
        for (auto token : tokens) {
            if (token.second > currentTime) {
                contador = contador + 1;
            }
        }
        return contador;
    }
};

int main() {
    int tiempoDeVida;
    cout << "Ingrese el tiempo de vida de los tokens: ";
    cin >> tiempoDeVida;

    AuthenticationManager* manager = new AuthenticationManager(tiempoDeVida);

    int opcion;
    while (true) {
        cout << "\n1. Generar token" << endl;
        cout << "2. Renovar token" << endl;
        cout << "3. Contar tokens activos" << endl;
        cout << "0. Salir" << endl;
        cout << "Elija una opcion: ";
        cin >> opcion;

        if (opcion == 0) {
            cout << "Saliendo..." << endl;
            break;
        }

        if (opcion == 1) {
            string tokenId;
            int currentTime;
            cout << "Ingrese el ID del token: ";
            cin >> tokenId;
            cout << "Ingrese el tiempo actual: ";
            cin >> currentTime;
            manager->generate(tokenId, currentTime);
            cout << "Token generado!" << endl;
        }

        if (opcion == 2) {
            string tokenId;
            int currentTime;
            cout << "Ingrese el ID del token a renovar: ";
            cin >> tokenId;
            cout << "Ingrese el tiempo actual: ";
            cin >> currentTime;
            manager->renew(tokenId, currentTime);
            cout << "Token renovado (si existia y no habia expirado)!" << endl;
        }

        if (opcion == 3) {
            int currentTime;
            cout << "Ingrese el tiempo actual: ";
            cin >> currentTime;
            int resultado = manager->countUnexpiredTokens(currentTime);
            cout << "Tokens activos: " << resultado << endl;
        }
    }

    return 0;
}