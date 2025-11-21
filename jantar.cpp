#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <vector>
#include <chrono>

using namespace std;

const int numeroDePensadores = 5;

vector<mutex> hashiDoReino(numeroDePensadores);

mutex salaoPrincipal;
vector<condition_variable> sinalDeComer(numeroDePensadores);
vector<int> estadoDoPensador(numeroDePensadores, 0); // 0: Pensando, 1: Esfomeado, 2: Comendo

int hashiDaEsquerda(int qualPensador) { return qualPensador; }
int hashiDaDireita(int qualPensador) { return (qualPensador + 1) % numeroDePensadores; }
int pensadorDaEsquerda(int qualPensador) { return (qualPensador + numeroDePensadores - 1) % numeroDePensadores; }
int pensadorDaDireita(int qualPensador) { return (qualPensador + 1) % numeroDePensadores; }

void testarSePodeComer(int qualPensador) {
    int vizinhoEsquerdo = pensadorDaEsquerda(qualPensador);
    int vizinhoDireito = pensadorDaDireita(qualPensador);

    if (estadoDoPensador[qualPensador] == 1 &&
        estadoDoPensador[vizinhoEsquerdo] != 2 &&
        estadoDoPensador[vizinhoDireito] != 2) {

        estadoDoPensador[qualPensador] = 2;
        sinalDeComer[qualPensador].notify_one();
    }
}

void pegarHashis(int qualPensador) {
    unique_lock<mutex> trancaDaCozinha(salaoPrincipal);

    estadoDoPensador[qualPensador] = 1;

    testarSePodeComer(qualPensador);

    if (estadoDoPensador[qualPensador] != 2) {
        sinalDeComer[qualPensador].wait(trancaDaCozinha);
    }
}

void devolverHashis(int qualPensador) {
    unique_lock<mutex> trancaDaCozinha(salaoPrincipal);

    estadoDoPensador[qualPensador] = 0;

    testarSePodeComer(pensadorDaEsquerda(qualPensador));
    testarSePodeComer(pensadorDaDireita(qualPensador));
}

void momentoDePensar(int qualPensador) {
    cout << "Pensador " << qualPensador << " Pensa sobre as coisas..." << endl;
    this_thread::sleep_for(chrono::milliseconds(rand() % 1000 + 500));
}

void momentoDeComer(int qualPensador) {
    cout << "Pensador " << qualPensador << " Devora o macarrão! Hashis: "
         << hashiDaEsquerda(qualPensador) << " e " << hashiDaDireita(qualPensador) << endl;
    this_thread::sleep_for(chrono::milliseconds(rand() % 1000 + 500));
    cout << "Pensador " << qualPensador << " terminou de comer." << endl;
}

void cicloDoPensador(int qualPensador) {
    while (true) {
        momentoDePensar(qualPensador);

        pegarHashis(qualPensador);
        momentoDeComer(qualPensador);
        devolverHashis(qualPensador);
    }
}

int main() {
    srand(time(NULL));
    vector<thread> turmaDeSabios;

    for (int i = 0; i < numeroDePensadores; ++i) {
        turmaDeSabios.emplace_back(cicloDoPensador, i);
    }

    for (auto& sabio : turmaDeSabios) {
        sabio.join();
    }

    return 0;
}