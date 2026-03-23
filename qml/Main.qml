import Clipman
import QtQuick
import QtQuick.Controls
import QtQuick.Effects
import QtQuick.Dialogs

Window {
    id: window
    width: 1920
    height: 1080
    visible: true
    color: "#2a2c2d"
    flags: Qt.Dialog
    modality: Qt.ApplicationModal
    title: qsTr("clipManager")


    MpvItem {
        id: mpv

        anchors.fill: parent

        // do not load file on Component.onCompleted
        // onReady: loadFile(["/path/to/video_file.mkv"])

        // the results of all the async methods calls are received by MpvItem::onAsyncReply
        onFileLoaded: commandAsync(["expand-text", "volume is ${volume}"], MpvItem.ExpandText);

        Rectangle {
            width: 200
            height: 40

            Text {
                text: `${mpv.formattedPosition} / ${mpv.formattedDuration}`
                anchors.centerIn: parent
            }
        }

        Slider {
            from: 0
            to: mpv.duration
            value: mpv.position
            onValueChanged: mpv.position = value

            anchors.bottom: mpv.bottom
            anchors.horizontalCenter: mpv.horizontalCenter
            anchors.bottomMargin: 20
            width: mpv.width - 50
        }

        Shortcut {
            sequence: "space"
            onActivated: mpv.pause = !mpv.pause
        }

        Shortcut {
            sequence: "m"
            onActivated: mpv.setPropertyAsync(MpvProperties.Mute, !mpv.getProperty(MpvProperties.Mute))
        }

        Shortcut {
            sequence: "f"
            onActivated: fileDialog.open()
        }

        Shortcut {
            sequence: "escape"
            onActivated: Qt.quit()
        }
    }

    FileDialog {
        id: fileDialog

        title: "Select file"
        currentFolder: StandardPaths.standardLocations(StandardPaths.MoviesLocation)[0]
        onAccepted: {
            mpv.loadFile(selectedFile)
        }
    }


    // StackView {
    //     id: stack
    //     anchors.fill: parent
    //     initialItem: ClipListView {}
    // }

    GameClipList {
        id: clipList
    }

    Ffmpeg {
        id: ffmpeg
    }

    Mainwindow {
        id: mainwindow
    }
}
