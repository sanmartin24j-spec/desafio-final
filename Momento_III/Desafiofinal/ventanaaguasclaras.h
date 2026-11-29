#ifndef VENTANAAGUASCLARAS_H
#define VENTANAAGUASCLARAS_H

#include <QGraphicsView>
#include <QGraphicsScene>
#include <QGraphicsRectItem>
#include <QGraphicsTextItem>
#include <QTimer>
#include <QKeyEvent>
#include "agenteautonomo.h"
#include <vector>

#include "crash.h"
#include "nivelaguasclaras.h"

#include <QGraphicsPixmapItem>

struct ResiduoNivel
{
    double x;
    double y;
    bool disponible;
    QGraphicsPixmapItem* grafico;
};

class VentanaAguasClaras : public QGraphicsView
{
private:


    QGraphicsScene escena;
    QGraphicsRectItem* crashGrafico;
    QGraphicsPixmapItem* spriteCrash;
    QGraphicsTextItem* tiempoTexto;

    QGraphicsPixmapItem* compuertaGrafica1;
    QGraphicsPixmapItem* compuertaGrafica2;
    QGraphicsPixmapItem* compuertaGrafica3;

    QGraphicsTextItem* compuertasTexto;
    QGraphicsTextItem* resultadoTexto;

    void actualizarCompuertas();

    QTimer temporizador;

    Crash crash;
    NivelAguasClaras nivel;

    void actualizarJuego();

    AgenteAutonomo agente;

    QGraphicsEllipseItem* agenteGrafico;
    QGraphicsPixmapItem* spriteRobot;


    QGraphicsTextItem* agenteTexto;



    std::vector<ResiduoNivel> residuos;
    int indiceObjetivo;

    int buscarResiduoMasCercano() const;

    QGraphicsTextItem* vidasTexto;


protected:
    void keyPressEvent(QKeyEvent* evento) override;

public:
    VentanaAguasClaras();
};

#endif