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
            text: "Settings"

            width: parent.width

            horizontalAlignment: Text.AlignHCenter

            font.pixelSize: 40
            font.bold: true

            color: "white"
        }

        CheckBox {
            text: "Sound"
            checked: true
        }

        CheckBox {
            text: "Music"
            checked: true
        }

        Button {
            text: "Back"

            width: parent.width

            onClicked: stackView.pop()
        }
    }
}