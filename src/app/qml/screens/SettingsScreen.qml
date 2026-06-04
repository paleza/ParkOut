import QtQuick
import QtQuick.Controls

Page {

    property var stackView

    Column {
        anchors.centerIn: parent
        spacing: 20

        Label {
            text: "LEVEL SELECT SCREEN"
        }

        Button {
            text: "Back"
            onClicked: stackView.pop()
        }
    }
}