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

    Repeater {

        model: gameBridge.platformCount()

        Rectangle {

            property int platformIndex: index

            x: gameBridge.platformCol(platformIndex) * 60
            y: gameBridge.platformRow(platformIndex) * 60

            width: 58
            height: 58

            radius: 10

            property var platformColors: [
                "#EF5350",
                "#42A5F5",
                "#66BB6A",
                "#FDD835"
            ]

            color: platformColors[
                platformIndex % platformColors.length
            ]

            border.width: 2
            border.color: "#202020"

            Rectangle {

                anchors.horizontalCenter: parent.horizontalCenter
                anchors.top: parent.top
                anchors.topMargin: 6

                width: 20
                height: 16

                radius: 2

                color: "#FFFFFF"
            }

            Rectangle {

                anchors.horizontalCenter: parent.horizontalCenter
                anchors.bottom: parent.bottom
                anchors.bottomMargin: 6

                width: 4
                height: 20

                color: "#8D6E63"
            }

            Text {

                anchors.centerIn: parent

                text: "🚏"

                font.pixelSize: 24
            }
        }
    }

    Repeater {

        model: gameBridge.busCount()

        Rectangle {

            property int busIndex: index

            property bool departed: false

            visible: !departed

            x: gameBridge.busCol(busIndex) * 60
            y: gameBridge.busRow(busIndex) * 60

            Behavior on x {
                NumberAnimation {
                    duration: 500
                }
            }

            Behavior on y {
                NumberAnimation {
                    duration: 500
                }
            }

            width: gameBridge.busSize(busIndex) * 60 - 2
            height: 58

            radius: 12

            color: gameBridge.busColor(busIndex)

            border.width: 2
            border.color: "#202020"

            Rectangle {

                anchors.fill: parent
                anchors.margins: 3

                radius: 10

                color: "transparent"

                border.width: 1
                border.color: "#55FFFFFF"
            }

            Rectangle {
                x: 10
                y: 8

                width: 18
                height: 12

                radius: 2

                color: "#D6F0FF"
            }

            Rectangle {
                x: 34
                y: 8

                width: 18
                height: 12

                radius: 2

                color: "#D6F0FF"
            }

            Rectangle {

                x: 58
                y: 8

                width: 18
                height: 12

                radius: 2

                color: "#D6F0FF"

                visible: parent.width > 100
            }

            Rectangle {

                x: 12
                y: parent.height - 6

                width: 12
                height: 12

                radius: 6

                color: "#202020"
            }

            Rectangle {

                x: parent.width - 24
                y: parent.height - 6

                width: 12
                height: 12

                radius: 6

                color: "#202020"
            }

            Text {

                anchors.centerIn: parent

                text: gameBridge.busId(busIndex)

                color: "white"

                font.bold: true
                font.pixelSize: 18
            }

            MouseArea {

                anchors.fill: parent

                onClicked: {

                    var wrongBus =
                        gameBridge.busColor(busIndex)
                        !==
                        gameBridge.firstPassengerColor()

                    gameBridge.moveBus(
                        gameBridge.busId(busIndex)
                    )

                    parent.x =
                        gameBridge.busCol(busIndex) * 60

                    parent.y =
                        gameBridge.busRow(busIndex) * 60

                    departTimer.start()

                    if (wrongBus)
                    {
                        console.log("YOU LOSE")
                    }
                }

            }

            Timer {

                id: departTimer

                interval: 600
                repeat: false

                onTriggered: {

                    departed = true
                }
            }
        }
    }
}
