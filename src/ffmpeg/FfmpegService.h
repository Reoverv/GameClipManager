#ifndef FFMPEG_H
#define FFMPEG_H

#include <filesystem>
#include <QObject>
#include <QProcess>
#include <QSet>
#include <QUrl>

class FfmpegService : public QObject {
    Q_OBJECT
    Q_PROPERTY(float firstValue READ firstValue WRITE setFirstValue NOTIFY firstValueChanged FINAL)
    Q_PROPERTY(
        float secondValue READ secondValue WRITE setSecondValue NOTIFY secondValueChanged FINAL)

public:
    explicit FfmpegService(QObject *parent = nullptr);

    static float generateClipLenght(std::filesystem::path videoPath);

    static void getFrameFromClip();

    static void generateThumbnail(std::filesystem::path videoPath, QString outputFile);

    float secondValue() const;

    float firstValue() const;

signals:
    void secondValueChanged();

    void firstValueChanged();

public slots:
    void setFirstValue(float newFirstValue);
    void setSecondValue(float newSecondValue);
    void exportClip(QUrl videoPath) const;

private:
    float m_secondValue;
    float m_firstValue;
};

#endif // FFMPEG_H
