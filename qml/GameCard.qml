import QtQuick

// One game on the selection screen.
Item {
    id: root
    property int gameId: 0
    property string title: ""
    property string info: ""
    property string glyph: ""
    property color tone: Theme.rosePop
    signal picked(int id)

    width: 292; height: 170

    PixelBox {
        id: card
        width: root.width - 6; height: root.height - 6
        shadow: ma.pressed ? 2 : 6
        x: ma.containsMouse ? -2 : 0
        y: ma.containsMouse ? -4 : 0
        Behavior on y { NumberAnimation { duration: 90 } }

        Rectangle {   // colored icon band
            x: 4; y: 4; width: parent.width - 8; height: 62
            color: root.tone
            Text {
                anchors.centerIn: parent
                visible: root.gameId !== 3
                text: root.glyph
                color: Theme.ink
                font.family: Theme.px
                font.pixelSize: 28
            }
            Row {   // Four in a Row: three discs
                anchors.centerIn: parent
                visible: root.gameId === 3
                spacing: 12
                Repeater {
                    model: [Theme.paper, Theme.sun, Theme.paper]
                    Rectangle { width: 28; height: 28; radius: 14; color: modelData; border.width: 4; border.color: Theme.ink; antialiasing: false }
                }
            }
        }
        Text {
            x: 12; y: 76; width: parent.width - 24
            text: root.title
            color: Theme.ink
            font.family: Theme.px
            font.pixelSize: root.width > 240 ? 14 : 12
            elide: Text.ElideRight
        }
        Text {
            x: 12; y: 102; width: parent.width - 24
            text: root.info
            color: Theme.muted
            wrapMode: Text.WordWrap
            lineHeight: 1.3
            font.family: Theme.px
            font.pixelSize: 8
        }
    }
    MouseArea {
        id: ma
        anchors.fill: parent
        hoverEnabled: true
        cursorShape: Qt.PointingHandCursor
        onClicked: root.picked(root.gameId)
    }
}
