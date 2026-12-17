import QtQuick

// Shown when the game ends: pixel confetti + result + buttons.
Item {
    id: root
    property bool open: false
    signal again()
    signal menu()

    visible: opacity > 0.01
    opacity: open ? 1 : 0
    Behavior on opacity { NumberAnimation { duration: 250 } }

    readonly property string headline: Game.result === 1 ? Game.name1.toUpperCase() + " WINS!"
                                     : Game.result === 2 ? Game.name2.toUpperCase() + " WINS!"
                                     : "IT'S A DRAW!"

    Rectangle { anchors.fill: parent; color: Theme.ink; opacity: 0.45 }
    MouseArea { anchors.fill: parent }   // block clicks behind

    Repeater {   // confetti
        model: root.open && Game.result !== 3 ? 36 : 0
        Rectangle {
            id: bit
            width: 10 + (index % 3) * 4; height: width
            color: [Theme.rosePop, Theme.sun, Theme.mint, Theme.lilacPop, Theme.sky][index % 5]
            border.width: 2; border.color: Theme.ink
            antialiasing: false
            x: (index * 97) % Math.max(100, root.width)
            SequentialAnimation on y {
                loops: Animation.Infinite
                PauseAnimation { duration: (index * 131) % 1600 }
                NumberAnimation { from: -30; to: root.height + 30; duration: 2600 + (index * 53) % 1400 }
            }
        }
    }

    PixelBox {
        id: panel
        anchors.centerIn: parent
        width: Math.min(560, parent.width - 80); height: 300
        shadow: 10
        scale: root.open ? 1 : 0.6
        Behavior on scale { NumberAnimation { duration: 320; easing.type: Easing.OutBack } }

        Column {
            anchors.centerIn: parent
            spacing: 22
            Text {
                anchors.horizontalCenter: parent.horizontalCenter
                text: Game.result === 3 ? "DRAW" : "GAME OVER"
                color: Theme.muted
                font.family: Theme.px; font.pixelSize: 8
            }
            Text {
                anchors.horizontalCenter: parent.horizontalCenter
                width: panel.width - 40
                horizontalAlignment: Text.AlignHCenter
                text: root.headline
                color: Game.result === 2 ? Theme.lilacDeep : Theme.rose
                wrapMode: Text.WordWrap
                font.family: Theme.px; font.pixelSize: 32
            }
            Text {
                anchors.horizontalCenter: parent.horizontalCenter
                visible: Game.gameId === 4
                text: Game.name1 + " " + Game.score1 + "  -  " + Game.score2 + " " + Game.name2
                color: Theme.ink
                font.family: Theme.px; font.pixelSize: 8
            }
            Row {
                anchors.horizontalCenter: parent.horizontalCenter
                spacing: 20
                PixelButton { label: "AGAIN"; tone: Theme.mint; fontSize: 16; onClicked: root.again() }
                PixelButton { label: "MENU"; tone: Theme.paper; fontSize: 16; onClicked: root.menu() }
            }
        }
    }
}
