/*Concepts obligatorios y personalizados
El estudiante debe definir y utilizar los siguientes concepts:
*/
//Addable Permite suma sum, Usado en variadic, tranform
//Divisible Permite división  Usado en mean
//Iterable Permite iterar Usado en varios algoritmos
#include "header.h"

int main(){
    std::vector<double>v{1.0 ,2.0 ,3.0};
    std::vector<std::string> data{"a","b","c"};
    //auto m =core_numeric::mean(v);
    //auto p =core_numeric::variance(v);
    //auto z =core_numeric::max(data);
    //auto l = core_numeric::TransformReduce(v, [](double x){ return x*x;});
    //std::cout << "Mean: " << m << std::endl;
    //std::cout << "Variance: "<< p<< std::endl;
    //std::cout << "Max: " << z << std::endl;
    //std::cout << "Transformed Sum: " << l << std::endl;
    auto s1 = core_numeric::sum_variadic (1 ,2 ,33 ,4);
    auto s2 = core_numeric::mean_variadic (0.1 ,2 ,3 ,4);
    auto s3 = core_numeric::variance_variadic(1 ,2 ,3 ,4);
    auto s4 = core_numeric::max_variadic (1 ,2.7 ,3 ,4);

    std::cout << "Sum Variadic: " << s1 << std::endl;
    std::cout << "Mean Variadic: " << s2 << std::endl;
    std::cout << "Variance Variadic: " << s3 << std::endl;
    std::cout << "Max Variadic: " << s4 << std::endl;
}