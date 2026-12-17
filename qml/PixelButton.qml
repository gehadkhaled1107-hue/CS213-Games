import QtQuick

// Chunky arcade button. Moves down when pressed, lifts when hovered.
Item {
    id: root
    property string label: "OK"
    property color tone: Theme.rosePop
    property int fontSize: 16
    property bool selected: false
    signal clicked()

    readonly property int lip: 5
    implicitWidth: txt.implicitWidth + 44
    implicitHeight: fontSize + 34
    width: implicitWidth
    height: implicitHeight
    opacity: enabled ? 1.0 : 0.45

    PixelBox {
        id: box
        width: root.width - root.lip
        height: root.height - root.lip
        color: root.selected ? Theme.sun : root.tone
        shadow: ma.pressed ? 1 : root.lip
        x: ma.pressed ? root.lip - 1 : (ma.containsMouse ? -1 : 0)
        y: ma.pressed ? root.lip - 1 : (ma.containsMouse ? -1 : 0)

        Text {
            id: txt
            anchors.centerIn: parent
            text: root.label
            color: Theme.ink
            font.family: Theme.px
            font.pixelSize: root.fontSize
        }
    }
    MouseArea {
        id: ma
        anchors.fill: parent
        hoverEnabled: true
        cursorShape: Qt.PointingHandCursor
        onClicked: root.clicked()
    }
}
