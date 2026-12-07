// tests/test_vector2d.cpp
#include <gtest/gtest.h>
#include "../src/vector2d.h"

TEST(Vector2D, Suma) {
    Vector2D a(1, 2);
    Vector2D b(3, 4);
    EXPECT_EQ(a + b, Vector2D(4, 6));
}

TEST(Vector2D, Igualdad) {
    EXPECT_TRUE(Vector2D(1, 1) == Vector2D(1, 1));
    EXPECT_FALSE(Vector2D(1, 1) == Vector2D(1, 2));
}

TEST(Vector2D, Impresion) {
    std::ostringstream salida;
    salida << Vector2D(5, 7);
    EXPECT_EQ(salida.str(), "(5, 7)");
}