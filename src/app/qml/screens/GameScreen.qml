import QtQuick
import QtQuick.Controls
import "../components"

Page {

    property var stackView

    background: Rectangle {
        gradient: Gradient {
            GradientStop { position: 0.0; color: "#CBEAFF" }
            GradientStop { position: 1.0; color: "#7FCBFF" }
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

        Row {

            spacing: 40

            Label {
                text: gameBridge ? "Moves: " + gameBridge.moveCount : "Moves: 0"

                color: "white"
                font.pixelSize: 20
            }

            Label {
                text: "Passengers: 0"

                color: "white"
                font.pixelSize: 20
            }
        }

        BoardGrid {

            rows: gameBridge ? gameBridge.boardRows : 8
            cols: gameBridge ? gameBridge.boardCols : 8
        }

        Row {

            spacing: 20

            Button {

                text: "Move Bus 1"
                width: 140

                onClicked: {
                    if (gameBridge)
                        gameBridge.moveBus(1)
                }
            }

            Button {

                text: "Undo"
                width: 140

                onClicked: {
                    if (gameBridge)
                        gameBridge.undo()
                }
            }

            Button {

                text: "Menu"
                width: 140

                onClicked: stackView.pop()
            }
        }
    }
}