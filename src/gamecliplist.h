#ifndef GAMECLIPLIST_H
#define GAMECLIPLIST_H

#include <QAbstractListModel>
#include <qimage.h>
#include <qurl.h>

struct S_Clip {
    QString name;
    QUrl thumbnail;
    QUrl videoPath;
    float duration;
};

class GameClipList : public QAbstractListModel {
    Q_OBJECT
    // Q_PROPERTY(QVector<S_Clip> clips READ clips WRITE setClips NOTIFY clipsChanged FINAL)

public:
    explicit GameClipList(QObject *parent = nullptr);

    enum Roles {
        NameRole = Qt::UserRole + 1,
        ThumbnailRole,
        VideoPathRole,
        Duration
    };

    // Basic functionality:
    int rowCount(const QModelIndex &parent = QModelIndex()) const override;

    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;

    QHash<int, QByteArray> roleNames() const override;

    // Add data:
    bool insertRows(int row, int count, const QModelIndex &parent = QModelIndex()) override;

    // Remove data:
    bool removeRows(int row, int count, const QModelIndex &parent = QModelIndex()) override;

    void setClips();

public slots:


signals:
    void clipsChanged();

private:
    QVector<S_Clip> clips;
};

#endif // GAMECLIPLIST_H
