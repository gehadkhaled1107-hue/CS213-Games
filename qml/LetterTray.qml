import QtQuick

// Word X-O: pick a letter here, then click a square on the board.
Item {
    id: root
    property string selected: ""
    signal letterPicked(string letter)

    implicitWidth: 13 * 46
    implicitHeight: 118

    Text {
        anchors.horizontalCenter: parent.horizontalCenter
        text: "PICK A LETTER"
        color: Theme.lilacDeep
        font.family: Theme.px; font.pixelSize: 8
    }
    Grid {
        y: 18
        anchors.horizontalCenter: parent.horizontalCenter
        columns: 13; spacing: 6
        Repeater {
            model: "ABCDEFGHIJKLMNOPQRSTUVWXYZ".split("")
            Item {
                width: 40; height: 44
                PixelBox {
                    width: 40; height: 40
                    shadow: root.selected === modelData ? 1 : 3
                    y: root.selected === modelData ? 2 : 0
                    color: root.selected === modelData ? Theme.sun : Theme.paper
                    Text { anchors.centerIn: parent; text: modelData; color: Theme.ink; font.family: Theme.px; font.pixelSize: 16 }
                }
                MouseArea {
                    anchors.fill: parent
                    cursorShape: Game.humanTurn ? Qt.PointingHandCursor : Qt.ArrowCursor
                    onClicked: if (Game.humanTurn) root.letterPicked(modelData)
                }
            }
        }
    }
}
