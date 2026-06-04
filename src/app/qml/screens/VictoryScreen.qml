import QtQuick
import QtQuick.Controls

Page {

    property var stackView

    Column {
        anchors.centerIn: parent
        spacing: 20

        Label {
            text: "VICTORY SCREEN"
        }

        Button {
            text: "Back to Menu"
            onClicked: stackView.pop()
        }
    }
}