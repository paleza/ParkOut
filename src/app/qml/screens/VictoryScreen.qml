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

        width: 280

        spacing: 20

        Label {

            text: "🎉 Victory!"

            width: parent.width

            horizontalAlignment: Text.AlignHCenter

            font.pixelSize: 42
            font.bold: true

            color: "white"
        }

        Label {

            text: "Level Completed"

            width: parent.width

            horizontalAlignment: Text.AlignHCenter

            font.pixelSize: 24

            color: "white"
        }

        Label {

            text: "Moves: 0"

            width: parent.width

            horizontalAlignment: Text.AlignHCenter

            font.pixelSize: 20

            color: "white"
        }

        Button {
            text: "Play Again"
            width: parent.width
        }

        Button {

            text: "Main Menu"

            width: parent.width

            onClicked: stackView.pop()
        }
    }
}