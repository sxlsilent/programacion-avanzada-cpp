#pragma once

#include "entidad.h"

class Enemigo : public Entidad {
public:
    Enemigo(Vector2D posicionInicial, int vidasIniciales)
        : Entidad(posicionInicial, vidasIniciales) {
    }

    virtual ~Enemigo() = default;

    virtual void mover(int cuadro) = 0;
    virtual bool debeDisparar(int cuadro) const = 0;
    virtual int puntos() const = 0;
};

class EnemigoRaso : public Enemigo {
public:
    EnemigoRaso(Vector2D posicionInicial)
        : Enemigo(posicionInicial, 1) {
        direccion = 1;
    }

    char simbolo() const override {
        return 'W';
    }

    void mover(int cuadro) override {
        if (cuadro % 10 != 0) {
            return;
        }

        int siguienteX = posicion.getX() + direccion;

        if (siguienteX < 0 || siguienteX >= 60) {
            posicion = Vector2D(posicion.getX(), posicion.getY() + 1);
            direccion = -direccion;
        } else {
            posicion = Vector2D(siguienteX, posicion.getY());
        }
    }

    bool debeDisparar(int cuadro) const override {
        return (cuadro + columnaInicial) % 60 == 0;
    }

    int puntos() const override {
        return 10;
    }

private:
    int direccion;
    int columnaInicial = posicion.getX();
};

class EnemigoZigzag : public Enemigo {
public:
    EnemigoZigzag(Vector2D posicionInicial)
        : Enemigo(posicionInicial, 1) {
        direccion = 1;
        avances = 0;
    }

    char simbolo() const override {
        return 'M';
    }

    void mover(int cuadro) override {
        if (cuadro % 5 != 0) {
            return;
        }

        int siguienteX = posicion.getX() + direccion;

        if (siguienteX < 0 || siguienteX >= 60) {
            direccion = -direccion;
            avances = 0;
            return;
        }

        posicion = Vector2D(siguienteX, posicion.getY());
        avances++;

        if (avances == 4) {
            direccion = -direccion;
            posicion = Vector2D(posicion.getX(), posicion.getY() + 1);
            avances = 0;
        }
    }

    bool debeDisparar(int) const override {
        return false;
    }

    int puntos() const override {
        return 20;
    }

private:
    int direccion;
    int avances;
};