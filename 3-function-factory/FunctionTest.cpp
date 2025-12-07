#include <gtest/gtest.h>
#include "FunctionFactory.h"
#include "Operators.h"
#include "GradientDescent.h"

TEST(FunctionCreationTest, CreateBasicFunctions) {
    FunctionFactory factory;

    auto ident = factory.Create("ident");
    EXPECT_EQ((*ident)(7), 7);
    EXPECT_EQ(ident->GetDeriv(7), 1);

    auto constant = factory.Create("const", -5);
    EXPECT_EQ((*constant)(10), -5);
    EXPECT_EQ(constant->GetDeriv(10), 0);

    auto power = factory.Create("power", 3);
    EXPECT_EQ((*power)(2), 8);
    EXPECT_EQ(power->GetDeriv(2), 12);

    auto expFunc = factory.Create("exp");
    EXPECT_NEAR((*expFunc)(1), 2.71828, 1e-5);
    EXPECT_NEAR(expFunc->GetDeriv(1), 2.71828, 1e-5);

    auto poly = factory.Create("polynomial", std::vector<double>{2, -1, 3});
    EXPECT_EQ((*poly)(2), 2 - 2 + 12);
    EXPECT_EQ(poly->GetDeriv(2), -1 + 12);
}

TEST(FunctionOperatorTest, ArithmeticOperations) {
    FunctionFactory factory;

    auto f = factory.Create("power", 2);
    auto g = factory.Create("const", 4);

    // +
    auto sum = *f + *g;
    EXPECT_EQ(sum(3), 13);
    EXPECT_EQ(sum.GetDeriv(3), 6);

    // *
    auto product = *f * *g;
    EXPECT_EQ(product(3), 36);
    EXPECT_EQ(product.GetDeriv(3), 24);

    // -
    auto diff = *f - *g;
    EXPECT_EQ(diff(3), 5);
    EXPECT_EQ(diff.GetDeriv(3), 6);

    // /
    auto div = *f / *g;
    EXPECT_EQ(div(4), 4);
    EXPECT_NEAR(div.GetDeriv(4), 2.0, 1e-9);

    EXPECT_THROW(*f + std::string("abc"), std::logic_error);
}

TEST(FunctionDerivativeTest, DerivativeCalculation) {
    FunctionFactory factory;

    auto poly = factory.Create("polynomial", std::vector<double>{1, 0, 0, 1});
    EXPECT_EQ(poly->GetDeriv(2), 12);
}

TEST(GradientDescentTest, FindRoot) {
    FunctionFactory factory;

    auto poly = factory.Create("polynomial", std::vector<double>{-9, 0, 1});
    double root = FindRootByGradientDescent(*poly, 5.0, 0.05, 500);

    EXPECT_NEAR(root, 3.0, 0.05);
}
