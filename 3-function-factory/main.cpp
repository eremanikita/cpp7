#include <iostream>
#include "TFunction.h"
#include "FunctionFactory.h"
#include "Operators.h"
#include "GradientDescent.h"

int main() {
    FunctionFactory funcFactory;
    std::vector<TFunctionPtr> cont;

    auto ident = *funcFactory.Create("ident");
    auto constant = *funcFactory.Create("const", 3);

    auto left = ident + constant;
    auto right = *funcFactory.Create("polinomial", std::vector<double>{-2, 1});

    auto result_func = left * right;

    std::cout << result_func(18) << std::endl;
    std::cout << FindRootByGradientDescent(result_func, 50, 0.01, 100) << std::endl;

    return 0;
}
