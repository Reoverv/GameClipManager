#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QDir>
#include <QMainWindow>
#include <QObject>

#include "ffmpeg/FfmpegService.h"


class MainWindow : public QObject {
    Q_OBJECT

public:
    explicit MainWindow(QObject *parent = nullptr);


    Q_INVOKABLE void openFile();

    void openClipInfo();

public slots:
   // void openFile();

    // bool openFile(const QString &fileName);

signals:

private:
    QDir m_currentDir;
    FfmpegService ffmpeg;
};

#endif // MAINWINDOW_H
