import QtQuick

// Numerical game: pick a number here, then click a square on the board.
Item {
    id: root
    property int selected: 0
    signal numberPicked(int n)

    implicitWidth: row.width
    implicitHeight: 98

    Text {
        anchors.horizontalCenter: parent.horizontalCenter
        text: Game.currentPlayer === 0 ? "PICK AN ODD NUMBER" : "PICK AN EVEN NUMBER"
        color: Game.currentPlayer === 0 ? Theme.rose : Theme.lilacDeep
        font.family: Theme.px; font.pixelSize: 8
    }
    Row {
        id: row
        y: 22
        anchors.horizontalCenter: parent.horizontalCenter
        spacing: 10
        Repeater {
            model: 9
            Item {
                id: tile
                readonly property int n: index + 1
                readonly property int st: Game.numberStates[index] === undefined ? 1 : Game.numberStates[index]  // 0 ok, 1 used, 2 other player's
                width: 56; height: 62
                opacity: st === 2 ? 0.4 : 1
                PixelBox {
                    width: 52; height: 52
                    shadow: root.selected === tile.n ? 1 : 4
                    y: root.selected === tile.n ? 3 : (ma.containsMouse && tile.st === 0 ? -2 : 0)
                    color: tile.st === 1 ? Theme.grayCard : (root.selected === tile.n ? Theme.sun : Theme.paper)
                    Text {
                        anchors.centerIn: parent
                        text: tile.n
                        color: tile.st === 1 ? Theme.muted : (tile.n % 2 === 1 ? Theme.rose : Theme.lilacDeep)
                        font.family: Theme.px; font.pixelSize: 24
                    }
                }
                MouseArea {
                    id: ma
                    anchors.fill: parent
                    hoverEnabled: true
                    cursorShape: tile.st === 0 && Game.humanTurn ? Qt.PointingHandCursor : Qt.ArrowCursor
                    onClicked: if (tile.st === 0 && Game.humanTurn) root.numberPicked(tile.n)
                }
            }
        }
    }
}
