import QtQuick

Item {
    id: root
    property int selectedNumber: 0
    property string selectedLetter: ""
    signal cellClicked(int index)

    readonly property int rows: Math.max(1, Game.rows)
    readonly property int cols: Math.max(1, Game.cols)
    readonly property real cell: Math.floor(Math.min(width / cols, height / rows))
    property int hoverIndex: -1
    readonly property bool holes: Game.gameId === 6 || Game.gameId === 7   // boards with squares missing

    Item {
        id: frame
        anchors.centerIn: parent
        width: root.cell * root.cols + (Game.gameId === 3 ? 0 : 6)
        height: root.cell * root.rows + (Game.gameId === 3 ? 0 : 6)

        PixelBox {   // the frame (not drawn when the board has holes: every square has its own border)
            anchors.fill: parent
            visible: !root.holes
            color: Game.gameId === 3 ? Theme.lilacDeep : Theme.ink
            shadow: 8
        }

        Item {
            anchors.centerIn: parent
            width: root.cell * root.cols; height: root.cell * root.rows

            Repeater {
                model: root.rows * root.cols
                BoardCell {
                    gameId: Game.gameId
                    idx: index
                    row: Math.floor(index / root.cols)
                    col: index % root.cols
                    x: col * root.cell; y: row * root.cell
                    size: root.cell
                    value: Game.cells[index] === undefined ? "" : Game.cells[index]
                    hidden: Game.hidden[index] === true
                    selected: Game.selectedIndex === index
                    isPlayed: Game.played[index] === true
                    hovered: Game.humanTurn && root.hoverIndex === index
                    columnHover: Game.humanTurn && Game.gameId === 3 && root.hoverIndex >= 0 && (root.hoverIndex % root.cols) === col
                    ghost: Game.gameId === 1 ? (root.selectedNumber > 0 ? String(root.selectedNumber) : "")
                         : Game.gameId === 10 ? root.selectedLetter
                         : (Game.gameId === 2 || Game.gameId === 9) ? ""
                         : Game.currentSymbol

                    MouseArea {
                        anchors.fill: parent
                        hoverEnabled: true
                        cursorShape: Game.humanTurn ? Qt.PointingHandCursor : Qt.ArrowCursor
                        onEntered: root.hoverIndex = index
                        onExited: if (root.hoverIndex === index) root.hoverIndex = -1
                        onClicked: root.cellClicked(index)
                    }
                }
            }
        }
    }
}
