import QtQuick
import QtQuick.Controls
import "screens"

ApplicationWindow {
    visible: true
    width: 800
    height: 600

    title: "ParkOut"

    StackView {
        id: stackView
        anchors.fill: parent

        initialItem: MainMenuScreen {
            stackView: stackView
        }
    }
}