#include "FfmpegService.h"
#include <QProcess>
#include <QStringList>
#include <QtLogging>
#include <filesystem>
#include <iostream>
#include <QDir>

#include <QUrl>
#include <QSqlQuery>
#include <set>
#include <QMimeData>
#include <QGuiApplication>
#include <QClipboard>
#include <sys/stat.h>

#include "../gamecliplist.h"

using std::set, std::string;

const std::string IMAGEFOLDER = "/resources/images/";
const std::string CLIPFOLDER = "/mnt/harddrivew/Clips/";

FfmpegService::FfmpegService(QObject *parent) : QObject{parent}, m_firstValue(0), m_secondValue(0) {
}



void FfmpegService::getFrameFromClip() {
    QString ffmpeg = "ffmpeg";
    QString program = "ffmpeg";

    QString dir = QDir().absolutePath() + QString::fromStdString(IMAGEFOLDER);

    QSqlDatabase db = QSqlDatabase::database();
    db.transaction();

    QSqlQuery q;
    q.prepare(R"(
            INSERT INTO clips (name, thumbnailPath, videoPath, duration)
            VALUES (?,?,?,?)
         )");

    for (const auto &entry: std::filesystem::directory_iterator(CLIPFOLDER)) {
        std::filesystem::path videoPath = entry.path();

        auto clipName = QString::fromStdString(videoPath.stem().string() + ".jpg");

        auto fTime = std::filesystem::last_write_time(entry);


        if (is_directory(videoPath))
            continue;
        auto outputFile = QString::fromStdString(dir.toStdString()) + clipName;

        q.addBindValue(clipName);
        q.addBindValue(outputFile);
        q.addBindValue(entry.path().c_str());
        q.addBindValue(0.0);

        if (!q.exec()) {
            continue;
        }

        generateThumbnail(videoPath, outputFile);

        QSqlQuery q2;
        q2.prepare(R"(
            UPDATE clips
            SET duration = ?
            WHERE name = ?
         )");

        float clipLenght = generateClipLenght(videoPath);

        qDebug() << clipLenght;

        q2.addBindValue(qRound(clipLenght * 10) / 10.0);
        q2.addBindValue(clipName);

        q2.exec();
    }
    db.commit();
}

void FfmpegService::generateThumbnail(std::filesystem::path videoPath, QString outputFile) {
    QProcess *proc = new QProcess;


    QStringList args;
    args << "-ss" << "10%" << "-i" << QString::fromStdString(videoPath) << "-frames:v"
            << "1"
            << "-vf" << "scale=640:360"
            << "-update" << "1"
            << "-y" << outputFile;

    proc->start("ffmpeg", args);
    //connect(proc, &QProcess::finished, proc, &QObject::deleteLater);
    proc->waitForFinished();
    delete(proc);
}

float FfmpegService::generateClipLenght(std::filesystem::path videoPath) {
    QProcess *process = new QProcess;

    QStringList args;
    args << "-i" << QString::fromStdString(videoPath)
            << "-show_entries" << "format=duration"
            << "-v" << "quiet"
            << "-of" << "csv=p=0";
    process->start("ffprobe", args);


    process->waitForFinished();
    float clipLenght = process->readAllStandardOutput().trimmed().toFloat();
    return clipLenght;
}

float FfmpegService::firstValue() const {
    return m_firstValue;
}

void FfmpegService::setFirstValue(float newFirstValue) {
    if (qFuzzyCompare(m_firstValue, newFirstValue))
        return;
    m_firstValue = newFirstValue;
    emit firstValueChanged();
}

float FfmpegService::secondValue() const {
    return m_secondValue;
}

void FfmpegService::setSecondValue(float newSecondValue) {
    if (qFuzzyCompare(m_secondValue, newSecondValue))
        return;
    m_secondValue = newSecondValue;

    emit secondValueChanged();
}

void FfmpegService::exportClip(QUrl videoPath) const {
    QString path = videoPath.toLocalFile();
    auto output = QString::fromStdString(CLIPFOLDER + "out.mp4");

    QProcess *process = new QProcess;
    QStringList args;
    const int targetBitrate = (75497472.0 / (secondValue() - firstValue()));

    args << "-i" << path
            //   << "-c:v" << "hevc_nvenc"
            << "-maxrate" << QString::number(targetBitrate / 1000) + "k"
            << "-b:v" << QString::number(targetBitrate / 1000) + "k"
            << "-ss" << QString::number(static_cast<int>(firstValue()))
            << "-to" << QString::number(static_cast<int>(secondValue()))
            << "-filter_complex" << "[0:a]amerge=inputs=2[aout]"
            << "-map" << "0:v"
            << "-map" << "[aout]"
            << "-vf" << "scale=1920:1080"
            << "-y"
            << "-c:v" << "hevc_nvenc"
            << "-c:a" << "aac" << output;
    process->start("ffmpeg", args);
    qDebug() << args;

    process->waitForFinished();
    qDebug() << process->readAllStandardError();
    delete(process);

    QMimeData *mime = new QMimeData;
    mime->setUrls({QUrl::fromLocalFile(output)});
    QGuiApplication::clipboard()->setMimeData(mime);
}
