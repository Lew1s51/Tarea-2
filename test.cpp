#include "header.h"
struct Coordenadas {
    int x, y;
    // Definimos operadores de comparación
    bool operator<(const Coordenadas& other) const { return (x*x + y*y) < (other.x*other.x + other.y*other.y); }
    bool operator>(const Coordenadas& other) const { return (x*x + y*y) > (other.x*other.x + other.y*other.y); }
    bool operator==(const Coordenadas& other) const { return x == other.x && y == other.y; }
};

int main(){
    std::vector<int> vi{1,2,3,4};
    std::vector<double> vd{1.0,2.0,3.0,4.0};
    std::vector<Coordenadas> vc{{1,2},{3,4},{0,5}};

    // sum con enteros
    auto s1 = core_numeric::sum(vi);
    std::cout << "Sum int vector: " << s1 << std::endl;

    // mean con doubles
    auto m1 = core_numeric::mean(vd);
    std::cout << "Mean double vector: " << m1 << std::endl;

    // varianza con doubles
    auto v1 = core_numeric::variance(vd);
    std::cout << "Variance double vector: " << v1 << std::endl;

    // max con Coordenadas (usa operadores definidos)
    auto cmax = core_numeric::max(vc);
    std::cout << "Max Coordenadas: (" << cmax.x << "," << cmax.y << ")\n";

    // variadic sum con ints
    auto vsum = core_numeric::sum_variadic(1,2,3,4);
    std::cout << "Sum variadic ints: " << vsum << std::endl;

    // variadic mean con mezcla int/double
    auto vmean = core_numeric::mean_variadic(1,2.5,3,4);
    std::cout << "Mean variadic mixed: " << vmean << std::endl;

    // variadic variance con ints
    auto vvar = core_numeric::variance_variadic(1,2,3,4);
    std::cout << "Variance variadic ints: " << vvar << std::endl;

    // variadic max con mezcla
    auto vmax = core_numeric::max_variadic(1,2.7,3,4);
    std::cout << "Max variadic mixed: " << vmax << std::endl;

    // ---------------- EJEMPLOS NO COMPILAN ----------------
    // 1. mean con std::string
    // auto m2 = core_numeric::mean(std::vector<std::string>{"a","b","c"});
    // ERROR: Concepto Divisible falla porque std::string no cumple con criterio de division

    // 2. sum_variadic con char
    // auto vsum2 = core_numeric::sum_variadic('a','b','c');
    // ERROR: Concepto Addable falla porque char + char devuelve diferente tipo

    // 3. variance con Coordenadas sin Divisible
    // auto v2 = core_numeric::variance(vc);
    // ERROR: Concepto Divisible falla porque Coordenadas no define operador / con size_t.

    return 0;
}