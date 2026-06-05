import QtQuick

Item {

    property int rows: 8
    property int cols: 8

    width: 480
    height: 480

    Grid {

        anchors.fill: parent

        rows: parent.rows
        columns: parent.cols

        spacing: 2

        Repeater {

            model: rows * cols

            Rectangle {

                width: 58
                height: 58

                radius: 4

                color: "white"

                border.width: 1
                border.color: "#A0CFFF"
            }
        }
    }

    Rectangle {
        x: 7 * 60
        y: 2 * 60

        width: 58
        height: 58

        radius: 8

        color: "#FFE082"

        border.width: 2
        border.color: "#F9A825"

        Text {
            anchors.centerIn: parent
            text: "P"
            font.pixelSize: 24
            font.bold: true
        }
    }

    Rectangle {
        x: 7 * 60
        y: 5 * 60

        width: 58
        height: 58

        radius: 8

        color: "#FFE082"

        border.width: 2
        border.color: "#F9A825"

        Text {
            anchors.centerIn: parent
            text: "P"
            font.pixelSize: 24
            font.bold: true
        }
    }

    Repeater {

        model: gameBridge.busCount()

        Rectangle {

            property int busIndex: index

            x: gameBridge.busCol(busIndex) * 60
            y: gameBridge.busRow(busIndex) * 60

            width: gameBridge.busSize(busIndex) * 60 - 2
            height: 58

            radius: 8

            color: gameBridge.busColor(busIndex)

            border.width: 2
            border.color: "black"

            Text {

                anchors.centerIn: parent

                text: gameBridge.busId(busIndex)

                color: "white"

                font.bold: true
            }

            MouseArea {

                anchors.fill: parent

                onClicked: {

                    gameBridge.moveBus(
                        gameBridge.busId(busIndex)
                    )

                    parent.x =
                        gameBridge.busCol(busIndex) * 60

                    parent.y =
                        gameBridge.busRow(busIndex) * 60
                }
            }
        }
    }
}