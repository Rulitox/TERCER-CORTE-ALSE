#include <iostream>
using namespace std;

class Clock {
private:
    int horas;
    int minutos;

    void normalizar() {
        int total = horas * 60 + minutos;

        
        total = ((total % 1440) + 1440) % 1440;

        horas = total / 60;
        minutos = total % 60;
    }

public:
    Clock(int h, int m) {
        horas = h;
        minutos = m;
        normalizar();
    }

    void add(int m) {
        minutos += m;
        normalizar();
    }

    void subtract(int m) {
        minutos -= m;
        normalizar();
    }

    bool igual(const Clock& otro) {
        return horas == otro.horas && minutos == otro.minutos;
    }

    void mostrar() {
        if (horas < 10) cout << "0";
        cout << horas << ":";

        if (minutos < 10) cout << "0";
        cout << minutos << endl;
    }
};

int main() {
    Clock c1(10, 0);
    c1.add(65);      // 11:05
    c1.mostrar();

    Clock c2(11, 5);

    if (c1.igual(c2)) {
        cout << "Son iguales" << endl;
    }

    c1.subtract(70); // 09:55
    c1.mostrar();

    return 0;
}