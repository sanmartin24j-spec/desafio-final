#include <vector>
#include <QApplication>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QGraphicsRectItem>
#include <QGraphicsTextItem>
#include <QTimer>
#include <QBrush>
#include <QColor>
#include <QPen>
#include <QFont>
#include <QPainter>
#include "ventanajuego.h"
#include "nivelrio.h"
#include <QGraphicsEllipseItem>
#include <iostream>
#include <QDebug>
#include "ventanaaguasclaras.h"
#include <QPixmap>
#include <QGraphicsPixmapItem>
#include "crash.h"
#include "plataforma.h"
#include <QString>
#include <stdexcept>
#include <QSoundEffect>
#include <QUrl>
#include <QMessageBox>


#include <QAbstractButton>
#include <QPushButton>


QPixmap cargarSpriteConRespaldo(
    const QString& ruta,
    const QPixmap& spriteBase)
{
    try
    {
        QPixmap imagen(ruta);

        if (imagen.isNull())
        {
            throw std::runtime_error(
                "No se pudo cargar: " + ruta.toStdString()
                );
        }

        return imagen;
    }
    catch (const std::exception& error)
    {
        qWarning() << "Excepcion:" << error.what();
        qWarning() << "Se utilizara el sprite base";

        return spriteBase;
    }
}



int probarAguasClaras()
{
    int argc = 1;
    char nombrePrograma[] = "Desafiofinal";
    char* argv[] = {nombrePrograma, nullptr};

    QApplication aplicacion(argc, argv);

    VentanaAguasClaras ventana;
    ventana.show();

    return aplicacion.exec();
}

