#include <gtest/gtest.h>

#include <sstream>
#include <string>
#include <vector>

#include "../src/enemigos.h"
#include "../src/grilla.h"
#include "../src/nivel.h"
#include "../src/vector2d.h"

TEST(Vector2D, SumaDosVectores) {
    Vector2D a(2, 3);
    Vector2D b(4, 5);

    Vector2D resultado = a + b;

    EXPECT_EQ(resultado, Vector2D(6, 8));
}

TEST(Vector2D, ComparaIgualdad) {
    Vector2D a(3, 7);
    Vector2D b(3, 7);
    Vector2D c(4, 7);

    EXPECT_TRUE(a == b);
    EXPECT_FALSE(a == c);
}

TEST(Vector2D, SePuedeImprimir) {
    Vector2D vector(4, 9);
    std::ostringstream salida;

    salida << vector;

    EXPECT_EQ(salida.str(), "(4, 9)");
}

TEST(Grilla, GuardaYLeeValores) {
    Grilla<int> grilla(3, 2);

    grilla.at(1, 1) = 8;

    EXPECT_EQ(grilla.at(1, 1), 8);
}

TEST(Grilla, FueraDeRangoLanza) {
    Grilla<int> grilla(3, 2);

    EXPECT_THROW(grilla.at(3, 0), std::out_of_range);
    EXPECT_THROW(grilla.at(0, 2), std::out_of_range);
    EXPECT_THROW(grilla.at(-1, 0), std::out_of_range);
}

TEST(Grilla, DimensionesInvalidasLanzan) {
    EXPECT_THROW(Grilla<int>(0, 3), std::invalid_argument);
    EXPECT_THROW(Grilla<int>(3, 0), std::invalid_argument);
    EXPECT_THROW(Grilla<int>(-1, 3), std::invalid_argument);
}

TEST(Grilla, MovimientoDejaOrigenVacio) {
    Grilla<int> original(2, 2);
    original.at(0, 0) = 5;

    Grilla<int> movida(std::move(original));

    EXPECT_EQ(movida.at(0, 0), 5);
    EXPECT_EQ(original.getAncho(), 0);
    EXPECT_EQ(original.getAlto(), 0);
}

TEST(Nivel, CantidadDeFilasInvalidaLanza) {
    std::vector<std::string> vacio;

    EXPECT_THROW(Nivel nivel(vacio), std::invalid_argument);
}

TEST(Nivel, FilaConLargoIncorrectoLanza) {
    std::vector<std::string> filas;
    filas.push_back(std::string(59, ' '));

    EXPECT_THROW(Nivel nivel(filas), std::invalid_argument);
}

TEST(Nivel, CaracterDesconocidoLanza) {
    std::vector<std::string> filas;
    std::string fila(60, ' ');
    fila[10] = '?';
    filas.push_back(fila);

    EXPECT_THROW(Nivel nivel(filas), std::invalid_argument);
}

TEST(EnemigoRaso, AvanzaCadaDiezCuadros) {
    EnemigoRaso enemigo(Vector2D(10, 2));

    enemigo.mover(9);
    EXPECT_EQ(enemigo.getPosicion(), Vector2D(10, 2));

    enemigo.mover(10);
    EXPECT_EQ(enemigo.getPosicion(), Vector2D(11, 2));
}

TEST(EnemigoRaso, BajaYRebotaEnElBorde) {
    EnemigoRaso enemigo(Vector2D(59, 2));

    enemigo.mover(10);

    EXPECT_EQ(enemigo.getPosicion(), Vector2D(59, 3));
}

TEST(EnemigoZigzag, AvanzaCadaCincoCuadros) {
    EnemigoZigzag enemigo(Vector2D(10, 2));

    enemigo.mover(4);
    EXPECT_EQ(enemigo.getPosicion(), Vector2D(10, 2));

    enemigo.mover(5);
    EXPECT_EQ(enemigo.getPosicion(), Vector2D(11, 2));
}