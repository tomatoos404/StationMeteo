#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTimer>
#include <QSqlDatabase>
#include "carte.h"

// Réglages de la mesure
const int CANAL_SONDE    = 1;
const int PERIODE        = 5000;
const int NB_MESURES_MAX = 60;

// Étalonnage : température = A*valeur + B
const double A = 0.32;
const double B = -22.94;

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = 0);
    ~MainWindow();

private slots:
    void on_boutonDemarrer_clicked();
    void on_boutonArreter_clicked();
    void faireMesure();

private:
    bool connecterBDD();
    void enregistrerMesure(int valeur, double tension, double temperature);

    Ui::MainWindow *ui;
    Carte carte;
    QTimer *timer;
    QSqlDatabase bdd;
    int nbMesures;
};

#endif
