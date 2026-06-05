import QtQuick

Rectangle {

    property color busColor: "red"

    width: 58
    height: 58

    radius: 8

    color: busColor

    border.width: 2
    border.color: "black"

    Text {
        anchors.centerIn: parent
        text: "🚌"
        font.pixelSize: 24
    }
}b