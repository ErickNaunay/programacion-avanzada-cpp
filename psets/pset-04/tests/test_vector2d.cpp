#include <gtest/gtest.h>

#include <sstream>

#include "vector2d.h"

TEST(Vector2D, SumaComponenteAComponente) {
    Vector2D a(3, 4);
    Vector2D b(-1, 2);
    Vector2D c = a + b;
    EXPECT_EQ(c.x, 2);
    EXPECT_EQ(c.y, 6);
}

TEST(Vector2D, IgualdadCompara) {
    EXPECT_TRUE(Vector2D(5, 7) == Vector2D(5, 7));
    EXPECT_FALSE(Vector2D(5, 7) == Vector2D(7, 5));
    EXPECT_FALSE(Vector2D(5, 7) == Vector2D(5, 8));
}

TEST(Vector2D, ImprimeConFormato) {
    std::ostringstream salida;
    salida << Vector2D(30, 19);
    EXPECT_EQ(salida.str(), "(30, 19)");
}
