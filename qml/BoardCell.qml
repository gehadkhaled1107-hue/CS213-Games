import QtQuick

// One square of the board. Looks different per game, but the code stays small.
Item {
    id: root
    property int gameId: 0
    property int idx: 0
    property int row: 0
    property int col: 0
    property real size: 100
    property string value: ""      // what the game says is in this cell ("" = empty)
    property bool isPlayed: false  // Memory game: a hidden mark is here
    property bool hidden: false     // not part of the board (Pyramid / Diamond)
    property bool selected: false   // 4x4 game: the piece you picked
    property bool hovered: false
    property bool columnHover: false
    property string ghost: ""      // faded preview of the mark that would be placed
    signal clicked(int index)

    width: size; height: size
    visible: !hidden

    readonly property bool isFour: gameId === 3
    readonly property color markColor: gameId === 10 ? Theme.lilacDeep
                                      : value === "X" ? Theme.rose
                                      : value === "O" ? Theme.lilacDeep
                                      : value === "S" ? Theme.rose
                                      : value === "U" ? Theme.teal
                                      : (parseInt(value) % 2 === 1 ? Theme.rose : Theme.lilacDeep)

    onValueChanged: if (value !== "") pop.restart()

    // ---------- tic-tac-toe style cell ----------
    Rectangle {
        visible: !root.isFour
        anchors.fill: parent; anchors.margins: 3
        color: root.selected ? Theme.sun
             : root.isPlayed && root.value === "" ? Theme.lilacPop
             : root.hovered ? "#FFFFFF" : Theme.paper
        border.width: 4; border.color: Theme.ink
        antialiasing: false

        Text {
            id: mark
            anchors.centerIn: parent
            visible: root.value !== ""
            text: root.value
            color: root.markColor
            font.family: Theme.px
            font.pixelSize: Math.max(16, Math.floor(root.size * 0.5 / 8) * 8)
            transformOrigin: Item.Center
            SequentialAnimation on scale {
                id: pop
                running: false
                NumberAnimation { from: 0.1; to: 1.25; duration: 140; easing.type: Easing.OutQuad }
                NumberAnimation { to: 1.0; duration: 120; easing.type: Easing.InOutQuad }
            }
        }
        Text {   // hidden card in the Memory game
            anchors.centerIn: parent
            visible: root.isPlayed && root.value === ""
            text: "?"
            color: Theme.paper
            font.family: Theme.px
            font.pixelSize: Math.max(16, Math.floor(root.size * 0.45 / 8) * 8)
        }
        Text {   // ghost preview
            anchors.centerIn: parent
            visible: root.hovered && root.value === "" && !root.isPlayed && root.ghost !== ""
            text: root.ghost
            opacity: 0.28
            color: Theme.ink
            font.family: Theme.px
            font.pixelSize: Math.max(16, Math.floor(root.size * 0.5 / 8) * 8)
        }
    }

    // ---------- Four in a Row cell ----------
    Rectangle {
        visible: root.isFour
        anchors.fill: parent
        color: root.columnHover ? "#8468C8" : Theme.lilacDeep
        antialiasing: false

        Rectangle {   // the hole
            anchors.centerIn: parent
            width: root.size - 14; height: width; radius: width / 2
            color: Theme.paper
            border.width: 3; border.color: Theme.ink
            antialiasing: false
        }
        Rectangle {   // the disc
            id: disc
            anchors.horizontalCenter: parent.horizontalCenter
            y: 7
            visible: root.value !== ""
            width: root.size - 14; height: width; radius: width / 2
            color: root.value === "X" ? Theme.rosePop : Theme.sun
            border.width: 4; border.color: Theme.ink
            antialiasing: false
            Rectangle { x: parent.width * 0.2; y: parent.height * 0.2; width: parent.width * 0.2; height: width
                        color: "#FFFFFF"; opacity: 0.6; antialiasing: false }   // pixel shine
        }
    }

    NumberAnimation {   // the disc drops from the top of its column
        id: drop
        target: disc; property: "y"
        from: -root.row * root.size + 7; to: 7
        duration: 160 + root.row * 70
        easing.type: Easing.OutBounce
    }
    Connections {
        target: root
        function onValueChanged() { if (root.isFour && root.value !== "") drop.restart() }
    }
}
