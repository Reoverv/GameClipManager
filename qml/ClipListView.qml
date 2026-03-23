import QtQuick
import QtQuick.Controls
import Clipman
import QtQuick.Effects

GridView {
    anchors.fill: parent
    anchors.leftMargin: 20
    anchors.rightMargin: 20
    anchors.topMargin: 75
    anchors.bottomMargin: 20

    readonly property int columns: 3
    cellWidth: Math.floor(width / columns)
    cellHeight: cellWidth / 16 * 9 // set to whatever fits your delegate nicely

    model: clipList
    delegate: Item {
        width: 600
        height: 337

        id: column

        Rectangle {
            id: rectangle

            color: "#2d1b1b"
            radius: 15
            border.width: 3
            anchors.verticalCenter: parent.verticalCenter
            anchors.fill: parent
            anchors.horizontalCenter: parent.horizontalCenter

            Image {
                id: image

                anchors.fill: parent
                anchors.left: parent.left
                anchors.right: parent.right
                anchors.top: parent.top
                anchors.bottom: parent.bottom
                anchors.leftMargin: 10
                anchors.rightMargin: 10
                anchors.topMargin: 10
                anchors.bottomMargin: 10

                layer.enabled: true

                layer.effect: MultiEffect {
                    maskEnabled: true
                    maskSource: mask
                }
                source: thumbnail
                antialiasing: true
                asynchronous: true

                MouseArea {
                    anchors.fill: parent
                    onClicked: {
                        stack.push("ClipInfoView.qml", {
                                       "videoPath": videopath,
                                       "duration": duration
                                   })
                    }
                    hoverEnabled: true
                    cursorShape: Qt.PointingHandCursor
                }

                Item {
                    id: mask
                    width: image.width
                    height: image.height
                    layer.enabled: true
                    visible: false
                    antialiasing: true

                    Rectangle {
                        width: image.width
                        height: image.height
                        color: "black"
                        radius: 15
                    }
                }
                Text {
                    color: "#ffffff"
                    text: name

                    anchors.bottom: parent.bottom
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignTop
                    wrapMode: Text.WordWrap
                    font.styleName: "Medium"
                    font.family: "JetBrainsMono Nerd Font"
                    font.weight: Font.Bold
                    styleColor: "#000000"
                    style: Text.Outline
                    anchors.horizontalCenter: parent.horizontalCenter
                }
            }
        }
    }
}
