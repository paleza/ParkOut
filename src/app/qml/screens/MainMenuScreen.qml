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

    Label {
        id: titleLabel

        text: "ParkOut"

        anchors {
            horizontalCenter: parent.horizontalCenter
            top: parent.top
            topMargin: 60
        }

        color: "white"

        font.pixelSize: 82
        font.bold: true
        font.italic: true

        style: Text.Outline
        styleColor: "#6AAEF5"
    }

    Rectangle {
        width: 220
        height: 100

        anchors {
            horizontalCenter: parent.horizontalCenter
            verticalCenter: parent.verticalCenter
            verticalCenterOffset: -70
        }

        radius: 18

        color: "#FFFFFF"

        border.color: "#E6E6E6"
        border.width: 1

        Button {
            anchors.fill: parent

            flat: true

            onClicked: stackView.push(
                "GameScreen.qml",
                { "stackView": stackView }
            )

            contentItem: Column {

                anchors.centerIn: parent

                spacing: 5

                Label {
                    text: "▶"
                    color: "#348CFF"
                    font.pixelSize: 42
                    horizontalAlignment: Text.AlignHCenter
                    width: parent.width
                }

                Label {
                    text: "PLAY"
                    color: "#194D9A"
                    font.pixelSize: 24
                    font.bold: true
                    horizontalAlignment: Text.AlignHCenter
                    width: parent.width
                }
            }
        }
    }

    Rectangle {
        width: 220
        height: 100

        anchors {
            horizontalCenter: parent.horizontalCenter
            top: parent.verticalCenter
            topMargin: 55
        }

        radius: 18

        color: "#FFFFFF"

        border.color: "#E6E6E6"
        border.width: 1

        Button {
            anchors.fill: parent

            flat: true

            onClicked: stackView.push(
                "LevelSelectScreen.qml",
                { "stackView": stackView }
            )

            contentItem: Column {

                anchors.centerIn: parent

                spacing: 5

                Label {
                    text: "☰"
                    color: "#348CFF"
                    font.pixelSize: 36
                    horizontalAlignment: Text.AlignHCenter
                    width: parent.width
                }

                Label {
                    text: "LEVELS"
                    color: "#194D9A"
                    font.pixelSize: 24
                    font.bold: true
                    horizontalAlignment: Text.AlignHCenter
                    width: parent.width
                }
            }
        }
    }

    Button {

        width: 65
        height: 65

        anchors {
            left: parent.left
            bottom: parent.bottom
            leftMargin: 25
            bottomMargin: 25
        }

        flat: true

        onClicked: stackView.push(
            "SettingsScreen.qml",
            { "stackView": stackView }
        )

        contentItem: Label {
            text: "⚙"
            color: "white"
            font.pixelSize: 34
            horizontalAlignment: Text.AlignHCenter
            verticalAlignment: Text.AlignVCenter
        }

        background: Rectangle {
            color: "transparent"
            border.color: "white"
            border.width: 3
            radius: 32
        }
    }
}