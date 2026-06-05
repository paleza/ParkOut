import QtQuick
import QtQuick.Controls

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

        width: 250

        spacing: 20

        Label {
            text: "Choose Level"

            width: parent.width

            horizontalAlignment: Text.AlignHCenter

            font.pixelSize: 38
            font.bold: true

            color: "white"
        }

        Button {

            text: "Level 1"

            width: parent.width

            onClicked: {

                gameBridge.loadLevel(1)

                stackView.push(
                    "GameScreen.qml",
                    {
                        "stackView": stackView
                    }
                )
            }
        }

        Button {

            text: "Level 2"

            width: parent.width

            onClicked: {

                gameBridge.loadLevel(2)

                stackView.push(
                    "GameScreen.qml",
                    {
                        "stackView": stackView
                    }
                )
            }
        }

        Button {

            text: "Level 3"

            width: parent.width

            onClicked: {

                gameBridge.loadLevel(3)

                stackView.push(
                    "GameScreen.qml",
                    {
                        "stackView": stackView
                    }
                )
            }
        }

        Button {

            text: "Back"

            width: parent.width

            onClicked: stackView.pop()
        }
    }
}