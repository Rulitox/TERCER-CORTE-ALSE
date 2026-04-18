#include <iostream>
using namespace std;

// Saber si es bisiesto
bool bisiesto(int y) {
    return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
}

// Días por mes
int diasMes(int m, int y) {
    if (m == 2) return bisiesto(y) ? 29 : 28;
    if (m == 4 || m == 6 || m == 9 || m == 11) return 30;
    return 31;
}

// Zeller (0=sábado,...)
int zeller(int d, int m, int y) {
    if (m < 3) {
        m += 12;
        y--;
    }
    int K = y % 100;
    int J = y / 100;
    return (d + (13*(m+1))/5 + K + K/4 + J/4 + 5*J) % 7;
}

// Convertir a 0=domingo,...6=sábado
int diaSemana(int d, int m, int y) {
    return (zeller(d, m, y) + 6) % 7;
}

// Función principal
int encontrar(int year, int month, int weekday, string tipo) {
    int dias = diasMes(month, year);
    int cont = 0, res = -1;

    for (int d = 1; d <= dias; d++) {
        if (diaSemana(d, month, year) == weekday) {
            cont++;

            if (tipo == "first" && cont == 1) return d;
            if (tipo == "second" && cont == 2) return d;
            if (tipo == "third" && cont == 3) return d;
            if (tipo == "fourth" && cont == 4) return d;

            // "decimo" = entre 13 y 19
            if (tipo == "decimo" && d >= 13 && d <= 19) return d;

            if (tipo == "last") res = d;
        }
    }
    return res;
}

int main() {
    // Ejemplo: décimo sábado agosto 1953
    int year = 1953;
    int month = 8;
    int weekday = 6; // sábado
    string tipo = "decimo";

    int dia = encontrar(year, month, weekday, tipo);

    cout << "Fecha: " << dia << "/" << month << "/" << year << endl;

    return 0;
}