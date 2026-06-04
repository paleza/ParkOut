import QtQuick
import QtQuick.Controls

Page {

    Column {
        anchors.centerIn: parent
        spacing: 20

        Label {
            text: "PARK OUT"
            font.pixelSize: 32
        }

        Button {
            text: "Play"
        }

        Button {
            text: "Levels"
        }

        Button {
            text: "Settings"
        }
    }
}