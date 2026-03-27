#include <iostream>
#include <map>
#include <mutex>
using namespace std;

class BankAccount {
private:
    double saldo;
    bool estaCerrada;
    mutex candado;

public:
    BankAccount() {
        saldo = 0;
        estaCerrada = false;
    }

    bool depositar(double cantidad) {
        lock_guard<mutex> bloqueo(candado);
        if (estaCerrada || cantidad <= 0) return false;
        saldo += cantidad;
        return true;
    }

    bool retirar(double cantidad) {
        lock_guard<mutex> bloqueo(candado);
        if (estaCerrada || cantidad <= 0 || saldo < cantidad) return false;
        saldo -= cantidad;
        return true;
    }

    bool cerrar() {
        lock_guard<mutex> bloqueo(candado);
        if (estaCerrada) return false;
        estaCerrada = true;
        return true;
    }

    double getSaldo() { return saldo; }
    bool isCerrada() { return estaCerrada; }
};

class Bank {
private:
    map<int, BankAccount*> cuentas;
    int siguienteId;

public:
    Bank() { siguienteId = 1; }

    int abrirCuenta() {
        cuentas[siguienteId] = new BankAccount();
        cout << "Cuenta #" << siguienteId << " abierta!" << endl;
        return siguienteId++;
    }

    void operacion(int id, string tipo, double cantidad = 0) {
        if (cuentas.count(id) == 0) { cout << "Cuenta no existe" << endl; return; }
        BankAccount* cuenta = cuentas[id];

        if (tipo == "cerrar") {
            cout << (cuenta->cerrar() ? "Cuenta cerrada!" : "Ya estaba cerrada") << endl;
        } else if (tipo == "depositar") {
            cout << (cuenta->depositar(cantidad) ? "Deposito exitoso! Saldo: " + to_string(cuenta->getSaldo()) : "Error en deposito") << endl;
        } else if (tipo == "retirar") {
            cout << (cuenta->retirar(cantidad) ? "Retiro exitoso! Saldo: " + to_string(cuenta->getSaldo()) : "Saldo insuficiente o cuenta cerrada") << endl;
        } else if (tipo == "saldo") {
            cout << "Saldo: " << cuenta->getSaldo() << endl;
        }
    }
};

int main() {
    Bank* banco = new Bank();
    int opcion;

    while (true) {
        cout << "\n1. Abrir cuenta\n2. Cerrar cuenta\n3. Depositar\n4. Retirar\n5. Ver saldo\n0. Salir\nOpcion: ";
        cin >> opcion;
        if (opcion == 0) break;

        if (opcion == 1) { banco->abrirCuenta(); continue; }

        int id;
        cout << "Numero de cuenta: ";
        cin >> id;

        if (opcion == 2) banco->operacion(id, "cerrar");
        if (opcion == 5) banco->operacion(id, "saldo");

        if (opcion == 3 || opcion == 4) {
            double cantidad;
            cout << "Cantidad: ";
            cin >> cantidad;
            banco->operacion(id, opcion == 3 ? "depositar" : "retirar", cantidad);
        }
    }
    return 0;
}