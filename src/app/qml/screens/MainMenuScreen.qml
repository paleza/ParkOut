import QtQuick
import QtQuick.Controls

Page {

    property var stackView

    Column {
        anchors.centerIn: parent
        spacing: 20

        Label {
            text: "PARK OUT"
            font.pixelSize: 32
        }

        Button {
            text: "Play"

            onClicked: stackView.push(
                "GameScreen.qml",
                { "stackView": stackView }
            )
        }

        Button {
            text: "Levels"

            onClicked: stackView.push(
                "LevelSelectScreen.qml",
                { "stackView": stackView }
            )
        }

        Button {
            text: "Settings"

            onClicked: stackView.push(
                "SettingsScreen.qml",
                { "stackView": stackView }
            )
        }
    }
}