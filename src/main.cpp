#include <iostream>
#include <QQmlApplicationEngine>

#include <qdir.h>
#include <qqmlcontext.h>
#include <QQuickWindow>

#include "gamecliplist.h"
#include "../mainwindow.h"
#include <QSqlQuery>

#include "MpvItem.h"
#include "ffmpeg/FfmpegService.h"


int main(int argc, char *argv[])
{
    QQuickWindow::setGraphicsApi(QSGRendererInterface::OpenGL);
    QGuiApplication app(argc, argv);

    QQmlApplicationEngine engine;
    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreationFailed,
        &app,
        []() { QCoreApplication::exit(-1); },
        Qt::QueuedConnection);

    QDir().mkpath("resources");
    QDir().mkpath("resources/images/");

    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName("clips.db");
    bool ok = db.open();

    QSqlQuery q;

    q.exec(R"(
    CREATE TABLE clips (
        id INTEGER PRIMARY KEY AUTOINCREMENT,
        name TEXT UNIQUE,
        thumbnailPath TEXT,
        videoPath TEXT,
        duration FLOAT(2)
    )
)");




    qmlRegisterType<MainWindow>("Clipman", 1, 0, "Mainwindow");
    qmlRegisterType<FfmpegService>("Clipman", 1, 0, "Ffmpeg");
    qmlRegisterType<GameClipList>("Clipman", 1, 0, "GameClipList");
    qmlRegisterType<MpvItem>("Clipman", 1, 0, "MpvItem");

    engine.loadFromModule("clipManager", "Main");


    return QGuiApplication::exec();
}
