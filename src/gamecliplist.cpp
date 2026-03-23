#include "../gamecliplist.h"

#include <filesystem>
#include <iostream>
#include <QSqlQuery>

#include "ffmpeg/FfmpegService.h"

GameClipList::GameClipList(QObject *parent)
    : QAbstractListModel(parent) {
    FfmpegService::getFrameFromClip();
    setClips();
}


int GameClipList::rowCount(const QModelIndex &parent) const {
    if (parent.isValid())
        return 0;

    return clips.size();
}

QVariant GameClipList::data(const QModelIndex &index, int role) const {
    if (!index.isValid())
        return {};

    S_Clip clip = clips[index.row()];

    switch (role) {
        case NameRole:
            return clip.name;
        case ThumbnailRole:
            return clip.thumbnail;
        case VideoPathRole:
            return clip.videoPath;
        case Duration:
            return clip.duration;
        default:
            return {};
    }
}

QHash<int, QByteArray> GameClipList::roleNames() const {
    return {
        {NameRole, "name"},
        {ThumbnailRole, "thumbnail"},
        {VideoPathRole, "videopath"},
        {Duration, "duration"}

    };
}

bool GameClipList::insertRows(int row, int count, const QModelIndex &parent) {
    beginInsertRows(parent, row, row + count - 1);
    // FIXME: Implement me!
    endInsertRows();
    return true;
}

bool GameClipList::removeRows(int row, int count, const QModelIndex &parent) {
    beginRemoveRows(parent, row, row + count - 1);
    // FIXME: Implement me!
    endRemoveRows();
    return true;
}

const std::string IMAGEFOLDER = "/mnt/harddrivew/Clips/clipManager/";


void GameClipList::setClips() {
    QVector<S_Clip> newClips;
    QSqlQuery q;

    q.exec(R"(
        SELECT * from clips
)");

    while (q.next()) {
        S_Clip clip{
            q.value(1).toByteArray(),
            QUrl::fromLocalFile(q.value(2).toByteArray()),
            QUrl::fromLocalFile(q.value(3).toByteArray()),
            q.value(4).toFloat()
        };

        newClips.push_back(clip);
    }
    if (newClips.isEmpty()) {
        return;
    }

    int first = clips.size();
    int last = first + newClips.size() - 1;

    beginInsertRows(QModelIndex(), first, last);
    clips.append(newClips);
    endInsertRows();

    emit clipsChanged();
}
