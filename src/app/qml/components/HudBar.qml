import QtQuick
import QtQuick.Controls

Rectangle {

    property int moves: 0
    property int passengers: 0

    width: 400
    height: 60

    radius: 12

    color: "white"

    Row {

        anchors.centerIn: parent

        spacing: 50

        Label {
            text: "Moves: " + moves
            font.pixelSize: 18
        }

        Label {
            text: "Passengers: " + passengers
            font.pixelSize: 18
        }
    }
}