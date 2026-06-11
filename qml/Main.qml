import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

ApplicationWindow {
    id: window
    width: 980
    height: 720
    visible: true
    title: "Car Jam"
    color: "#f3f6fb"

    property real unit: Math.max(34, Math.min((boardArea.width - 24) / game.boardCols, (boardArea.height - 24) / game.boardRows))
    property real boardWidth: unit * game.boardCols
    property real boardHeight: unit * game.boardRows

    function isMovable(id) {
        return game.movableBusIds.indexOf(id) >= 0
    }

    header: Rectangle {
        height: 76
        color: "#ffffff"

        RowLayout {
            anchors.fill: parent
            anchors.leftMargin: 18
            anchors.rightMargin: 18
            spacing: 12

            Label {
                text: "Car Jam"
                font.pixelSize: 28
                font.bold: true
                color: "#172033"
            }

            ComboBox {
                id: levelPicker
                Layout.preferredWidth: 180
                textRole: "name"
                valueRole: "index"
                model: game.levels
                currentIndex: game.levelIndex
                delegate: ItemDelegate {
                    width: levelPicker.width
                    text: modelData.name + (modelData.locked ? "  Bloqueado" : "")
                    enabled: !modelData.locked
                }
                onActivated: game.selectLevel(currentIndex)
            }

            Button {
                text: "Restart"
                onClicked: game.restart()
            }

            Button {
                text: "Undo"
                onClicked: game.undo()
            }

            Item { Layout.fillWidth: true }

            Label {
                text: "Movimentos " + game.moves
                font.pixelSize: 15
                color: "#3a4358"
            }

            Label {
                text: "Tempo " + game.elapsedSeconds + "s"
                font.pixelSize: 15
                color: "#3a4358"
            }

            Label {
                text: "Score " + game.score
                font.pixelSize: 15
                font.bold: true
                color: "#111827"
            }
        }
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 16
        spacing: 12

        RowLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            spacing: 14

            Rectangle {
                id: boardArea
                Layout.fillWidth: true
                Layout.fillHeight: true
                radius: 18
                color: "#dbe4ef"
                border.color: "#c4cfdd"
                border.width: 1
                clip: true

                Rectangle {
                    id: board
                    width: window.boardWidth
                    height: window.boardHeight
                    anchors.centerIn: parent
                    radius: 14
                    color: "#eef3f8"
                    border.color: "#b9c5d4"
                    border.width: 2

                    Repeater {
                        model: game.boardRows * game.boardCols
                        Rectangle {
                            width: window.unit
                            height: window.unit
                            x: (index % game.boardCols) * window.unit
                            y: Math.floor(index / game.boardCols) * window.unit
                            color: (Math.floor(index / game.boardCols) + index) % 2 === 0 ? "#f8fafc" : "#edf2f7"
                            border.color: "#d5dde8"
                            border.width: 1
                        }
                    }

                    Repeater {
                        model: game.platforms
                        Rectangle {
                            x: modelData.col * window.unit + 5
                            y: modelData.row * window.unit + 5
                            width: window.unit - 10
                            height: window.unit - 10
                            radius: 8
                            color: modelData.free ? "#ffffff" : modelData.color
                            border.color: modelData.color
                            border.width: 4

                            Label {
                                anchors.centerIn: parent
                                text: modelData.free ? modelData.id : modelData.occupiedBy
                                font.pixelSize: Math.max(11, window.unit * 0.25)
                                font.bold: true
                                color: modelData.free ? modelData.color : "#ffffff"
                            }
                        }
                    }

                    Repeater {
                        model: game.buses
                        Rectangle {
                            id: busItem
                            property bool horizontalBus: modelData.horizontal
                            property int visualCol: modelData.reverse && horizontalBus ? modelData.col - modelData.length + 1 : modelData.col
                            property int visualRow: modelData.reverse && !horizontalBus ? modelData.row - modelData.length + 1 : modelData.row

                            x: visualCol * window.unit + 4
                            y: visualRow * window.unit + 4
                            width: (horizontalBus ? modelData.length : 1) * window.unit - 8
                            height: (horizontalBus ? 1 : modelData.length) * window.unit - 8
                            radius: 11
                            color: modelData.color
                            border.width: window.isMovable(modelData.id) ? 4 : 2
                            border.color: window.isMovable(modelData.id) ? "#10b981" : "#ffffff"
                            opacity: modelData.status === "boarding" ? 0.74 : 1
                            scale: modelData.status === "driving" ? 1.04 : 1

                            Behavior on x { NumberAnimation { duration: 360; easing.type: Easing.OutCubic } }
                            Behavior on y { NumberAnimation { duration: 360; easing.type: Easing.OutCubic } }
                            Behavior on opacity { NumberAnimation { duration: 220 } }
                            Behavior on scale { NumberAnimation { duration: 180 } }

                            Column {
                                anchors.centerIn: parent
                                spacing: 1

                                Label {
                                    anchors.horizontalCenter: parent.horizontalCenter
                                    text: modelData.id
                                    font.pixelSize: Math.max(12, window.unit * 0.26)
                                    font.bold: true
                                    color: "#ffffff"
                                }

                                Label {
                                    anchors.horizontalCenter: parent.horizontalCenter
                                    text: modelData.occupied + "/" + modelData.capacity
                                    font.pixelSize: Math.max(10, window.unit * 0.19)
                                    font.bold: true
                                    color: "#ffffff"
                                }
                            }

                            Label {
                                anchors.right: parent.right
                                anchors.bottom: parent.bottom
                                anchors.margins: 5
                                text: modelData.direction === "right" ? ">" : modelData.direction === "left" ? "<" : modelData.direction === "down" ? "v" : "^"
                                font.pixelSize: Math.max(14, window.unit * 0.34)
                                font.bold: true
                                color: "#ffffff"
                            }

                            MouseArea {
                                anchors.fill: parent
                                onClicked: game.tapBus(modelData.id)
                            }
                        }
                    }
                }

                BusyIndicator {
                    anchors.centerIn: parent
                    running: game.loading
                    visible: game.loading
                }
            }

            Rectangle {
                Layout.preferredWidth: Math.min(260, window.width * 0.28)
                Layout.fillHeight: true
                radius: 14
                color: "#ffffff"
                border.color: "#d8e0eb"

                ColumnLayout {
                    anchors.fill: parent
                    anchors.margins: 14
                    spacing: 12

                    Label {
                        text: "Passageiros"
                        font.pixelSize: 20
                        font.bold: true
                        color: "#172033"
                    }

                    Flow {
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        spacing: 7

                        Repeater {
                            model: game.passengers
                            Rectangle {
                                width: 24
                                height: 24
                                radius: 12
                                color: modelData.color
                                border.color: "#ffffff"
                                border.width: 2
                            }
                        }
                    }

                    Rectangle {
                        Layout.fillWidth: true
                        height: 1
                        color: "#e5eaf1"
                    }

                    Label {
                        Layout.fillWidth: true
                        text: game.message
                        wrapMode: Text.WordWrap
                        font.pixelSize: 14
                        color: "#3a4358"
                    }

                    Label {
                        text: "Melhor score: " + game.bestScore
                        font.pixelSize: 13
                        color: "#697386"
                    }

                    Label {
                        text: "Melhor tempo: " + (game.bestTime === 0 ? "-" : game.bestTime + "s")
                        font.pixelSize: 13
                        color: "#697386"
                    }
                }
            }
        }
    }

    Rectangle {
        anchors.fill: parent
        visible: game.won || game.lost
        color: "#990f172a"

        Rectangle {
            width: Math.min(380, parent.width - 36)
            height: 240
            anchors.centerIn: parent
            radius: 18
            color: "#ffffff"

            ColumnLayout {
                anchors.fill: parent
                anchors.margins: 22
                spacing: 12

                Label {
                    Layout.alignment: Qt.AlignHCenter
                    text: game.won ? "Nivel concluido" : "Sem movimentos"
                    font.pixelSize: 28
                    font.bold: true
                    color: "#111827"
                }

                Label {
                    Layout.alignment: Qt.AlignHCenter
                    text: game.won ? "Score " + game.score + "  |  Tempo " + game.elapsedSeconds + "s" : "Reinicie ou use Undo para tentar outra ordem."
                    font.pixelSize: 16
                    color: "#3a4358"
                }

                Item { Layout.fillHeight: true }

                RowLayout {
                    Layout.alignment: Qt.AlignHCenter
                    Button {
                        text: "Repetir"
                        onClicked: game.restart()
                    }
                    Button {
                        text: "Proximo"
                        visible: game.won
                        enabled: game.levelIndex < game.levels.length - 1
                        onClicked: game.selectLevel(game.levelIndex + 1)
                    }
                }
            }
        }
    }
}
