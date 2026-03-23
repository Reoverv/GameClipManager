import QtQuick
import QtMultimedia
import QtQuick.Controls

Rectangle {
    MediaDevices {
        id: mediaDevices
    }
    required property url videoPath
    required property double duration
    width: 1920
    height: 1080
    color: "#1a0f0e"
    // color: "#241715"
    anchors.fill: parent
    id: homeNode
    Component.onCompleted: {
        const devices = mediaDevices.audioOutputs

        for (let i = 0; i < devices.length; i++) {
            console.log("Device:", devices[i].description)

            if (devices[i].description === "Game") {
                console.log("Using GameSink")
                audioOut.device = devices[i]
                break
            }
        }


    }

    Shortcut {
        sequence: "space"
        onActivated: playPauseButton.clicked()
    }

    RoundButton {
        text: "Back"
        onClicked: {
            stack.pop()
        }
    }

    Row {
        id: row
        anchors.left: parent.left
        anchors.top: parent.top
        anchors.leftMargin: 20
        anchors.topMargin: 20
        anchors.rightMargin: width / 2

        spacing: 10

        Rectangle {
            width: Math.min(homeNode.width, homeNode.height * 16 / 9) / 1.7
            height: homeNode.height
            visible: true
            color: "#00ffffff"
            clip: false

            Column {
                id: column
                anchors.fill: parent
                spacing: 20
                Rectangle {
                    id: rectangle
                    width: Math.min(homeNode.width,
                        homeNode.height * 16 / 9) / 1.7
                    height: width * 9 / 16
                    radius: 30
                    color: "#a12222"

                    VideoOutput {

                        id: videoOutput

                        anchors.fill: parent
                        layer.enabled: true
                        visible: mediaPlayer.hasVideo
                    }
                    AudioOutput {
                        id: audioOut
                    }

                    MediaPlayer {
                        id: mediaPlayer
                        loops: 9999
                        videoOutput: videoOutput
                        audioOutput: audioOut
                        source: homeNode.videoPath

                        onTracksChanged: {
                            activeAudioTrack = 1
                            mediaPlayer.play()
                        }

                        onPositionChanged: {
                            if (!seekable)
                                return

                            if (mediaPlayer.position / 1000 < rangeSlider.first.value
                                || mediaPlayer.position / 1000 > rangeSlider.second.value) {
                                mediaPlayer.setPosition(
                                    rangeSlider.first.value * 1000)
                            }
                        }
                    }
                }

                RoundButton {
                    id: playPauseButton

                    property bool playing: true
                    property url iconSource: "qrc:/Resources/play.svg"

                    width: 100
                    height: 60
                    radius: 20
                    anchors.horizontalCenter: parent.horizontalCenter

                    topPadding: 6

                    display: AbstractButton.IconOnly
                    icon.source: iconSource
                    onClicked: {
                        console.log(mediaPlayer.audioTracks)
                        if (playing) {
                            mediaPlayer.pause()
                            playing = false
                            iconSource = "qrc:/Resources/pause.svg"
                        } else {
                            mediaPlayer.play()
                            playing = true
                            iconSource = "qrc:/Resources/play.svg"
                        }
                    }
                }

                Rectangle {
                    id: rectangle1

                    Row {
                        anchors.fill: parent

                        RangeSlider {
                            id: rangeSlider
                            width: parent.width / 1.1
                            height: 35
                            enabled: true
                            live: false

                            to: homeNode.duration
                            second.value: homeNode.duration

                            anchors.centerIn: parent

                            background: Rectangle {
                                color: "#633838"
                                radius: 20
                                implicitHeight: 8
                            }

                            second.handle {
                                width: 15
                                height: 30
                            }

                            first.handle {
                                width: 15
                                height: 30
                            }

                            ProgressBar {
                                id: progressBar
                                width: parent.width
                                height: 35

                                to: homeNode.duration
                                value: mediaPlayer.position / 1000
                                anchors.centerIn: parent

                                background: Rectangle {
                                    visible: false
                                }

                                contentItem: Rectangle {
                                    implicitHeight: 14
                                    radius: 0
                                    color: "#b36666"
                                    width: progressBar.position * parent.width
                                    anchors.verticalCenter: parent.verticalCenter
                                }

                                Rectangle {
                                    id: handle
                                    x: progressBar.leftPadding + progressBar.visualPosition
                                        * (progressBar.availableWidth - width)
                                    y: progressBar.topPadding
                                        + progressBar.availableHeight / 2 - height / 2
                                    z: 3
                                    width: 20
                                    height: 50
                                    radius: 10
                                    color: handleMouse.pressed ? "#ab2c2c" : "#2d0a0a"
                                    border.color: "#cbb9b9"

                                    MouseArea {
                                        id: handleMouse
                                        anchors.fill: parent
                                        drag.axis: Drag.XAxis

                                        onPressed: {
                                            console.log("HEllo world")
                                            mediaPlayer.pause()
                                        }

                                        onReleased: mediaPlayer.play()

                                        onPositionChanged: mouse => {
                                            let pos = mouse.x + handle.x
                                            let ratio = Math.max(
                                                0, Math.min(
                                                    1,
                                                    pos / progressBar.availableWidth))
                                            let newPos = ratio
                                                * progressBar.to * 1000

                                            mediaPlayer.setPosition(
                                                newPos)
                                        }
                                    }
                                }
                            }
                        }
                    }

                    width: parent.width / 1.1
                    height: parent.height / 10
                    color: "#472525"
                    radius: 40
                    border.width: 0
                    anchors.horizontalCenter: parent.horizontalCenter
                }
                RoundButton {
                    text: "Export clip"
                    anchors.horizontalCenter: parent.horizontalCenter
                    font.weight: Font.Bold
                    font.underline: false
                    font.bold: true
                    font.family: "JetBrainsMono Nerd Font"
                    font.pointSize: 20

                    width: 200
                    height: 60
                    radius: 20

                    onClicked: {
                        ffmpeg.setSecondValue(rangeSlider.second.value)
                        ffmpeg.setFirstValue(rangeSlider.first.value)
                        ffmpeg.exportClip(homeNode.videoPath)
                    }
                }
            }
        }
    }
}
