import QtQuick
import QtQuick.Controls
import "../components"

Page {

    property var stackView
    property bool showVictory: false

    background: Rectangle {
        gradient: Gradient {
            GradientStop { position: 0.0; color: "#CBEAFF" }
            GradientStop { position: 1.0; color: "#7FCBFF" }
        }
    }

    Timer {

        id: victoryTimer

        interval: 1200

        repeat: false

        running: gameBridge
                 ? gameBridge.passengerCount === 0
                   && gameBridge.moveCount > 0
                   && !showVictory
                 : false

        onTriggered: {

            showVictory = true
        }
    }

    Rectangle {

        anchors.fill: parent

        visible: showVictory

        color: "#66000000"

        z: 999

        Rectangle {

            anchors.centerIn: parent

            width: 340
            height: 220

            radius: 20

            color: "white"

            border.width: 3
            border.color: "#42A5F5"

            Column {

                anchors.centerIn: parent

                spacing: 20

                Label {

                    text: "🎉 LEVEL COMPLETE 🎉"

                    color: "#1565C0"

                    font.pixelSize: 24
                    font.bold: true
                }

                Label {

                    text: gameBridge
                          ? "Moves: " + gameBridge.moveCount
                          : ""

                    color: "#202020"

                    font.pixelSize: 18
                }

                Button {

                    text: "Back To Levels"

                    width: 180

                    onClicked: {

                        showVictory = false

                        stackView.pop()
                    }
                }
            }
        }
    }

    Column {

        anchors.centerIn: parent
        spacing: 15

        Label {

            text: "ParkOut"

            color: "white"

            font.pixelSize: 42
            font.bold: true
            font.italic: true
        }

        Column {

            spacing: 10

            Row {

                spacing: 40

                Label {

                    text: gameBridge
                          ? "Moves: " + gameBridge.moveCount
                          : "Moves: 0"

                    color: "white"
                    font.pixelSize: 20
                }

                Label {

                    text: gameBridge
                          ? "Waiting: " + gameBridge.passengerCount
                          : "Waiting: 0"

                    color: "white"
                    font.pixelSize: 20
                }
            }

            Row {

                spacing: 6

                Repeater {

                    model: gameBridge
                           ? gameBridge.passengerCount
                           : 0

                    Rectangle {

                        width: 22
                        height: 22

                        radius: 11

                        color: gameBridge.passengerColor(index)

                        border.width: 1
                        border.color: "white"

                        Text {

                            anchors.centerIn: parent

                            text: "👤"

                            font.pixelSize: 12
                        }
                    }
                }
            }
        }

        BoardGrid {

            rows: gameBridge ? gameBridge.boardRows : 8
            cols: gameBridge ? gameBridge.boardCols : 8
        }

        Row {

            spacing: 20

            Button {

                text: "Undo"
                width: 160

                onClicked: {
                    if (gameBridge)
                        gameBridge.undo()
                }
            }

            Button {

                text: "Menu"
                width: 160

                onClicked: stackView.pop()
            }
        }
    }
}