int main(int argc, char *argv[])
{

    QApplication aplicacion(argc, argv);

    QMessageBox ventanaDificultad;

    ventanaDificultad.setWindowTitle("Crash - San Fernando");
    ventanaDificultad.setText("Selecciona la dificultad del juego");

    ventanaDificultad.setInformativeText(
        "Normal: barreras con movimiento moderado.\n"
        "Dificil: barreras mas rapidas y mayor amplitud."
        );

    QAbstractButton* botonNormal =
        ventanaDificultad.addButton(
            "Normal",
            QMessageBox::AcceptRole
            );

    QAbstractButton* botonDificil =
        ventanaDificultad.addButton(
            "Dificil",
            QMessageBox::AcceptRole
            );

    ventanaDificultad.setDefaultButton(
        qobject_cast<QPushButton*>(botonNormal)
        );

    ventanaDificultad.exec();

    NivelRio::Dificultad dificultadElegida =
        ventanaDificultad.clickedButton() == botonDificil
            ? NivelRio::Dificultad::Dificil
            : NivelRio::Dificultad::Normal;

    QSoundEffect musica;
    musica.setSource(QUrl("qrc:/Sonidos/ambiente_planta.wav"));
    musica.setLoopCount(QSoundEffect::Infinite);
    musica.setVolume(0.15f);

    QSoundEffect sonidoPieza;
    sonidoPieza.setSource(QUrl("qrc:/Sonidos/recoger_pieza.wav"));
    sonidoPieza.setVolume(0.55f);

    QSoundEffect sonidoGolpe;
    sonidoGolpe.setSource(QUrl("qrc:/Sonidos/recibir_dano.wav"));
    sonidoGolpe.setVolume(0.55f);

    NivelRio nivel1(dificultadElegida);
    nivel1.iniciar();

    Crash& crash = nivel1.getCrash();
    std::vector<Plataforma> plataformas = {
        Plataforma(0, 0, 7, 1),
        Plataforma(12, 0, 8, 1),
        Plataforma(4, -3, 7, 1),
        Plataforma(13, -6, 7, 1),
        Plataforma(5, -9, 7, 1)
    };

    //ventana y fondo
    QGraphicsScene escena;
    escena.setSceneRect(0, 0, 640, 360);
    escena.setBackgroundBrush(QColor("#DDF3FF"));

    QPixmap fondo(":/imagenes/fondo_sanfernando.png");

    if (fondo.isNull())
    {
        qDebug() << "ERROR: no se cargo el fondo";
    }
    else
    {
        QGraphicsPixmapItem* fondoGrafico = escena.addPixmap(
        fondo.scaled(640,360,Qt::IgnoreAspectRatio,Qt::SmoothTransformation)
            );

        fondoGrafico->setPos(0, 0);
        fondoGrafico->setZValue(-100);
    }

    const double escala = 20.0;
    const double sueloY = 300.0;

    QPixmap imagenPlataforma(":/imagenes/Recursos/Plataforma.png");

    for (const Plataforma& plataforma : plataformas)
    {
        double x = plataforma.getX() * escala;
        double y = sueloY + plataforma.getY() * escala;

        double ancho = plataforma.getAncho() * escala;
        double alto = plataforma.getAlto() * escala;

        if (!imagenPlataforma.isNull())
        {
            const int grosorVisual = 80;

            QGraphicsPixmapItem* grafico = escena.addPixmap(
                imagenPlataforma.scaled(
                    static_cast<int>(ancho),
                    grosorVisual,
                    Qt::IgnoreAspectRatio,
                    Qt::SmoothTransformation
                    )
                );


            const int ajusteVisualY = 30;

            grafico->setPos(
                x,
                y - ajusteVisualY
                );

            grafico->setZValue(1);
        }
        else
        {
            escena.addRect(
                x, y, ancho, alto,
                QPen(Qt::NoPen),
                QBrush(QColor("#16A085"))
                );
        }
    }


    //zorro
    QGraphicsRectItem *crashGrafico = escena.addRect(0, 0, 24, 32,QPen(Qt::NoPen),QBrush(QColor("#F28C28")));


    crashGrafico->setPen(QPen(Qt::NoPen));
    crashGrafico->setBrush(QBrush(Qt::NoBrush));


    QPixmap imagenCrash(":/imagenes/Recursos/Crashstatico.png");

    QGraphicsPixmapItem* spriteCrash = nullptr;

    if (imagenCrash.isNull())
    {
        qDebug() << "ERROR: No se pudo cargar Crashstatico.png";

        // en caso de fallo
        crashGrafico->setBrush(QBrush(QColor("#F28C28")));
    }
    else
    {
        spriteCrash = escena.addPixmap(imagenCrash.scaled(36, 44,
        Qt::IgnoreAspectRatio,Qt::SmoothTransformation)
        );

        spriteCrash->setZValue(10);
    }

    QPixmap imagenCaminar = cargarSpriteConRespaldo(
        ":/imagenes/Crashmovimiento.png",
        imagenCrash
        );

    QPixmap imagenSaltar = cargarSpriteConRespaldo(
        ":/imagenes/Recursos/Crashsalto.png",
        imagenCrash
        );


    crashGrafico->setPos(crash.getX() * escala,sueloY + crash.getY() * escala - 32);


    QGraphicsTextItem *titulo =escena.addText("Crash - PTAR San Fernando");

    titulo->setDefaultTextColor(Qt::white);
    titulo->setFont(QFont("Arial", 15, QFont::Bold));
    titulo->setPos(20, 10);

    QGraphicsTextItem *vidasTexto =escena.addText("VIDAS: 3");

    vidasTexto->setDefaultTextColor(Qt::white);
    vidasTexto->setFont(QFont("Arial", 14, QFont::Bold));
    vidasTexto->setPos(490, 10);

    QGraphicsTextItem *piezasTexto = escena.addText("PIEZAS: 0/3");

    piezasTexto->setDefaultTextColor(Qt::white);
    piezasTexto->setFont(QFont("Arial", 13, QFont::Bold));
    piezasTexto->setPos(330, 10);

    QGraphicsTextItem *victoriaTexto =
        escena.addText("NIVEL 1 COMPLETADO");

    victoriaTexto->setDefaultTextColor(Qt::white);
    victoriaTexto->setFont(QFont("Arial", 24, QFont::Bold));
    victoriaTexto->setPos(145, 140);


    victoriaTexto->setVisible(false);


    victoriaTexto->setZValue(100);

    QPixmap pixmapMaquina(":/imagenes/Recursos/maquina.png");

    QGraphicsPixmapItem *maquinaGrafica = escena.addPixmap(
        pixmapMaquina.scaled(90, 90, Qt::KeepAspectRatio, Qt::SmoothTransformation)
        );

    VentanaJuego vista(&escena, &crash, &nivel1,crashGrafico,maquinaGrafica,victoriaTexto);
    vista.setWindowTitle("Crash Bandicoot - Nivel 1");
    vista.setRenderHint(QPainter::Antialiasing);
    vista.setFixedSize(1280, 720);

    vista.setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    vista.setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    vista.show();

    vista.fitInView(
        escena.sceneRect(),
        Qt::KeepAspectRatio
        );
    musica.play();
    vista.setFocus();
    QGraphicsRectItem* barreraGrafica = escena.addRect(
        0, 0, 30, 50,
        QPen(QColor("#FACC15"), 3),
        QBrush(QColor("#EA580C"))
        );


    QGraphicsRectItem* barreraSuperiorGrafica = escena.addRect(
        0, 0, 30, 50,
        QPen(QColor("#FACC15"), 3),
        QBrush(QColor("#EA580C"))
        );

    QPixmap pixmapResiduo(":/imagenes/Recursos/Residuos.png");

    QGraphicsPixmapItem *residuoGrafico = escena.addPixmap(
        pixmapResiduo.scaled(26, 26, Qt::KeepAspectRatio, Qt::SmoothTransformation)
        );

    QGraphicsEllipseItem *piezaGrafica1 = escena.addEllipse( 0, 0, 16, 16,QPen(Qt::NoPen), QBrush(QColor("#FFD700")));

    QGraphicsEllipseItem *piezaGrafica2 = escena.addEllipse(0, 0, 16, 16,QPen(Qt::NoPen), QBrush(QColor("#FFD700")));

    QGraphicsEllipseItem *piezaGrafica3 = escena.addEllipse(0, 0, 16, 16,QPen(Qt::NoPen), QBrush(QColor("#FFD700")));

    // Las mismas posiciones definidas en NivelRio
    piezaGrafica1->setPos(2 * escala,sueloY - 16);

    piezaGrafica2->setPos(6 * escala,sueloY - 3 * escala - 16);

    piezaGrafica3->setPos(8 * escala,sueloY - 9 * escala - 16);

    QGraphicsTextItem *maquinaTexto =escena.addText("MAQUINA");

    maquinaTexto->setDefaultTextColor(Qt::white);
    maquinaTexto->setFont(QFont("Arial", 10, QFont::Bold));

    maquinaTexto->setPos(nivel1.getMaquinaX() * escala - 8, sueloY + nivel1.getMaquinaY() * escala - 75);

    piezasTexto->setPlainText(QString("PIEZAS: %1/3").arg(nivel1.getPiezasRecolectadas()) );

    int piezasAnteriores = nivel1.getPiezasRecolectadas();
    int vidasAnteriores = crash.getVidas();

    QTimer temporizador;
    temporizador.setInterval(50);

    QObject::connect(&temporizador, &QTimer::timeout,[&]()
    {
        if (nivel1.estaCompletado())
        {
            temporizador.stop();
            musica.stop();

            VentanaAguasClaras* nivel2 = new VentanaAguasClaras();

            nivel2->setAttribute(Qt::WA_DeleteOnClose);

            nivel2->show();

            nivel2->fitInView(
                nivel2->scene()->sceneRect(),
                Qt::KeepAspectRatio
                );

            nivel2->setFocus();

            vista.hide();

            return;
        }

        if (!crash.estaVivo())
        {
            temporizador.stop();
            return;
        }

    crash.limitarMovimiento(0, (640.0 - 24.0) / escala);
    crash.actualizarFisicaNivel(0.05, plataformas);

    if (crash.getY() > 6 && crash.estaVivo())
    {
        std::cout << "Crash cayo al vacio" << std::endl;

        nivel1.recibirGolpe(false);

        std::cout << "Vidas restantes: "
                  << crash.getVidas() << std::endl;
    }

    nivel1.actualizarPeligros(0.05);


    crashGrafico->setPos(crash.getX() * escala,sueloY + crash.getY() * escala - 32);
    if (spriteCrash != nullptr)
    {
        spriteCrash->setPos(crash.getX() * escala - 6,
        sueloY + crash.getY() * escala - 44);
    }

    barreraGrafica->setPos(
        nivel1.getBarreraX() * escala,
        sueloY + nivel1.getBarreraY() * escala - 50
        );

    barreraSuperiorGrafica->setPos(nivel1.getBarreraSuperiorX() * escala,sueloY + nivel1.getBarreraSuperiorY() * escala - 50);

    residuoGrafico->setPos(nivel1.getResiduoX() * escala,sueloY + nivel1.getResiduoY() * escala - 18);

    bool golpeResiduo =residuoGrafico->collidesWithItem(crashGrafico);

    bool golpeBarrera =barreraGrafica->collidesWithItem(crashGrafico);

    bool golpeBarreraSuperior =barreraSuperiorGrafica->collidesWithItem(crashGrafico);

    piezaGrafica1->setVisible(!nivel1.pieza1Recogida());
    piezaGrafica2->setVisible(!nivel1.pieza2Recogida());
    piezaGrafica3->setVisible(!nivel1.pieza3Recogida());

    maquinaGrafica->setPos(
        nivel1.getMaquinaX() * escala,
        sueloY + nivel1.getMaquinaY() * escala - 60
        );


    if (golpeResiduo || golpeBarrera || golpeBarreraSuperior)
    {
    nivel1.recibirGolpe(golpeResiduo);

    crashGrafico->setPos(crash.getX() * escala,sueloY + crash.getY() * escala - 32 );

    residuoGrafico->setPos(nivel1.getResiduoX() * escala,sueloY + nivel1.getResiduoY() * escala - 18);
    }
    //return to the origin
    if (spriteCrash != nullptr)
    {
    spriteCrash->setPos(crash.getX() * escala - 6,sueloY + crash.getY() * escala - 44);
    }

    if (nivel1.getPiezasRecolectadas() > piezasAnteriores)
    {
        sonidoPieza.play();
    }

    piezasAnteriores = nivel1.getPiezasRecolectadas();


    if (crash.getVidas() < vidasAnteriores)
    {
        sonidoGolpe.play();
    }

    vidasAnteriores = crash.getVidas();


    vidasTexto->setPlainText(QString("VIDAS: %1").arg(crash.getVidas()));
    piezasTexto->setPlainText(QString("PIEZAS: %1/3").arg(nivel1.getPiezasRecolectadas())
        );

    if (!crash.estaVivo())
    {
    temporizador.stop();
    musica.stop();
    QGraphicsTextItem *mensaje = escena.addText("GAME OVER");

    mensaje->setDefaultTextColor(Qt::white);
    mensaje->setFont(QFont("Arial", 28, QFont::Bold));
    mensaje->setPos(205, 140);}
    });


    temporizador.start();


    return aplicacion.exec();
}
