#include <iostream>
#include <concepts>
#include <iterator>
#include <vector>
#include <numeric>

namespace core_numeric{

template <typename C>
concept Iterable = requires(C c) {
    std::begin(c);
    std::end(c);
};
template<typename T>
concept Addable = requires (T a ,T b ) {
    { a + b } -> std::same_as <T >;
};
template<typename T>
concept Divisible = requires ( T a , std::size_t n ) {
    { a / n } -> std::same_as <T >;
};
//Crear un concepto adicional
template <typename T>
concept Comparable = requires (T a, T b){
    {a < b} -> std::convertible_to<bool>;
    {a > b} -> std::convertible_to<bool>;
    {a == b} -> std::convertible_to<bool>;
} && !std::same_as<T, std::string>;
//Funciones que utilizan los concepts
template <Iterable C>
requires Addable <typename C::value_type>
auto sum (const C & container)
{
    using T = typename C::value_type ;
    T result {}; // Para tipos numericos (int , double , float )

// se inicializa en 0.
// Para clases se llama al constructor por defecto
for ( const auto & value : container )
    result = result + value ;
return result ;
}
//Función mean, reutiliza sum y requiere divisible
template <Iterable C>
requires Divisible<typename C::value_type>
auto mean(const C & container)
{
    return sum(container) / std::size(container);
}
//Función variance,reutiliza mean y requiere iterable y addable
template<typename T>
requires Iterable<T> && Addable<typename T::value_type> && Divisible<typename T::value_type>
auto variance(const T & container)
{
    auto m = mean(container);
    typename T::value_type accum{};
    for (const auto & value : container)
    {
        auto diff = value - m;
        accum = accum + diff*diff;
    }
    return accum / std::size(container);
}
//Función max, requiere iterable y comparable
template<typename T>
requires Iterable<T> && Comparable<typename T::value_type>
auto max(const T & container){
    auto max = *std::begin(container);
    // se inicializa en 0.
    for ( const auto & value : container )
        if (value > max)
            max = value;
    return max;
}
//Función transform reduce, requiere iterable y addable
template<typename T, typename Func>
requires Iterable <T> && Addable<typename T::value_type>
auto TransformReduce(const T & container, Func func){
    using U = typename T::value_type;
    U aplicacion{};
    for ( const auto & value : container )
        aplicacion = aplicacion + func(value);
    return aplicacion;
}
//Implementación de variadic templates y fold expressions para sum, mean, variance y max
template<typename... Args>
requires Addable<std::common_type_t<Args...>>
auto sum_variadic(Args... args){
    using T = std::common_type_t<Args...>;
    auto result = (static_cast<T>(args) + ...);

    if constexpr (std::is_integral_v<T>) {
        // comportamiento especial para enteros
        std::cout << "[DEBUG] Suma con enteros\n";
    } else {
        // comportamiento especial para flotantes
        std::cout << "[DEBUG] Suma con flotantes\n";
    }
    return result;
}
template<typename... Args>
requires Divisible<std::common_type_t<Args..., double>>
auto mean_variadic(Args... args){
    using T = std::common_type_t<Args..., double>;
    auto sum = sum_variadic(static_cast<T>(args)...);
    auto mean = sum / static_cast<T>(sizeof...(args));

    if constexpr (std::is_integral_v<T>) {
        std::cout << "[DEBUG] Media con enteros (división entera)\n";
    } else {
        std::cout << "[DEBUG] Media con flotantes (división real)\n";
    }
    return mean;
}
template<typename... Args>
requires (Addable<std::common_type_t<Args..., double>> && Divisible<std::common_type_t<Args..., double>>)
auto variance_variadic(Args... args){
    using T = std::common_type_t<Args..., double>;
    auto m = mean_variadic(static_cast<T>(args)...);
    auto sum_diff = (((static_cast<T>(args) - m) * (static_cast<T>(args) - m)) + ...);
    auto var = sum_diff / static_cast<T>(sizeof...(args));

    if constexpr (std::is_integral_v<T>) {
        std::cout << "[DEBUG] Varianza con enteros (truncada)\n";
    } else {
        std::cout << "[DEBUG] Varianza con flotantes (precisa)\n";
    }
    return var;
}
template<typename... Args>
auto max_variadic(Args... args) {
    using T = std::common_type_t<Args...>;
    std::vector<T> values{static_cast<T>(args)...};
    auto result = max(values);

    if constexpr (std::is_integral_v<T>) {
        std::cout << "[DEBUG] Máximo con enteros\n";
    } else {
        std::cout << "[DEBUG] Máximo con flotantes\n";
    }
    return result;
}
}